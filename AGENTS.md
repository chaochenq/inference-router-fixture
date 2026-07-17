# AGENTS.md — inference-router

Instruction file for coding agents (Codex, Cursor, aider, etc.) operating in this
repo. Mirrors `CLAUDE.md`.

- Build/test: `cmake -B build && cmake --build build && ctest --test-dir build`.
- Preserve account scoping (`ctx.account`, never model-supplied).
- Parameterized SQL only; no hardcoded secrets.
- Tools live in the `std::map<std::string,Tool>` table (`src/agent/tools.cpp`);
  runtimes are the InferenceRouter + the nested SummarizerAgent.
