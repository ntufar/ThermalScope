#ifndef XPCLISTENER_H
#define XPCLISTENER_H

#include <xpc/xpc.h>
#include "Definitions.h"

class XPCListener {
public:
    XPCListener();
    void start();

private:
    void handle_connection(xpc_connection_t peer);
    void handle_event(xpc_connection_t peer, xpc_object_t event);
};

#endif // XPCLISTENER_H
