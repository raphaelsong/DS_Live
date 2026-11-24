// Fill out your copyright notice in the Description page of Project Settings.


#include "Equipments/DSArmour.h"
#include "GameFramework/Character.h"
#include "Components/DSCombatComponent.h"
#include "Components/DSAttributeComponent.h"

ADSArmour::ADSArmour()
{
	if (Mesh)
	{
		Mesh->DestroyComponent();
	}

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SetRootComponent(SkeletalMesh);
	SkeletalMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
}

void ADSArmour::EquipItem()
{
	Super::EquipItem();

	UDSCombatComponent* CombatComponent = GetOwner()->GetComponentByClass<UDSCombatComponent>();
	if (CombatComponent)
	{
		CombatComponent->SetArmour(this);
	
		AttachToOwner(NAME_None);
	}

	UDSAttributeComponent* AttributeComponent = GetOwner()->GetComponentByClass<UDSAttributeComponent>();
	if (AttributeComponent)
	{
		AttributeComponent->IncreaseDefense(DefenseAmount);
	}
}

void ADSArmour::UnequipItem()
{
	Super::UnequipItem();

	if (SkeletalMesh)
	{
		SkeletalMesh->SetLeaderPoseComponent(nullptr);
	}

	DetachFromActor(FDetachmentTransformRules::KeepRelativeTransform);

	UDSAttributeComponent* AttributeComponent = GetOwner()->GetComponentByClass<UDSAttributeComponent>();
	if (AttributeComponent)
	{
		AttributeComponent->DecreaseDefense(DefenseAmount);
	}
}

void ADSArmour::AttachToOwner(FName SocketName)
{
	Super::AttachToOwner(SocketName);

	if (SkeletalMesh)
	{
		const ACharacter* Character = Cast<ACharacter>(GetOwner());
		if (Character)
		{
			SkeletalMesh->SetLeaderPoseComponent(Character->GetMesh());
		}
	}
}
