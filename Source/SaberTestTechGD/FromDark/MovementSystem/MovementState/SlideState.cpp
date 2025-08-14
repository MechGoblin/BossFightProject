// Fill out your copyright notice in the Description page of Project Settings.


#include "SlideState.h"

#include "../CustomCharacterMovementComponent.h"

void USlideState::EnterState(UCustomCharacterMovementComponent* MovementComponent)
{
	
	
	MovementComponent->MaxWalkSpeed = MovementComponent->SlideMaxSpeed;
	MovementComponent->MaxAcceleration = MovementComponent->CrouchMaxAcceleration;
	MovementComponent->GroundFriction = MovementComponent->GroundFrictionSlide;
	MovementComponent->BrakingDecelerationWalking = MovementComponent->BrakingDecelerationSlide;



	MovementComponent->CrouchTimelineComponent->PlayFromStart();
	MovementComponent->SlideTimelineComponent->PlayFromStart();
	MovementComponent->CameraTimelineComponent->PlayFromStart();
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Enter Slide state"));
}

void USlideState::TickState(UCustomCharacterMovementComponent* MovementComponent, float DeltaTime)
{
	MovementComponent->Velocity -= MovementComponent->Velocity * DeltaTime * 2;
	MovementComponent->UpdateComponentVelocity();
	
	if (MovementComponent->Velocity.Length() <= MovementComponent->thresholdVelosity) {
		MovementComponent->ChangeState(MovementComponent->GetState(ECustomMovementMode::MOVE_Walk));
	}
}

void USlideState::ExitState(UCustomCharacterMovementComponent* MovementComponent)
{
	MovementComponent->CrouchTimelineComponent->ReverseFromEnd();
	MovementComponent->CameraTimelineComponent->ReverseFromEnd();
	MovementComponent->SlideTimelineComponent->Stop();
	MovementComponent->GroundFriction = MovementComponent->GeneralGroundFriction;
	MovementComponent->BrakingDecelerationWalking = MovementComponent->GeneralBrakingDeceleration;
	MovementComponent->MaxAcceleration = MovementComponent->ComonAcceleration;
}
