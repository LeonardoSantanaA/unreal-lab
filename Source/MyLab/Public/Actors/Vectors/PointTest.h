// LeonardoSantanaA Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PointTest.generated.h"

UCLASS()
class MYLAB_API APointTest : public AActor
{
	GENERATED_BODY()
	
public:	
	APointTest();

protected:
	virtual void BeginPlay() override;
	

};
