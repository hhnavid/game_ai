#include "stdafx.h"
#include "Kinematic.h"

using namespace Kinematic;

Behavior::Behavior(Static character_, float maxSpeed_)
{
	character = character_;	
	maxSpeed = maxSpeed_;
}

Behavior::~Behavior()
{}

Seek::Seek(Static character_, Static target_, float maxSpeed_) :
	Behavior(character_, maxSpeed_)
{
	target = target_;
}

Seek::~Seek()
{}

VelSteeringOutput2D Seek::GetSteering()
{
	// Create the structure for output
	VelSteeringOutput2D steering;

	// Get the direction to the target
	steering.linearVel = target.position - character.position;

	// The velocity is along this direction, at full speed
	steering.linearVel.Normalize();
	steering.linearVel *= maxSpeed;

	// Face in the direction we want to move
	character.orientation = GetNewOrientation(character.orientation,
											  steering.linearVel);
	// Output the steering
	steering.rotation = character.orientation;
	return steering;
}

Flee::Flee(Static character_, Static target_, float maxSpeed_) : 
	Behavior(character_, maxSpeed_)
{
	target = target_;
}

Flee::~Flee()
{}

VelSteeringOutput2D Flee::GetSteering()
{
	// Create the structure for output
	VelSteeringOutput2D steering;

	// Get the direction to the target
	steering.linearVel = character.position - target.position;

	// The velocity is along this direction, at full speed
	steering.linearVel.Normalize();
	steering.linearVel *= maxSpeed;

	// Face in the direction we want to move
	character.orientation = GetNewOrientation(character.orientation,
											  steering.linearVel);
	// Output the steering
	steering.rotation = character.orientation;
	return steering;
}

Arrive::Arrive(Static character_, Static target_, 
								 float maxSpeed_, float radius_, float timeToTarget_) :
	Behavior(character_, maxSpeed_)
{
	target = target_;
	radius = radius_;
	timeToTarget = timeToTarget_;
}

Arrive::~Arrive()
{}

VelSteeringOutput2D Arrive::GetSteering()
{
	// Create the structure for output
	VelSteeringOutput2D steering;

	// Get the direction to the target
	steering.linearVel = target.position - character.position;

	// Check if we're close enough to the target
	if (steering.linearVel.Norm() < radius)
	{
		// Yap! we're close enough stop the seeking
		steering.rotation = 0;
		steering.linearVel = VECTOR2(0, 0);
		return steering;
	}

	// keep moving toward the target but keep the
	// speed proportional to the distance to target
	steering.linearVel /= timeToTarget;

	// clip the velocity to its max value if needed
	if (steering.linearVel.Norm() > maxSpeed)
	{
		steering.linearVel.Normalize();
		steering.linearVel *= maxSpeed;
	}
	// Face in the direction we want to move
	character.orientation = GetNewOrientation(character.orientation,
											  steering.linearVel);
	// Output the steering
	steering.rotation = 0;
	return steering;
}

Wander::Wander(Static character_, float maxSpeed_, float maxRotation_) :
	Behavior(character_, maxSpeed_)
{
	maxRotation = maxRotation_;
}

Wander::~Wander()
{}

VelSteeringOutput2D Wander::GetSteering()
{
	// Create the structure for output
	VelSteeringOutput2D steering;

	// Get velocity from the vector form of the orientation
	steering.linearVel = maxSpeed * character.OrientationAsVector();

	// Change the steering orientation randomly to create a wandering motion
	steering.rotation = RandomBinomial() * maxRotation;

	// Output the steering
	return steering;
}