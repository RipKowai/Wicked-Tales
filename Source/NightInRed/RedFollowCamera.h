#pragma once

#include "CoreMinimal.h"
#include "RedStaticCamera.h"
#include "RedFollowCamera.generated.h"

class USpringArmComponent;
UCLASS()
class NIGHTINRED_API ARedFollowCamera : public ARedStaticCamera
{
	GENERATED_BODY()

public:
	ARedFollowCamera();
	
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float CameraOffsetX = -1800.f;

	UPROPERTY(EditDefaultsOnly)
	float CameraOffsetY = 0.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float CameraOffsetZ = 600.f;

	// Insert a StaticCamera at 0,0,0 in the level and
	// make it this actor... Don't ask. 
	UPROPERTY(EditInstanceOnly)
	AActor* FollowStaticCamera;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;
	
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* SpringArm = nullptr;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* CameraPosition;

	UPROPERTY(EditDefaultsOnly)
	double PlayerFollowAlpha = 30.f;

	UPROPERTY(EditDefaultsOnly)
	double OffsetRotationUpward = 45.f;

private:
	UPROPERTY()
	ACharacter* PlayerCharacter;

	UPROPERTY()
	FRotator LookAtPlayer;

	FVector FollowingCameraVector;
};