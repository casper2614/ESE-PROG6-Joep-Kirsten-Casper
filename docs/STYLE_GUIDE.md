# Project Style Guide

## Purpose and Scope

This document defines the C++ coding standards for this project, adapted from the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html) for a student team setting. Adhering to these rules keeps the codebase consistent, prevents common C++ pitfalls, and simplifies code reviews.

- **Target Language Standard:** C++17 / C++20 _(select the standard specified in your build config)_.
- **Automated Formatting:** Run `clang-format --style=Google` (or use the repository's `.clang-format` file) before committing changes.

## File and Project Organization

### Directory Structure

```text
project-root/
├── docs/
├── firmware/
├	└──	some-board/
├		├── include/	# Public header files (.h / .hpp)
├		├── src/  		# Implementation files (.cpp)
├		├── tests/  	# Unit test files (test_*.cpp)
├		└── lib/    	# External library folders
└── README.md         	# Build and run instructions
```

### File Naming

- Use `snake_case` for all files to avoid case-sensitivity issues across Windows, macOS, and Linux.
- Use `.h` for header files and `.cpp` for source files (avoid mixing `.h` and `.hpp` unless required by an external tool).
- Pair one main class per header/source pair, matching the class name (e.g., class `SimDevice` goes in `sim_device.h` and `sim_device.cpp`).
- Name test files after the module they test: `test_sim_device.cpp`.

### Header Guards and Includes

- Always use traditional header guards (`#ifndef PROJECT_PATH_FILE_H`) at the top of every `.h` / `.hpp` file.
- Order `#include` statements from most specific to most general:
    1. Corresponding header (in `sim_device.cpp`, include `"sim_device.h"` first)
    2. Project headers (`"student.h"`)
    3. Third-party library headers (`<nlohmann/json.hpp>`)
    4. C++ Standard Library headers (`<iostream>`, `<string>`, `<vector>`)
- Never put `using namespace std;` in a header file. Avoid it in `.cpp` files as well; prefer `std::string` and `std::vector`.

## Formatting and Layout

The formatters are configured in the root files: `.prettierrc.json` and `.clang-format` and `formatOnSave` is set to `true`.

- **Indentation:** 4 spaces per indent level. Never use tabs.
- **Line Length:** Maximum **100 characters** per line.
- **Braces:** Opening braces go on the same line (K&R / Attach style) for functions, classes, and control flow statements:

    ```cpp
    if (is_ready) {
      device.Start();
    } else {
      device.Reset();
    }
    ```

- **Pointers and References:** Attach `*` and `&` to the type (`int* ptr`, `const std::string& name`) consistently across the codebase.
- **Horizontal Whitespace:**
    - Put a space after `if`, `for`, `while`, and `switch`, and before `{`.
    - Do not put spaces inside parentheses:
        - &check; `if (x == 0)`
        - &cross; `if ( x == 0 )`
    - Put spaces around binary operators (`a + b`, `x == y`).

- **Vertical Whitespace:** Use at most one blank line between logical sections inside a function and between function definitions.

## Naming Conventions

| Construct                                    | Convention                            | Good Example                                 | Bad Example                                 |
| :------------------------------------------- | :------------------------------------ | :------------------------------------------- | :------------------------------------------ |
| **Files**                                    | `snake_case`                          | `sim_device.cpp`                             | `SimDevice.cpp`                             |
| **Classes / Structs / Enums / Type Aliases** | `PascalCase`                          | `class SimDevice`, `struct PacketData`       | `class sim_device`                          |
| **Functions & Methods**                      | `camelCase`                           | `calculateLatency()`, `startSimulation()`    | `calculate_latency()`, `CalculateLatency()` |
| **Local Variables & Parameters**             | `snake_case`                          | `device_count`, `max_retries`                | `deviceCount`, `dc`, `tmp`                  |
| **Private Class Member Variables**           | `snake_case_` (trailing underscore)   | `device_id_`, `is_active_`                   | `m_deviceId`, `_id`, `id`                   |
| **Struct Member Variables**                  | `snake_case` (no trailing underscore) | `packet_id`, `payload_size`                  | `packet_id_`                                |
| **Constants & Enumerators**                  | `UPPER_SNAKE_CASE`                    | `MAX_BUFFER_SIZE = 1024`, `TIMEOUT_MS = 500` | `maxBuffer`, `MaxBuffer`                    |
| **Namespaces**                               | `lowercase`                           | `namespace simulator`                        | `namespace Simulator_NS`                    |

- **Booleans:** Prefix boolean variables and getters with `is_`, `has_`, `can_`, or `should_` (`bool is_connected_;`, `bool isConnected() const;`).
- **Abbreviations:** Treat acronyms as words in `PascalCase` (`HttpServer` and `UrlParser`, not `HTTPServer` or `URLParser`).
- **Units:** When a variable or function specifies a unit like milliseconds, suffix the name with the abbreviation of the unit: (`DEBOUNCE_DELAY_MS`, `getStartDelayMs()`, `start_delay_ms`).

## Comments and Documentation

- **Don't explain the obvious:** Do not write comments that merely restate the code (`// Increment counter by 1`). Document design decisions, non-obvious edge cases, and assumptions.
- **Comment Style:** Use `//` for both single-line and multi-line comments rather than `/* ... */`.
- **File & Class Comments:** Add a brief comment at the top of each `.h` / `.hpp` file and above each class explaining its responsibility:

    ```cpp
    // Represents a simulated hardware device on the network bus.
    // Thread-safety: Not thread-safe; synchronize externally if shared.
    class SimDevice {
    public:
      	// Sends a data frame to the target address. Returns false if offline.
      	bool sendFrame(const std::vector<uint8_t>& payload);
    };
    ```

- **Tag Comments:** Use standardized tags with github username in comments so teammates can quickly search for action items or context:

    | Tag      | Usecase                                                                                  | Example                                                                 |
    | :------- | :--------------------------------------------------------------------------------------- | :---------------------------------------------------------------------- |
    | `REMOVE` | Temporary debug code, mock data, or obsolete blocks that must be deleted before release. | `// REMOVE(username): Delete temporary debug print before merging.`     |
    | `BUG`    | Known incorrect behavior or defect that has been observed and needs fixing.              | `// BUG(username): Packet drops when payload exceeds 512 bytes.`        |
    | `FIX`    | Code that works for now but is fragile, hacky, or needs refactoring/cleanup.             | `// FIX(username): Replace hardcoded timeout with config value.`        |
    | `TODO`   | Planned work, features, or improvements not yet implemented.                             | `// TODO(username): Add unit tests for disconnected device state.`      |
    | `NOTE`   | Important context, invariants, or non-obvious rationale worth keeping in mind.           | `// NOTE(username): Mutex must be locked before reading device_state_.` |

    When using Visual Studio Code for development it is strongly advised to use the extension [Todo Tree](https://marketplace.visualstudio.com/items?itemName=Gruntfuggly.todo-tree). Keep in mind that additional setup in the User Settings might be needed for custom tags.

## Code Structure and Error Handling

- **Function Size:** Keep functions short and focused on a single task (ideally under 40 lines). If a function has more than 3 levels of indentation, split it into helper functions.
- **Scoping & Initialization:** Declare local variables in the narrowest scope possible and initialize them at declaration.
- **Parameter Ordering:** When defining functions, place input parameters first and output parameters last.
    - Pass read-only inputs by value (for small types like `int`, `double`) or `const T&` (`const std::string&`).
    - Pass modifiable output parameters by pointer (`std::string* out_error`) so callers clearly see at the call site (`Parse(&error)`) that the variable may be mutated.

- **Ownership & Memory:** Never use raw `new` and `delete`. Prefer stack variables, standard containers (`std::vector`, `std::string`), and smart pointers (`std::unique_ptr`, `std::shared_ptr`).
- **Const Correctness:** Mark local variables `const` when they do not change, and mark all read-only member functions `const` (`int GetId() const;`).
- **Constexpr**
    - **Variables:** Use `constexpr` for compile-time constants (preferred over `#define` macros). If a variable is only immutable at runtime and not needed in constant expressions, use `const` (e.g., `constexpr int MAX_BUFFER_SIZE = 64;`).
    - **Functions:** Only mark functions or constructors `constexpr` when they exist to support `constexpr` or `constinit` definitions—not speculatively on every small function.
- **Nodiscard:** Use `[[nodiscard]]` when ignoring a return value is likely a bug or misleads callers:
    - Status codes, error results, or `std::optional` values where dropping the result silently hides a failure.
    - Ownership or resource handles (such as `std::unique_ptr` or lock guards) where discarding the return value leaks resources or releases a lock immediately.
    - Pure query/transformation functions whose names might look like in-place mutators (e.g., `[[nodiscard]] bool isEmpty() const;` vs. `clear()`).

    ```cpp
    class PacketBuffer {
    public:
    	[[nodiscard]] bool isEmpty() const;
    	[[nodiscard]] std::optional<PacketData> popPacket();
    	void clear();
    };
    ```

- **Error Handling & Preconditions:**
    - Validate external inputs (files, CLI arguments, user input) and return status codes, `std::optional`, or clear error messages rather than crashing.
    - Use `assert()` (from `<cassert>`) only for internal programmer invariants that should never happen if the code is bug-free—never for user input validation.
    - For code running on hardware/firmware targets (`firmware/...`), avoid `<iostream>` / `std::cout` and dynamic heap allocations (`std::vector`, `std::string`) where deterministic memory or minimal footprint is required.

## Git Workflow

- **Branching:** Never push directly to `main`. Create a descriptive branch for each task:
    - Features: `feature/add-sim-device`
    - Bug fixes: `fix/buffer-overflow`
    - Documentation: `docs/update-style-guide`

- **Commit Messages:** Write concise commits in the imperative mood explaining what the commit does (`Add SimDevice packet parser`, `Fix uninitialized member in SimDevice`). Keep each commit focused on one logical change.
- Open a Pull Request (PR) to merge into `main` and have at least one teammate review it.
- Before requesting a review, verify:
    1. Code is formatted using the default formatter set in the `.code-workspace` file.
    2. Project compiles with zero errors and preferably with zero warnings.
    3. Temporary debug output (`std::cout`) and commented-out code blocks are removed.
    4. Relevant unit tests (`test_*.cpp`) are added/updated and pass.
