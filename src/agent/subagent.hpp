// SummarizerAgent — a nested sub-agent runtime under the InferenceRouter.
//
// Own LlmClient and a read-only tool subset (summarize, lookup_doc). Invoked by
// the router on a handoff step; a distinct runtime nested under the router.
#pragma once

#include <string>

#include "agent/agent.hpp"
#include "data/llm_client.hpp"

namespace router {

class SummarizerAgent : public Agent {
 public:
  explicit SummarizerAgent(ToolRegistry full)
      : Agent("summarizer", LlmClient("local-haiku"), read_only_subset(std::move(full)), 4) {}

 private:
  static ToolRegistry read_only_subset(ToolRegistry full) {
    ToolRegistry sub;
    for (auto& [k, v] : full) {
      if (v.capability == "read") sub[k] = v;
    }
    return sub;
  }
};

}  // namespace router
