#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "RpcGasWidgetData.generated.h"

USTRUCT(BlueprintType)
struct FStatusBarAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayAttribute CurrentAttribute;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayAttribute RegenAttribute;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayAttribute MaxAttribute;
	
	// 重载相等比较
	bool operator==(const FStatusBarAttributes& Other) const
	{
		return CurrentAttribute == Other.CurrentAttribute
			&& MaxAttribute == Other.MaxAttribute
			&& RegenAttribute == Other.RegenAttribute;
	}

	bool operator!=(const FStatusBarAttributes& Other) const
	{
		return !(*this == Other);
	}
};