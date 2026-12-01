// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DSPotionInventoryComponent.h"
#include "Components/DSAttributeComponent.h"
#include "GameFramework/Character.h"
#include "Item/DSPotion.h"

UDSPotionInventoryComponent::UDSPotionInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}

void UDSPotionInventoryComponent::DrinkPotion()
{
	if (PotionQuantity <= 0)
	{
		return;
	}

	UDSAttributeComponent* AttributeComponent = GetOwner()->GetComponentByClass<UDSAttributeComponent>();
	if (AttributeComponent)
	{
		AttributeComponent->HealPlayer(PotionHealAmount);
		SetPotionQuantity(PotionQuantity - 1);
	}
}

void UDSPotionInventoryComponent::SpawnPotion()
{
	SpawnedPotion = GetWorld()->SpawnActor<ADSPotion>(PotionClass, GetOwner()->GetActorTransform());
	if (SpawnedPotion)
	{
		const ACharacter* Character = Cast<ACharacter>(GetOwner());
		if (Character)
		{
			SpawnedPotion->AttachToComponent(Character->GetMesh(), FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true), PotionSocketName);
		}
	}
}

void UDSPotionInventoryComponent::DespawnPotion()
{
	if (IsValid(SpawnedPotion))
	{
		SpawnedPotion->Destroy();
	}
}


