// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/SBCharacter.h"
#include "AbilitySystemComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Interactable/SBInteractableTargetInterface.h"
#include "Net/UnrealNetwork.h"
#include "GameplayTagsManager.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayEffect.h"
#include "Game/SBGameplayTags.h"
#include "Data/ItemData.h"
#include "Data/SBInteractionSpec.h"
#include "Game/SBGameInstance.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
ASBCharacter::ASBCharacter()
	:Super()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(FName(TEXT("AbilitySystemComponent")));
	// Replication 설정
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	// Ability Activate 이벤트 콜백 등록
	AbilitySystemComponent->AbilityActivatedCallbacks.AddUObject(this, &ASBCharacter::OnAbilityActivated);
	AbilitySystemComponent->OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(this, &ASBCharacter::OnEffectActivated);


	// 캐릭터 이동 컴포넌트 가져오기


}

class UAbilitySystemComponent* ASBCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}


bool ASBCharacter::LocalRegisterInteractionTarget(TScriptInterface<ISBInteractableTargetInterface>InteractionTarget)
{
	if (!InteractionTarget || !IsLocallyControlled() || !AbilitySystemComponent)
		return false;

	ServerRegisterInteractionTarget(InteractionTarget);
	return true;
}

bool ASBCharacter::LocalUnregiaterInteractionTarget(TScriptInterface<ISBInteractableTargetInterface>InteractionTarget)
{
	if(!InteractionTarget || !IsLocallyControlled() || !AbilitySystemComponent)
		return false;

	ServerUnregisterInteractionTarget(InteractionTarget);
	return true;
}

FGameplayAbilitySpecHandle ASBCharacter::AddGameplayAbilityByClass(TSubclassOf<class UGameplayAbility> AbilityClass,const struct FGameplayEventData* AbilityEventData)
{
	// Only Server
	if (GetLocalRole() != ROLE_Authority || !IsValid(AbilitySystemComponent))
	{
		return FGameplayAbilitySpecHandle();
	}

	FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass);
	return AbilitySystemComponent->GiveAbilityAndActivateOnce(AbilitySpec, AbilityEventData);
}

// Called when the game starts or when spawned
void ASBCharacter::BeginPlay()
{
	Super::BeginPlay();

	AddCharacterAbilities();
}

void ASBCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	// server - asc 초기화
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
	 
	SetOwner(NewController);
}


void ASBCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	// client - asc 초기화

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}

void ASBCharacter::AddCharacterAbilities()
{
	if (GetLocalRole() != ROLE_Authority || !IsValid(AbilitySystemComponent))
	{
		return;
	}

	for (TSubclassOf<UGameplayAbility>& StartupAbility : InitialCharacterAbilities)
	{
		if(IsValid(StartupAbility))
		{
			const FGameplayAbilitySpec& Spec = AbilitySystemComponent->BuildAbilitySpecFromClass(StartupAbility);
			AbilitySystemComponent->GiveAbility(Spec);
		}
	}

}

void ASBCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ASBCharacter, InteractableActors);
}


void ASBCharacter::OnRep_Interactables()
{
	// 클라이언트
	// 인터렉션 목록 변경 시 호출
	if (IsLocallyControlled())
	{
		OnInteractionTargetListChanged.Broadcast(InteractableActors.IsEmpty() ? nullptr : InteractableActors.Top());
	}
}


void ASBCharacter::ServerInteract_Implementation()
{
	if (!HasAuthority())
		return;

	if (InteractableActors.IsEmpty())
		return;

	if (!AbilitySystemComponent)
		return;

	if (TScriptInterface<ISBInteractableTargetInterface> InteractionTarget = InteractableActors.Top())
	{
		InteractionTarget->ExecuteInteraction(this);

		ServerUnregisterInteractionTarget(InteractionTarget);
	}
}
void ASBCharacter::ServerRegisterInteractionTarget_Implementation(const TScriptInterface<ISBInteractableTargetInterface>& InteractionTarget)
{
	if (!HasAuthority() || !InteractionTarget)
		return;

	InteractableActors.AddUnique(InteractionTarget);

	TArray<TSubclassOf<class UGameplayAbility>> GrantAbilities;
	InteractionTarget->GetGrantAbilities(GrantAbilities);

	// 어빌리티 부여
	for (const auto& ability : GrantAbilities)
	{
		const FGameplayAbilitySpec& Spec = AbilitySystemComponent->BuildAbilitySpecFromClass(ability);
		AbilitySystemComponent->GiveAbility(Spec);
	}

	// 우선 순위 순으로 정렬한다.
	InteractableActors.StableSort([](auto A, auto B) 
		{
			const auto* SA = A->GetInteractionSpec();
			const auto* SB = B->GetInteractionSpec();

			if (!SA || !SB) 
				return SB != nullptr; // null 이면 뒤로

			return SA->Priority < SB->Priority;
		});


	OnRep_Interactables();
}


void ASBCharacter::ServerUnregisterInteractionTarget_Implementation(const TScriptInterface<ISBInteractableTargetInterface>& InteractionTarget)
{
	if (!HasAuthority() || !InteractionTarget)
		return;

	InteractableActors.Remove(InteractionTarget);

	TArray<TSubclassOf<class UGameplayAbility>> GrantAbilities;
	InteractionTarget->GetGrantAbilities(GrantAbilities);

	// 부여된 어빌리티 삭제
	for (const auto& ability : GrantAbilities)
	{
		if (!IsValid(ability))
			continue;

		if (FGameplayAbilitySpec* Spec = AbilitySystemComponent->FindAbilitySpecFromClass(ability))
		{
			// 활성화 중이면 중단?
			if (Spec->IsActive())
			{
				AbilitySystemComponent->CancelAbilityHandle(Spec->Handle);
			}

			AbilitySystemComponent->ClearAbility(Spec->Handle);
		}
	}

	OnRep_Interactables();
}

void ASBCharacter::OnAbilityActivated(class UGameplayAbility* ActivatedAbility)
{
	if (!ActivatedAbility)
		return;

	if (!AbilitySystemComponent)
		return;
	
	for(const auto& tag : AbilitySystemComponent->GetOwnedGameplayTags())
	{
		FString Msg = FString::Printf(TEXT("%s"), *tag.ToString());
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Msg);
	}
		
	//UpdateHUD();
}

void ASBCharacter::OnEffectActivated(class UAbilitySystemComponent* ASC, const struct FGameplayEffectSpec& EffectSpec, struct FActiveGameplayEffectHandle EffectHandle)
{
	// Server 
	if (ASC != AbilitySystemComponent)
		return;

	const UGameplayEffect* GameplayEffectCDO = EffectSpec.Def;
	if (!GameplayEffectCDO) 
		return;

	// HUD 업데이트 이벤트 발생 시, HUD 업데이트
	const FGameplayTagContainer& AssetTags = GameplayEffectCDO->CachedAssetTags;
	if (AssetTags.HasTagExact(SBGameplayTag::GE_UpdateHUD))
	{
		// Client RPC
		UpdateHUD();
	}
}

void ASBCharacter::UpdateHUD_Implementation()
{
	if (IsLocallyControlled())
	{
		// Item 정보 업데이트
		if (const USBGameInstance* gameInstance = Cast<USBGameInstance>(GetGameInstance()))
		{
			UItemDataMap* ItemDataMap = Cast<UItemDataMap>(gameInstance->ItemDataMap.LoadSynchronous());

			if (!ItemDataMap)
				return;

			CachedItemDatas.Empty();
			for (const auto& Tag : AbilitySystemComponent->GetOwnedGameplayTags())
			{
				if (!Tag.MatchesTag(SBGameplayTag::Item))
					return;

				int32 count = AbilitySystemComponent->GetTagCount(Tag);

				if (count > 0)
				{
					if (FItemUIInfo* ItemUIInfo = ItemDataMap->ItemUIDatas.Find(Tag))
					{
						UItemListItemData* ItemData = NewObject<UItemListItemData>();
						ItemData->ItemUIInfo = ItemUIInfo;
						ItemData->Count = AbilitySystemComponent->GetTagCount(Tag);
						CachedItemDatas.Add(ItemData);
					}
				}
			}
			OnLocalCharacterItemsChanged.Broadcast(CachedItemDatas);
		}
	}

}
