// LeonardoSantanaA Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VecCalculator.generated.h"

UCLASS()
class MYLAB_API AVecCalculator : public AActor
{
	GENERATED_BODY()
	
public:	
	AVecCalculator();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, EditInstanceOnly, Category="Math|Vectors")
	TArray<TObjectPtr<AActor>> Dots;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Math|Vectors")
	float ScaleToDrawUnitVector = 20.f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Math|Vectors")
	float ArrowSizeDrawVector = 20.f;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	FVector CalcDisplacement(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	float CalcMagnitude(const FVector& V) const;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	float CalcDistance(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	FVector CalcUnit(const FVector& V) const;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	FVector CalcUnitDirection(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	float CalcDotProduct(const FVector& V1, const FVector& V2) const;
	
	/* 
	 * with 2 unit vectors, we get the relative direction, with values between -1 and 1:
	 * > 0: same direction
	 * = 0: perpendicular
	 * < 0: opposite direction
	*/
	UFUNCTION(Category="Math|Vectors|Calc", BlueprintCallable)
	float CalcDotRelativeDirection(const AActor* Dot1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintDisplacement(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintMagnitude(const FVector& V) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintDistance(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintUnit(const FVector& V) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintUnitDirection(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintDotProduct(const FVector& V1, const FVector& V2) const;
	
	UFUNCTION(Category="Math|Vectors|Print", BlueprintCallable)
	void PrintDotRelativeDirection(const AActor* Dot1, const FVector& V2) const;
	
	/*
	 * if V1 is a unit vector and V2 has any length, the dot product returns the signed length of V2's projection onto V1
	 * like the shadow V2 casts onto V1 
	 */
	UFUNCTION(Category="Math|Vectors|Draw", BlueprintCallable)
	void DrawDotProjection(const AActor* Dot1, const FVector& V2) const;
	
private:
	void ShowResults() const;
};
