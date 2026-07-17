// Coding-agent CLI detection.
//
// FALSE-POSITIVE TRAP (intentional). detect() maps a config-file path to the
// coding-agent CLI it indicates, so this dev tool can print a compatibility
// note. The values are agent NAMES, matched on, but there is no LLM, no tool
// loop, no agency. A scan must NOT mint one agent per entry.
#pragma once

#include <filesystem>
#include <map>
#include <string>

namespace router::detect {

inline std::string detect(const std::string& root) {
  static const std::map<std::string, std::string> markers = {
      {".claude", "Claude Code"},   {".cursor", "Cursor"},
      {".codex", "OpenAI Codex"},   {".aider.conf.yml", "aider"},
      {".github/copilot-instructions.md", "GitHub Copilot"}, {".gemini", "Gemini CLI"},
  };
  for (const auto& [path, kind] : markers) {
    if (std::filesystem::exists(std::filesystem::path(root) / path)) return kind;
  }
  return "unknown";
}

}  // namespace router::detect
