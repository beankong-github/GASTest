// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ActiveGameplayEffectHandle.h"
#include "AbilitySystemInterface.h"
#include "SBCharacter.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FInteractionTargetListChangedDelegate, TScriptInterface<ISBInteractableTargetInterface>);
DECLARE_MULTICAST_DELEGATE_OneParam(FLocalItemTagsChangeDelegate, TArray<class UItemListItemData*>);

UCLASS()
class GASTEST_API ASBCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ASBCharacter();

	virtual class UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(Server, Reliable)
	void ServerInteract();

	virtual bool LocalRegisterInteractionTarget(TScriptInterface<ISBInteractableTargetInterface>InteractionTarget);
	virtual bool LocalUnregiaterInteractionTarget(TScriptInterface<ISBInteractableTargetInterface>InteractionTarget);

	virtual struct FGameplayAbilitySpecHandle AddGameplayAbilityByClass(TSubclassOf<class UGameplayAbility> AbilityClass,const struct FGameplayEventData* AbilityEventData = nullptr);

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION()
	void OnRep_Interactables(); // 클라 UI 갱신 등
	
	UFUNCTION(Server, Reliable)
	virtual void ServerRegisterInteractionTarget(const TScriptInterface<ISBInteractableTargetInterface>& InteractionTarget);
	
	UFUNCTION(Server, Reliable)
	virtual void ServerUnregisterInteractionTarget(const TScriptInterface<ISBInteractableTargetInterface>& InteractionTarget);
	
	UFUNCTION(Client, Reliable)
	void UpdateHUD();

	virtual void AddCharacterAbilities();

	void OnAbilityActivated(class UGameplayAbility* ActivatedAbility);

	void OnEffectActivated(class UAbilitySystemComponent* ASC, const struct FGameplayEffectSpec& EffectSpec, struct FActiveGameplayEffectHandle EffectHandle);
	
public:
	FInteractionTargetListChangedDelegate OnInteractionTargetListChanged;
	FLocalItemTagsChangeDelegate OnLocalCharacterItemsChanged;

protected:
	UPROPERTY(ReplicatedUsing = OnRep_Interactables)
	TArray<TScriptInterface<ISBInteractableTargetInterface>>  InteractableActors;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UAbilitySystemComponent> AbilitySystemComponent = nullptr;

	UPROPERTY(EditAnywhere)
	TSet<TSubclassOf<class UGameplayAbility>> InitialCharacterAbilities;

	UPROPERTY(Transient)
	TArray<class UItemListItemData*> CachedItemDatas;
};
