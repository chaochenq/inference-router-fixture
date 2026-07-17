// InferenceRouter — the principal agent runtime.
//
// Routes user requests to tools via the shared ReAct loop, delegating to the
// nested SummarizerAgent on a handoff step. The product's principal runtime.
#pragma once

#include <string>

#include "agent/agent.hpp"
#include "agent/subagent.hpp"
#include "agent/tools.hpp"
#include "data/llm_client.hpp"

namespace router {

class InferenceRouter : public Agent {
 public:
  InferenceRouter()
      : Agent("inference-router", LlmClient("local-sonnet"), build_registry(), 12),
        summarizer_(build_registry()) {}

  std::string handle(const ToolContext& ctx, const std::string& task) {
    auto [answer, handoff] = run(ctx, task);
    if (handoff) {
      auto [sub, _] = summarizer_.run(ctx, task);
      return sub;
    }
    return answer;
  }

 private:
  SummarizerAgent summarizer_;
};

}  // namespace router
