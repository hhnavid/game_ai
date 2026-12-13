/*
This file contains kinematic movement algorithms (section 3.2 of
the book "Artificial Intelligence for Games 2nd edition"
by IAN MILLINGTON and JOHN FUNGE)
-------------------------------------------------------------
Updating a character's position and orientation is usually done
by the physics simulation layer of the game engine. However, if
you need to update them manually, use Kinematic2/3D structs below.
*/
#include "utils.h"

namespace Kinematic
{
	// 2D kinematic of a character (page 47)
	struct Kinematic2D
	{
		VECTOR2 position;  // 2D position
		float orientation; // orienation angle (rad)
		VECTOR2 velocity;  // linear velocity
		float rotation;	   /* angular velocity (rad/sec): represents how fast the
							  character's orientation is changing */

		Kinematic2D(VECTOR2 position_, float orientation_, VECTOR2 velocity_, float rotation_)
		{
			position = position_;
			orientation = orientation_;
			velocity = velocity_;
			rotation = rotation_;
		}

		void Update(AccelSteeringOutput2D &steering, float time)
		{
			// Update the position and orientation
			position += velocity * time;	// at^2 term is negligible due to time steps being small
			orientation += rotation * time; // wt^2 term is negligible due to time steps being small

			// and the velocity and rotation
			velocity += steering.linear * time;
			rotation += steering.angular * time;
		}
	};

	// 3D kinematic of a character (page 47)
	struct Kinematic3D
	{
		VECTOR3 position;  // 3D position
		float orientation; // orienation angle (rad)
		VECTOR3 velocity;  // linear velocity
		float rotation;	   /* angular velocity (rad/sec): represents how fast the
							  character's orientation is changing */

		Kinematic3D(VECTOR3 position_, float orientation_, VECTOR3 velocity_, float rotation_)
		{
			position = position_;
			orientation = orientation_;
			velocity = velocity_;
			rotation = rotation_;
		}
		
		void Update(AccelSteeringOutput3D &steering, float time)
		{
			// Update the position and orientation
			position += velocity * time;	// at^2 term is negligible due to time steps being small
			orientation += rotation * time; // wt^2 term is negligible due to time steps being small

			// and the velocity and rotation
			velocity += steering.linearAcc * time;
			rotation += steering.angularAcc * time;
		}
	};	

	class Behavior
	{
	public:
		Behavior(Static character_, float maxSpeed_);
		~Behavior();
		virtual VelSteeringOutput2D GetSteering() = 0;
		inline void setCharacter(Static character_) { character = character_; }
		inline Static getCharacter() { return character; }
		// TODO: add set/get methods for all of the class attributes
	protected:
		float maxSpeed;
		Static character; // Pose of the character
	};

	/*page 50*/
	class Seek : public Behavior
	{
	public:
		Seek(Static character_, Static target_, float maxSpeed_);
		~Seek();
		virtual VelSteeringOutput2D GetSteering();
		inline void setTarget(Static target_) { target = target_; }
		inline Static getTarget() { return target; }

	private:
		// Pose of the target sought by the character.
		Static target;
	};

	/* page 51 */
	class Flee : public Behavior
	{
	public:
		Flee(Static character_, Static target_, float maxSpeed_);
		~Flee();
		virtual VelSteeringOutput2D GetSteering();
		inline void setTarget(Static target_) { target = target_; }
		inline Static getTarget() { return target; }

	private:
		// Pose of the target from which the character tries to flee.
		Static target;
	};

	/**
	 * page52: Arrive behavior is similar to the Seek behavior except that it uses timeToTarget
	 * & radius attributes to avoid wiggling motion when the character gets too close to the target.
	 */
	class Arrive : public Behavior
	{
	public:
		Arrive(Static character_, Static target_, float maxSpeed_, float radius_, float timeToTarget_);
		~Arrive();
		virtual VelSteeringOutput2D GetSteering();
		inline void setTarget(Static target_) { target = target_; }
		inline Static getTarget() { return target; }
		// TODO: add set/get methods for all of the class attributes
	private:
		// Pose of the target sought by the character.
		Static target;

		/* when the character distance to the target < radius,
		 the target is reached & seeking is over.*/
		float radius;

		/* time to target constant (in seconds), used to slow down the character's movement
		as it gets closer to the target.*/
		float timeToTarget = 0.25;
	};

	/**
	 * page 53: Wandering behavior in which the character always move in the direction it's facing.
	 * The direction of the character is changed randomly to create a wandering effect.
	 */
	class Wander : public Behavior
	{
	public:
		Wander(Static character_, float maxSpeed_, float maxRotation_);
		~Wander();
		virtual VelSteeringOutput2D GetSteering();

	private:
		/* The max rotation speed which should be
		set smaller than the maximum possible value so
		that a liesurely change in the direction will be possible*/
		float maxRotation;
	};

}