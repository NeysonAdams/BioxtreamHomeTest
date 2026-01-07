#include "TherapySession.h"

TherapySession::TherapySession(
	IControllerSdk& sdk, 
	ForceController& controller, 
	UnityState& sharedState, 
	std::mutex& stateMutex, 
	std::atomic<bool>& running) 
	: sdk_(sdk),
	controller_(controller),
	sharedState_(sharedState),
	stateMutex_(stateMutex),
	running_(running)
{

}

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
