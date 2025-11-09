// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SBRoom.generated.h"

UCLASS()
class GASTEST_API ASBRoom : public AActor
{
	GENERATED_BODY()
	
public:	
	ASBRoom();

protected:
	virtual void BeginPlay() override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnBeginOverlap(class UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const struct FHitResult& SweepResult);

	UFUNCTION()
	void OnEndOverlap(class UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION(Server, Reliable)
	void ServerOnEnterPlayer(class ASBPlayerCharacter* Character);
	
	UFUNCTION(Server, Reliable)
	void ServerOnExitPlayer(class ASBPlayerCharacter* Character);

	void ServerCloseDoor();
	
	void ServerItemSpawn();

protected:

	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* RoomVolume;
	UPROPERTY(EditAnywhere)
	TSubclassOf<class ASBProximityInteractableActor> RoomSpawnItemClass;
	UPROPERTY(Replicated)
	TObjectPtr<class ASBProximityInteractableActor> RoomSpawnItem = nullptr;

	UPROPERTY(EditAnywhere)
	float DoorCloseDelayTime = 1.5f;
	FTimerHandle DoorCloseTimerHandle;
	
	UPROPERTY()
	TSet<TWeakObjectPtr<class ASBPlayerCharacter>> PlayersInRoom;
	UPROPERTY()
	TObjectPtr<class ASBProximityInteractableActor> Door;

};
