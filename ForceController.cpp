#include "ForceController.h"
// TODO: implement

ForceController::ForceController(double k, double b, double maxAbsForce)
	:k_(k), b_(b), maxAbsForce_(maxAbsForce)
{
}

double ForceController::computeForce(const SensorSample& sample)
{
	double force = -k_ * sample.position - b_ * sample.velocity;

	if (force > maxAbsForce_) force = maxAbsForce_;
	if (force < -maxAbsForce_) force = -maxAbsForce_;

	return force;
}

