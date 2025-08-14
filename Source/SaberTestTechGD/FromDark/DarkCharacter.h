// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterWeaponHolder.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Camera/CameraComponent.h"
#include "DarkCharacter.generated.h"


class AShooterWeapon;
class USphereComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UInputComponent;
class UCustomCharacterMovementComponent;

struct FInputActionValue;

// DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class ADarkCharacter : public ACharacter, public IShooterWeaponHolder
{
	GENERATED_BODY()

	/** Pawn mesh: 1st person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Mesh, meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/* Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* JumpAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta=(AllowPrivateAccess = "true"))
	UInputAction* MoveAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* CrouchAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AttackAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ChargeAction;
	
	/** Custom Movement Component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	UCustomCharacterMovementComponent* CustomCharacterMovementComponent;
	
	bool CanUseWeapon = true;

protected:
	/** Weapon */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category ="Weapons")
	FName FirstPersonWeaponSocket = FName("HandGrip_R");
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category ="Aim")
	float MaxAimDistance = 10000.0f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category ="Aim")
	TSubclassOf<AShooterWeapon> CurrentWeaponClass;
	UPROPERTY(EditAnywhere, Category="Animation")
	TSubclassOf<UAnimInstance> FirstPersonAnimReloadClass;
	
	TObjectPtr<AShooterWeapon> CurrentWeapon;
	TArray<AShooterWeapon*> OwnedWeapons;

	
public:
	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Health", meta = (AllowPrivateAccess = "true"))
	bool bDisableInput = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Health", meta = (AllowPrivateAccess = "true"))
	bool bDead = false;
	
	ADarkCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSprintStart);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSprintStop);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCrouch);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnJumpStart);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttack);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStopAttack);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteract);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleaseInteract);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMouseInput);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartCharge);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReleaseCharge);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBulletCountUpdatedDelegate, int32, MagazineSize, int32, Bullets);

	UPROPERTY(BlueprintAssignable)
	FOnSprintStart OnSprintStart;
	UPROPERTY(BlueprintAssignable)
	FOnSprintStop OnSprintStop;
	UPROPERTY(BlueprintAssignable)
	FOnCrouch OnCrouch;
	UPROPERTY(BlueprintAssignable)
	FOnJumpStart OnJumpStart;
	UPROPERTY(BlueprintAssignable)
	FOnAttack OnAttack;
	UPROPERTY(BlueprintAssignable)
	FOnStopAttack OnStopAttack;
	UPROPERTY(BlueprintAssignable)
	FOnInteract OnInteract;
	UPROPERTY(BlueprintAssignable)
	FOnReleaseInteract OnReleaseInteract;
	UPROPERTY(BlueprintAssignable)
	FOnMouseInput OnMouseInput;
	UPROPERTY(BlueprintAssignable)
	FOnStartCharge OnStartCharge;
	UPROPERTY(BlueprintAssignable)
	FOnReleaseCharge OnReleaseCharge;
	UPROPERTY(BlueprintAssignable)
	FBulletCountUpdatedDelegate OnBulletCountUpdated;

protected:
	void Tick(float DeltaTime);


	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void StartCrouch();
	void StartAttack();
	void StopAttack();
	virtual void Jump() override;
	virtual void StopJumping() override;

	// APawn interface
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	// End of APawn interface
	
public: 
	//~Begin IShooterWeaponHolder interface
	virtual void AttachWeaponMeshes(AShooterWeapon* Weapon) override;
	virtual void PlayFiringMontage(UAnimMontage* Montage) override;
	virtual void AddWeaponRecoil(float Recoil) override;
	virtual void UpdateWeaponHUD(int32 CurrentAmmo, int32 MagazineSize) override;
	virtual FVector GetWeaponTargetLocation() override;
	virtual void AddWeaponClass(const TSubclassOf<AShooterWeapon>& WeaponClass) override;
	virtual void OnWeaponActivated(AShooterWeapon* Weapon) override;
	virtual void OnWeaponDeactivated(AShooterWeapon* Weapon) override;
	virtual void OnSemiWeaponRefire() override;
	AShooterWeapon* FindWeaponOfType(TSubclassOf<AShooterWeapon> WeaponClass) const;
	//~End IShooterWeaponHolder interface

public:
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }
	UFUNCTION(BlueprintCallable)
	UCustomCharacterMovementComponent* GetCustomMovement() const { return CustomCharacterMovementComponent; }

};

