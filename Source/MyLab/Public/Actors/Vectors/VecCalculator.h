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
	TArray<AActor*> Dots;
	

private:
	FVector CalcDisplacement(const FVector& V1, const FVector& V2);
	float CalcMagnitude(const FVector& V);
	float CalcMagnitude(const FVector& V1, const FVector& V2);
	FVector CalcUnit(const FVector& V1, const FVector& V2);
	
	FVector CalcNormalize(const FVector& V);
	
	void PrintResults();
};
