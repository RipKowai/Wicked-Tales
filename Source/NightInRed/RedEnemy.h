#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RedEnemy.generated.h"

class USphereComponent;
UCLASS()
class ARedEnemy : public AActor
{
	GENERATED_BODY()

public:
	ARedEnemy();

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent)
	void Patrol();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	float HandleAimDot(AActor* Target);

	UFUNCTION()
	AActor* FindPatrolStation();

	UFUNCTION()
	void HandleMovement(AActor* Target, float Time);

	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	UPROPERTY(VisibleAnywhere)
	USphereComponent* RangeSphere = nullptr;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root = nullptr;

	UPROPERTY(EditInstanceOnly)
	AActor* AttackTarget = nullptr;

	UPROPERTY(EditInstanceOnly)
	AActor* PatrolTarget = nullptr;

	UPROPERTY(EditDefaultsOnly)
	float Range = 800.f;

	UPROPERTY(EditDefaultsOnly)
	float PatrolTime = 5.f;

	UPROPERTY(EditDefaultsOnly)
	float MovementSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly)
	float AttackRange = 200.f;

	UPROPERTY(EditDefaultsOnly)
	float PatrolDistance = 100.f;

	UPROPERTY(EditDefaultsOnly)
	float PatrolRotationSpeed = 1.f;

	UPROPERTY(EditDefaultsOnly)
	float DetectionAngle_AimDot = 0.5f;

	UPROPERTY(EditInstanceOnly)
	TArray<AActor*> PatrolTargets;

	float Timer = 0.f;
	bool IsPatroling = false;
	FHitResult Visibility;
	bool isPlayerSeen = false;
};
