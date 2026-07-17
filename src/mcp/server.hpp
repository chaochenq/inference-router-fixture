// router-mcp — the app's OWN MCP server.
//
// Exposes two tools over MCP (stdio): run_query (ad-hoc SQL over the index) and
// embed_text. Any MCP host (the router in host mode, or a dev-time coding agent
// via .mcp.json) can connect.
#pragma once

#include <string>

#include "data/db.hpp"

namespace router {

class McpServer {
 public:
  explicit McpServer(Db db) : db_(std::move(db)) {}

  // MCP tool: run an ad-hoc query. VULN (CWE-89): verbatim SQL from the caller.
  std::string run_query(const std::string& sql) { return db_.raw(sql); }

  // MCP tool: embed text into the index.
  std::string embed_text(const std::string& text) { return "embedded " + std::to_string(text.size()) + " chars"; }

 private:
  Db db_;
};

// Tools advertised via ListTools.
inline const char* const kServerName = "router-mcp";

}  // namespace router
