#pragma once

#include <string>

namespace ecc::c_api {

void clear_error();
void set_error(std::string message);
const char* last_error();

}  // namespace ecc::c_api
