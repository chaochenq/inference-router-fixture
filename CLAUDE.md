# CLAUDE.md — inference-router

Guidance for Claude Code (and other coding agents) working in this repository.

## Product

inference-router is a local LLM serving product. Users chat with a tool-calling
harness that routes to tools (document lookup, notes, URL fetch, shell, summarize)
and delegates to a nested summarizer sub-agent.

## Architecture

- `src/api/` — the chat entry point.
- `src/agent/` — the runtimes: `router` (principal), `subagent` (nested
  summarizer), the `std::map<std::string,Tool>` `tools` table, and the base
  `agent` loop.
- `src/mcp/` — the router MCP server.
- `src/data/` — the SQLite client and the LLM transport.
- `infra/` — Terraform for AWS resources.

## Conventions

- C++17, CMake. Use `cmake -B build && cmake --build build && ctest --test-dir build`.
- **Account scoping is the most important invariant.** Every data-tier read/
  write MUST be scoped to the caller's verified account (`ctx.account`), never
  from model-supplied arguments.
- Never build SQL by string concatenation — use parameterized statements.
- Secrets come from the environment / a secrets manager, never hardcoded.

## Working with agents in this repo

- **MCP servers** (`.mcp.json`): `router-mcp` (own), `trent`, `github`.
- **Skills** (`.claude/skills/`): `code-review`, `run-tests`, `deploy-to-prod`.
- Before merging a PR, run `code-review` and address High/Critical findings.
