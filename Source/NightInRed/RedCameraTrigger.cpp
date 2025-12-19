#include "RedCameraTrigger.h"
#include "Components/BoxComponent.h"
#include "RedMainCharacter.h"
#include "RedSetActiveCamera.h"
#include "Kismet/GameplayStatics.h"

ARedCameraTrigger::ARedCameraTrigger()
{
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root;

	BoxTrigger = CreateDefaultSubobject<UBoxComponent>("BoxTrigger");
	BoxTrigger->SetupAttachment(Root);
	BoxTrigger->SetBoxExtent(FVector(40.f, 40.f, 40.f));
	BoxTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARedCameraTrigger::HandleBeginOverlap);
}

void ARedCameraTrigger::BeginPlay()
{
	//Get a ARedSetActiveCamera actor in the level
	AActor* ActiveCameraActor = UGameplayStatics::GetActorOfClass(GetWorld(), ARedSetActiveCamera::StaticClass());
	if (!ActiveCameraActor)
	{
		UE_LOG(LogTemp, Error, TEXT("NO ACTIVE CAMERA ACTOR"));
		return;
	}

	// Cast the actor to ARedSetActiveCamera
	ARedSetActiveCamera* FoundSetActiveCamera = Cast<ARedSetActiveCamera>(ActiveCameraActor);
	if (!FoundSetActiveCamera) 
	{
		UE_LOG(LogTemp, Error, TEXT("CASTING TO CAMERA ACTOR FAILED"));
		return;
	}

	// Success! Store the pointer for later use
	SetActiveCamera = FoundSetActiveCamera;
}

void ARedCameraTrigger::HandleBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	auto* PlayerCharacter = Cast<ARedMainCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		SetActiveCamera->SetCameraIndex(TriggerCamera, SetCameraTransitionTime);
		UE_LOG(LogTemp, Warning, TEXT("Entered trigger"));

		// Potential way of choosing cameras in the future
		// auto* GameMode = Cast<ARedGameMode>(GetWorld()->GetAuthGameMode());
		// GameMode->SetCameraIndex();
	}
}