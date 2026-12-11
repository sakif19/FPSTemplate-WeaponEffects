#include "ItemPickup.h"
// Needed to cast the overlapping actor to the player character
#include "FPSTemplateCharacter.h"
// Needed to call AddItem on the player's inventory component
#include "InventoryComponent.h"
// Needed for GEngine->AddOnScreenDebugMessage
#include "Engine/Engine.h"

// Sets default values for this actor's properties
AItemPickup::AItemPickup()
{
	// Ticking is turned off because pickup items do not need to update every frame
	PrimaryActorTick.bCanEverTick = false;

	// Create the static mesh component and set it as the root component
	Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Item Model"));
	RootComponent = Model;
	
	// The mesh has no collision so the player can walk into the item; the box collider handles pickup
	Model->SetCollisionProfileName(TEXT("NoCollision"));

	// Create the box collider component and attach it to the model
	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("Item Collider"));
	Collider->SetupAttachment(Model);

	// Set a sensible overlap size for the collider box
	Collider->SetBoxExtent(FVector(60.f));
}

// Called when the game starts or when spawned
void AItemPickup::BeginPlay()
{
	// Call the base class BeginPlay first
	Super::BeginPlay();

	// Bind our OnOverlapBegin function to the collider's overlap event
	Collider->OnComponentBeginOverlap.AddDynamic(this, &AItemPickup::OnOverlapBegin);
}

// Base item usage behavior; child classes can call Super::UseItem(User) and add their own effect
void AItemPickup::UseItem(AFPSTemplateCharacter* User)
{
	// Display a debug message showing which item was used
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, TEXT("Used ") + ItemName);
	}
}

// Triggered when another actor overlaps this item's box collider
void AItemPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Check if the overlapping actor is the player character
	AFPSTemplateCharacter* Player = Cast<AFPSTemplateCharacter>(OtherActor);

	// Only pick up the item if the cast to the player succeeded
	if (Player)
	{
		// Add this item to the player's inventory component
		if (Player->GetInventory())
		{
			Player->GetInventory()->AddItem(this);
		}

		// Hide the item in the world without destroying it so the inventory can still reference it
		SetActorHiddenInGame(true);

		// Disable collision so the player cannot pick up the same item again
		SetActorEnableCollision(false);

		// Display a debug message showing which item was picked up
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Picked up ") + ItemName);
		}
	}
}