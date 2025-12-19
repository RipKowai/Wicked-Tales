#pragma once

#include "CoreMinimal.h"
#include "RedSetActiveCamera.h"
#include "GameFramework/Actor.h"
#include "RedCameraTrigger.generated.h"

class USceneComponent;
class UBoxComponent;
UCLASS()
class NIGHTINRED_API ARedCameraTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	ARedCameraTrigger();

	UPROPERTY(EditInstanceOnly)
	int TriggerCamera = 0;

	UPROPERTY(EditAnywhere)
	float SetCameraTransitionTime = 2.f;

	UFUNCTION()
	virtual void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

protected:
	virtual void BeginPlay() override;

private: 

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root = nullptr;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* BoxTrigger = nullptr;

	ARedSetActiveCamera* SetActiveCamera;
};
