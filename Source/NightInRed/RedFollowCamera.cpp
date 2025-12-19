#include "RedFollowCamera.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"

ARedFollowCamera::ARedFollowCamera()
{
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(Root);

	CameraPosition = CreateDefaultSubobject<USceneComponent>("CameraPosition");
	CameraPosition->SetupAttachment(SpringArm);
	
	PrimaryActorTick.bCanEverTick = true;
}

void ARedFollowCamera::BeginPlay()
{
	Super::BeginPlay();
	PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
}

void ARedFollowCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("NO PLAYER TO FOLLOW"));
	}
	
	if (PlayerCharacter == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("No Player Character. Looking for it"));
		PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	}
	
	else
	{
		// Find rotation towards player 
		LookAtPlayer = UKismetMathLibrary::RLerp(
			GetActorRotation(),
			UKismetMathLibrary::FindLookAtRotation(
				FVector(GetActorLocation()),
				FVector(PlayerCharacter->GetActorLocation().X,
				GetActorLocation().Y,
				PlayerCharacter->GetActorLocation().Z + OffsetRotationUpward)),
				0.01f,
				false 
			);
		
		SetActorRotation(LookAtPlayer);

		if (!FollowStaticCamera)
		{
			UE_LOG(LogTemp, Warning, TEXT("Following camera doesn't wobble. No FollowStaticCamera inside RedFollowCamera"));
			FollowingCameraVector = FVector(0.f, 0.f, 0.f);
		}
		
		if (FollowStaticCamera == nullptr)
		{
			UE_LOG(LogTemp, Warning, TEXT("Following camera doesn't wobble. INSERT STATIC CAMERA AT 0,0,0 INTO 'FollowStaticCamera' INSIDE RedFollowCamera"));
			FollowingCameraVector = FVector(0.f, 0.f, 0.f);
		}

		else
		{
			FollowingCameraVector = FollowStaticCamera->GetActorLocation();
		}
		
		RootComponent->SetWorldLocation(
			FMath::Lerp(
				GetActorLocation(), FVector(
				PlayerCharacter->GetActorLocation().X + CameraOffsetX,
				PlayerCharacter->GetActorLocation().Y + CameraOffsetY,
				PlayerCharacter->GetActorLocation().Z + CameraOffsetZ)
				+ FollowingCameraVector, PlayerFollowAlpha/100.f));

		SetActorLocation(CameraPosition->GetComponentLocation());
	}
}