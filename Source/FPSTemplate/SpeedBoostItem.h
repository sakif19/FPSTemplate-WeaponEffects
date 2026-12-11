#pragma once

#include "CoreMinimal.h"
#include "ItemPickup.h"
#include "SpeedBoostItem.generated.h"

UCLASS()
class FPSTEMPLATE_API ASpeedBoostItem : public AItemPickup
{
	GENERATED_BODY()

public:
	// Overrides the base UseItem function to double the player's movement speed
	virtual void UseItem(class AFPSTemplateCharacter* User) override;
};