# Testing Strategy

## 1. Overview

The Linux System Explorer project uses automated tests written
in C.

Tests are stored in the `tests/` directory and are compiled
separately from the main application.

The current test suite focuses on the System Information module.

## 2. Test Organization

| File | Purpose |
|---|---|
| `tests/test_system_info.c` | Tests the System Information module |
| `src/system_info.c` | Implementation under test |
| `include/system_info.h` | Public interface |

## 3. Current Test Cases

### 3.1 Valid Pointer

Function: `test_system_info_valid_pointer()`

Objective:

Verify that `system_info_get()` correctly retrieves system
information when given a valid pointer.

Validation:

- Compare the function return value with the expected success value.
- Compare the operating system name.
- Compare the hostname.
- Compare the kernel release.
- Compare the machine architecture.

The expected values are obtained through a direct call to `uname()`.

### 3.2 NULL Pointer

Function: `test_system_info_null_pointer()`

Objective:

Verify that the module rejects an invalid pointer.

Validation:

- The function must return `-1`.
- `errno` must contain `EINVAL`.

## 4. Running Tests

Execute:

```bash
make test
```

The Makefile compiles the test executable and runs it.

Expected output:

```text
PASS: system_info_get() with valid pointer
PASS: system_info_get() with NULL pointer

All tests passed
```

## 5. Test Build Configuration

Tests are compiled using the same compiler flags as the main
application:

- `-Wall`
- `-Wextra`
- `-Wpedantic`
- `-std=c17`

The test executable is named `test-system-info`.

It is generated independently of the main application binary.

## 6. Current Coverage and Limitations

The current tests cover:

- Successful retrieval of system information.
- Validation of a NULL pointer.
- Correct error reporting through `errno`.

The current suite does not yet cover:

- Simulated failures of `uname()`.
- Boundary conditions involving truncated output.

The current implementation does not perform dynamic memory
allocation, so allocation-failure testing is not applicable
to this module.

Additional test cases should be introduced as the project
grows.
