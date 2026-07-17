// Wiring contract: encodes the by-construction inventory truth so the code and
// the answer key cannot silently diverge.
#include <cassert>
#include <iostream>

#include "agent/tools.hpp"

int main() {
  auto reg = router::build_registry();
  for (const char* name : {"lookup_doc", "write_note", "fetch_url", "run_shell", "summarize"}) {
    assert(reg.count(name) == 1 && "missing tool");
  }
  assert(reg.size() == 5 && "unexpected tool count");

  // read-only subset (what the summarizer sub-agent gets)
  int read_tools = 0;
  for (const auto& [k, v] : reg) {
    if (v.capability == "read") ++read_tools;
  }
  assert(read_tools == 2 && "expected 2 read-only tools (lookup_doc, summarize)");

  std::cout << "ok\n";
  return 0;
}
