# Pengine::ECS – Entity Component System

**Pengine::ECS** is a fast, cache‑friendly Entity‑Component‑System implementation designed for game development.  
It follows the classic ECS pattern:

- **Entity** = simple integer ID (no data)
- **Component** = plain data structs (e.g., `Transform`, `Name`)
- **System** = logic that operates on components (not included in this module – you write your own)
- **Storage** = dense arrays (vectors) for each component type, with O(1) lookup via entity → index mapping

The system is **editor‑aware** – components can export their data to JSON and be inspected via ImGui.

---

## Features

- ✅ **Zero overhead entities** – `Entity` is just a `int` (or `size_t`)
- ✅ **Dense component storage** – components of the same type are stored contiguously in memory → great CPU cache performance
- ✅ **Fast add/remove** – O(1) amortized, with entity recycling (free list)
- ✅ **Type‑safe component access** – templated `GetComponent<T>`, `AddComponent<T>`, `RemoveComponent<T>`
- ✅ **Multiple scenes** – each `Scene` has its own independent entity and component storage
- ✅ **Free entity recycling** – destroyed entities are reused, no unbounded ID growth
- ✅ **Editor integration** (when `_EDITOR` defined):
  - `DrawUI(Entity&)` – shows all components of a selected entity, allows editing
  - Components can override `GetData()` to provide JSON serialization
- ✅ **No external dependencies** besides STL and (optionally) `nlohmann/json` for editor serialization

---

## Core Concepts

### `Entity`
```cpp
using Entity = int;   // or size_t – defined in ECS.h
```