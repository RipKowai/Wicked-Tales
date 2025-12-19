#include "RedMainCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Runtime/Engine/Classes/Kismet/KismetSystemLibrary.h"

ARedMainCharacter::ARedMainCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARedMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis("MoveInward", this, &ARedMainCharacter::HandleInwardInput);
	PlayerInputComponent->BindAxis("MoveSideways", this, &ARedMainCharacter::HandleSidewaysInput);
	PlayerInputComponent->BindAxis("MouseUpward", this, &ARedMainCharacter::HandleMouseUpwardInput);
	PlayerInputComponent->BindAxis("MouseSideways", this, &ARedMainCharacter::HandleMouseSidewaysInput);
	
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ARedMainCharacter::HandleJump);
	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &ARedMainCharacter::HandleCrouch);
	PlayerInputComponent->BindAction("Run", IE_Pressed, this, &ARedMainCharacter::HandleRunInput);
	PlayerInputComponent->BindAction("Run", IE_Released, this, &ARedMainCharacter::HandleStopRunning);
	PlayerInputComponent->BindAction("Howl", IE_Pressed, this, &ARedMainCharacter::ToggleHowl);
}

void ARedMainCharacter::BeginPlay()
{
	Super::BeginPlay();

	CameraManager = Cast<APlayerCameraManager>(UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0));
	bIsHowling = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	CurrentState = EPS_Walking;
	ChangeState();
	Stamina = SetMaxStaminaInSeconds;
}

void ARedMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovementOutput();
	MouseOutput();
	HandleStamina();
	LineTrace();
	
	if (bIsHowling)
		HandleHowlingTime();
}

void ARedMainCharacter::ChangeState()
{
	switch (CurrentState)
	{
		case EPS_Walking:
			UnCrouch();
			GetCharacterMovement()->MaxWalkSpeed = SetWalkingSpeed;
			GetCharacterMovement()->bOrientRotationToMovement = true;
			break;
		
		case EPS_Running:
			UnCrouch();
			GetCharacterMovement()->MaxWalkSpeed = SetRunSpeed;
			break;
		
		case EPS_Hiding:
			//Crouch();
			GetCharacterMovement()->MaxWalkSpeed = SetWalkingSpeed/2;	
			break;
		
		case EPS_Crouching:
			Crouch();
			GetCharacterMovement()->MaxWalkSpeed = SetWalkingSpeed;	
			break;

		case EPS_MovingObject:
			GetCharacterMovement()->MaxWalkSpeed = GetCharacterMovement()->MaxWalkSpeedCrouched;
			UnCrouch();
			GetCharacterMovement()->bOrientRotationToMovement = false;
			break;
		
		case EPS_Climbing:
			UnCrouch();
			GetCharacterMovement()->MaxWalkSpeed = SetWalkingSpeed;	
			GetCharacterMovement()->SetMovementMode(MOVE_Flying);
			GetCharacterMovement()->bOrientRotationToMovement = false;
			break;

		case EPS_ClimbingLedge:
			ClimbingTime = 0.f;
			GetCharacterMovement()->SetMovementMode(MOVE_Walking);
			GetCharacterMovement()->bOrientRotationToMovement = true;
			break;

		default:
			UE_LOG(LogTemp, Warning, TEXT("NO CURRENT PLAYER STATE"))
			break;
	}
}

void ARedMainCharacter::HandleInwardInput(float Value)
{
	CharacterMovementInward = Value * GetWorld()->DeltaTimeSeconds;
}

void ARedMainCharacter::HandleSidewaysInput(float Value)
{
	CharacterMovementSideways = Value * GetWorld()->DeltaTimeSeconds;
}

void ARedMainCharacter::MovementOutput()
{
	// if (CurrentState == EPS_MovingObject)
	// 	CharacterPosition = FVector(CharacterMovementInward, CharacterMovementSideways, 0.f) * GetActorForwardVector();
	// 	
	if (CurrentState != EPS_Climbing)
		CharacterPosition = FVector(CharacterMovementInward, CharacterMovementSideways, 0.f);

	else if (CurrentState == EPS_Climbing)
		CharacterPosition = FVector(0.f, 0.f, CharacterMovementInward);

	CharacterPosition.Normalize();

	// Rotates controller input towards camera view. 
	if (CameraManager && CurrentState != EPS_Climbing)
	{
		CameraRotation = CameraManager->GetCameraRotation();
		CharacterPosition = CameraRotation.RotateVector(CharacterPosition);
	}

	if (CurrentState != EPS_ClimbingLedge)
		AddMovementInput(CharacterPosition);

	else if (CurrentState == EPS_ClimbingLedge)
	{
		ClimbingTime += GetWorld()->DeltaTimeSeconds;
		if (ClimbingTime >= SetMaxClimbingTime)
		{
			CurrentState = EPS_Walking;
			ChangeState();
		}
	}
}

void ARedMainCharacter::HandleMouseSidewaysInput(float Value)
{
	if (MouseSideways < MaxMouseRotation.X && MouseSideways > -MaxMouseRotation.X)
		MouseSideways += Value * GetWorld()->DeltaTimeSeconds * MouseSpeed;
}

void ARedMainCharacter::HandleMouseUpwardInput(float Value)
{
	if (MouseUpward < MaxMouseRotation.Y && MouseUpward > -MaxMouseRotation.Y)
		MouseUpward += Value * GetWorld()->DeltaTimeSeconds * MouseSpeed;
}

void ARedMainCharacter::MouseOutput()
{
	if (MouseSideways < 0.f)
		MouseSideways += MouseResetSpeed * GetWorld()->DeltaTimeSeconds;
	
	else if (MouseSideways > 0.f)
		MouseSideways -= MouseResetSpeed * GetWorld()->DeltaTimeSeconds;
	
	if (MouseUpward < 0.f)
		MouseUpward += MouseResetSpeed * GetWorld()->DeltaTimeSeconds;
	
	else if (MouseUpward > 0.f)
		MouseUpward -= MouseResetSpeed * GetWorld()->DeltaTimeSeconds;
	
	MouseRotation = FRotator(MouseSideways, MouseUpward, 0.f);
}

// INTERACTIONS AND TOGGLES BENEATH 
// INTERACTIONS AND TOGGLES BENEATH 
// INTERACTIONS AND TOGGLES BENEATH 

void ARedMainCharacter::HandleJump()
{
	if (CurrentState != EPS_ClimbingLedge
		&& CurrentState != EPS_MovingObject
		&& CurrentState != EPS_Climbing)
		Jump();

	else if (CurrentState == EPS_Climbing)
		StopClimbing();
}

void ARedMainCharacter::HandleCrouch()
{
	if (CurrentState != EPS_Crouching && CurrentState != EPS_Hiding && CurrentState != EPS_ClimbingLedge && CurrentState != EPS_MovingObject)
	{
		CurrentState = EPS_Crouching;
		ChangeState();
	}

	else if (CurrentState == EPS_Crouching)
	{
		CurrentState = EPS_Walking;
		ChangeState();
	}
}

void ARedMainCharacter::HandleClimb()
{
	if (WithinClimbingReach && CurrentState != EPS_Climbing && CurrentState != EPS_MovingObject)
	{
		CurrentState = EPS_Climbing;
		ChangeState();
	}
}

void ARedMainCharacter::StopClimbing()
{
	CurrentState = EPS_Walking;
	ChangeState();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	GetCharacterMovement()->bOrientRotationToMovement = true;
}

void ARedMainCharacter::StartHiding()
{
	CurrentState = EPS_Hiding;
	ChangeState();
}

void ARedMainCharacter::StopHiding()
{
	CurrentState = EPS_Walking;
	ChangeState();
}

void ARedMainCharacter::HandleRunInput()
{
	if (CurrentState == EPS_Walking && bHasStamina || CurrentState == EPS_Crouching && bHasStamina)
	{
		CurrentState = EPS_Running;
		ChangeState();
	}
}

void ARedMainCharacter::HandleStopRunning()
{
	if (CurrentState == EPS_Running)
	{
		CurrentState = EPS_Walking;
		ChangeState();
	}
}

void ARedMainCharacter::HandleStamina()
{
	// Fill up stamina. 
	if (CurrentState != EPS_Running && Stamina < SetMaxStaminaInSeconds)
		Stamina += GetWorld()->DeltaTimeSeconds;

	// Use stamina.
	else if (CurrentState == EPS_Running && Stamina > 0.f)
		Stamina -= GetWorld()->DeltaTimeSeconds;

	// Stop running when stamina is depleted. 
	if (Stamina <= 0.f)
	{
		bHasStamina = false;
		CurrentState = EPS_Walking;
		ChangeState();
	}

	// If stamina is depleted you're unable to run until it's full again 
	if (Stamina >= SetMaxStaminaInSeconds)
		bHasStamina = true;
}

void ARedMainCharacter::ToggleHowl()
{
	if (!bIsHowling)
	{
		UE_LOG(LogTemp, Warning, TEXT("Start howling"));
		bIsHowling = true;
		TimeSinceHowling = 0.f;
	}
}

void ARedMainCharacter::HandleHowlingTime()
{
	if (TimeSinceHowling < HowlingTime)
		TimeSinceHowling += GetWorld()->DeltaTimeSeconds;
	
	else if (TimeSinceHowling >= HowlingTime)
	{
		bIsHowling = false;
		UE_LOG(LogTemp, Warning, TEXT("Stop howling"));
	}
}

void ARedMainCharacter::HandlePush()
{
	if (CurrentState == EPS_MovingObject)
		CurrentState = EPS_Walking;

	else
		CurrentState = EPS_MovingObject;
	
	ChangeState();
}

void ARedMainCharacter::LineTrace()
{
	// Look for wall to climb
	FVector StartWall = GetActorLocation();
	FVector EndWall = GetActorLocation() + GetActorForwardVector() * 10.f;

	FHitResult HitResult;
	FCollisionQueryParams Parameters;
	Parameters.AddIgnoredActor(this);

	// Collision: GameTraceChannel1 is Climbing
	if (GetWorld()->LineTraceSingleByChannel(HitResult, StartWall, EndWall, ECC_GameTraceChannel1, Parameters, FCollisionResponseParams()))
	{
		if (!WithinClimbingReach)
		{
			WithinClimbingReach = true;
			HandleClimb();
		}
	}
	
	else if (WithinClimbingReach)
	{
		StopClimbing();
		WithinClimbingReach = false;
	}

	// DrawDebugLine(GetWorld(), StartWall, EndWall, FColor::Red, false, 0.5f, 0.f, 2.f);

	// Look for ledge to climb onto
	FVector StartTop = GetActorLocation() + GetActorForwardVector() * 10.f;
	FVector EndTop = StartTop + GetActorUpVector() * 25.f;

	FLatentActionInfo LatentInfo;
	LatentInfo.CallbackTarget = this;

	// Collision: GameTraceChannel2 is Ledge
	if (GetWorld()->LineTraceSingleByChannel(HitResult, StartTop, EndTop, ECC_GameTraceChannel2, Parameters, FCollisionResponseParams()) && CurrentState != EPS_MovingObject)
	{
		// Climb atop ledge 
		CurrentState = EPS_ClimbingLedge;
		ChangeState();
		UKismetSystemLibrary::MoveComponentTo(
			RootComponent,
			EndTop + FVector(0.f, 0.f, 10.f),
			FRotator(GetActorForwardVector().Rotation()),
			false,
			false,
			SetMaxClimbingTime,
			false,
			EMoveComponentAction::Type::Move,
			LatentInfo
			);
	}
	// DrawDebugLine(GetWorld(), StartTop, EndTop, FColor::Green, false, 0.5f, 0.f, 2.f);
}