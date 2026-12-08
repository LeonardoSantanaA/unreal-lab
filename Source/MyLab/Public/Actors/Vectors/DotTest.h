// LeonardoSantanaA Copyright.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DotTest.generated.h"

UCLASS()
class MYLAB_API ADotTest : public AActor
{
	GENERATED_BODY()
	
public:	
	ADotTest();

protected:
	virtual void BeginPlay() override;
	

};
