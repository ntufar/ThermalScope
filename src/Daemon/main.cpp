#include "XPCListener.h"
#include <iostream>
#include <thread>
#include <chrono>

int main(int argc, char* argv[]) {
    // In a real launchd scenario, we just call xpc_main.
    // For testing, we might want to parse args.
    
    std::cout << "ThermalScope Daemon Starting..." << std::endl;
    
    // Check for standalone mode
    bool standalone = false;
    if (argc > 1 && std::string(argv[1]) == "--standalone") {
        standalone = true;
    }

    if (standalone) {
        std::cout << "Running in standalone mode (No XPC)..." << std::endl;
        while (true) {
            // Keep alive
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    } else {
        // Create listener and start
        XPCListener listener;
        listener.start();
    }
    
    return 0;
}
