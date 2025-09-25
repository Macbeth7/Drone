// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputMappingContext.h" 
#include "InputAction.h" 
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "CollisionQueryParams.h"
#include "MyDrone.generated.h"


UCLASS()
class DRONE_API AMyDrone : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AMyDrone();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Mesh", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* _Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* _MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* _UpDownAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Input", meta = (AllowPrivateAccess = "true"))
	UInputAction* _LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Input", meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* _DefaultMappingContext;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone|Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* _CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Drone|Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* _FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Drone|Status")
	float _Speed = 500.f;

protected:
	UPROPERTY()
	bool _isLanding = true;

	UPROPERTY()
	float _ZVelocity = 0;

	UPROPERTY()
	FHitResult _hitResult;

	FCollisionQueryParams _collisionParams;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void Move(const FInputActionValue& Value);

	void UpDown(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	float GetSpeed() {
		if (_isLanding)
		{
			return _Speed;
		}
		else {
			return _Speed * 0.4f;
		}
	}

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void NotifyControllerChanged() override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
