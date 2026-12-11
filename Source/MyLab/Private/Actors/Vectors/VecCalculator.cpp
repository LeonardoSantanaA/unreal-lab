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
	UE_LOG(LogTemp, Display, TEXT("Displacement -> Vector 1: %s"), *V1.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("Displacement -> Vector 2: %s"), *V2.ToCompactString());
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("Displacement -> Formula: %s"), *CalcDisplacement(V1, V2).ToCompactString());
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}

void AVecCalculator::DrawDisplacement(const FVector& V1, const FVector& V2) const
{
	// just an arrow from Point1 to Point2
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
	UE_LOG(LogTemp, Display, TEXT("Magnitude -> Vector to calculate: %s"), *V.ToCompactString());
	UE_LOG(LogTemp, Display, TEXT("Magnitude -> Unreal: %f"), V.Length());
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("Magnitude -> Formula: %f"), CalcMagnitude(V));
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
	UE_LOG(LogTemp, Display, TEXT("Distance -> Unreal: %f"), FVector::Dist(V1, V2));

	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("Distance -> Formula: %f"), CalcDistance(V1, V2));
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
	UE_LOG(LogTemp, Display, TEXT("Unit -> Unreal: %s"), *V.GetSafeNormal().ToCompactString());

	if (GEngine)
	{
		const FVector UnitVector = CalcUnit(V);
		const FString Msg = FString::Printf(TEXT("Unit -> Formula: %s"), *UnitVector.ToCompactString());
		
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
	UE_LOG(LogTemp, Display, TEXT("UnitVector -> Unreal: %s"), *V.GetSafeNormal().ToCompactString());
	
	const FVector UnitVector = CalcUnit(V);

	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("UnitVector -> Formula: %s"), *UnitVector.ToCompactString());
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

void AVecCalculator::DrawDotProjection(const AActor* Point1, const FVector& V2) const
{
	if (!IsValid(Point1) || !GetWorld()) return;
	
	const FVector Point1Direction = Point1->GetActorForwardVector(); //returns unit vector
	const FVector V1 = Point1->GetActorLocation();
	const FVector Displacement = CalcDisplacement(V1, V2);
	
	const float ProjLength = CalcDotProduct(Point1Direction, Displacement);// returns the length of projection
	const FVector ProjPoint = V1 + (Point1Direction * ProjLength); // end point of the shadow
	
	// the direction of Point1
	DrawDebugDirectionalArrow(GetWorld(), V1, V1 + Point1Direction * ScaleToDrawUnitVector , ArrowSizeDrawVector, FColor::Black, true, -1, 1);
	
	// the "shadow"
	DrawDebugLine(GetWorld(),  V1, ProjPoint, FColor::Magenta, true);

	// perpendicular line
	DrawDebugLine(GetWorld(), ProjPoint, V2, FColor::Yellow, true);
}

void AVecCalculator::PrintDotProduct(const FVector& V1, const FVector& V2) const
{
	UE_LOG(LogTemp, Display, TEXT("DotProduct -> Unreal: %f"), FVector::DotProduct(V1, V2));
	
	if (GEngine)
	{
		const FString Msg = FString::Printf(TEXT("DotProduct -> Formula: %f"), CalcDotProduct(V1, V2));
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	}
}

float AVecCalculator::CalcDotRelativeDirection(const AActor* Point1, const FVector& V2) const
{
	if (!IsValid(Point1)) return 0;
	
	const FVector Point1Direction = Point1->GetActorForwardVector(); //returns unit vector
	const FVector DirToTarget = CalcUnitDirection(Point1->GetActorLocation(), V2); // returns unit vector
	const float RelativeDirection = CalcDotProduct(Point1Direction, DirToTarget);
	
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
		TEXT("DotRelativeDirection: Left or Right"));
		
	}else 	if (RelativeDirection > 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, 
				TEXT("DotRelativeDirection: Forward"));
	}else
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Red, 
			TEXT("DotRelativeDirection: Backward"));
	}
	
}

FVector AVecCalculator::CalcCrossProduct(const FVector& V1, const FVector& V2) const
{
	// parenthesis are not even necessary, just for clarity
	const float CrossX = (V1.Y * V2.Z) - (V1.Z * V2.Y);
	const float CrossY = (V1.Z * V2.X) - (V1.X * V2.Z);
	const float CrossZ = (V1.X * V2.Y) - (V1.Y * V2.X);
	const FVector CrossProduct(CrossX, CrossY, CrossZ);
	
	return CrossProduct;
}

float AVecCalculator::CalcCrossRelativeDirection(const AActor* Point1, const FVector& V2) const
{
	if (!IsValid(Point1)) return 0.f;
	
	const FVector Point1Direction = Point1->GetActorForwardVector(); // unit vector
	
	const FVector DirToTarget = CalcUnitDirection(Point1->GetActorLocation(), V2);
	const FVector Cross = CalcCrossProduct(Point1Direction, DirToTarget);
	
	// project onto Point1's local Up vector instead of reading Z axis directly,
	// so left/right detection stays accurate even when Point1 is pitched or rolled.
	const float SideAlignment = CalcDotProduct(Cross, Point1->GetActorUpVector());
	
	return SideAlignment;
}

void AVecCalculator::PrintCrossProduct(const FVector& V1, const FVector& V2) const
{
	if (!GEngine) return;
	
	const FVector CrossProduct = CalcCrossProduct(V1, V2);
	const float ParallelogramArea = CalcMagnitude(CrossProduct);
	const float TriangleArea = ParallelogramArea * 0.5f;
	
	UE_LOG(LogTemp, Display, TEXT("CrossProduct -> Unreal: %s"), *FVector::CrossProduct(V1, V2).ToString());
	
	const FString Msg = FString::Printf(TEXT("CrossProduct -> Formula: %s"), *CrossProduct.ToCompactString());
	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, Msg);
	
	const FString Msg2 = FString::Printf(TEXT("CrossProduct -> Parallelogram area: %f"), ParallelogramArea);
	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Blue, Msg2);
	
	const FString Msg3 = FString::Printf(TEXT("CrossProduct -> Triangle area: %f"), TriangleArea);
	GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Blue, Msg3);
}

void AVecCalculator::PrintCrossRelativeDirection(const AActor* Point1, const FVector& V2) const
{
	if (!GEngine) return;
	if (!IsValid(Point1)) return;
	
	const float RelativeDirection = CalcCrossRelativeDirection(Point1, V2);
	
	if (FMath::IsNearlyZero(RelativeDirection)){
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Yellow, 
		TEXT("CrossRelativeDirection: Front or Back"));
	}else if (RelativeDirection > 0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Green, 
				TEXT("CrossRelativeDirection: Right"));
	}else
	{
		GEngine->AddOnScreenDebugMessage(-1, 150.f, FColor::Red, 
			TEXT("CrossRelativeDirection: Left"));
	}

}

void AVecCalculator::DrawCrossPerpendicular(const FVector& V1, const FVector& V2) const
{
	if (!GetWorld()) return;
	
	const FVector CrossVector = CalcCrossProduct(V1, V2);
	
	//TODO: for now we'll using ZeroVector for start point, change it to a point later!
	const FVector StartVector = FVector::ZeroVector;
	
	// first vector
	DrawDebugDirectionalArrow(GetWorld(), StartVector, V1, ArrowSizeDrawVector, FColor::Black, true, -1, 1);

	// second vector
	DrawDebugDirectionalArrow(GetWorld(), StartVector, V2, ArrowSizeDrawVector, FColor::Black, true, -1, 1);

	// perpendicular vector (cross product, normalized because of size)
	DrawDebugDirectionalArrow(GetWorld(), StartVector, CalcUnit(CrossVector) * ScaleToDrawUnitVector, ArrowSizeDrawVector, FColor::Yellow, true, -1, 1);

	// parallelogram lines
	DrawDebugLine(GetWorld(), V1, V1 + V2, FColor::Blue, true);
	DrawDebugLine(GetWorld(), V2, V1 + V2, FColor::Blue, true);
	
	// parallelogram diagonal
	DrawDebugLine(GetWorld(), V1, V2, FColor::Green, true);
}


void AVecCalculator::ShowResults() const
{
	if (Points.Num() < 2) return;
	
	const AActor* Point1 = Points[0];
	const AActor* Point2 = Points[1];
	if (!IsValid(Point1) || !IsValid(Point2)) return;
	
	const FVector V1 = Point1->GetActorLocation();
	const FVector V2 = Point2->GetActorLocation();
	
	// basic calcs
	//PrintDisplacement(V1, V2);
	//PrintDistance(V1, V2);
	//PrintUnitDirection(V1, V2);
	
	// dot product
	//PrintDotRelativeDirection(Point1, V2);
	//DrawDotProjection(Point1, V2);
	
	// cross product
	PrintCrossProduct(V1, V2);
	DrawCrossPerpendicular(V1, V2);
	PrintCrossRelativeDirection(Point1, V2);
}


