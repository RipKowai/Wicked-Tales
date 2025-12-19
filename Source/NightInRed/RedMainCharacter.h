#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RedMainCharacter.generated.h"

class ARedStaticCamera;

UENUM(BlueprintType)
enum EPlayerState
{
	EPS_Walking,
	EPS_Running,
	EPS_Hiding,
	EPS_Crouching,
	EPS_MovingObject,
	EPS_Climbing,
	EPS_ClimbingLedge
};

UCLASS()
class NIGHTINRED_API ARedMainCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ARedMainCharacter();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadWrite)
	TEnumAsByte<EPlayerState> CurrentState;

	UPROPERTY(BlueprintReadWrite)
	bool WithinClimbingReach = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsHowling = false;
	
	UPROPERTY(BlueprintReadOnly)
	float Stamina;

	UPROPERTY(BlueprintReadOnly)
	bool bHasStamina = true;
	
	UFUNCTION(BlueprintCallable)
	void HandleMouseSidewaysInput(float Value);
	
	UFUNCTION(BlueprintCallable)
	void HandleMouseUpwardInput(float Value);

	UFUNCTION(BlueprintCallable)
	void StopClimbing();

	UFUNCTION(BlueprintCallable)
	void StartHiding();

	UFUNCTION(BlueprintCallable)
	void StopHiding();

	UFUNCTION(BlueprintCallable)
	void HandlePush();
	
	FVector CharacterPosition;

	FRotator MouseRotation;
	
private:	
	UPROPERTY(EditDefaultsOnly)
	float SetWalkingSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly)
	float SetRunSpeed = 1000.f;
	
	UPROPERTY(EditDefaultsOnly)
	float SetMaxStaminaInSeconds = 4.f;

	UPROPERTY(EditDefaultsOnly)
	float SetMaxClimbingTime = 2.f;

	UPROPERTY(EditDefaultsOnly)
	float MouseSpeed = 100.f;
	
	UPROPERTY(EditDefaultsOnly)
	float MouseResetSpeed = 50.f;
	
	UPROPERTY(EditDefaultsOnly)
	FVector MaxMouseRotation = FVector(10.f, 10.f, 0.f);
	
	void ChangeState();
	
	void HandleInwardInput(float Value);
	void HandleSidewaysInput(float Value);
	void MovementOutput();
	
	void MouseOutput();
	
	double MouseSideways = 0.f;
	double MouseUpward = 0.f;

	void HandleJump();
	void HandleCrouch();
	void HandleClimb();
	void HandleRunInput();
	void HandleStopRunning();
	void HandleStamina();
	void ToggleHowl();
	void HandleHowlingTime();

	void LineTrace();

	float CharacterMovementInward = 0.f;
	float CharacterMovementSideways = 0.f;

	
	float MovementSpeed = 10.f;
	float RunCooldown = 0.f;
	float ClimbingTime = 0.f;
	float HowlingTime = 2.f;
	float TimeSinceHowling = 0.f;

	FVector CameraPosition;
	FRotator CameraRotation;
	
	UPROPERTY()
	APlayerCameraManager* CameraManager;

	// UPROPERTY()
	// ARedStaticCamera* StaticCamera;
};