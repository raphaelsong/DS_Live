// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// 디파인 관련
#define COLLISION_OBJECT_INTERACTION ECC_GameTraceChannel3
#define COLLISION_OBJECT_TARGETING ECC_GameTraceChannel4
#define COLLISION_TRACE_LOCKON ECC_GameTraceChannel5

// 열거자 관련
UENUM(BlueprintType)
enum class EDSAttributeType : uint8
{
	Stamina,
	Health,
};

UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Front,
	Back,
	Left,
	Right,
};


UENUM(BlueprintType)
enum class ESwitchingDirection : uint8
{
	None,
	Left,
	Right,
};


UENUM(BlueprintType)
enum class EDSAIBehavior : uint8
{
	Idle,
	Patrol,
	MeleeAttack,
	Approach,
};

UENUM(BlueprintType)
enum class EDSArmourType : uint8
{
	Chest,		// 상의
	Pants,		// 바지
	Boots,		// 신발
	Gloves,		// 장갑
};