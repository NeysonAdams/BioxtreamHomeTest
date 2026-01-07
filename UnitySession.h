#pragma once
#include "FakeUnityClient.h"
#include "UnityState.h"
#include <atomic>
#include <mutex>

class UnitySession {
public:
    UnitySession(FakeUnityClient& client,
                 UnityState& sharedState,
                 std::mutex& stateMutex,
                 std::atomic<bool>& running);

    void run();

private:
    FakeUnityClient& client_;
    UnityState& sharedState_;
    std::mutex& stateMutex_;
    std::atomic<bool>& running_;
};
