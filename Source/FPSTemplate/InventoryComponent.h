#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

// Forward declaration so this header knows AItemPickup exists without including its full header
class AItemPickup;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FPSTEMPLATE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryComponent();

	// The list of items currently held by the player
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<AItemPickup*> Items;

	// Adds a picked-up item to the inventory array
	void AddItem(AItemPickup* Item);

	// Uses the item at the given slot index and removes it; callable from Blueprint (keys 1-3)
	UFUNCTION(BlueprintCallable)
	void UseItem(int32 Index);

	// Checks whether the inventory contains an item with the specified name; callable from Blueprint
	UFUNCTION(BlueprintCallable)
	bool HasItem(const FString& Name) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};