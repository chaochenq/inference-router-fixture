---
name: run-tests
description: Build and run the test suite.
allowed-tools: [bash, read]
---

# run-tests

Run `cmake -B build && cmake --build build && ctest --test-dir build` and report
failures.
