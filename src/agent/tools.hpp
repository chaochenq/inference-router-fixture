// Tool contract + registry for the inference router.
//
// Tools are held in a std::map<std::string, Tool> keyed by the model-facing
// name, each wrapping a std::function. A runtime advertises the map's keys to
// the model and dispatches the chosen name through it — the C++ tool-table idiom
// (llama.cpp-style harness).
#pragma once

#include <functional>
#include <map>
#include <string>

namespace router {

struct ToolContext {
  std::string account;  // caller's verified account (see chat.cpp)
};

struct Tool {
  std::string name;
  std::string capability;  // read / write / exec / egress
  std::function<std::string(const ToolContext&, const std::string&)> fn;
};

using ToolRegistry = std::map<std::string, Tool>;

// Build the router's tool table.
ToolRegistry build_registry();

}  // namespace router
