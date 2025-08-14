// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DarkGameMode.generated.h"

class UShooterUI;

UCLASS(minimalapi)
class ADarkGameMode : public AGameModeBase
{
	GENERATED_BODY()
protected:
	/** Type of UI widget to spawn */
	UPROPERTY(EditAnywhere, Category="Shooter")
	TSubclassOf<UShooterUI> ShooterUIClass;
	UPROPERTY(EditAnywhere, Category="Shooter")
	TSubclassOf<UShooterUI> PauseUIClass;
	/** Pointer to the UI widget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UShooterUI> ShooterUI;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UShooterUI> PauseUI;

public:
	ADarkGameMode();

protected:
	virtual void BeginPlay() override;
};



