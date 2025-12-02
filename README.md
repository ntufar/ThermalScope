# ThermalScope

ThermalScope is a macOS thermal and power monitoring application that correlates hardware metrics with active processes.

## Prerequisites

- macOS with Apple Silicon or Intel chip
- Xcode Command Line Tools (for `clang++` and `swiftc`)

## Project Structure

- `src/Daemon`: C++ background service for low-level data acquisition (IOKit/IOReport).
- `src/App`: SwiftUI frontend application.
- `src/Shared`: Shared definitions and XPC protocols.

## Build Instructions

The project uses a `Makefile` for building both the Daemon and the App.

### Build All
To build both the Daemon and the App:
```bash
make all
```
The binaries will be placed in the `build/` directory:
- `build/ThermalScopeDaemon`
- `build/ThermalScopeApp`

### Clean Build
To remove build artifacts:
```bash
make clean
```

## Running the Project

1.  **Start the Daemon**:
    ```bash
    ./build/ThermalScopeDaemon
    ```
    *Note: In the future, this will need to be run as a root LaunchDaemon.*

2.  **Start the App**:
    ```bash
    ./build/ThermalScopeApp
    ```
