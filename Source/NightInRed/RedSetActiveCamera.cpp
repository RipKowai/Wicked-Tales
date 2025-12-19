#include "RedSetActiveCamera.h"
#include "Kismet/GameplayStatics.h"

ARedSetActiveCamera::ARedSetActiveCamera()
{
}

void ARedSetActiveCamera::BeginPlay()
{
	Super::BeginPlay();
	
	OurPlayer = UGameplayStatics::GetPlayerController(this, 0);
	OurPlayer->SetViewTargetWithBlend(CameraPositions[0], CameraTransitionTime);
}

void ARedSetActiveCamera::ChangeCamera()
{
	if (CameraPositions.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No cameras in RedSetActiveCamera's Camera Positions array"));
	}
	
	else
	{
		OurPlayer->SetViewTargetWithBlend(CameraPositions[CameraIndex], CameraTransitionTime, EViewTargetBlendFunction::VTBlend_Cubic);
	}
}