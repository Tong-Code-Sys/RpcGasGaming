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
	// WidgetComponent的Slate渲染依赖Component Tick;Gameplay UI更新不使用Tick，而是Delegate驱动
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void URpcGas_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	// 初始化UI与GAS的桥接关系;ASC可能存在延迟初始化
	InitAbilitySystemData();
	//处理存在延迟初始化的情况
	if (!IsAbilitySystemReady())
	{
		//通过绑定单位身上的广播，在有效的时候重新初始化
		CreatureBase->OnAscInitialize.AddDynamic(this,&URpcGas_WidgetComponent::OnAscInitialized);
		return;
	}
	//处理属性初始化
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
	if (!CreatureBase.IsValid()) return;
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(CreatureBase->GetAttributeSet());
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(CreatureBase->GetAbilitySystemComponent());
	if (IsAbilitySystemReady())
	{
		CreatureBase->OnDeathForUI.AddUObject(this,&URpcGas_WidgetComponent::HandleDeathWidget);
	}
}

bool URpcGas_WidgetComponent::IsAbilitySystemReady() const
{
	return RpcGasAbilityComponent.IsValid()&&RpcGasAttributeSet.IsValid();
}

void URpcGas_WidgetComponent::OnAscInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	//延迟初始化通过角色内部广播完成，因此需要再次确认ASC和AttributeSet的有效性
	RpcGasAttributeSet = Cast<URpcGasAttributeSet>(AS);
	RpcGasAbilityComponent=Cast<URpcGasAbilityComponent>(ASC);
	if (!IsAbilitySystemReady())return;
	RpcGasAttributeSet->OnAttributesInitialized.AddDynamic(this,&ThisClass::BindToAttributeChanges);
	CreatureBase->OnDeathForUI.AddUObject(this,&URpcGas_WidgetComponent::HandleDeathWidget);
	InitializeAttributeDelegate();
}

void URpcGas_WidgetComponent::InitializeAttributeDelegate()
{
	//处理初始化的属性还未初始化的情况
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
	//绑定WidgetComponent的WidgetClass下需要做绑定的Widget，完成UI交互需求
	GetUserWidgetObject()->WidgetTree->ForEachWidget([&](UWidget* ChildWidget)
	{
		URpcGas_AttributeBarWidget* AttributeWidget=Cast<URpcGas_AttributeBarWidget>(ChildWidget);
		if (!IsValid(AttributeWidget)) return;
		for (auto& AttributesProgressBars:AttributesProgressBars)
		{
			if (AttributeWidget->StatusBarMatches(AttributesProgressBars))
			{
				//属性条类绑定
				BindWidgetToAttributeBarChanges(AttributeWidget,AttributesProgressBars);
				break;
			}
		}
	});
}

void URpcGas_WidgetComponent::BindWidgetToAttributeBarChanges(URpcGas_AttributeBarWidget* AttributeBarWidget,
	const FStatusBarAttributes& AttributeBar) 
{
	TWeakObjectPtr<URpcGas_AttributeBarWidget> WeakWidget(AttributeBarWidget);
	if (WeakWidget.IsValid())
	{
		WeakWidget->OnAttributeChange(AttributeBar, RpcGasAttributeSet.Get());
	}
	BindAttributeDelegate(AttributeBar.CurrentAttribute, WeakWidget, AttributeBar);
	BindAttributeDelegate(AttributeBar.RegenAttribute, WeakWidget, AttributeBar);
	BindAttributeDelegate(AttributeBar.MaxAttribute, WeakWidget, AttributeBar);
}

void URpcGas_WidgetComponent::BindAttributeDelegate(const FGameplayAttribute& Attribute,
	TWeakObjectPtr<URpcGas_AttributeBarWidget> WeakWidget, const FStatusBarAttributes& AttributeBar)
{
	TWeakObjectPtr<URpcGas_WidgetComponent> WeakThis(this);
	FDelegateHandle Handle =
	RpcGasAbilityComponent
	->GetGameplayAttributeValueChangeDelegate(Attribute)
	.AddLambda(
	[WeakThis, WeakWidget, AttributeBar](const FOnAttributeChangeData&)
	{
		if (!WeakThis.IsValid()) return;
		if (!WeakThis->RpcGasAttributeSet.IsValid()) return;
		if (!WeakWidget.IsValid()) return;
		WeakWidget->OnAttributeChange(
			AttributeBar,
			WeakThis->RpcGasAttributeSet.Get()
		);
	});
	AttributeDelegateHandles.Add({Attribute,Handle});
}

void URpcGas_WidgetComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (!RpcGasAbilityComponent.IsValid()) return;
	for (const FAttributeDelegateBinding& Binding : AttributeDelegateHandles)
	{
		RpcGasAbilityComponent
		->GetGameplayAttributeValueChangeDelegate(Binding.Attribute)
		.Remove(Binding.Handle);
	}
	AttributeDelegateHandles.Empty();
}

void URpcGas_WidgetComponent::HandleDeathWidget()
{
	SetVisibility(false);
}






