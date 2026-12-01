// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "DSCharacter.generated.h"

struct FInputActionValue;
class UInputMappingContext;
class UInputAction;

UCLASS()
class DS_API ADSCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADSCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	// Hit & Death 
public:
	virtual void OnDeath();

	bool IsDeath() const;

public:
	void ImpactEffect(const FVector& Location);
	void HitReaction(const AActor* Attacker);
	UAnimMontage* GetHitReactAnimation(const AActor* Attacker) const;

	void BlockingEffect(const FVector& Location);
	void BlockHitReaction(const AActor* Attacker);

protected:
	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<USoundCue> ImpactSound;

	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<UParticleSystem> ImpactParticle;

	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<USoundCue> BlockingSound;

	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<UParticleSystem> BlockingParticle;

protected:
	UPROPERTY(EditAnywhere, Category = "Montage | HitReact")
	TObjectPtr<UAnimMontage> HitReactFrontAnimation;

	UPROPERTY(EditAnywhere, Category = "Montage | HitReact")
	TObjectPtr<UAnimMontage> HitReactBackAnimation;

	UPROPERTY(EditAnywhere, Category = "Montage | HitReact")
	TObjectPtr<UAnimMontage> HitReactLeftAnimation;

	UPROPERTY(EditAnywhere, Category = "Montage | HitReact")
	TObjectPtr<UAnimMontage> HitReactRightAnimation;

	UPROPERTY(EditAnywhere, Category = "Montage | BlockHitReact")
	TObjectPtr<UAnimMontage> BlockingHitAnimation;

/** 캐릭터의 관련 기능 */
public:
	bool IsMoving();
	bool IsSpringing();
	bool IsBlockingEnabled();
	bool CanToggleCombat() const;
	bool CanPerformAttack(const FGameplayTag& AttackTypeTag) const;
	bool CanPlayerBlockStance();
	bool CanPerformAttackBlocking();

/** 공격 관련 기능*/
public:
	// 콤보 실행
	void ExecuteComboAttack(const FGameplayTag& AttackTypeTag);

	// 공격 실행
	void DoAttack(const FGameplayTag& AttackTypeTag);

	// 콤보 초기화
	void ResetCombo();

public:
	// 콤보 윈도우
	void EnableComboWindow();
	void DisableComboWindow();

protected:
	// 콤보 입력 가능?
	bool bCanComboInput = false;

	// 콤보 카운터
	int32 ComboCounter = 0;

	// 콤보 입력 여부
	bool bSavedComboInput = false;

	// 적과 대치중인 방향인가?
	bool bFacingEnemy = false;

protected:
	/** 질주 속도*/
	UPROPERTY(EditAnywhere, Category = Sprinting)
	float SprintingSpeed = 700.0f;

	/** 일반 속도*/
	UPROPERTY(EditAnywhere, Category = Sprinting)
	float NormalSpeed = 350.0f;

	/** 블록킹 속도*/
	UPROPERTY(EditAnywhere, Category = Blocking)
	float BlockingSpeed = 250.0f;

	/** 기본적인 스테미나 사용량*/
	UPROPERTY(EditAnywhere, Category = Sprinting)
	float BaseStaminaCost = 0.1f;

	UPROPERTY(VisibleAnywhere, Category = Sprinting)
	bool bSprinting = false;

	/** 롤링 스테미나 사용량 */
	UPROPERTY(EditAnywhere, Category = Rolling)
	float RollingStaminaCost = 15.0f;

	/** 블로킹 스테미나 사용량 */
	UPROPERTY(EditAnywhere, Category = Blocking)
	float BlockingStaminaCost = 20.0f;

/** Animation Section*/
protected:
	UPROPERTY(EditAnywhere, Category = Montage)
	TObjectPtr<class UAnimMontage> RollingMontage;

/** UI Section*/
protected:
	UPROPERTY(EditAnywhere, Category = UI)
	TSubclassOf<UUserWidget> WBP_PlayerHUDWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSPlayerHUDWidget> PlayerHUDWidget;

/** 캐릭터의 컴포넌트들*/
protected:
	// 각종 스탯 관리
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSAttributeComponent> AttributeComponent;

	// 캐릭터의 상태 관리
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSStateComponent> StateComponent;

	// 캐릭터의 전투 관리
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSCombatComponent> CombatComponent;

	// 타켓팅 관리 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSTargetingComponent> TargetingComponent;

	// 포션 인벤토리
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UDSPotionInventoryComponent> PotionInventoryComponent;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UCameraComponent> Camera;

#pragma region InputSystem
public:
	void Input_Move(const FInputActionValue& InputValue);
	void Input_Look(const FInputActionValue& InputValue);

	void Sprinting();
	void StopSprint();
	void Rolling();
	void Interact();
	void ToggleCombat();

	void ComboAttack();
	void SpecialAttack();

	void BlockingBegin();
	void BlockingEnd();

	void LockOnTarget();
	void LeftTarget();
	void RightTarget();

protected:
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> SprintRollingAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> ToggleCombatAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> BlockingAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LockOnTargetAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LeftTargetAction;

	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> RightTargetAction;
#pragma endregion
};
