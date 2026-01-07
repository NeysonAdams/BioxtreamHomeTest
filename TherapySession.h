#pragma once
#include "IControllerSdk.h"
#include "ForceController.h"
#include "UnityState.h"
#include <atomic>
#include <mutex>

class TherapySession {
public:
    TherapySession(IControllerSdk& sdk,
                   ForceController& controller,
                   UnityState& sharedState,
                   std::mutex& stateMutex,
                   std::atomic<bool>& running);

    void run();

private:
    IControllerSdk& sdk_;
    ForceController& controller_;
    UnityState& sharedState_;
    std::mutex& stateMutex_;
    std::atomic<bool>& running_;
};
