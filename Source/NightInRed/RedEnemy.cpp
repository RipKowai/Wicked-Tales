#include "RedEnemy.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Math/UnrealMathUtility.h"

ARedEnemy::ARedEnemy()
{
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	RootComponent = Root;

	RangeSphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	RangeSphere->SetupAttachment(Root);
	RangeSphere->SetSphereRadius(Range);
	RangeSphere->OnComponentBeginOverlap.AddDynamic(this, &ARedEnemy::HandleBeginOverlap);
	RangeSphere->OnComponentEndOverlap.AddDynamic(this, &ARedEnemy::HandleEndOverlap);

	PrimaryActorTick.bCanEverTick = true;
}

void ARedEnemy::BeginPlay()
{
	Super::BeginPlay();

	PatrolTarget = FindPatrolStation();
	Timer = GetWorld()->GetTimeSeconds();
}

void ARedEnemy::HandleBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor->IsA<ACharacter>())
	{
		AttackTarget = OtherActor;
	}
}

void ARedEnemy::HandleEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor == AttackTarget)
	{
		AttackTarget = nullptr;
	}
}

float ARedEnemy::HandleAimDot(AActor* Target)
{
	FVector CurrentDirection = Root->GetForwardVector();
	FVector TargetDirection = Target->GetActorLocation() - Root->GetComponentLocation();
	float AimDotProduct = FVector::DotProduct(CurrentDirection, TargetDirection);
	return AimDotProduct;
}

AActor* ARedEnemy::FindPatrolStation()
{
	int32 AmountPatrolStations = PatrolTargets.Num() - 1;
	AActor* CurrentPatrolStation = PatrolTargets[FMath::RandRange(0, AmountPatrolStations)];
	if (CurrentPatrolStation == PatrolTarget)
	{
		return FindPatrolStation();
	}
	return CurrentPatrolStation;
}

void ARedEnemy::HandleMovement(AActor* Target, float Time)
{
	FVector CurrentDirection = Root->GetForwardVector();
	FVector TargetDirection = Target->GetActorLocation() - Root->GetComponentLocation();
	CurrentDirection = UKismetMathLibrary::Vector_SlerpVectorToDirection(CurrentDirection, TargetDirection, 5.f * Time);

	FRotator TargetRotation = UKismetMathLibrary::MakeRotFromX(CurrentDirection);
	Root->SetWorldRotation(FRotator(0.f, TargetRotation.Yaw, 0.f));

	float AimdotProduct = HandleAimDot(Target);

	if (AimdotProduct > 0.95f)
	{
		AddActorLocalOffset(FVector::ForwardVector * MovementSpeed * Time);
	}
}

void ARedEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (AttackTarget)
	{
		GetWorld()->LineTraceSingleByChannel(Visibility, GetActorLocation(), AttackTarget->GetActorLocation(), ECollisionChannel::ECC_Visibility);
		if (Visibility.GetActor() == AttackTarget && HandleAimDot(AttackTarget) > DetectionAngle_AimDot)
		{
			IsPatroling = false;
			isPlayerSeen = true;
			HandleMovement(AttackTarget, DeltaTime);
		}
		if (GetDistanceTo(AttackTarget) < AttackRange)
		{
			AttackTarget->Destroy();
		}
	}
	if (!AttackTarget && isPlayerSeen)
	{
		isPlayerSeen = false;
	}
	if (PatrolTarget && !isPlayerSeen)
	{
		if (GetDistanceTo(PatrolTarget) < PatrolDistance)
		{
			IsPatroling = true;
			PatrolTarget = FindPatrolStation();
			Timer = GetWorld()->GetTimeSeconds();
		}
		if (IsPatroling && GetWorld()->TimeSince(Timer) > PatrolTime)
		{
			IsPatroling = false;
		}
		if (IsPatroling)
		{
			Root->AddWorldRotation(FRotator(0, PatrolRotationSpeed, 0));
		}
		if (!IsPatroling)
		{
			HandleMovement(PatrolTarget, DeltaTime);
		}
	}
}