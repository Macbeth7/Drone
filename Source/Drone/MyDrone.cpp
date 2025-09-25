// Fill out your copyright notice in the Description page of Project Settings.


#include "MyDrone.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Sets default values
AMyDrone::AMyDrone()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	_Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	_Mesh->SetGenerateOverlapEvents(false); 
	_Mesh->SetNotifyRigidBodyCollision(false);
	SetRootComponent(_Mesh);

	_CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	_CameraBoom->SetupAttachment(RootComponent);
	_CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	_CameraBoom->bUsePawnControlRotation = false; // Rotate the arm based on the controller
	_CameraBoom->bInheritPitch = true;
	_CameraBoom->bInheritYaw = true;
	_CameraBoom->bInheritRoll = false;

	_FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	_FollowCamera->SetupAttachment(_CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	_FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	AutoPossessPlayer = EAutoReceiveInput::Player0;
}

// Called when the game starts or when spawned
void AMyDrone::BeginPlay()
{
	Super::BeginPlay();
	_collisionParams.AddIgnoredActor(this);
}

void AMyDrone::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	float DeltaTime = GetWorld()->GetDeltaSeconds();

	if (Controller != nullptr)
	{
		FVector Forward(GetActorForwardVector().X, GetActorForwardVector().Y, 0);
		Forward *= MovementVector.Y  * DeltaTime;
		AddActorWorldOffset(Forward * GetSpeed(), true);
		AddActorLocalOffset(FVector(0, MovementVector.X * DeltaTime * GetSpeed(), 0), true);
	}
}

void AMyDrone::UpDown(const FInputActionValue& Value)
{
	float Movement = Value.Get<float>();

	if (Controller != nullptr)
	{	
		if (_isLanding)
		{
			if (Movement > 0)
			{
				_ZVelocity = 10;
				_isLanding = false;
				AddActorLocalOffset(FVector(0, 0, _ZVelocity), true);
			}
		}
		else {
			float DeltaTime = GetWorld()->GetDeltaSeconds();
			_ZVelocity += DeltaTime * 19.6f * Movement;
		}
	}
}

void AMyDrone::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector LookAxisVector = Value.Get<FVector>();
	if (Controller != nullptr)
	{
		AddActorLocalRotation(FRotator(LookAxisVector.Y, LookAxisVector.X, LookAxisVector.Z), true);
	}
}

// Called every frame
void AMyDrone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	const FVector start = GetActorLocation();
	const FVector end = start - FVector(0, 0, 50);

	if (GetWorld()->LineTraceSingleByChannel(_hitResult, start, end, ECC_Visibility, _collisionParams))
	{
		_isLanding = true;
	}
	else {
		_isLanding = false;
	}

	if (_isLanding)
	{
		_ZVelocity = 0;
	}
	else {
		_ZVelocity -= DeltaTime * 9.8f;
	}

	AddActorWorldOffset(FVector(0, 0, _ZVelocity), true);
	GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Red, FString::Printf(TEXT("_ZVelocity : %f"), _ZVelocity));
	GEngine->AddOnScreenDebugMessage(2, 5.f, FColor::Red, FString::Printf(TEXT("Speed : %f"), GetSpeed()));
}

void AMyDrone::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(_DefaultMappingContext, 0);
		}
	}
}

// Called to bind functionality to input
void AMyDrone::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		// Moving
		EnhancedInputComponent->BindAction(_MoveAction, ETriggerEvent::Triggered, this, &AMyDrone::Move);

		// Looking
		EnhancedInputComponent->BindAction(_LookAction, ETriggerEvent::Triggered, this, &AMyDrone::Look);

		EnhancedInputComponent->BindAction(_UpDownAction, ETriggerEvent::Triggered, this, &AMyDrone::UpDown);
	}
	else
	{
		//UE_LOG(, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

