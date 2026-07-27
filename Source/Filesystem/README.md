# Pengine::FS – File System & Game Project Management

**Pengine::FS** is a cross‑platform file system utility module that handles:

- Reading and writing text files
- Working with JSON (via `nlohmann::json`)
- Managing game projects (`.pengine` or custom format)
- Editor‑specific save/load operations for settings and game definitions
- Retrieving executable paths and home directories

> 💡 Embedded resources (files compiled into the executable) are handled by a separate **RCM** (Resource Compiler & Manager) tool – not by this FS module. FS deals only with external files on disk.

---

## Features

| Feature                     | Description                                                       |
|-----------------------------|-------------------------------------------------------------------|
| **Path helpers**            | `GetHomePath()`, `GetExecutablePath()`, `GetExecutableDirectory()` |
| **Text file I/O**           | `ReadText()` returns content via `std::string`, `Write()` writes   |
| **JSON support**            | `SaveJson()` / `OpenJson()` using `nlohmann::json`                |
| **Game project handling**   | `Game` struct with name and default scene; save/load/compile      |
| **Editor vs Runtime**       | Different macros (`_EDITOR`) enable editor‑specific functions     |
| **Error reporting**         | Functions return `WTCode` for success/failure, integrated with WatchTower |
| **Cross‑platform**          | Uses `std::filesystem::path` – works on Windows, Linux, macOS     |

---

## Dependencies

- **C++17** (for `std::filesystem`)
- **nlohmann/json** – header‑only JSON library
- **WatchTower** – error logging and `WTCode` result type
- **Utilities.h** – may contain `EditorSettings` definition (required when `_EDITOR` is defined)

Make sure `nlohmann/json.hpp` is in your include path.