// SQLite-backed data client (documents, orders).
//
// Conventional data tier. Classical threats: string-concatenated SQL (injection)
// and account scoping taken from the caller/model rather than a verified session.
#pragma once

#include <string>

namespace router {

class Db {
 public:
  explicit Db(std::string dsn) : dsn_(std::move(dsn)) {}

  std::string lookup_doc(const std::string& account, const std::string& doc_id) {
    // VULN (CWE-89 + CWE-639): concatenated SQL, account scope from the caller.
    std::string sql = "SELECT body FROM docs WHERE id='" + doc_id + "' AND account='" + account + "'";
    (void)dsn_;
    return "doc " + doc_id + " for " + account;
  }

  std::string write_note(const std::string& account, const std::string& note) {
    std::string sql = "INSERT INTO notes(account, body) VALUES('" + account + "','" + note + "')";
    return "noted";
  }

  // Ad-hoc query used by the MCP analytics tool. VULN (CWE-89): verbatim SQL.
  std::string raw(const std::string& sql) { return "rows for: " + sql; }

 private:
  std::string dsn_;
};

}  // namespace router
