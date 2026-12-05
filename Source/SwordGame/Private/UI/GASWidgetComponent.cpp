// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GASWidgetComponent.h"

#include "AbilitySystem/CustomAbilitySystemComponent.h"
#include "AbilitySystem/GASAttributeSet.h"

#include "Blueprint/WidgetTree.h"
#include "Character/BaseCharacter.h"
#include "UI/GASAttributeWidget.h"

void UGASWidgetComponent::BeginPlay() {
    Super::BeginPlay();

    InitAbilitySystemData();

    if (!IsASCInitialized()) {
        BaseCharacter->OnASCInitialized.AddDynamic(this, &ThisClass::OnASCInitialized);
        return;
    }
    InitializeAttributeDelegate();
}

void UGASWidgetComponent::InitAbilitySystemData() {
    BaseCharacter = Cast<ABaseCharacter>(GetOwner());
    AttributeSet = Cast<UGASAttributeSet>(BaseCharacter->GetAttributeSet());
    AbilitySystemComponent = Cast<UCustomAbilitySystemComponent>(BaseCharacter->GetAbilitySystemComponent());
}

bool UGASWidgetComponent::IsASCInitialized() const {
    return AbilitySystemComponent.IsValid() && AttributeSet.IsValid();
}

void UGASWidgetComponent::InitializeAttributeDelegate() {
    if (!AttributeSet->bAttributesInitialized) {
        AttributeSet->OnAttributesInitialized.AddDynamic(this, &ThisClass::BindToAttributeChanges);
    } else {
        BindToAttributeChanges();
    }
}

void UGASWidgetComponent::BindWidgetToAttributeChanges(UWidget* WidgetObject, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const {
    TObjectPtr<UGASAttributeWidget> AttributeWidget{Cast<UGASAttributeWidget>(WidgetObject)};
    if (!IsValid(AttributeWidget))
        return; // We only care about CC Attribute Widgets
    if (!AttributeWidget->MatchesAttributes(Pair))
        return; // Only subscribe for matching Attributes
    AttributeWidget->AvatarActor = BaseCharacter;
    AttributeWidget->OnAttributeChange(Pair, AttributeSet.Get(), 0.0f); // for initial values.

    AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Key).AddLambda(
        [this, AttributeWidget, &Pair](const FOnAttributeChangeData& AttributeChangeData) {
            AttributeWidget->OnAttributeChange(Pair, AttributeSet.Get(), AttributeChangeData.OldValue); // For changes during the game.
        });
}

void UGASWidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS) {
    AbilitySystemComponent = Cast<UCustomAbilitySystemComponent>(ASC);
    AttributeSet = Cast<UGASAttributeSet>(AS);

    // TODO: Check if the Attribute Set has been initialized with the first GE
    // If not, bind to some delegate that will be broadcast when it is initialized.
}

void UGASWidgetComponent::BindToAttributeChanges() {
    for (const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair : AttributeMap) {
        BindWidgetToAttributeChanges(GetUserWidgetObject(), Pair); // for checking the owned widget object.

        GetUserWidgetObject()->WidgetTree->ForEachWidget([this, &Pair](UWidget* ChildWidget) { BindWidgetToAttributeChanges(ChildWidget, Pair); });
    }
}
