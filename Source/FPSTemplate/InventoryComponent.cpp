#include "InventoryComponent.h"
// Needed to access ItemName and call UseItem on collected items
#include "ItemPickup.h"
// Needed to cast the owning actor to the player character
#include "FPSTemplateCharacter.h"
// Needed for GEngine->AddOnScreenDebugMessage
#include "Engine/Engine.h"

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Ticking is turned off because the inventory does not need to update every frame
	PrimaryComponentTick.bCanEverTick = false;
}

// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	// Call the base class BeginPlay first
	Super::BeginPlay();
}

// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// Call the base class TickComponent
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// Adds a valid item pointer to the Items array
void UInventoryComponent::AddItem(AItemPickup* Item)
{
	// Make sure the item pointer is valid before adding it
	if (Item)
	{
		Items.Add(Item);
	}
}

// Uses the item at the specified index and removes it from the inventory
void UInventoryComponent::UseItem(int32 Index)
{
	// Check if the requested slot index exists in the Items array
	if (!Items.IsValidIndex(Index))
	{
		// Show a message on screen if the slot is empty and exit early
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("No item in that slot"));
		}
		return;
	}

	// Get the player character that owns this inventory component
	AFPSTemplateCharacter* Player = Cast<AFPSTemplateCharacter>(GetOwner());

	// Call UseItem on the chosen item if it is valid
	if (Items[Index])
	{
		Items[Index]->UseItem(Player);
	}

	// Remove the item from the inventory since items are single-use
	Items.RemoveAt(Index);
}

// Loops through all held items and returns true if any item matches the given name
bool UInventoryComponent::HasItem(const FString& Name) const
{
	// Check each item currently stored in the inventory
	for (AItemPickup* Item : Items)
	{
		// Return true if the item is valid and its ItemName matches
		if (Item && Item->ItemName == Name)
		{
			return true;
		}
	}

	// No matching item was found
	return false;
}