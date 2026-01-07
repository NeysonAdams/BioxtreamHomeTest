#include "FakeControllerSdk.h"
#include <iostream>

FakeControllerSdk::FakeControllerSdk(const std::vector<SensorSample>& samples)
    : samples_(samples) {}

bool FakeControllerSdk::tryReadSample(SensorSample& out) {
    if (index_ >= samples_.size()) {
        return false;
    }
    out = samples_[index_++];
    return true;
}

void FakeControllerSdk::sendForceCommand(double force) {
    std::cout << "[Controller] Force=" << force << std::endl;
}
