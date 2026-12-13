//-------------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//    File      : dllmain.cpp
//    Project   : CodeArt Engine
//    Authors   : Ali Salmanizadegan, Dr. Seyed Navid Hosseini
//    Date      : 2025-07-13
//    Time      : 20:22:00
//    Copyright : (c) CODEART ENGINE Corporation. All rights reserved.
//-----------------------------------------------------------------------------
//-------------------------------------------------------------------------------

#include "targetver.h"
#include "stdafx.h"

#define WIN32_LEAN_AND_MEAN
#define EXP __declspec(dllexport)

// Windows Header Files
#include <typeinfo>
#include <windows.h>
#include <thread>

#include "./AI/Kinematic.h"
#include "./AI/Dynamic.h"


BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	case DLL_PROCESS_DETACH:
		break;
	}

	return TRUE;
}

typedef void (*CallbackFunctionVoid)(void (*)());
typedef void (*CallbackFunctionBool)(void (*)(bool));
typedef void (*CallbackFunctionInt)(void (*)(int));
typedef void (*CallbackFunctionChar)(void (*)(char *));
typedef void (*CallbackFunctionIntInt)(void (*)(int, int));
typedef void (*CallbackFunctionIntIntFloat)(void (*)(int, int, float *));
typedef void (*CallbackFunctionIntIntIntFloat)(void (*)(int, int, int &, float **));
typedef void (*CallbackFunctionIntIntFloatFloat)(void (*)(int, int, float *, float *));
typedef void (*CallbackFunctionIntIntFloatVFloatV)(void (*)(int, int, float &, float &));
typedef void (*CallbackFunctionIntIntIntFloatFloat)(void (*)(int, int, int &, float *, float **));
typedef void (*CallbackFunctionIntIntIntInt)(void (*)(int, int, int &, int &));
typedef void (*CallbackFunctionVecVecVecFloatIntBool)(void (*)(float *, float *, float *, float, int &, bool &));

typedef void (*CallbackFunctionVoidCaller)();
typedef void (*CallbackFunctionBoolCaller)(bool);
typedef void (*CallbackFunctionIntCaller)(int);
typedef void (*CallbackFunctionCharCaller)(char *);
typedef void (*CallbackFunctionIntIntCaller)(int, int);
typedef void (*CallbackFunctionIntIntFloatCaller)(int, int, float *);
typedef void (*CallbackFunctionIntIntIntFloatCaller)(int, int, int &, float **);
typedef void (*CallbackFunctionIntIntFloatFloatCaller)(int, int, float *, float *);
typedef void (*CallbackFunctionIntIntFloatVFloatVCaller)(int, int, float &, float &);
typedef void (*CallbackFunctionIntIntIntFloatFloatCaller)(int, int, int &, float *, float **);
typedef void (*CallbackFunctionIntIntIntIntCaller)(int, int, int &, int &);
typedef void (*CallbackFunctionVecVecVecFloatIntBoolCaller)(float *, float *, float *, float, int &, bool &);

extern "C"
{
#pragma region Game

	CallbackFunctionBool Game_Play = NULL;
	EXP void SetGame_Play_Callback(CallbackFunctionBool f) { Game_Play = f; }

#pragma endregion

#pragma region Level

	CallbackFunctionInt Level_Reload = NULL;
	EXP void SetLevel_Reload_Callback(CallbackFunctionInt f) { Level_Reload = f; }

#pragma endregion

#pragma region Utils

	CallbackFunctionChar Utils_LogRender = NULL;
	EXP void SetUtils_LogRender_Callback(CallbackFunctionChar f) { Utils_LogRender = f; }

#pragma endregion

#pragma region Spline

	CallbackFunctionIntIntIntFloat Spline_GetPoints = NULL;
	EXP void SetSpline_GetPoints_Callback(CallbackFunctionIntIntIntFloat f) { Spline_GetPoints = f; }

	CallbackFunctionIntIntIntFloatFloat Spline_GetNearestPoints = NULL;
	EXP void SetSpline_GetNearestPoints_Callback(CallbackFunctionIntIntIntFloatFloat f) { Spline_GetNearestPoints = f; }

	CallbackFunctionIntIntFloat Spline_GetWidth = NULL;
	EXP void SetSpline_GetWidth_Callback(CallbackFunctionIntIntFloat f) { Spline_GetWidth = f; }

	CallbackFunctionIntIntFloatFloat Spline_GetWayPercent = NULL;
	EXP void SetSpline_GetWayPercent_Callback(CallbackFunctionIntIntFloatFloat f) { Spline_GetWayPercent = f; }

#pragma endregion

#pragma region Vehicle

	CallbackFunctionIntIntFloat Vehicle_GetPosition = NULL;
	EXP void SetVehicle_GetPosition_Callback(CallbackFunctionIntIntFloat f) { Vehicle_GetPosition = f; }

	CallbackFunctionIntIntFloat Vehicle_GetForwardVector = NULL;
	EXP void SetVehicle_GetForwardVector_Callback(CallbackFunctionIntIntFloat f) { Vehicle_GetForwardVector = f; }

	CallbackFunctionIntIntIntInt Vehicle_HasCollided = NULL;
	EXP void SetVehicle_HasCollided_Callback(CallbackFunctionIntIntIntInt f) { Vehicle_HasCollided = f; }

	CallbackFunctionIntInt Vehicle_Forward = NULL;
	EXP void SetVehicle_Forward_Callback(CallbackFunctionIntInt f) { Vehicle_Forward = f; }

	CallbackFunctionIntInt Vehicle_Backward = NULL;
	EXP void SetVehicle_Backward_Callback(CallbackFunctionIntInt f) { Vehicle_Backward = f; }

	CallbackFunctionIntInt Vehicle_Left = NULL;
	EXP void SetVehicle_Left_Callback(CallbackFunctionIntInt f) { Vehicle_Left = f; }

	CallbackFunctionIntInt Vehicle_Right = NULL;
	EXP void SetVehicle_Right_Callback(CallbackFunctionIntInt f) { Vehicle_Right = f; }

	CallbackFunctionIntInt Vehicle_ReleaseForwadBackward = NULL;
	EXP void SetVehicle_ReleaseForwadBackward_Callback(CallbackFunctionIntInt f) { Vehicle_ReleaseForwadBackward = f; }

	CallbackFunctionIntInt Vehicle_ReleaseLeftRight = NULL;
	EXP void SetVehicle_ReleaseLeftRight_Callback(CallbackFunctionIntInt f) { Vehicle_ReleaseLeftRight = f; }

	CallbackFunctionIntInt Vehicle_Handbrake = NULL;
	EXP void SetVehicle_Handbrake_Callback(CallbackFunctionIntInt f) { Vehicle_Handbrake = f; }

	CallbackFunctionIntInt Vehicle_ReleaseHandbrake = NULL;
	EXP void SetVehicle_ReleaseHandbrake_Callback(CallbackFunctionIntInt f) { Vehicle_ReleaseHandbrake = f; }

	CallbackFunctionIntIntFloatVFloatV Vehicle_GetSpeed = NULL;
	EXP void SetVehicle_GetSpeed_Callback(CallbackFunctionIntIntFloatVFloatV f) { Vehicle_GetSpeed = f; }

	CallbackFunctionIntIntFloat Vehicle_SetPosition = NULL;
	EXP void SetVehicle_SetPosition_Callback(CallbackFunctionIntIntFloat f) { Vehicle_SetPosition = f; }

	CallbackFunctionIntIntFloatFloat Vehicle_ForwardBackwardLeftRight = NULL;
	EXP void SetVehicle_ForwardBackwardLeftRight_Callback(CallbackFunctionIntIntFloatFloat f) { Vehicle_ForwardBackwardLeftRight = f; }

#pragma endregion

#pragma region Timer2D

	CallbackFunctionIntInt Timer2D_Reset = NULL;
	EXP void SetTimer2D_Reset_Callback(CallbackFunctionIntInt f) { Timer2D_Reset = f; }

	CallbackFunctionIntIntFloat Timer2D_GetTimerTime = NULL;
	EXP void SetTimer2D_GetTimerTime_Callback(CallbackFunctionIntIntFloat f) { Timer2D_GetTimerTime = f; }

#pragma endregion

#pragma region Math

	CallbackFunctionVecVecVecFloatIntBool Ray_Test = NULL;
	EXP void SetRay_Test_Callback(CallbackFunctionVecVecVecFloatIntBool f) { Ray_Test = f; }

#pragma endregion

#pragma region StaticMesh

	CallbackFunctionIntIntFloat StaticMesh_GetPosition = NULL;
	EXP void SetStaticMesh_GetPosition_Callback(CallbackFunctionIntIntFloat f) { StaticMesh_GetPosition = f; }

	CallbackFunctionIntIntFloat StaticMesh_SetPosition = NULL;
	EXP void SetStaticMesh_SetPosition_Callback(CallbackFunctionIntIntFloat f) { StaticMesh_SetPosition = f; }

	CallbackFunctionIntIntFloat StaticMesh_GetRotation = NULL;
	EXP void SetStaticMesh_GetRotation_Callback(CallbackFunctionIntIntFloat f) { StaticMesh_GetRotation = f; }

	CallbackFunctionIntIntFloat StaticMesh_SetRotation = NULL;
	EXP void SetStaticMesh_SetRotation_Callback(CallbackFunctionIntIntFloat f) { StaticMesh_SetRotation = f; }

#pragma endregion

#pragma region Init
	void SeekThread();
	void FleeThread();
	void ArriveThread();
	void WanderThread();
	void SeekAndWanderThread();

	// void DynamicSeekThread();
	// void SecondThread();

	EXP void Init()
	{
		static bool init = false;
		if (!init)
		{
			init = true;
			// set the thread to be executed here:
			std::thread StreamThread(SeekThread);
			StreamThread.detach();
		}
	}

#pragma endregion

#pragma region Development

	void SeekThread()
	{
		char buffer[64];

		int actorId = 1;
		float actorPos[3], actorRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, actorId, actorPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, actorId, actorRPY);

		float z0 = actorPos[2];
		Static aiActor(VECTOR2(actorPos[0], actorPos[1]), actorRPY[2] * DEG_TO_RAD);

		int targetId = 3;
		float targetPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
		Static aiTarget(VECTOR2(targetPos[0], targetPos[1]), 0);

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.;
		float maxSpeed = 1.5;
		Kinematic::Seek seekBehavior(aiActor, aiTarget, maxSpeed);

		while (true)
		{
			// Seek target
			VelSteeringOutput2D aiSteer = seekBehavior.GetSteering();

			// Update the engine state for the actor
			actorPos[0] += aiSteer.linearVel.x * dtSec;
			actorPos[1] += aiSteer.linearVel.y * dtSec;
			// keep roll & pitch unchanged
			actorRPY[2] = aiSteer.rotation * RAD_TO_DEG;

			// osd state
			sprintf_s(buffer, "vel: %.2f, %.2f, yaw: %.2f", aiSteer.linearVel.x, aiSteer.linearVel.y, actorRPY[2]);
			((CallbackFunctionCharCaller)Utils_LogRender)(buffer);

			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, actorId, actorPos);
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, actorId, actorRPY);

			// Set Seek actor to the updated state
			Static aiTmpActor(VECTOR2(actorPos[0], actorPos[1]), aiSteer.rotation);
			seekBehavior.setCharacter(aiTmpActor);

			// Update target for seeking
			((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
			aiTarget.position.x = targetPos[0];
			aiTarget.position.y = targetPos[1];
			aiTarget.orientation = 0.;
			seekBehavior.setTarget(aiTarget);

			Sleep(dt); // 300 ms period time to get, check and change position of objects
		}
	}

	void FleeThread()
	{
		int actorId = 2;
		float actorPos[3], actorRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, actorId, actorPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, actorId, actorRPY);

		float z0 = actorPos[2];
		Static aiActor(VECTOR2(actorPos[0], actorPos[1]), actorRPY[2] * DEG_TO_RAD);

		int targetId = 3;
		float targetPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
		Static aiTarget(VECTOR2(targetPos[0], targetPos[1]), 0);

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.;
		float maxSpeed = 1;
		Kinematic::Flee fleeBehavior(aiActor, aiTarget, maxSpeed);

		while (true)
		{
			// Flee from target
			VelSteeringOutput2D aiSteer = fleeBehavior.GetSteering();

			// Update the engine state for the actor
			actorPos[0] += aiSteer.linearVel.x * dtSec;
			actorPos[1] += aiSteer.linearVel.y * dtSec;
			// keep roll & pitch unchanged
			actorRPY[2] = aiSteer.rotation * RAD_TO_DEG;

			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, actorId, actorPos);
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, actorId, actorRPY);

			// Set Flee actor to the updated state
			Static aiTmpActor(VECTOR2(actorPos[0], actorPos[1]), aiSteer.rotation);
			fleeBehavior.setCharacter(aiTmpActor);

			// Update target for fleeing
			((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
			aiTarget.position.x = targetPos[0];
			aiTarget.position.y = targetPos[1];
			aiTarget.orientation = 0.;
			fleeBehavior.setTarget(aiTarget);

			Sleep(dt); // 300 ms period time to get, check and change position of objects
		}
	}

	void ArriveThread()
	{
		int characterId = 2;
		float characterPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, characterId, characterPos);
		float z0 = characterPos[2];
		Static character;
		character.position = VECTOR2(characterPos[0], characterPos[1]);
		character.orientation = 0;

		int targetId = 3;
		float targetPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
		Static target;
		target.position = VECTOR2(targetPos[0], targetPos[1]);
		target.orientation = 0;

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.;
		float maxSpeed = 4;
		Kinematic::Arrive arriveBehavior(character, target, maxSpeed, 0.1, 0.25);

		while (true)
		{
			// Get seek steering based on current state of the
			// character & the target
			VelSteeringOutput2D steer = arriveBehavior.GetSteering();

			// Update character state
			characterPos[0] += steer.linearVel.x * dtSec;
			characterPos[1] += steer.linearVel.y * dtSec;

			// Set Arrive character to the updated state
			Static tmpChar = arriveBehavior.getCharacter();
			tmpChar.position.x = characterPos[0];
			tmpChar.position.y = characterPos[1];
			arriveBehavior.setCharacter(tmpChar);
			// Update the engine state for the character
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, characterId, characterPos);

			// Get engine's target state & set Arrive target to it
			((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
			target.position.x = targetPos[0];
			target.position.y = targetPos[1];
			target.orientation = 0.;
			arriveBehavior.setTarget(target);

			Sleep(dt); // 300 ms period time to get, check and change position of objects
		}
	}

	void WanderThread()
	{
		char buffer[64];

		// Get character state from the engine
		int actorId = 1;
		float actorPos[3];
		float actorRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, actorId, actorPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, actorId, actorRPY);
		// Convert orientation to rad
		actorRPY[0] *= DEG_TO_RAD; // roll
		actorRPY[1] *= DEG_TO_RAD; // pitch
		actorRPY[2] *= DEG_TO_RAD; // yaw

		Static aiActor(VECTOR2(actorPos[0], actorPos[1]), actorRPY[2]);

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.0;
		float maxSpeed = 1.5;
		float maxRotation = 5 * DEG_TO_RAD;
		Kinematic::Wander wanderBehavior(aiActor, maxSpeed, maxRotation);

		while (true)
		{
			// Start wandering around
			VelSteeringOutput2D aiSteer = wanderBehavior.GetSteering();

			// Update character state
			actorPos[0] += aiSteer.linearVel.x * dtSec;
			actorPos[1] += aiSteer.linearVel.y * dtSec;
			actorRPY[2] += aiSteer.rotation;

			// Set Wandering character to the updated state
			Static tmpChar(VECTOR2(actorPos[0], actorPos[2]), actorRPY[2]);
			wanderBehavior.setCharacter(tmpChar);

			// Update the engine state for the character
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, actorId, actorPos);
			float tmpRPYDeg[3] = {
				actorRPY[0] * RAD_TO_DEG,
				actorRPY[1] * RAD_TO_DEG,
				actorRPY[2] * RAD_TO_DEG,
			};
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, actorId, tmpRPYDeg);

			// osd state
			sprintf_s(buffer, "vel: %.2f, %.2f, yaw: %.2f", aiSteer.linearVel.x, aiSteer.linearVel.y, tmpRPYDeg[2]);
			((CallbackFunctionCharCaller)Utils_LogRender)(buffer);

			Sleep(dt); // 300 ms period time to get, check and change position of objects
		}
	}

	void SeekAndWanderThread()
	{
		char buffer[64];

		// setup wanderer agent
		int wandererId = 1;
		float wandererPos[3];
		float wandererRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, wandererId, wandererPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, wandererId, wandererRPY);
		// Convert orientation to rad
		wandererRPY[0] *= DEG_TO_RAD; // roll
		wandererRPY[1] *= DEG_TO_RAD; // pitch
		wandererRPY[2] *= DEG_TO_RAD; // yaw

		Static aiWanderer(VECTOR2(wandererPos[0], wandererPos[1]), wandererRPY[2]);

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.0;
		float maxSpeed = 2;
		float maxRotation = 5 * DEG_TO_RAD;
		Kinematic::Wander wanderBehavior(aiWanderer, maxSpeed, maxRotation);

		// setup seeker agent
		int seekerId = 2;
		float seekerPos[3], seekerRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, seekerId, seekerPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, seekerId, seekerRPY);

		float z0 = seekerPos[2];
		Static aiSeeker(VECTOR2(seekerPos[0], seekerPos[1]), seekerRPY[2] * DEG_TO_RAD);

		int targetId = 3;
		float targetPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
		Static aiTargetToSeek(VECTOR2(wandererPos[0], wandererPos[1]), 0);		
		
		maxSpeed = 2.1;
		Kinematic::Seek seekBehavior(aiSeeker, aiTargetToSeek, maxSpeed);

		while (true)
		{
			VelSteeringOutput2D aiWanderSteer = wanderBehavior.GetSteering(); // wander around
			VelSteeringOutput2D aiSeekSteer = seekBehavior.GetSteering();	  // Seek target

			// Update the engine state for the seeker & wanderer
			seekerPos[0] += aiSeekSteer.linearVel.x * dtSec;
			seekerPos[1] += aiSeekSteer.linearVel.y * dtSec;
			seekerRPY[2] = aiSeekSteer.rotation * RAD_TO_DEG; // yaw update			
			wandererPos[0] += aiWanderSteer.linearVel.x * dtSec;
			wandererPos[1] += aiWanderSteer.linearVel.y * dtSec;
			wandererRPY[2] += aiWanderSteer.rotation * RAD_TO_DEG; // yaw update
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, seekerId, seekerPos);
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, seekerId, seekerRPY);
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, wandererId, wandererPos);
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, wandererId, wandererRPY);

			// Set ai Seeker & ai wanderer to the updated state
			Static aiTmpSeeker(VECTOR2(seekerPos[0], seekerPos[1]), aiSeekSteer.rotation);
			seekBehavior.setCharacter(aiTmpSeeker);
			Static aiTmpWanderer(VECTOR2(wandererPos[0], wandererPos[2]), wandererRPY[2]);
			wanderBehavior.setCharacter(aiTmpWanderer);

			// Update target for seeking
			seekBehavior.setTarget(aiTmpWanderer);

			Sleep(dt); // 300 ms period time to get, check and change position of objects
		}
	}

	/*void DynamicSeekThread()
	{
		int actorId = 2;
		float actorPos[3], actorRPY[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, actorId, actorPos);
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, actorId, actorRPY);

		float z0 = actorPos[2];
		Static aiActor(VECTOR2(actorPos[0], actorPos[1]), actorRPY[2] * DEG_TO_RAD);

		int targetId = 3;
		float targetPos[3];
		((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, targetId, targetPos);
		Static aiTarget(VECTOR2(targetPos[0], targetPos[1]), 0);

		DWORD dt = 20; // delta time in (ms)
		float dtSec = dt / 1000.;		
		float maxAcc = 0.1; // m/s^2
		Dynamic::Seek dynSeekBehavior(aiActor, aiTarget, maxAcc);
		Dynamic::
		while (true)
		{
			// Seek target
			AccelSteeringOutput2D aiSteer = dynSeekBehavior.GetSteering();
			
			// Update the engine state for the actor
			actorPos[0] += aiSteer.linear.x * dtSec;
			actorPos[1] += aiSteer.velocity.y * dtSec;
			// keep roll & pitch unchanged
			actorRPY[2] = aiSteer.rotation * RAD_TO_DEG;
		}
	}*/

	/*void SecondThread()
	{
		char buffer[64];

		while (true)
		{
			// >>>>>>>>>> ADD YOUR CODE HERE <<<<<<<<<<
			float position[3] = { 0, 0, 0 };
			float rotation[3] = { 0, 0, 0 };

			((CallbackFunctionIntIntFloatCaller)StaticMesh_GetPosition)(0, 1, position);
			position[0] += 0.1f; // add to x
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetPosition)(0, 1, position);

			((CallbackFunctionIntIntFloatCaller)StaticMesh_GetRotation)(0, 1, rotation);
			rotation[2] += 0.5f; // add to z
			((CallbackFunctionIntIntFloatCaller)StaticMesh_SetRotation)(0, 1, rotation);

			// to print position on the game screen
			sprintf_s(buffer, "Position X : %.2f Y : %.2f Z : %.2f", position[0], position[1], position[2]);
			((CallbackFunctionCharCaller)Utils_LogRender)(buffer);

			Sleep(100); // 300 ms period time to get, check and change position of objects
		}
	}*/

#pragma endregion
}