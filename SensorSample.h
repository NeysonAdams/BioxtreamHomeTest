#pragma once

struct SensorSample {
    double time;      // seconds (monotonic)
    double position;  // meters
    double velocity;  // m/s
};
