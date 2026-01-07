#pragma once
#include "SensorSample.h"

class IControllerSdk {
public:
    virtual ~IControllerSdk() {}
    // Returns true if a new sample is available.
    virtual bool tryReadSample(SensorSample& out) = 0;

    // Sends a force command (Newtons) to the controller.
    virtual void sendForceCommand(double force) = 0;
};
