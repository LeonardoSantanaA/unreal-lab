// LeonardoSantanaA Copyright.


#include "Actors/Vectors/VecCalculator.h"
#include "DrawDebugHelpers.h"
#include "GeometryCollection/GeometryCollectionParticlesData.h"

AVecCalculator::AVecCalculator()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AVecCalculator::BeginPlay()
{
	Super::BeginPlay();
	
	PrintResults();
	
}

FVector AVecCalculator::CalcDisplacement(const FVector& V1, const FVector& V2)
{
	UE_LOG(LogTemp, Display, TEXT("CalcDisplacement -> Vector 1: %s"), *V1.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("CalcDisplacement -> Vector 2: %s"), *V2.ToCompactString());
	
	
	
	return V2 - V1;
}

float AVecCalculator::CalcMagnitude(const FVector& V)
{
	const float Sum = FMath::Square(V.X) + FMath::Square(V.Y) + FMath::Square(V.Z);
	const float Magnitude = FMath::Sqrt(Sum);
	
	
	return Magnitude;
}

float AVecCalculator::CalcMagnitude(const FVector& V1, const FVector& V2)
{
	const FVector V = CalcDisplacement(V1, V2);
	
	UE_LOG(LogTemp, Display, TEXT("CalcMagnitude (between 2 vectors) -> Vector to calculate: %s"), *V.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("CalcMagnitude (between 2 vectors) -> Unreal Mag: %f"), V.Length());
	
	const float Magnitude = CalcMagnitude(V);
	
	// print magnitude
	const FString Msg = FString::Printf(TEXT("CalcMagnitude (between 2 vectors) -> Formula: %f"), Magnitude);
	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	
	
	return Magnitude;
}

FVector AVecCalculator::CalcUnit(const FVector& V1, const FVector& V2)
{
	const FVector V = CalcDisplacement(V1, V2);
	if (V == FVector::ZeroVector) return FVector::ZeroVector;
	
	UE_LOG(LogTemp, Display, TEXT("CalcUnit -> Unreal Unit: %s"), *V.GetSafeNormal().ToCompactString());

	const float Magnitude = CalcMagnitude(V1, V2);
	
	const FVector UnitVector = V / Magnitude;
	
	// print unit
	const FString Msg = FString::Printf(TEXT("CalcUnit -> Formula: %s"), *UnitVector.ToCompactString());
	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);

	DrawDebugLine(GetWorld(), V1, V1 + UnitVector, FColor::Black, true, -1, 1);
	return UnitVector;
}


void AVecCalculator::PrintResults()
{
	const AActor* Dot1 = Dots[0];
	const AActor* Dot2 = Dots[1];
	if (!IsValid(Dot1) || !IsValid(Dot2)) return;
	
	const FVector V1 = Dot1->GetActorLocation();
	const FVector V2 = Dot2->GetActorLocation();
	
	// line from Dot1 to Dot2
	DrawDebugLine(GetWorld(), V1, V2, FColor::Green, true);
	
	CalcMagnitude(V1, V2);
	CalcUnit(V1, V2);
}


