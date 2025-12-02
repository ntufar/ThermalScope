# ThermalScope Makefile
#
# Usage:
#   make all        - Build both Daemon and App
#   make daemon     - Build only the C++ Daemon
#   make app        - Build only the SwiftUI App
#   make clean      - Remove build artifacts
#
# Output:
#   Binaries are placed in the 'build' directory.

# Compiler settings
CXX = clang++
SWIFT = swiftc

# Directories
SRC_DIR = src
BUILD_DIR = build
DAEMON_DIR = $(SRC_DIR)/Daemon
APP_DIR = $(SRC_DIR)/App
SHARED_DIR = $(SRC_DIR)/Shared

# Targets
DAEMON_TARGET = $(BUILD_DIR)/ThermalScopeDaemon
APP_TARGET = $(BUILD_DIR)/ThermalScopeApp

# Flags
CXXFLAGS = -std=c++17 -framework IOKit -framework CoreFoundation -I$(SHARED_DIR)
SWIFTFLAGS = -I $(SHARED_DIR)

# Source files
DAEMON_SRCS = $(DAEMON_DIR)/main.cpp \
              $(DAEMON_DIR)/SMCReader.cpp \
              $(DAEMON_DIR)/IOReportReader.cpp \
              $(DAEMON_DIR)/XPCListener.cpp

APP_SRCS = $(APP_DIR)/ThermalScopeApp.swift \
           $(APP_DIR)/ContentView.swift \
           $(APP_DIR)/DashboardView.swift \
           $(APP_DIR)/XPCClient.swift

# Default rule
all: directories daemon app

# Create build directory
directories:
	mkdir -p $(BUILD_DIR)

# Build Daemon
daemon: $(DAEMON_TARGET)

$(DAEMON_TARGET): $(DAEMON_SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $(DAEMON_SRCS)

# Build App
app: $(APP_TARGET)

$(APP_TARGET): $(APP_SRCS)
	$(SWIFT) $(SWIFTFLAGS) -o $@ $(APP_SRCS)

# Clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all directories daemon app clean
