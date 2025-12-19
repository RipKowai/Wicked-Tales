#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RedStaticCamera.generated.h"

class ARedMainCharacter;

UCLASS()
class NIGHTINRED_API ARedStaticCamera : public AActor
{
	GENERATED_BODY()
	
public:	
	ARedStaticCamera();

	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere)
	FVector MaxCameraMovement;

	UPROPERTY(BlueprintReadOnly)
	FVector CurrentDestination;
	
	UPROPERTY(BlueprintReadOnly)
	FVector PreviousDestination;

	UFUNCTION(BlueprintImplementableEvent)
	void ReachNewDestination();

	UFUNCTION(BlueprintCallable)
	void FindNewDestination();

protected:
	virtual void BeginPlay() override;
	
	ARedMainCharacter* RedMainCharacter;
	
	FRotator RotationOnBeginPlay;
	FRotator RotateWithMouse;
	
private:
	FVector MaxCurrentCameraVector;
	FVector MinCurrentCameraVector;
	FVector DestinationOffset;
};