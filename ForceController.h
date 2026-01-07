#pragma once
#include "SensorSample.h"


class ForceController {
public:
    ForceController(double k, double b, double maxAbsForce);
    double computeForce(const SensorSample& sample);

private:
    double k_;
    double b_;
    double maxAbsForce_;
};
