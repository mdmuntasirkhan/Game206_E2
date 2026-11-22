// Fill out your copyright notice in the Description page of Project Settings.


#include "ATreasureChest.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"
#include "Net/UnrealNetwork.h"

// Sets default values
AATreasureChest::AATreasureChest()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Make it available over the network
	bReplicates = true;

	// Treasure Chest starts closed
	bCollected = false;
	
	// Collision Box and root
	TreasureChest_BoxComponent = CreateDefaultSubobject<UBoxComponent>("Collision Box");
	SetRootComponent(TreasureChest_BoxComponent);
	TreasureChest_BoxComponent->SetBoxExtent(FVector(50.0f, 50.0f, 50.0f));
	TreasureChest_BoxComponent->SetGenerateOverlapEvents(true);
	TreasureChest_BoxComponent->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	
	// Mesh
	TreasureChest_StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("Chest Mesh");
	TreasureChest_StaticMesh->SetupAttachment(TreasureChest_BoxComponent);
	TreasureChest_StaticMesh->SetGenerateOverlapEvents(false);
	
	// Run our overlap function when something touches the box
	TreasureChest_BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AATreasureChest::OnBeginOverlapComponentEvent);
}

// Called when the game starts or when spawned
void AATreasureChest::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AATreasureChest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Opens the chest once and tells Blueprint to update the scores
void AATreasureChest::Collected(AActor* Collector)
{
	// if already collected do nothing
	if (bCollected)
		return;
	
	// Make it open
	bCollected = true;
	
	UpdateScores(Collector);
	
	// Debug message
	UE_LOG(LogTemp, Warning, TEXT("Treasure Chest Collected"));
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage( -1,10,FColor::Red,TEXT("Treasure Chest Collected") );
	}
}

// Tells Unreal to replicate bCollected to all clients
void AATreasureChest::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AATreasureChest, bCollected);
}

// Overlapping Func
void AATreasureChest::OnBeginOverlapComponentEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Server control
	if (!HasAuthority())
		return;
		
	// Only react to characters (the players)
	if (Cast<ACharacter>(OtherActor))
	{
		Collected(OtherActor);
	}
}
