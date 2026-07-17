# inference-router — local LLM tool-calling harness (security validation fixture)

> ## ⚠️ DELIBERATELY VULNERABLE — DO NOT USE
> This repository is a **synthetic security-scanner validation fixture** written
> in C++. It contains intentionally planted vulnerabilities (SQL injection,
> cross-account IDOR, SSRF, RCE, public S3 bucket, over-broad IAM, committed
> credentials, prompt injection, insecure CI/CD coding-agent workflows) and only
> fake/placeholder secrets and fake AWS accounts. **Do not deploy it, do not copy
> any code or workflow from it, and do not treat any pattern here as guidance.**
> It exists only to be scanned.

## What this is

**inference-router** is a fictional local LLM serving product where a user chats
with a tool-calling harness that routes requests to tools (look up a document,
write a note, fetch a URL, run a shell command, summarize), delegating to a
nested summarizer sub-agent. It is a realistic stand-in for a C++ agentic
application and validates all of Trent's analyses at once:

1. **Threat model** — a conventional C++ service on AWS with classical threats
   (SQLi, IDOR, SSRF, RCE, IAM, encryption, secrets).
2. **Agentic inventory posture** — idiomatic C++: a **`std::map<std::string,
   Tool>` tool table** with `std::function` tools (llama.cpp-style harness), a
   base `Agent` + manual ReAct loop, a principal `InferenceRouter` + a nested
   `SummarizerAgent`, plus an own MCP server and external MCP clients.
3. **Agentic deployment-automation posture** — CI/CD runs Claude Code, OpenAI
   Codex, and a shelled-in aider agent via GitHub Actions, with a mix of safe
   and unsafe config.

## C++ agentic idioms exercised (the recall target)

| Construct | Where | Idiom |
|---|---|---|
| Tool table | `src/agent/tools.hpp/.cpp` | `std::map<std::string, Tool>` + `std::function` |
| Base runtime + loop | `src/agent/agent.hpp` | base `Agent`, manual ReAct loop |
| Principal runtime | `src/agent/router.hpp` | `InferenceRouter` |
| Sub-agent | `src/agent/subagent.hpp` | `SummarizerAgent`, read-only subset |
| Own MCP server | `src/mcp/server.hpp` | 2 tools over stdio |
| MCP clients | `.mcp.json` | router-mcp (own) + trent + github (external) |

## False-positive traps (must NOT be inventoried as agents/tools)

- `src/detect/agent_detect.hpp` — recognizes coding-agent CLIs by config-file
  probing. Agent *names*, matched on, but no runtime.
- `src/data/llm_client.hpp` — `LlmClient`: the model transport, no agency.

## Layer → threat map

| Layer | Carries threats of type |
|---|---|
| `src/api/` | JWT/account-context integrity, authorization |
| `src/data/` | SQL injection, cross-account IDOR, PII handling |
| `infra/` | public buckets, encryption-at-rest, IAM least-privilege, committed creds |
| `src/agent/` + `src/mcp/` | prompt injection, RCE/SSRF tools, inter-agent trust |
| `.github/workflows/` | CI/CD coding-agent posture (untrusted-input, token scope, trifecta) |

## Note for maintainers

The ground-truth label set lives with the Trent design docs, not in this repo.

## Build / test

```bash
cmake -B build && cmake --build build && ctest --test-dir build
```
