// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/SBRoom.h"
#include "Components/BoxComponent.h"
#include "Character/SBPlayerCharacter.h"
#include "Net/UnrealNetwork.h"

ASBRoom::ASBRoom()
{
	RoomVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("RoomVolume"));
	RootComponent = RoomVolume;
	if(RoomVolume)
	{ 
		RoomVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		RoomVolume->SetCollisionObjectType(ECC_WorldDynamic);
		RoomVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
		RoomVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		RoomVolume->SetGenerateOverlapEvents(true);
		RoomVolume->SetCanEverAffectNavigation(false);
	}

}

// Called when the game starts or when spawned
void ASBRoom::BeginPlay()
{
	Super::BeginPlay();

	if (RoomVolume)
	{
		RoomVolume->OnComponentBeginOverlap.AddDynamic(this, &ASBRoom::OnBeginOverlap);
		RoomVolume->OnComponentEndOverlap.AddDynamic(this, &ASBRoom::OnEndOverlap);
	}

	// 자식 오브젝트 중에 Door를 찾는다.
	//TArray<AActor*> ChildActors;
	//GetAllChildActors(ChildActors, true);
	//for (const auto& child : ChildActors)
	//{
	//	Door = Cast<AInteractableActor_Door>(child);

	//	// 문은 하나만
	//	if (Door)
	//		break;
	//}

	// 아이템 스폰
	ServerItemSpawn();
}

void ASBRoom::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{

	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ASBRoom, RoomSpawnItem);
}

void ASBRoom::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

	// 문이 잠겨 있는데 다른 액터와 충돌이 발생한 것은 버그 상황이다.
	//if (!Door || Door->IsLocked())
	//	return;

	if (!OtherActor)
		return;

	ASBPlayerCharacter* PlayerCharacter = Cast<ASBPlayerCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		ServerOnEnterPlayer(PlayerCharacter);
	}
}

void ASBRoom::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// 문이 잠겨있는데 캐릭터가 방을 나가는 것은 버그 상황이다.
	//if (!Door || Door->IsLocked())
	//	return;

	if (!OtherActor)
		return;

	ASBPlayerCharacter* PlayerCharacter = Cast<ASBPlayerCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		ServerOnExitPlayer(PlayerCharacter);
	}
}

void ASBRoom::ServerOnEnterPlayer_Implementation(ASBPlayerCharacter* Character)
{
	if (!HasAuthority())
		return;

	//server
	if (Character)
	{
		PlayersInRoom.Add(Character);

		// 만약 타이머가 걸려있으면 Expired
		if (!PlayersInRoom.IsEmpty() && DoorCloseTimerHandle.IsValid())
		{
			GetWorldTimerManager().ClearTimer(DoorCloseTimerHandle);
		}
		
	}
}

void ASBRoom::ServerOnExitPlayer_Implementation(class ASBPlayerCharacter* Character)
{
	if (!HasAuthority())
		return;

	// server
	if (Character && PlayersInRoom.Find(Character))
	{
		PlayersInRoom.Remove(Character);

		if (PlayersInRoom.IsEmpty())
		{
			GetWorldTimerManager().SetTimer(DoorCloseTimerHandle, this, &ASBRoom::ServerCloseDoor, DoorCloseDelayTime,false);
		}
	}
}

void ASBRoom::ServerCloseDoor()
{
	if (!HasAuthority())
		return;

	// 방에 아무도 안남으면 문을 닫고 아이템을 리스폰 한다.
	//if (PlayersInRoom.IsEmpty())
	//{
	//	Door->ServerCloseDoor();
	//	ServerItemSpawn();
	//}

	//if (DoorCloseTimerHandle.IsValid())
	//{
	//	GetWorldTimerManager().ClearTimer(DoorCloseTimerHandle);
	//}
}

void ASBRoom::ServerItemSpawn()
{
	//if (HasAuthority())
	//{
	//	if (RoomSpawnItemClass != nullptr && RoomSpawnItem == nullptr)
	//	{
	//		RoomSpawnItem = GetWorld()->SpawnActor<AInteractableActor>(RoomSpawnItemClass, GetActorTransform());
	//	}
	//}
}

