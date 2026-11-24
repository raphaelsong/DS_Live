// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DSDefine.h"
#include "Equipments/DSEquipment.h"
#include "DSArmour.generated.h"

/**
 * 
 */
UCLASS()
class DS_API ADSArmour : public ADSEquipment
{
	GENERATED_BODY()
	
public:
	ADSArmour();

public:
	virtual void EquipItem() override;
	virtual void UnequipItem() override;
	virtual void AttachToOwner(FName SocketName) override;

public:
	FORCEINLINE EDSArmourType GetArmourType() const { return ArmourType; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Equipment | Armour")
	TObjectPtr<USkeletalMeshComponent> SkeletalMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment | Armour")
	EDSArmourType ArmourType = EDSArmourType::Chest;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment | Armour")
	float DefenseAmount = 0.0f;
};
