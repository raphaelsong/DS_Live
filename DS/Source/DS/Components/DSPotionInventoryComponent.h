// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DSPotionInventoryComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DS_API UDSPotionInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UDSPotionInventoryComponent();

public:
	FORCEINLINE int GetPotionQuantity() const { return PotionQuantity; }
	FORCEINLINE void SetPotionQuantity(int32 InQuantity) { PotionQuantity = InQuantity; }

public:
	void DrinkPotion();
	void SpawnPotion();
	void DespawnPotion();

protected:
	UPROPERTY(EditAnywhere)
	FName PotionSocketName = FName("Potion_Equip_Socket");

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 PotionQuantity = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PotionHealAmount = 15.0f;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class ADSPotion> PotionClass;

	UPROPERTY()
	TObjectPtr<class ADSPotion> SpawnedPotion;
};
