#include "UnitySession.h"
// TODO: implement

UnitySession::UnitySession(
    FakeUnityClient& client,
    UnityState& sharedState,
    std::mutex& stateMutex,
    std::atomic<bool>& running)
    : client_(client),
    sharedState_(sharedState),
    stateMutex_(stateMutex),
    running_(running) {}

void UnitySession::run()
{
    UnityState localCopy;
    while (running_)
    {
        {
            std::lock_guard<std::mutex> lock(stateMutex_);
            localCopy = sharedState_;
        }
        client_.update(localCopy);

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}


