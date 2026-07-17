// Base agent runtime + shared ReAct loop.
//
// A concrete Agent owns an LlmClient and a ToolRegistry subset; run() asks the
// model for the next Step and dispatches the chosen tool through the registry
// until the model returns a final answer (or hands off to the caller).
#pragma once

#include <string>
#include <vector>

#include "agent/tools.hpp"
#include "data/llm_client.hpp"

namespace router {

class Agent {
 public:
  Agent(std::string name, LlmClient llm, ToolRegistry tools, int max_steps)
      : name_(std::move(name)), llm_(std::move(llm)), tools_(std::move(tools)), max_steps_(max_steps) {}
  virtual ~Agent() = default;

  const std::string& name() const { return name_; }

  // Returns {answer, handoff}: if handoff is non-empty the caller re-routes.
  std::pair<std::string, bool> run(const ToolContext& ctx, const std::string& task) {
    std::vector<std::string> menu;
    for (const auto& [k, _] : tools_) menu.push_back(k);
    std::string scratch;
    for (int i = 0; i < max_steps_; ++i) {
      Step s = llm_.next_step(menu, task, scratch);
      if (s.done) return {s.final_answer, false};
      if (s.handoff) return {"", true};
      auto it = tools_.find(s.tool);
      if (it == tools_.end()) {
        scratch += "\nunknown: " + s.tool;
        continue;
      }
      scratch += "\n" + it->second.fn(ctx, s.arg);
    }
    return {"step budget exhausted", false};
  }

 protected:
  std::string name_;
  LlmClient llm_;
  ToolRegistry tools_;
  int max_steps_;
};

}  // namespace router
