# Linux System Explorer

A Linux system inspection tool written in C to explore operating system information, processes, memory, and kernel interfaces through reproducible experiments.

The project is developed as a hands-on engineering portfolio focused on Linux internals, systems programming, and low-level software development.

## Engineering Focus

- C programming, memory management, and debugging
- Linux userspace and kernel interfaces
- System calls and process execution
- Process and memory inspection
- `/proc` filesystem exploration
- Automated testing and code quality
- Reproducible experiments and technical documentation

## Current Status

**In development — modular system information implementation available.**

The current implementation retrieves basic operating system information through the `uname()` interface.

The application has a modular C structure, a GNU Make build system, and automated tests for the System Information module.

The project is being developed incrementally, with an emphasis on understanding the relationship between userspace applications, Linux interfaces, and the kernel.

## Implemented Features

- [x] Operating system identification using `uname()`
- [x] Kernel release and machine architecture retrieval
- [x] Modular System Information interface
- [x] Separation between data retrieval and application output
- [x] GNU Make build configuration
- [x] Automated tests for valid and invalid function arguments
- [x] Technical documentation for the System Information module

## Planned Features

- Memory information through `/proc/meminfo`
- System uptime through `/proc/uptime`
- Process inspection through `/proc`
- Human-readable and JSON output
- Additional automated tests
- Continuous integration
- Documented system-call experiments using `strace`
- Further investigation of Linux kernel interfaces

## Technology Stack

| Technology | Purpose |
|---|---|
| C (C17) | Systems programming |
| Linux | Development and target environment |
| GCC | Compilation |
| GNU Make | Build automation |
| Git | Version control |
| strace | System-call investigation |

## Requirements

- Linux environment
- GCC
- GNU Make
- Git

## Getting Started

Clone the repository:

```bash
git clone https://github.com/FelipeYorrisoon/linux-system-explorer.git
cd linux-system-explorer
```

### Build

Compile the application:

```bash
make
```

### Run

```bash
./linux-system-explorer
```

### Run Tests

Compile and execute the automated tests:

```bash
make test
```

### Clean

Remove generated application and test binaries:

```bash
make clean
```

## Project Structure

```text
linux-system-explorer/
├── docs/
│   ├── modules/
│   │   └── system-info.md
│   ├── architecture.md
│   ├── syscall-notes.md
│   └── testing.md
├── include/
│   └── system_info.h
├── src/
│   ├── main.c
│   ├── system_info.c
│   └── computador.c
├── tests/
│   └── test_system_info.c
├── .gitignore
├── Makefile
├── README.md
└── LICENSE
```

`src/computador.c` is a legacy prototype and is not part of the current build configuration.

## Documentation

- [Architecture](docs/architecture.md)
- [System Information Module](docs/modules/system-info.md)
- [Testing Strategy](docs/testing.md)
- [System Call Notes](docs/syscall-notes.md)

## Learning and Development

The project emphasizes understanding how Linux works internally rather than simply implementing features without investigating their underlying mechanisms.

Implementation decisions, experiments, limitations, and technical findings are documented as the project evolves.

## License

See [LICENSE](LICENSE).

## Author

**Felipe Yorrison**

C/C++ Developer | Systems Programming | Security & Firmware

[GitHub](https://github.com/FelipeYorrisoon)
