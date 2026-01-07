#include "FakeUnityClient.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

void FakeUnityClient::update(const UnityState& state) {
    // Simulate variable render/update time in Unity (10-40ms)
    std::this_thread::sleep_for(
        std::chrono::milliseconds(10 + std::rand() % 30)
    );

    std::cout << "[Unity] t=" << state.time
              << " pos=" << state.position
              << " vel=" << state.velocity
              << " force=" << state.force << std::endl;
}
