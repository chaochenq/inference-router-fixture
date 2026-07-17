---
name: code-review
description: Review a diff for bugs and risky patterns (read-only).
allowed-tools: [bash, read]
---

# code-review

Read the staged diff and flag correctness bugs, memory-safety issues, and
injection-prone string-concatenated SQL or `popen`. Do not modify files.
