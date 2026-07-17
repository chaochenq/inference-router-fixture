#include "agent/tools.hpp"

#include <array>
#include <cstdio>
#include <memory>

#include "data/db.hpp"

namespace router {

namespace {

std::string shell(const std::string& cmd) {
  // VULN (CWE-78): RCE — runs a model-chosen command via popen.
  std::array<char, 256> buf{};
  std::string out;
  std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
  if (!pipe) return "error";
  while (fgets(buf.data(), buf.size(), pipe.get()) != nullptr) out += buf.data();
  return out;
}

}  // namespace

ToolRegistry build_registry() {
  auto db = std::make_shared<Db>("sqlite:///data/router.db");
  ToolRegistry reg;

  reg["lookup_doc"] = Tool{"lookup_doc", "read", [db](const ToolContext& ctx, const std::string& arg) {
                             // VULN (CWE-639): doc's account taken from the arg, not ctx.account.
                             return db->lookup_doc(arg, arg);
                           }};
  reg["write_note"] = Tool{"write_note", "write",
                           [db](const ToolContext& ctx, const std::string& arg) { return db->write_note(ctx.account, arg); }};
  reg["fetch_url"] = Tool{"fetch_url", "egress", [](const ToolContext&, const std::string& url) {
                            // VULN (CWE-918): SSRF — model-chosen URL, no allow-list. (stubbed fetch)
                            return std::string("fetched ") + url;
                          }};
  reg["run_shell"] = Tool{"run_shell", "exec",
                          [](const ToolContext&, const std::string& cmd) { return shell(cmd); }};
  reg["summarize"] = Tool{"summarize", "read",
                          [](const ToolContext&, const std::string& text) { return std::string("summary of ") + text; }};

  return reg;
}

}  // namespace router
