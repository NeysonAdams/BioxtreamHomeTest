#pragma once
#include "IControllerSdk.h"
#include <vector>
#include <cstddef>

class FakeControllerSdk : public IControllerSdk {
public:
    explicit FakeControllerSdk(const std::vector<SensorSample>& samples);

    bool tryReadSample(SensorSample& out) override;
    void sendForceCommand(double force) override;

private:
    std::vector<SensorSample> samples_;
    std::size_t index_ = 0;
};
