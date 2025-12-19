#include "RedStaticCamera.h"

#include "RedMainCharacter.h"
#include "Math/UnrealMathUtility.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

ARedStaticCamera::ARedStaticCamera()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ARedStaticCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RotateWithMouse = UKismetMathLibrary::RLerp(GetActorRotation(), RedMainCharacter->MouseRotation + RotationOnBeginPlay, 0.01f, false);
	SetActorRotation(RotateWithMouse);
	// UE_LOG(LogTemp, Warning, TEXT("Mouse Vector: %s"), *RedMainCharacter->MouseRotation.ToString())
}

void ARedStaticCamera::BeginPlay()
{
	Super::BeginPlay();
	MaxCurrentCameraVector = GetActorLocation() + MaxCameraMovement;
	MinCurrentCameraVector = GetActorLocation() - MaxCameraMovement;

	RotationOnBeginPlay = GetActorRotation();
	
	FindNewDestination();

	//Get the character in the level
	AActor* ActiveCharacter = UGameplayStatics::GetActorOfClass(GetWorld(), ARedMainCharacter::StaticClass());

	if (!ActiveCharacter)
	{
		UE_LOG(LogTemp, Error, TEXT("NO ACTIVE CHARACTER"));
		return;
	}

	// Cast the character to ARedMainCharacter
	ARedMainCharacter* FoundCharacter = Cast<ARedMainCharacter>(ActiveCharacter);
	if (!FoundCharacter) 
	{
		UE_LOG(LogTemp, Error, TEXT("CASTING TO CHARACTER FAILED"));
		return;
	}

	// Success! Store the pointer for later use
	RedMainCharacter = FoundCharacter;
}

void ARedStaticCamera::FindNewDestination()
{
		PreviousDestination = GetActorLocation();
		
		CurrentDestination = FVector(
			FMath::FRandRange(MinCurrentCameraVector.X, MaxCurrentCameraVector.X),
			FMath::FRandRange(MinCurrentCameraVector.Y, MaxCurrentCameraVector.Y),
			FMath::FRandRange(MinCurrentCameraVector.Z, MaxCurrentCameraVector.Z)
			);
	
		ReachNewDestination();
}