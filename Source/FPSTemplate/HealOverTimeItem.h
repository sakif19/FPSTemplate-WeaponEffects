#pragma once

#include "CoreMinimal.h"
#include "ItemPickup.h"
#include "HealOverTimeItem.generated.h"

UCLASS()
class FPSTEMPLATE_API AHealOverTimeItem : public AItemPickup
{
	GENERATED_BODY()

public:
	// Overrides the base UseItem function to start healing the player over time
	virtual void UseItem(class AFPSTemplateCharacter* User) override;

protected:
	// Amount of health restored on each timer tick
	UPROPERTY(EditAnywhere)
	float HealPerTick = 5.f;

	// Total number of ticks to heal for (5 ticks at 1 second each = 5 seconds)
	UPROPERTY(EditAnywhere)
	int32 TotalTicks = 5;

	// Tracks how many healing ticks are left before the timer stops
	int32 TicksRemaining = 0;

	// Handle used to manage and clear the repeating heal timer
	FTimerHandle HealTimerHandle;

	// Stores a pointer to the player character receiving the healing
	class AFPSTemplateCharacter* HealTarget = nullptr;

	// Called every second by the timer to apply one tick of healing
	void HealTick();
};