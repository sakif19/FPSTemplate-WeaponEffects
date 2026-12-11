#include "SpeedBoostItem.h"
// Needed to access the player character passed into UseItem
#include "FPSTemplateCharacter.h"
// Needed to access and modify MaxWalkSpeed on the movement component
#include "GameFramework/CharacterMovementComponent.h"

// Applies the speed boost effect when the player uses this item
void ASpeedBoostItem::UseItem(AFPSTemplateCharacter* User)
{
	// Call the base class UseItem first so the on-screen debug message still displays
	Super::UseItem(User);

	// Make sure the player and their movement component are valid before changing speed
	if (User && User->GetCharacterMovement())
	{
		// Double the player's maximum walking speed
		User->GetCharacterMovement()->MaxWalkSpeed *= 2.f;
	}
}