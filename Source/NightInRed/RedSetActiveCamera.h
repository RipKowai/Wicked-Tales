#pragma once

#include "CoreMinimal.h"
#include "Containers/Array.h"
#include "GameFramework/Actor.h"
#include "RedSetActiveCamera.generated.h"

UCLASS()
class NIGHTINRED_API ARedSetActiveCamera : public AActor{
	GENERATED_BODY()
	
public:	
	ARedSetActiveCamera();
	
	UPROPERTY(EditAnywhere)
	TArray<AActor*> CameraPositions;

	float CameraTransitionTime = 2.f;
	
	UFUNCTION(BlueprintCallable)
	void SetCameraIndex(int NewCamera, float ThisTransitionTime)
	{
		CameraIndex = NewCamera;
		CameraTransitionTime = ThisTransitionTime;
		ChangeCamera();
	}

protected:
	virtual void BeginPlay() override;

private:	
	int CameraIndex;
	void ChangeCamera();

	UPROPERTY()
	APlayerController* OurPlayer;
};