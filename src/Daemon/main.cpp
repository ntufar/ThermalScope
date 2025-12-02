#include "XPCListener.h"
#include <iostream>

int main(int argc, char* argv[]) {
    // In a real launchd scenario, we just call xpc_main.
    // For testing, we might want to parse args.
    
    std::cout << "ThermalScope Daemon Starting..." << std::endl;
    
    // Create listener and start
    // Note: xpc_main is a C function that takes a handler block.
    // We can't easily wrap it in a class method without static glue, 
    // but let's just call it here or use the helper.
    
    // Since XPCListener::start() calls xpc_main, we just use that.
    XPCListener listener;
    listener.start();
    
    return 0;
}
