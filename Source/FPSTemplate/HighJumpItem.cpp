#include "HighJumpItem.h"
// Needed to access the player character passed into UseItem
#include "FPSTemplateCharacter.h"
// Needed to access and modify JumpZVelocity on the movement component
#include "GameFramework/CharacterMovementComponent.h"

// Applies the high jump effect when the player uses this item
void AHighJumpItem::UseItem(AFPSTemplateCharacter* User)
{
	// Call the base class UseItem first so the on-screen debug message still displays
	Super::UseItem(User);

	// Make sure the player and their movement component are valid before changing jump velocity
	if (User && User->GetCharacterMovement())
	{
		// Multiply jump velocity by the square root of 2, which doubles jump height (height grows with velocity squared)
		User->GetCharacterMovement()->JumpZVelocity *= FMath::Sqrt(2.f);
	}
}