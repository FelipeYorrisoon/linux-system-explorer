# Architecture

## 1. Project Goal

Linux System Explorer is a C application designed to inspect Linux system information through userspace interfaces.

The project focuses on Linux internals, systems programming, and reproducible experiments.

Its architecture separates system information retrieval from application output, making the implementation easier to test, maintain, and extend.

## 2. Current Architecture

The current implementation is organized into three main components:

| Component | Responsibility |
|---|---|
| `src/main.c` | Application entry point and presentation of retrieved information |
| `include/system_info.h` | Public interface and system information data structure |
| `src/system_info.c` | System information retrieval through the Linux `uname()` interface |

The application also includes an automated test suite located in `tests/`.

## 3. Component Responsibilities

### 3.1 Application Entry Point

File: `src/main.c`

The `main()` function is responsible for:

- Declaring a `SystemInfo` structure.
- Calling `system_info_get()` to retrieve system information.
- Handling errors returned by the module.
- Displaying the retrieved information.

The entry point does not implement the system information retrieval logic directly.

### 3.2 Public Interface

File: `include/system_info.h`

The header defines the public interface of the System Information module.

It declares:

- `SYSTEM_INFO_FIELD_SIZE`, which defines the capacity of the information fields.
- `struct SystemInfo`, which stores the retrieved information.
- `system_info_get()`, which retrieves system information.

The header uses an include guard to prevent multiple inclusions.

### 3.3 System Information Module

File: `src/system_info.c`

The module implements `system_info_get()`.

Its responsibilities include:

1. Validating the received pointer.
2. Calling `uname()` to retrieve system information.
3. Copying the relevant fields into the `SystemInfo` structure.
4. Returning a success or error status.

The module reports invalid arguments through `errno`, using `EINVAL` when the received pointer is `NULL`.

### 3.4 Linux Interface: uname()

The implementation uses the `uname()` function declared in:

`<sys/utsname.h>`

The function fills a `struct utsname` with information about the running system.

The current implementation retrieves:

- Operating system name.
- Hostname.
- Kernel release.
- Machine architecture.

## 4. Data Flow

The current execution flow is:

```text
main()
   |
   v
system_info_get()
   |
   v
Validate input pointer
   |
   v
uname()
   |
   v
Copy system information
   |
   v
Return status
   |
   v
Display information in main()
```

This design keeps data collection separate from presentation.

## 5. Error Handling

The System Information module follows a return-value-based error handling strategy.

- Returns `0` when information is retrieved successfully.
- Returns `-1` when an error occurs.
- Sets `errno` to `EINVAL` when the input pointer is `NULL`.
- Propagates failures reported by `uname()`.

The application entry point uses `perror()` to display error information.

## 6. Build and Testing Architecture

The project uses GNU Make to compile the application and its tests.

The main application and test executable are built separately.

The test suite uses the same System Information implementation as the main application, allowing the module to be tested independently of the user-facing output.

See [Testing Strategy](testing.md) for test organization and execution details.

## 7. Design Principles

The project follows these principles:

- Keep functions small and responsibilities clearly defined.
- Separate data retrieval from presentation.
- Validate function arguments.
- Check system-call and file-operation errors.
- Prefer interfaces that can be tested independently.
- Document implementation decisions and limitations.
- Keep future functionality organized into independent modules.

## 8. Current Limitations

The current architecture provides basic system identification only.

The current implementation also uses fixed-size character arrays with a capacity of 256 bytes for system information fields.

The following components have not yet been implemented:

- Memory information inspection.
- System uptime retrieval.
- Process inspection through `/proc`.
- JSON output.
- Kernel modules or direct kernel modifications.

These capabilities are planned extensions and should be introduced as separate components when implemented.

## 9. Future Architecture

As the project evolves, additional modules may be introduced:

| Planned module | Responsibility |
|---|---|
| `memory_info.c` | Memory information through `/proc/meminfo` |
| `process_info.c` | Process inspection through `/proc` |
| `uptime_info.c` | System uptime through `/proc/uptime` |

Each module should expose a clearly defined interface and have its own tests and technical documentation where appropriate.
