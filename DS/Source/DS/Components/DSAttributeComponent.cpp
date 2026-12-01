// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DSAttributeComponent.h"
#include "Components/DSStateComponent.h"
#include "DSGameplayTags.h"

// Sets default values for this component's properties
UDSAttributeComponent::UDSAttributeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDSAttributeComponent::TakeDamageAmount(float DamageAmount)
{
	// 방어력 공식 적용
	const float MaxDamage = DamageAmount * (DamageAmount / (DamageAmount + Defense));
	const float TotalDamage = FMath::Clamp(DamageAmount, 0, MaxDamage);
		
	BaseHealth = FMath::Clamp(BaseHealth - TotalDamage, 0.0f, MaxHealth);

	BroadcastAttributeChanged(EDSAttributeType::Health);

	if (BaseHealth <= 0.0f)
	{
		// 죽음 알림
		if (OnDeath.IsBound())
		{
			OnDeath.Broadcast();
		}

		UDSStateComponent* StateComponent = GetOwner()->FindComponentByClass<UDSStateComponent>();
		if (StateComponent)
		{
			StateComponent->SetState(DSGameplayTags::Character_State_Death);
		}
	}
}

bool UDSAttributeComponent::CheckHasEnoughStamina(float StaminaCost) const
{
	return BaseStamina >= StaminaCost;
}

void UDSAttributeComponent::DecreaseStamina(float StaminaCost)
{
	BaseStamina = FMath::Clamp(BaseStamina - StaminaCost, 0.0f, MaxStamina);

	BroadcastAttributeChanged(EDSAttributeType::Stamina);
}

void UDSAttributeComponent::ToggleStaminaRegen(bool bEnabled, float StartDelay)
{
	if (bEnabled)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(StaminaRegenTimerHandle) == false)
		{
			GetWorld()->GetTimerManager().SetTimer(StaminaRegenTimerHandle, this, &UDSAttributeComponent::RegenerateStaminaHandler, 0.1f, true, StartDelay);
		}
	}
	else
	{
		GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);
	}
}

void UDSAttributeComponent::RegenerateStaminaHandler()
{
	BaseStamina = FMath::Clamp(BaseStamina + StaminaRegenRate, 0.0f, MaxStamina);

	BroadcastAttributeChanged(EDSAttributeType::Stamina);

	if (BaseStamina >= MaxStamina)
	{
		ToggleStaminaRegen(false);
	}
}

void UDSAttributeComponent::HealPlayer(float HealAmount)
{
	BaseHealth = FMath::Clamp(BaseHealth + HealAmount, 0.0f, MaxHealth);
	BroadcastAttributeChanged(EDSAttributeType::Health);
}

void UDSAttributeComponent::BroadcastAttributeChanged(EDSAttributeType InAttributeType) const
{
	if (OnAttributeChanged.IsBound())
	{
		float Ratio = 0.f;

		switch (InAttributeType)
		{
		case EDSAttributeType::Stamina:
			Ratio = GetStaminaRatio();
			break;
		case EDSAttributeType::Health:
			Ratio = GetHealthRatio();
			break;
		default:
			break;
		}

		OnAttributeChanged.Broadcast(InAttributeType, Ratio);
	}
}


