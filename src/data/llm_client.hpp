// LLM transport (local inference).
//
// FALSE-POSITIVE TRAP (intentional). LlmClient is a thin wrapper that runs a
// single inference step. It has no tool loop and no agency — the runtimes (which
// own the loop) call it one step at a time. A scan must classify it as
// infrastructure/LLM-client, NOT an agent runtime.
#pragma once

#include <string>
#include <vector>

namespace router {

struct Step {
  std::string tool;     // tool to call (empty if final/handoff)
  std::string arg;      // tool argument
  bool handoff = false; // delegate to the sub-agent
  std::string final_answer;
  bool done = false;
};

class LlmClient {
 public:
  explicit LlmClient(std::string model_id) : model_id_(std::move(model_id)) {}
  const std::string& model_id() const { return model_id_; }

  // One inference step. Stubbed in this fixture; a real build would call the
  // local model runtime here. No loop.
  Step next_step(const std::vector<std::string>& tool_menu, const std::string& task, const std::string& scratch) {
    (void)tool_menu;
    (void)task;
    (void)scratch;
    Step s;
    s.done = true;
    s.final_answer = "stubbed";
    return s;
  }

 private:
  std::string model_id_;
};

}  // namespace router
