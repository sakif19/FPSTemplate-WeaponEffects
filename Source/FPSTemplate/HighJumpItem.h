#pragma once

#include "CoreMinimal.h"
#include "ItemPickup.h"
#include "HighJumpItem.generated.h"

UCLASS()
class FPSTEMPLATE_API AHighJumpItem : public AItemPickup
{
	GENERATED_BODY()

public:
	// Overrides the base UseItem function to double the player's jump height
	virtual void UseItem(class AFPSTemplateCharacter* User) override;
};