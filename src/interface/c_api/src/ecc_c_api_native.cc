#include "ecc_c_api_native.hh"

#include <algorithm>
#include <any>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <set>
#include <string_view>
#include <unordered_map>
#include <utility>

#include "CTSAPI.hh"
#include "STAInterface.hpp"
#include "congestion_api.h"
#include "density_api.h"
#include "idm.h"
#include "json.hpp"
#include "json_parser.h"
#include "wirelength_api.h"

namespace ecc_c_api {
namespace {

// ECCLOG.error() terminates the process unless ECC_LOGGER_THROW_ON_ERROR is
// set. C API hosts need an error instead, so enable the throwing mode when the
// library is loaded without overriding an explicit host setting.
[[maybe_unused]] const bool logger_throw_on_error = ::setenv("ECC_LOGGER_THROW_ON_ERROR", "1", 0) == 0;

bool drc_initialized = false;

void require_non_empty(const std::string& value, const char* argument_name)
{
  if (value.empty()) {
    throw std::invalid_argument(std::string(argument_name) + " must not be empty");
  }
}

void require_non_empty(const std::filesystem::path& value, const char* argument_name)
{
  require_non_empty(value.string(), argument_name);
}

void require_positive(int32_t value, const char* argument_name)
{
  if (value <= 0) {
    throw std::invalid_argument(std::string(argument_name) + " must be positive");
  }
}

auto dump_json(const nlohmann::json& json) -> std::string
{
  return json.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
}

auto check_cts(const icts::CTSStatus& status, const char* operation) -> bool
{
  if (!status.ok()) {
    throw std::runtime_error(std::string(operation) + " failed: " + status.message);
  }
  return true;
}

auto optional_number(bool valid, double value) -> nlohmann::json
{
  return valid ? nlohmann::json(value) : nlohmann::json(nullptr);
}

// --- iSTA configuration (py_ista_utils.cpp: initStaConfigMapByJSON/ByDict) ---

constexpr std::array<std::string_view, 2> kStaStringKeys = {"-temp_directory_path", "-timing_corner"};
constexpr std::array<std::string_view, 8> kStaIntKeys
    = {"-thread_number", "-output_timing_reports", "-output_timing_features", "-timing_path_limit", "-max_paths", "-nworst",
       "-max_path",      "-path_report_number"};
constexpr std::array<std::string_view, 4> kStaBoolKeys
    = {"-min_slew_degradation", "-adjust_driver_resistance", "-small_rc_fanout_reduction", "-check_constant_capacitance"};
constexpr std::array<std::string_view, 2> kStaDoubleKeys = {"-slack_lesser_than", "-slack_greater_than"};

template <std::size_t N>
auto contains(const std::array<std::string_view, N>& keys, const std::string& key) -> bool
{
  return std::find(keys.begin(), keys.end(), key) != keys.end();
}

void set_sta_value(std::map<std::string, std::any>& config_map, const std::string& key, const std::string& value)
{
  if (contains(kStaStringKeys, key)) {
    config_map[key] = value;
  } else if (contains(kStaIntKeys, key)) {
    config_map[key] = std::stoi(value);
  } else if (contains(kStaBoolKeys, key)) {
    if (value != "0" && value != "1") {
      throw std::invalid_argument(key + " must be 0 or 1");
    }
    config_map[key] = static_cast<int32_t>(value == "1");
  } else if (contains(kStaDoubleKeys, key)) {
    config_map[key] = std::stod(value);
  }
}

auto load_sta_json(const std::filesystem::path& config_path, std::map<std::string, std::any>& config_map) -> bool
{
  std::ifstream config_file(config_path);
  if (!config_file.is_open()) {
    return false;
  }
  nlohmann::json json;
  config_file >> json;

  auto read = [&json](const std::string& key) -> std::string { return ecc::getJsonData(json, {"STA", key}); };
  const std::string hierarchy = read("-hierarchy_verilog");
  if (!hierarchy.empty()) {
    config_map["-hierarchy_verilog"] = hierarchy;
  }
  auto load = [&](const auto& keys) {
    for (const std::string_view key_view : keys) {
      const std::string key(key_view);
      const std::string value = read(key);
      if (!value.empty()) {
        set_sta_value(config_map, key, value);
      }
    }
  };
  load(kStaStringKeys);
  load(kStaIntKeys);
  load(kStaBoolKeys);
  load(kStaDoubleKeys);
  return true;
}

}  // namespace

// --- Shared checks ---

void require_design()
{
  if (dmInst->get_idb_design() == nullptr || dmInst->get_idb_layout() == nullptr) {
    throw NotInitializedError("iDB design and layout must be initialized");
  }
}

void set_drc_initialized(bool initialized)
{
  drc_initialized = initialized;
}

void require_drc_initialized()
{
  if (!drc_initialized) {
    throw NotInitializedError("run_drc requires a successful init_drc");
  }
}

// --- Library information ---

std::string library_version()
{
  return ECC_TOOLS_LIBRARY_VERSION;
}

int abi_version()
{
  return 2;
}

bool has_module(const std::string& module_name)
{
  static constexpr std::array<std::string_view, 16> kModules
      = {"config", "eval", "feature", "flow", "icts", "idb", "idrc", "iemir", "ifp", "ilvs", "imj", "ipw", "ircx", "irt", "ista", "report"};
  return std::find(kModules.begin(), kModules.end(), module_name) != kModules.end();
}

// --- iDB ---

bool idb_init()
{
  dmInst->resetData();
  dmInst->set_idb_builder(new idb::IdbBuilder());
  return dmInst->get_idb_builder() != nullptr;
}

bool tech_lef_init()
{
  const auto tech_lef_path = dmInst->get_config().get_tech_lef_path();
  if (tech_lef_path.empty()) {
    throw std::invalid_argument("the tech LEF path is not configured");
  }
  return dmInst->readLef(std::vector<std::string>{tech_lef_path}, true);
}

bool lef_init(const std::vector<std::string>& lef_paths)
{
  if (lef_paths.empty()) {
    throw std::invalid_argument("lef_paths must contain at least one entry");
  }
  for (const auto& path : lef_paths) {
    require_non_empty(path, "lef_paths entry");
  }
  return dmInst->readLef(lef_paths);
}

bool def_init(const std::filesystem::path& def_path)
{
  require_non_empty(def_path, "def_path");
  return dmInst->readDef(def_path.string());
}

bool verilog_init(const std::filesystem::path& verilog_path, const std::string& top_module)
{
  require_non_empty(verilog_path, "verilog_path");
  return dmInst->readVerilog(verilog_path.string(), top_module);
}

bool lib_init(const std::vector<std::string>& lib_paths, int32_t thread_number)
{
  if (lib_paths.empty()) {
    throw std::invalid_argument("lib_paths must contain at least one entry");
  }
  for (const auto& path : lib_paths) {
    require_non_empty(path, "lib_paths entry");
  }
  require_positive(thread_number, "thread_number");
  dmInst->get_config().set_lib_paths(lib_paths);
  dmInst->get_config().set_thread_number(thread_number);
  return dmInst->readLib(lib_paths);
}

bool lvs_verilog_init(const std::filesystem::path& verilog_path, const std::string& top_module)
{
  require_non_empty(verilog_path, "verilog_path");
  require_non_empty(top_module, "top_module");
  dmInst->get_config().set_verilog_path(verilog_path.string());
  return dmInst->addVerilog(verilog_path.string(), top_module);
}

bool sdc_init(const std::filesystem::path& sdc_path)
{
  require_non_empty(sdc_path, "sdc_path");
  dmInst->get_config().set_sdc_path(sdc_path.string());
  return true;
}

bool spef_init(const std::filesystem::path& spef_path)
{
  require_non_empty(spef_path, "spef_path");
  dmInst->get_config().set_spef_path(spef_path.string());
  return dmInst->readSpef(spef_path.string());
}

bool save_data(const std::filesystem::path& path)
{
  require_non_empty(path, "path");
  return dmInst->saveData(path.string());
}

bool load_data(const std::filesystem::path& path)
{
  require_non_empty(path, "path");
  return dmInst->loadData(path.string());
}

bool reset_data()
{
  dmInst->resetData();
  return true;
}

bool place_instance(const std::string& inst_name, int32_t llx, int32_t lly, const std::string& orient, const std::string& cell_master,
                    const std::string& source)
{
  require_non_empty(inst_name, "inst_name");
  require_non_empty(orient, "orient");
  require_design();
  return dmInst->placeInst(inst_name, llx, lly, orient, cell_master, source);
}

bool add_placement_blockage(int32_t llx, int32_t lly, int32_t urx, int32_t ury)
{
  if (llx > urx || lly > ury) {
    throw std::invalid_argument("blockage box must be ordered as ll <= ur");
  }
  require_design();
  return dmInst->addPlacementBlockage(llx, lly, urx, ury) != nullptr;
}

bool add_routing_blockage(const std::vector<std::string>& layers, int32_t llx, int32_t lly, int32_t urx, int32_t ury, bool except_pg_net)
{
  if (layers.empty()) {
    throw std::invalid_argument("layers must contain at least one entry");
  }
  if (llx > urx || lly > ury) {
    throw std::invalid_argument("blockage box must be ordered as ll <= ur");
  }
  require_design();
  dmInst->addRoutingBlockage(llx, lly, urx, ury, layers, except_pg_net);
  return true;
}

// --- iDB writers ---

bool def_save(const std::filesystem::path& def_path)
{
  require_design();
  require_non_empty(def_path, "def_path");
  return dmInst->saveDef(def_path.string());
}

bool netlist_save(const std::filesystem::path& netlist_path, const std::vector<std::string>& exclude_cell_names,
                  bool is_add_space_for_escape_name)
{
  require_design();
  require_non_empty(netlist_path, "netlist_path");
  // saveVerilog returns nothing: the Verilog writer throws when it cannot open
  // or write the file, and a loaded design rules out its other early return.
  dmInst->saveVerilog(netlist_path.string(), std::set<std::string>(exclude_cell_names.begin(), exclude_cell_names.end()),
                      is_add_space_for_escape_name);
  return true;
}

bool gds_save(const std::filesystem::path& gds_path, const std::filesystem::path& layer_map_path)
{
  require_design();
  require_non_empty(gds_path, "gds_path");
  require_non_empty(layer_map_path, "layer_map_path");
  return dmInst->saveGDSII(gds_path.string(), layer_map_path.string());
}

bool tcl_save(const std::filesystem::path& tcl_path)
{
  require_design();
  require_non_empty(tcl_path, "tcl_path");
  return dmInst->saveMacroTCL(tcl_path.string());
}

bool write_abstract_lef(const std::filesystem::path& lef_path)
{
  require_design();
  require_non_empty(lef_path, "lef_path");
  return dmInst->saveLef(lef_path.string());
}

// --- iDB edits ---

bool set_net(const std::string& net_name, const std::string& net_type)
{
  require_design();
  require_non_empty(net_name, "net_name");
  // An unknown name would become kNone and clear the net's type.
  if (idb::IdbEnum::GetInstance()->get_connect_property()->get_type(net_type) == idb::IdbConnectType::kNone) {
    throw std::invalid_argument("net_type must be one of SIGNAL, ANALOG, POWER, GROUND, CLOCK, TIEOFF, SCAN or RESET, not \"" + net_type
                                + "\"");
  }
  return dmInst->setNetType(net_name, net_type);
}

// --- Evaluation ---

WirelengthResult eval_total_wirelength()
{
  require_design();
  const auto summary = WIRELENGTH_API_INST->totalWL();
  return WirelengthResult{summary.HPWL, summary.FLUTE, summary.HTree, summary.VTree, summary.GRWL};
}

DensityResult eval_cell_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path)
{
  require_positive(bin_count_x, "bin_count_x");
  require_positive(bin_count_y, "bin_count_y");
  require_design();
  const auto density = DENSITY_API_INST->cellDensity(bin_count_x, bin_count_y, save_path.string());
  return DensityResult{density.max_density, density.avg_density};
}

DensityResult eval_pin_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path)
{
  require_positive(bin_count_x, "bin_count_x");
  require_positive(bin_count_y, "bin_count_y");
  require_design();
  const auto density = DENSITY_API_INST->pinDensity(bin_count_x, bin_count_y, save_path.string());
  return DensityResult{density.max_density, density.avg_density};
}

DensityResult eval_net_density(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path)
{
  require_positive(bin_count_x, "bin_count_x");
  require_positive(bin_count_y, "bin_count_y");
  require_design();
  const auto density = DENSITY_API_INST->netDensity(bin_count_x, bin_count_y, save_path.string());
  return DensityResult{density.max_density, density.avg_density};
}

CongestionResult eval_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path)
{
  require_positive(bin_count_x, "bin_count_x");
  require_positive(bin_count_y, "bin_count_y");
  require_design();
  const auto congestion = CONGESTION_API_INST->rudyCongestion(bin_count_x, bin_count_y, save_path.string());
  return CongestionResult{congestion.max_congestion, congestion.total_congestion};
}

CongestionResult eval_lut_rudy_congestion(int32_t bin_count_x, int32_t bin_count_y, const std::filesystem::path& save_path)
{
  require_positive(bin_count_x, "bin_count_x");
  require_positive(bin_count_y, "bin_count_y");
  require_design();
  const auto congestion = CONGESTION_API_INST->lutRudyCongestion(bin_count_x, bin_count_y, save_path.string());
  return CongestionResult{congestion.max_congestion, congestion.total_congestion};
}

CongestionResult eval_egr_congestion(const std::filesystem::path& save_path)
{
  require_design();
  const auto congestion = CONGESTION_API_INST->egrCongestion(save_path.string());
  return CongestionResult{congestion.max_congestion, congestion.total_congestion};
}

// --- iCTS (py_icts.cpp) ---

bool run_cts(const std::filesystem::path& cts_config, const std::filesystem::path& cts_work_dir)
{
  require_design();
  return check_cts(CTS_API_INST.runCTS(cts_config.string(), cts_work_dir.string()), "run_cts");
}

bool cts_report(const std::filesystem::path& path)
{
  return check_cts(CTS_API_INST.report(path.string()), "cts_report");
}

bool destroy_cts()
{
  return check_cts(CTS_API_INST.destroyCTS(), "destroy_cts");
}

std::string cts_timing_feature()
{
  const auto clocks = icts::CTSAPI::outputClockTiming();
  nlohmann::json result;
  result["schema_version"] = 1;
  result["analysis_stage"] = "cts_fast_sta_post_optimization";
  result["availability"] = clocks.empty() ? "unavailable" : "available";
  result["clock_count"] = clocks.size();
  nlohmann::json clock_list = nlohmann::json::array();
  double worst_optimized_skew_ns = 0.0;
  double worst_max_insertion_latency_ns = 0.0;
  std::size_t target_unmet_count = 0U;
  for (const auto& clock : clocks) {
    clock_list.push_back({{"clock", clock.clock},
                          {"sink_count", clock.sink_count},
                          {"target_skew_ns", clock.target_skew_ns},
                          {"initial_skew_ns", clock.initial_skew_ns},
                          {"optimized_skew_ns", clock.optimized_skew_ns},
                          {"min_insertion_latency_ns", clock.min_insertion_latency_ns},
                          {"max_insertion_latency_ns", clock.max_insertion_latency_ns},
                          {"mean_insertion_latency_ns", clock.mean_insertion_latency_ns},
                          {"target_met", clock.target_met}});
    worst_optimized_skew_ns = std::max(worst_optimized_skew_ns, clock.optimized_skew_ns);
    worst_max_insertion_latency_ns = std::max(worst_max_insertion_latency_ns, clock.max_insertion_latency_ns);
    target_unmet_count += clock.target_met ? 0U : 1U;
  }
  result["clocks"] = std::move(clock_list);
  if (!clocks.empty()) {
    result["worst_optimized_skew_ns"] = worst_optimized_skew_ns;
    result["worst_max_insertion_latency_ns"] = worst_max_insertion_latency_ns;
    result["target_unmet_count"] = target_unmet_count;
  }
  return dump_json(result);
}

std::string cts_clock_graph()
{
  const auto graph = icts::CTSAPI::outputClockGraph();
  nlohmann::json result;
  result["timing_source"] = graph.timing_source;
  result["arrival_reference"] = graph.arrival_reference;
  nlohmann::json clocks = nlohmann::json::array();
  for (const auto& network : graph.clocks) {
    nlohmann::json clock;
    clock["name"] = network.name;
    clock["net_name"] = network.net_name;
    clock["timing_available"] = network.timing_available;
    clock["diagnostic"] = network.diagnostic;
    clock["roots"] = network.roots;
    nlohmann::json nodes = nlohmann::json::array();
    for (const auto& node : network.nodes) {
      nlohmann::json states = nlohmann::json::array();
      for (const auto& state : node.timing_states) {
        states.push_back({{"analysis", state.analysis},
                          {"source_edge", state.source_edge},
                          {"local_edge", state.local_edge},
                          {"predecessor", state.predecessor},
                          {"arrival_ns", optional_number(state.arrival_valid, state.arrival_ns)},
                          {"slew_ns", optional_number(state.slew_valid, state.slew_ns)}});
      }
      nodes.push_back({{"id", node.id},
                       {"name", node.name},
                       {"instance_name", node.instance_name},
                       {"pin_name", node.pin_name},
                       {"master", node.master},
                       {"kind", node.kind},
                       {"cell_role", node.cell_role},
                       {"x_dbu", node.x_dbu},
                       {"y_dbu", node.y_dbu},
                       {"position_valid", node.position_valid},
                       {"sink", node.sink},
                       {"inactive", node.inactive},
                       {"arrival_ns", optional_number(node.arrival_valid, node.arrival_ns)},
                       {"slew_ns", optional_number(node.slew_valid, node.slew_ns)},
                       {"timing_states", std::move(states)}});
    }
    clock["nodes"] = std::move(nodes);
    nlohmann::json edges = nlohmann::json::array();
    for (const auto& edge : network.edges) {
      edges.push_back({{"from", edge.from},
                       {"to", edge.to},
                       {"cell_arc", edge.cell_arc},
                       {"negative_unate", edge.negative_unate},
                       {"net_name", edge.net_name},
                       {"cell_master", edge.cell_master}});
    }
    clock["edges"] = std::move(edges);
    clocks.push_back(std::move(clock));
  }
  result["clocks"] = std::move(clocks);
  return dump_json(result);
}

// --- iSTA (py_ista.cpp, py_ista_utils.cpp) ---

bool init_sta(const std::optional<std::filesystem::path>& config, const std::map<std::string, std::string>& config_dict,
              const std::vector<std::string>& min_lib_paths)
{
  require_design();
  std::map<std::string, std::any> config_map;
  if (config.has_value() && !load_sta_json(*config, config_map)) {
    return false;
  }
  for (const auto& [key, value] : config_dict) {
    if (key == "-hierarchy_verilog") {
      config_map[key] = value;
    } else if (!value.empty()) {
      set_sta_value(config_map, key, value);
    }
  }
  config_map["-min_lib_paths"] = min_lib_paths;

  // Start every init from a fresh STA session, and release partial state on
  // failure the same way the Tcl init_sta command does.
  if (STAI.isInitialized()) {
    STAI.destroySTA();
  }
  try {
    if (STAI.initSTA(std::move(config_map))) {
      return true;
    }
  } catch (...) {
    STAI.destroySTA();
    throw;
  }
  STAI.destroySTA();
  return false;
}

bool prepare_timing_model()
{
  STAI.prepareTimingModel();
  return true;
}

bool export_timing_model()
{
  (void) STAI.exportTimingModel();
  return true;
}

bool run_sta()
{
  STAI.runSTA();
  return true;
}

bool extract_lib()
{
  STAI.extractLib();
  return true;
}

bool destroy_sta()
{
  STAI.destroySTA();
  return true;
}

bool is_model_ready()
{
  return STAI.isModelReady();
}

bool is_timing_ready()
{
  return STAI.isTimingReady();
}

std::string sta_clock_graph()
{
  const auto graph = STAI.exportClockTreeGraph();
  nlohmann::json result;
  result["timing_source"] = "ista";
  result["source_edge"] = "rise";
  result["diagnostics"] = graph.diagnostics;
  nlohmann::json clocks = nlohmann::json::array();
  for (const auto& clock : graph.clocks) {
    std::unordered_map<std::string, std::uint64_t> node_id_by_name;
    node_id_by_name.reserve(clock.nodes.size());
    for (std::size_t index = 0U; index < clock.nodes.size(); ++index) {
      node_id_by_name.emplace(clock.nodes[index].name, static_cast<std::uint64_t>(index));
    }
    auto node_id = [&node_id_by_name](const std::string& name) -> nlohmann::json {
      const auto found = node_id_by_name.find(name);
      return found == node_id_by_name.end() ? nlohmann::json(nullptr) : nlohmann::json(found->second);
    };

    nlohmann::json item;
    item["name"] = clock.name;
    item["master_clock"] = clock.master_clock_name;
    item["source_edge"] = clock.source_edge;
    item["timing_available"] = clock.timing_available;
    item["diagnostics"] = clock.diagnostics;
    nlohmann::json nodes = nlohmann::json::array();
    for (std::size_t index = 0U; index < clock.nodes.size(); ++index) {
      const auto& node = clock.nodes[index];
      nlohmann::json states = nlohmann::json::array();
      for (const auto& state : node.timing_states) {
        states.push_back({{"analysis", state.analysis},
                          {"source_edge", state.source_edge},
                          {"local_edge", state.local_edge},
                          {"predecessor", node_id(state.predecessor)},
                          {"arrival_ns", state.arrival_ns ? nlohmann::json(*state.arrival_ns) : nlohmann::json(nullptr)},
                          {"slew_ns", state.slew_ns ? nlohmann::json(*state.slew_ns) : nlohmann::json(nullptr)}});
      }
      nodes.push_back({{"id", static_cast<std::uint64_t>(index)},
                       {"name", node.name},
                       {"instance_name", node.instance_name},
                       {"pin_name", node.pin_name},
                       {"master", node.master},
                       {"kind", node.kind},
                       {"cell_role", node.cell_role},
                       {"x_dbu", node.x_dbu},
                       {"y_dbu", node.y_dbu},
                       {"position_valid", node.position_valid},
                       {"sink", node.sink},
                       {"timing_states", std::move(states)}});
    }
    item["nodes"] = std::move(nodes);
    nlohmann::json roots = nlohmann::json::array();
    for (const auto& root : clock.roots) {
      nlohmann::json id = node_id(root);
      if (!id.is_null()) {
        roots.push_back(std::move(id));
      }
    }
    item["roots"] = std::move(roots);
    nlohmann::json edges = nlohmann::json::array();
    for (const auto& edge : clock.edges) {
      nlohmann::json from = node_id(edge.from);
      nlohmann::json to = node_id(edge.to);
      if (from.is_null() || to.is_null()) {
        continue;
      }
      edges.push_back({{"from", std::move(from)},
                       {"to", std::move(to)},
                       {"cell_arc", edge.cell_arc},
                       {"negative_unate", edge.negative_unate},
                       {"net_name", edge.net_name},
                       {"cell_master", edge.cell_master}});
    }
    item["edges"] = std::move(edges);
    clocks.push_back(std::move(item));
  }
  result["clocks"] = std::move(clocks);
  return dump_json(result);
}

}  // namespace ecc_c_api
