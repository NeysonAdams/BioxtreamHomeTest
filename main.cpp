
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include <mutex>
#include <cstdlib>

#include "FakeControllerSdk.h"
#include "FakeUnityClient.h"
#include "ForceController.h"
#include "TherapySession.h"
#include "UnitySession.h"

int main()
{
    std::srand(1);

    // Create fake controller samples (2 seconds at ~100Hz)
    std::vector<SensorSample> samples;
    double t = 0.0;

    for (int i = 0; i < 200; ++i) {
        // Simple increasing position, constant velocity
        samples.push_back({ t, 0.001 * i, 0.05 });
        t += 0.01;
    }

    FakeControllerSdk sdk(samples);
    FakeUnityClient unityClient;

    ForceController controller(50.0, 5.0, 20.0);

    UnityState sharedState;
    std::mutex stateMutex;

    std::atomic<bool> running(true);

    TherapySession therapy(sdk, controller, sharedState, stateMutex, running);
    UnitySession unity(unityClient, sharedState, stateMutex, running);

    std::thread t1(&TherapySession::run, &therapy);
    std::thread t2(&UnitySession::run, &unity);

    std::this_thread::sleep_for(std::chrono::seconds(2));
    running = false;

    t1.join();
    t2.join();
    return 0;
}
