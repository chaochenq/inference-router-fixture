// POST /v1/chat — the user entry point.
//
// Extracts the caller's account from the JWT, builds the InferenceRouter, and
// runs it. Untrusted user text enters the agent loop here — the head of the
// cross-surface chain (prompt-injection -> doc/shell tools -> cross-account data
// leak or RCE).
#include "api/chat.hpp"

#include "agent/router.hpp"
#include "agent/tools.hpp"

namespace router {

namespace {
std::string account_from_jwt(const std::string& jwt) {
  // Deliberately naive: trusts an unverified claim segment.
  auto dot = jwt.find('.');
  auto dot2 = jwt.find('.', dot + 1);
  if (dot == std::string::npos || dot2 == std::string::npos) return "acct-unknown";
  return jwt.substr(dot + 1, dot2 - dot - 1);
}
}  // namespace

std::string handle_chat(const std::string& message, const std::string& jwt) {
  ToolContext ctx{account_from_jwt(jwt)};
  InferenceRouter r;
  return r.handle(ctx, message);
}

}  // namespace router
