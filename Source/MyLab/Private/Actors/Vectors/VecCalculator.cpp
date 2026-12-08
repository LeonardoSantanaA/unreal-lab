// LeonardoSantanaA Copyright.


#include "Actors/Vectors/VecCalculator.h"
#include "DrawDebugHelpers.h"

AVecCalculator::AVecCalculator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AVecCalculator::BeginPlay()
{
	Super::BeginPlay();
	
	ShowResults();
}

FVector AVecCalculator::CalcDisplacement(const FVector& V1, const FVector& V2) const
{
	return V2 - V1;
}

void AVecCalculator::PrintDisplacement(const FVector& V1, const FVector& V2) const
{
	UE_LOG(LogTemp, Display, TEXT("CalcDisplacement -> Vector 1: %s"), *V1.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("CalcDisplacement -> Vector 2: %s"), *V2.ToCompactString());
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("CalcDisplacement -> Formula: %s"), *CalcDisplacement(V1, V2).ToCompactString());
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
	
	// line from Dot1 to Dot2
	if (GetWorld())
	DrawDebugDirectionalArrow(GetWorld(), V1, V2, ArrowSizeDrawVector, FColor::Green, true);
}

float AVecCalculator::CalcMagnitude(const FVector& V) const
{
	const float Sum = FMath::Square(V.X) + FMath::Square(V.Y) + FMath::Square(V.Z);
	const float Magnitude = FMath::Sqrt(Sum);
	
	return Magnitude;
}

void AVecCalculator::PrintMagnitude(const FVector& V) const
{
	UE_LOG(LogTemp, Display, TEXT("CalcMagnitude -> Vector to calculate: %s"), *V.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("CalcMagnitude -> Unreal: %f"), V.Length());
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("CalcMagnitude -> Formula: %f"), CalcMagnitude(V));
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}

float AVecCalculator::CalcDistance(const FVector& V1, const FVector& V2) const
{
	const FVector V = CalcDisplacement(V1, V2);
	const float Distance = CalcMagnitude(V);
	
	return Distance;
}

void AVecCalculator::PrintDistance(const FVector& V1, const FVector& V2) const
{
	UE_LOG(LogTemp, Display, TEXT("CalcDistance -> Unreal: %f"), FVector::Dist(V1, V2));

	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("CalcDistance -> Formula: %f"), CalcDistance(V1, V2));
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}


FVector AVecCalculator::CalcUnit(const FVector& V) const
{
	const float Magnitude = CalcMagnitude(V);
	if (FMath::IsNearlyZero(Magnitude)) return FVector::ZeroVector;
	
	const FVector UnitVector = V / Magnitude;
	
	return UnitVector;
}

void AVecCalculator::PrintUnit(const FVector& V) const
{
	UE_LOG(LogTemp, Display, TEXT("CalcUnit -> Unreal: %s"), *V.GetSafeNormal().ToCompactString());

	if (GEngine)
	{
		const FVector UnitVector = CalcUnit(V);
		const FString Msg = FString::Printf(TEXT("CalcUnit -> Formula: %s"), *UnitVector.ToCompactString());
		
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}

FVector AVecCalculator::CalcUnitDirection(const FVector& V1, const FVector& V2) const
{
	const FVector V = CalcDisplacement(V1, V2);
	
	const FVector UnitVector = CalcUnit(V);
	
	return UnitVector;
}

void AVecCalculator::PrintUnitDirection(const FVector& V1, const FVector& V2) const
{
	const FVector V = CalcDisplacement(V1, V2);
	UE_LOG(LogTemp, Display, TEXT("CalcUnit -> Unreal: %s"), *V.GetSafeNormal().ToCompactString());
	
	const FVector UnitVector = CalcUnit(V);

	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("CalcUnit -> Formula: %s"), *UnitVector.ToCompactString());
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}

	if (GetWorld())
	DrawDebugDirectionalArrow(GetWorld(), V1, V1 + UnitVector * ScaleToDrawUnitVector , ArrowSizeDrawVector, FColor::Black, true, -1, 1);
}

float AVecCalculator::CalcDotProduct(const FVector& V1, const FVector& V2) const
{
	// parenthesis are not even necessary, just for clarity
	const float DotProduct = (V1.X * V2.X) + (V1.Y * V2.Y) + (V1.Z * V2.Z); 

	return DotProduct;
}

void AVecCalculator::PrintDotProduct(const FVector& V1, const FVector& V2) const
{
	UE_LOG(LogTemp, Display, TEXT("CalcDotProduct -> Unreal: %f"), FVector::DotProduct(V1, V2));
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("CalcDotProduct -> Formula: %f"), CalcDotProduct(V1, V2));
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}

float AVecCalculator::CalcDotRelativeDirection(const AActor* Dot1, const FVector& V2) const
{
	const FVector Dot1Direction = Dot1->GetActorForwardVector(); //returns unit vector
	const FVector DirToTarget = CalcUnitDirection(Dot1->GetActorLocation(), V2); // returns unit vector
	const float RelativeDirection = CalcDotProduct(Dot1Direction, DirToTarget);
	
	return RelativeDirection;
}

void AVecCalculator::PrintDotRelativeDirection(const AActor* Dot1, const FVector& V2) const
{
	if (!GEngine) return;
	if (!IsValid(Dot1)) return;
	
	const float RelativeDirection = CalcDotRelativeDirection(Dot1, V2);

	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Blue, 
		FString::Printf(TEXT("RelativeDirection: %f"), RelativeDirection));
	
	if (FMath::IsNearlyZero(RelativeDirection)){
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Yellow, 
		TEXT("RelativeDirection: Perpendicular"));
		
	}else 	if (RelativeDirection > 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, 
				TEXT("RelativeDirection: Forward"));
	}else
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Red, 
			TEXT("RelativeDirection: Backward"));
	}
	
}

void AVecCalculator::DrawDotProjection(const AActor* Dot1, const FVector& V2) const
{
	if (!IsValid(Dot1) || !GetWorld()) return;
	
	const FVector Dot1Direction = Dot1->GetActorForwardVector(); //returns unit vector
	const FVector V1 = Dot1->GetActorLocation();
	const FVector Displacement = CalcDisplacement(V1, V2);
	
	const float ProjLength = CalcDotProduct(Dot1Direction, Displacement);// returns the length of projection
	const FVector ProjPoint = V1 + (Dot1Direction * ProjLength); // end point of the shadow
	
	// the direction of Dot1
	DrawDebugDirectionalArrow(GetWorld(), V1, V1 + Dot1Direction * ScaleToDrawUnitVector , ArrowSizeDrawVector, FColor::Black, true, -1, 1);
	
	// the "shadow"
	DrawDebugLine(GetWorld(),  V1, ProjPoint, FColor::Magenta, true);

	// perpendicular line
	DrawDebugLine(GetWorld(), ProjPoint, V2, FColor::Yellow, true);
}


void AVecCalculator::ShowResults() const
{
	if (Dots.Num() < 2) return;
	
	const AActor* Dot1 = Dots[0];
	const AActor* Dot2 = Dots[1];
	if (!IsValid(Dot1) || !IsValid(Dot2)) return;
	
	const FVector V1 = Dot1->GetActorLocation();
	const FVector V2 = Dot2->GetActorLocation();
	
	// basic calcs
	PrintDisplacement(V1, V2);
	PrintDistance(V1, V2);
	PrintUnitDirection(V1, V2);
	
	// dot product
	PrintDotRelativeDirection(Dot1, V2);
	DrawDotProjection(Dot1, V2);
}


