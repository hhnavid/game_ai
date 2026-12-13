/*
This file contains steering algorithms involving acceleration
(section 3.3.1 of the book "Artificial Intelligence for Games 2nd edition"
by IAN MILLINGTON and JOHN FUNGE)
*/
#include "utils.h"

namespace Dynamic
{
    // 2D kinematic of a character (page 52)
    struct Kinematic2D
    {
        VECTOR2 position;  // 2D position
        float orientation; // orienation angle (rad)
        VECTOR2 velocity;  // linear velocity
        float rotation;    /* angular velocity (rad/sec): represents how fast the
                              character's orientation is changing */

        Kinematic2D(VECTOR2 position_, float orientation_, VECTOR2 velocity_, float rotation_)
        {
            position = position_;
            orientation = orientation_;
            velocity = velocity_;
            rotation = rotation_;
        }

        void Update(AccelSteeringOutput2D &steering, float maxSpeed, float time)
        {
            // Update the position and orientation
            position += velocity * time;    // at^2 term is negligible due to time steps being small
            orientation += rotation * time; // wt^2 term is negligible due to time steps being small

            // and the velocity and rotation
            velocity += steering.linear * time;
            rotation += steering.angular * time;

            // Check for speeding & clip
            if (velocity.Norm() > maxSpeed)
            {
                velocity.Normalize();
                velocity *= maxSpeed;
            }
        }
    };

    // 3D kinematic of a character (page 52)
    struct Kinematic3D
    {
        VECTOR3 position;  // 2D position
        float orientation; // orienation angle (rad)
        VECTOR3 velocity;  // linear velocity
        float rotation;    /* angular velocity (rad/sec): represents how fast the
                              character's orientation is changing */

        void Update(AccelSteeringOutput3D &steering, float maxSpeed, float time)
        {
            // Update the position and orientation
            position += velocity * time;    // at^2 term is negligible due to time steps being small
            orientation += rotation * time; // wt^2 term is negligible due to time steps being small

            // and the velocity and rotation
            velocity += steering.linearAcc * time;
            rotation += steering.angularAcc * time;

            // Check for speeding & clip
            if (velocity.Norm() > maxSpeed)
            {
                velocity.Normalize();
                velocity *= maxSpeed;
            }
        }
    };

    class Behavior
    {
    public:
        Behavior(Static character_, Static target_);
        ~Behavior();
        virtual AccelSteeringOutput2D GetSteering() = 0;
        inline void setCharacter(Static character_) { character = character_; }
        inline Static getCharacter() { return character; }
        // TODO: add set/get methods for all of the class attributes
    protected:
        Static character; // Pose of the character
        Static target;
    };

    /*page 58*/
    class Seek : public Behavior
    {
    public:
        Seek(Static character_, Static target_, float maxAcc_);
        ~Seek();
        virtual AccelSteeringOutput2D GetSteering();
        inline void setTarget(Static target_) { target = target_; }
        inline Static getTarget() { return target; }

    private:
        float maxAcc; // maximum allowed acceleration
    };
}