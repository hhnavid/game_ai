#include "stdafx.h"
#include "Dynamic.h"

using namespace Dynamic;

Behavior::Behavior(Static character_, Static target_)
{
    character = character_;
    target = target_;
}

Behavior::~Behavior()
{
}

Seek::Seek(Static character_, Static target_, float maxAcc_) : Behavior(character_, target_)
{
    maxAcc = maxAcc_;
}

Seek::~Seek()
{
}

AccelSteeringOutput2D Seek::GetSteering()
{
    // Create the structure for output
    AccelSteeringOutput2D steering;    

    // Get the direction to the target
    steering.linear = target.position -
                      character.position;

    // Give full acceleration along this direction
    steering.linear.Normalize();
    steering.linear *= maxAcc;

    // Output the steering
    steering.angular = 0;
    return steering;
}