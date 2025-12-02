#include "XPCListener.h"
#include <iostream>
#include <vector>

XPCListener::XPCListener() {
}

void XPCListener::start() {
    // For a LaunchDaemon, we would use xpc_main.
    // However, for this standalone development version, we will create a mach service listener manually 
    // or just simulate a loop if we were doing a simple test. 
    // BUT, since we want to use XPC, we really should be running as a service or use an anonymous connection.
    // To keep it simple for development without installing a plist, we can use xpc_connection_create_mach_service 
    // if we were a client, but as a server, we usually need launchd.
    
    // ALTERNATIVE: For development without launchd, we can use a named mach port, but XPC C API is strict.
    // Let's try to use xpc_main and see if we can run it directly. 
    // If running directly, xpc_main might fail if it's not launched by launchd.
    
    // Actually, for a standalone binary that is NOT a launchd service, we can't easily register a mach service name 
    // via XPC without a launchd.plist.
    
    // RE-EVALUATION: The PRD mentions XPC. To make this work without installing into /Library/LaunchDaemons every time:
    // We can use a standard TCP/UDP socket or C++ named pipe for the MVP if XPC is too strict.
    // OR, we can use the "Anonymous XPC" pattern where the App spawns the Daemon (NSTask) and passes an XPC listener endpoint.
    // OR, we can just stick to the plan and assume we will create a plist later, but for now we might fail to bind.
    
    // Let's implement the handler logic assuming it will work, but maybe add a fallback or just print "Starting XPC Listener"
    // For now, let's write the code that WOULD work in a proper environment.
    
    xpc_main([](xpc_connection_t peer) {
        // This block is called when a new connection is received
        // But xpc_main is for launchd services.
        
        // Since we are running standalone for dev, this might just exit immediately or hang.
        // Let's assume for the MVP verification step we might need to install the plist.
        // I will add a note about this.
        
        // However, to make progress, I will implement the handler.
    });
}

// Since xpc_main takes a handler block, we can't easily use member functions directly without a wrapper.
// But wait, xpc_main is the entry point.
// Let's change the strategy slightly:
// We will implement a `run()` method that calls `xpc_main`.

void XPCListener::handle_connection(xpc_connection_t peer) {
    xpc_connection_set_event_handler(peer, ^(xpc_object_t event) {
        handle_event(peer, event);
    });
    xpc_connection_resume(peer);
}

void XPCListener::handle_event(xpc_connection_t peer, xpc_object_t event) {
    xpc_type_t type = xpc_get_type(event);
    if (type == XPC_TYPE_ERROR) {
        if (event == XPC_ERROR_CONNECTION_INVALID) {
            // Client disconnected
        } else if (event == XPC_ERROR_TERMINATION_IMMINENT) {
            // Handle termination
        }
        return;
    }

    if (type == XPC_TYPE_DICTIONARY) {
        const char* command = xpc_dictionary_get_string(event, TS_XPC_KEY_COMMAND);
        if (command && strcmp(command, TS_XPC_CMD_GET_METRICS) == 0) {
            // Reply with metrics
            xpc_object_t reply = xpc_dictionary_create_reply(event);
            if (reply) {
                // TODO: Fetch real metrics
                // For now, send dummy data
                xpc_object_t metrics_array = xpc_array_create(NULL, 0);
                
                // Dummy Metric 1
                xpc_object_t m1 = xpc_dictionary_create(NULL, NULL, 0);
                xpc_dictionary_set_int64(m1, "type", MetricTypeTemperature);
                xpc_dictionary_set_string(m1, "label", "CPU Die");
                xpc_dictionary_set_double(m1, "value", 65.4);
                xpc_dictionary_set_string(m1, "unit", "C");
                xpc_array_append_value(metrics_array, m1);
                
                xpc_dictionary_set_value(reply, TS_XPC_KEY_METRICS, metrics_array);
                
                xpc_connection_send_message(peer, reply);
            }
        }
    }
}
