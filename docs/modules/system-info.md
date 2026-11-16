# System Information Module

## 1. Overview

The System Information module is responsible for retrieving basic
information about the operating system and exposing it through a
structured C interface.

It is part of the Linux System Explorer project and represents the
first modular implementation of the application.

The module currently retrieves:

- Operating system name
- Hostname
- Kernel release
- Machine architecture

## 2. Files

| File | Responsibility |
|---|---|
| `include/system_info.h` | Public interface and data structure |
| `src/system_info.c` | System information retrieval |
| `src/main.c` | Application entry point |
| `tests/test_system_info.c` | Automated tests |

## 3. Data Structure

The module defines the `SystemInfo` structure:

```c
#define SYSTEM_INFO_FIELD_SIZE 256

struct SystemInfo {
    char system[SYSTEM_INFO_FIELD_SIZE];
    char hostname[SYSTEM_INFO_FIELD_SIZE];
    char kernel_release[SYSTEM_INFO_FIELD_SIZE];
    char architecture[SYSTEM_INFO_FIELD_SIZE];
};
```

Each field stores one piece of system information as a
null-terminated character array.

The `SYSTEM_INFO_FIELD_SIZE` constant centralizes the capacity
of these fields.

## 4. Public Function

```c
int system_info_get(struct SystemInfo *info);
```

The function receives a pointer to a `SystemInfo` structure and
populates its fields with information obtained from the operating
system.

### Return values

| Return value | Meaning |
|---|---|
| `0` | Information retrieved successfully |
| `-1` | An error occurred |

### Error handling

The function checks whether the received pointer is `NULL`.

If it is, the function:

- Sets `errno` to `EINVAL`.
- Returns `-1`.

If the `uname()` call fails, the function returns `-1`, preserving
the error reported by the underlying call.

## 5. Linux Interface: uname()

The implementation uses the `uname()` function provided by
`<sys/utsname.h>`.

It fills a `struct utsname` with information about the system.

The module maps the following fields:

| SystemInfo field | utsname field |
|---|---|
| `system` | `sysname` |
| `hostname` | `nodename` |
| `kernel_release` | `release` |
| `architecture` | `machine` |

The information is copied into the module's public structure
using `snprintf()`.

## 6. Internal Operation

The function follows this sequence:

1. Receive a pointer to `struct SystemInfo`.
2. Validate that the pointer is not `NULL`.
3. Declare a local `struct utsname`.
4. Call `uname()` to retrieve system information.
5. Copy the relevant fields into `SystemInfo`.
6. Return `0` when the operation succeeds.

## 7. Error Handling Strategy

The module uses return codes to communicate success or failure.

For invalid input, it uses `EINVAL` to indicate that the supplied
argument is invalid.

For failures reported by `uname()`, the function propagates the
failure through its return value.

The application entry point uses `perror()` to display the
associated error message.

## 8. Testing

Automated tests are located in:

`tests/test_system_info.c`

The current test suite covers:

### Valid pointer

Verifies that:

- The function returns `0`.
- All four fields are populated with values matching a direct
  `uname()` query.

### NULL pointer

Verifies that:

- The function returns `-1`.
- `errno` is set to `EINVAL`.

## 9. Build and Execution

Build the application:

```bash
make
```

Run the application:

```bash
./linux-system-explorer
```

Build and execute the tests:

```bash
make test
```

Remove generated binaries:

```bash
make clean
```

## 10. Current Limitations

The current implementation is intentionally small.

It does not yet provide:

- Memory information.
- Process inspection.
- Uptime information.
- JSON output.
- Tests that simulate a failure inside `uname()`.

These features may be introduced through separate modules
and documented as they are implemented.

## 11. Design Considerations

The module separates system information retrieval from
application output.

This separation makes the functionality easier to test,
reuse, and extend.

The public structure and function declaration are kept in
the header file, while the implementation remains in
`src/system_info.c`.
