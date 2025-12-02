#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <stdint.h>

// Metric Types
enum MetricType {
    MetricTypeTemperature = 0,
    MetricTypePower = 1,
    MetricTypeFan = 2,
    MetricTypeVoltage = 3,
    MetricTypeCurrent = 4
};

// Data Structure for a single metric
struct ThermalMetric {
    MetricType type;
    char label[64]; // e.g., "CPU Die", "Fan 1"
    double value;   // e.g., 55.0 (deg C), 12.5 (Watts), 2000 (RPM)
    char unit[16];  // e.g., "C", "W", "RPM"
};

// XPC Keys
#define TS_XPC_SERVICE_NAME "com.thermalscope.daemon"
#define TS_XPC_KEY_COMMAND "command"
#define TS_XPC_CMD_GET_METRICS "get_metrics"
#define TS_XPC_KEY_METRICS "metrics"

#endif // DEFINITIONS_H
