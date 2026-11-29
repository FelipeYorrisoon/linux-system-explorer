# Contributing to Linux System Explorer

Thank you for your interest in contributing to Linux System Explorer.

Linux System Explorer is a C application focused on Linux internals, systems programming, and operating system inspection through userspace interfaces.

Contributions that improve code quality, reliability, testing, documentation, and understanding of Linux interfaces are welcome.

## 1. Development Requirements

To build and test the project, you need:

- A Linux environment.
- GCC.
- GNU Make.
- Git.

The project uses the C17 standard.

## 2. Getting the Source Code

Clone the repository:

```bash
git clone https://github.com/FelipeYorrisoon/linux-system-explorer.git
cd linux-system-explorer
```

## 3. Building the Project

Compile the application using:

```bash
make
```

Run the application:

```bash
./linux-system-explorer
```

## 4. Running Tests

The project includes automated tests for the System Information module.

Compile and execute the tests:

```bash
make test
```

The current test suite checks:

- Successful system information retrieval.
- Handling of a NULL pointer.
- Error reporting through errno.

Please run the tests before submitting changes.

## 5. Cleaning Build Artifacts

Remove generated application and test binaries:

```bash
make clean
```

## 6. Contribution Guidelines

Before submitting a change:

- Keep changes focused on a clearly defined problem or improvement.
- Follow the existing code organization and naming conventions.
- Keep functions small and responsibilities clearly defined.
- Validate function arguments.
- Handle errors returned by system and library interfaces.
- Add or update tests when changing existing behavior.
- Update technical documentation when implementation details change.
- Do not introduce undocumented behavior or claim features that have not been implemented.

## 7. Submitting Changes

For contributions, use a separate Git branch rather than committing directly to `main`.

Use clear commit messages that describe the purpose of the change.

Before opening a Pull Request:

1. Review your changes.
2. Build the application.
3. Run the automated tests.
4. Ensure generated binaries and unrelated files are not included.
5. Explain the motivation and technical impact of your changes.

Pull Requests should describe:

- What changed.
- Why the change was necessary.
- How the change was tested.
- Any known limitations.

## 8. Project Scope

Linux System Explorer is developed incrementally.

Contributions should respect the current architecture and distinguish implemented functionality from planned features.

The project currently focuses on Linux userspace interfaces. Kernel modules and direct kernel modifications are not part of the current implementation.
