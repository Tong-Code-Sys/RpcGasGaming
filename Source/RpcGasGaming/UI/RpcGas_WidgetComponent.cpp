// Fill out your copyright notice in the Description page of Project Settings.


#include "RpcGas_WidgetComponent.h"

#include "RpcGas_AttributeBarWidget.h"
#include "Blueprint/WidgetTree.h"

#include "RpcGasGaming/Creature/CreatureBase.h"
#include "RpcGasGaming/GasFramework/AbilitySystemComponent/RpcGasAbilityComponent.h"
#include "RpcGasGaming/GasFramework/AttributeSet/RpcGasAttributeSet.h"


// Sets default values for this component's properties
URpcGas_WidgetComponent::URpcGas_WidgetComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void URpcGas_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	//尝试获取三个RpcGasAttributeSet,RpcGasAbilityComponent,CreatureBase所需指针的值
	InitAbilitySystemData();
	//查看RpcGasAttributeSet和RpcGasAbilityComponent是否有效
	if (!IsAscInitialized())
	{
		//无效绑定角色身上的广播，在有效的时候调用OnAscInitialized()
		CreatureBase->OnAscInitialize.AddDynamic(this,&URpcGas_WidgetComponent::OnAscInitialized);
		//已经初始化跳过绑定OnAscInitialized;
		return;
	}
	InitializeAttributeDelegate();
}


// Called every frame
void URpcGas_WidgetComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void URpcGas_WidgetComponent::InitAbilitySystemData()
{
	CreatureBase = Cast<ACreatureBase>(GetOwner());
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(CreatureBase->GetAttributeSet());
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(CreatureBase->GetAbilitySystemComponent());
}

bool URpcGas_WidgetComponent::IsAscInitialized() const
{
	return RpcGasAbilityComponent.IsValid()&&RpcGasAttributeSet.IsValid();
}

void URpcGas_WidgetComponent::OnAscInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	//此时RpcGasAttributeSet和RpcGasAbilityComponent已经正确初始化，赋值;
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(AS);
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(ASC);
	//再判断一次
	if (!IsAscInitialized())return;
	//确定AttributeSet是否收到了第一个游戏效果(赋予初始属性的GE)
	InitializeAttributeDelegate();
}

void URpcGas_WidgetComponent::InitializeAttributeDelegate()
{
	if (!RpcGasAttributeSet->bAttributesInitialized)
	{
		RpcGasAttributeSet->OnAttributesInitialized.AddDynamic(this,&ThisClass::BindToAttributeChanges);
	}
	else
	{
		BindToAttributeChanges();
	}
}

void URpcGas_WidgetComponent::BindToAttributeChanges()
{
	//循环所有想要绑定UI的进度条类属性
	GetUserWidgetObject()->WidgetTree->ForEachWidget([&](UWidget* ChildWidget)
	{
		URpcGas_AttributeBarWidget* AttributeWidget=Cast<URpcGas_AttributeBarWidget>(ChildWidget);
		if (!IsValid(AttributeWidget)) return;
		for (auto& AttributesProgressBars:AttributesProgressBars)
		{
			if (AttributeWidget->StatusBarMatches(AttributesProgressBars))
			{
				BindWidgetToAttributeBarChanges(AttributeWidget,AttributesProgressBars);
				break;
			}
		}
	});
}

void URpcGas_WidgetComponent::BindWidgetToAttributeBarChanges(URpcGas_AttributeBarWidget* AttributeBarWidget,
	const FStatusBarAttributes& AttributeBar) const
{
	AttributeBarWidget->OnAttributeChange(AttributeBar,RpcGasAttributeSet.Get());
	RpcGasAbilityComponent->GetGameplayAttributeValueChangeDelegate(AttributeBar.CurrentAttribute)
	.AddLambda([this, AttributeBarWidget, AttributeBar](const FOnAttributeChangeData&)
	{
		if (RpcGasAttributeSet.IsValid())
		{
			AttributeBarWidget->OnAttributeChange(AttributeBar, RpcGasAttributeSet.Get());
		}
	});
	RpcGasAbilityComponent->GetGameplayAttributeValueChangeDelegate(AttributeBar.RegenAttribute)
	.AddLambda([this, AttributeBarWidget, AttributeBar](const FOnAttributeChangeData&)
	{
		if (RpcGasAttributeSet.IsValid())
		{
			AttributeBarWidget->OnAttributeChange(AttributeBar, RpcGasAttributeSet.Get());
		}
	});
	RpcGasAbilityComponent->GetGameplayAttributeValueChangeDelegate(AttributeBar.MaxAttribute)
	.AddLambda([this, AttributeBarWidget, AttributeBar](const FOnAttributeChangeData&)
	{
		if (RpcGasAttributeSet.IsValid())
		{
			AttributeBarWidget->OnAttributeChange(AttributeBar, RpcGasAttributeSet.Get());
		}
	});
}



