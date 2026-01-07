# Take-Home Assignment – C++14 (Controller + Unity)
## 1. Threads
 - The programm uses """2 Threads""":
	1. `TherapySession` - reads data from the FakeControllerSdk, calculates force, and sends it to the controller.
	2. `UnitySession` - updates Unity via FakeUnityClient based on the latest `UnityState`
 - Threads run in parallel using `std::thread`.

## 2. Thread Safety (Mutex / Shared State)
 - The shared object `UnityState sharedState` is protected by `std::mutex stateMutex`.
 - Acces to the state is done via `std::lock_guard<std::mutex>` for safe reading and writing.
 - In `UnitySession`, the mutex is not held during `client_.update()` -> the control loop is not blocked.

```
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
```

## 3. Handling No-Sample / Time Gaps
 - if `tryReadSample` returns false (no new samples). the loop does a short `sleep_for(1ms)` and retries.
 - If the time gap between samples (`dt = sample.time - prevTime`) exceeds 0.1s:
    - Send """force""" = 0 (safe action)
    - This prevents sudden commands and ensures safety for the controller.

```
void TherapySession::run()
{ 

	SensorSample sample;
	double prevTime = 0.0;

	while (running_)
	{
		//TODO :: Read Sensor Sample;
		bool gotSample = sdk_.tryReadSample(sample);

		if (!gotSample)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}

		//TODO Calculate force
		double dt = sample.time - prevTime;
		prevTime = sample.time;

		double force = 0.0;

		if (dt <= 0.1) force = controller_.computeForce(sample);

		sdk_.sendForceCommand(force);

		//TODO : Read Sample Update Unity State
		{
			std::lock_guard<std::mutex> lock(stateMutex_);
			sharedState_.force = force;
			sharedState_.time = sample.time;
			sharedState_.position = sample.position;
			sharedState_.velocity = sample.velocity;
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}
```

## 4. Force Calculation
 - `ForceController` calculates force using the formula:
```
F = -k * position - b * velocity
```

 - The force """is clamped to""" `maxAbsForce`
 - This ensures safe commands to the controller and prevents overload.

 ```
 double ForceController::computeForce(const SensorSample& sample)
 {
	double force = -k_ * sample.position - b_ * sample.velocity;

	if (force > maxAbsForce_) force = maxAbsForce_;
	if (force < -maxAbsForce_) force = -maxAbsForce_;

	return force;
 }
 ```

## 5. Program Execution
 - The program runs for ~2 seconds (adjustable in`main()`)
 - Threads exit cleanly via `running = false` and `join()`.
 - Console output shows the force sent at each sample:
```
[Controller] Force=...
```

## 6. Compilation / Running
### Linux / macOS:.
```
g++ -std=c++14 -O2 -Wall -Wextra -pedantic *.cpp -o takehome
./takehome
```
### Windows (Developer Command Prompt for VS 2022):
```
cl /EHsc /std:c++14 *.cpp
takehome.exe
```