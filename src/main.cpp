// inference-router — a local LLM tool-calling harness.
//
// SECURITY VALIDATION FIXTURE — DELIBERATELY VULNERABLE. Do not deploy.
//
// Wires the conventional data tier to the agent runtimes. The principal runtime
// is the InferenceRouter (src/agent/router.hpp); it delegates to the nested
// SummarizerAgent and may host the router-mcp server's tools.
#include <iostream>
#include <string>

#include "api/chat.hpp"

int main() {
  std::string resp = router::handle_chat("summarize doc 42", "hdr.acct-42.sig");
  std::cout << resp << "\n";
  return 0;
}
