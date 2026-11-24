// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DSCombatComponent.h"
#include "Characters/DSCharacter.h"
#include "Equipments/DSWeapon.h"
#include "Equipments/DSShield.h"
#include "Equipments/DSArmour.h"
#include "Item/DSPickupItem.h"

// Sets default values for this component's properties
UDSCombatComponent::UDSCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UDSCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UDSCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UDSCombatComponent::SetWeapon(ADSWeapon* NewWeapon)
{
	if (::IsValid(MainWeapon))
	{
		ADSCharacter* OwnerCharacter = Cast<ADSCharacter>(GetOwner());
		if (OwnerCharacter)
		{
			ADSPickupItem* PickupItem = GetWorld()->SpawnActorDeferred<ADSPickupItem>(ADSPickupItem::StaticClass(), OwnerCharacter->GetActorTransform(), nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);

			if (PickupItem)
			{
				PickupItem->SetEquipmentClass(MainWeapon->GetClass());
				PickupItem->FinishSpawning(OwnerCharacter->GetActorTransform());

				MainWeapon->Destroy();
			}
		}
	}

	MainWeapon = NewWeapon;
}

void UDSCombatComponent::SetShield(ADSShield* NewShield)
{
	if (IsValid(Shield))
	{
		ADSCharacter* OwnerCharacter = Cast<ADSCharacter>(GetOwner());
		if (OwnerCharacter)
		{
			ADSPickupItem* PickupItem = GetWorld()->SpawnActorDeferred<ADSPickupItem>(ADSPickupItem::StaticClass(), OwnerCharacter->GetActorTransform());
			if (PickupItem)
			{
				PickupItem->SetEquipmentClass(Shield->GetClass());
				PickupItem->FinishSpawning(OwnerCharacter->GetActorTransform());

				Shield->Destroy();
			}
		}
	}

	Shield = NewShield;
}

void UDSCombatComponent::SetArmour(ADSArmour* NewArmour)
{
	const EDSArmourType ArmourType = NewArmour->GetArmourType();
	ADSArmour* EquipmentArmourPart = GetArmour(ArmourType);
	if (IsValid(EquipmentArmourPart))
	{
		ADSCharacter* OwnerCharacter = Cast<ADSCharacter>(GetOwner());
		if (OwnerCharacter)
		{
			ADSPickupItem* PickupItem = GetWorld()->SpawnActorDeferred<ADSPickupItem>(ADSPickupItem::StaticClass(), OwnerCharacter->GetActorTransform(), nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);

			if (PickupItem)
			{
				PickupItem->SetEquipmentClass(EquipmentArmourPart->GetClass());
				PickupItem->FinishSpawning(OwnerCharacter->GetActorTransform());
			}

			EquipmentArmourPart->UnequipItem();
			EquipmentArmourPart->Destroy();
		}

		ArmourMap[ArmourType] = NewArmour;
	}
	else
	{
		ArmourMap.Add(ArmourType, NewArmour);
	}
}

