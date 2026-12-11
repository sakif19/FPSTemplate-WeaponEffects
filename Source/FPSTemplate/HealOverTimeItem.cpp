#include "HealOverTimeItem.h"
// Needed to access the player character and their health component getter
#include "FPSTemplateCharacter.h"
// Needed to call Heal() on the player's health component
#include "HealthComponent.h"
// Needed for FTimerManager and SetTimer/ClearTimer
#include "TimerManager.h"

// Starts a repeating timer that heals the player once per second
void AHealOverTimeItem::UseItem(AFPSTemplateCharacter* User)
{
	// Call the base class UseItem first so the on-screen debug message still displays
	Super::UseItem(User);

	// Store the player as the target to heal and reset the remaining tick counter
	HealTarget = User;
	TicksRemaining = TotalTicks;

	// Start a looping timer that calls HealTick every 1.0 second
	GetWorldTimerManager().SetTimer(HealTimerHandle, this, &AHealOverTimeItem::HealTick, 1.0f, true);
}

// Applies one tick of healing and stops the timer once all ticks are complete
void AHealOverTimeItem::HealTick()
{
	// Make sure the player and their health component are valid before healing
	if (HealTarget && HealTarget->GetHealthComponent())
	{
		// Heal the player by HealPerTick
		HealTarget->GetHealthComponent()->Heal(HealPerTick);
	}

	// Decrease the number of ticks remaining
	TicksRemaining--;

	// Stop and clear the timer once no ticks remain
	if (TicksRemaining <= 0)
	{
		GetWorldTimerManager().ClearTimer(HealTimerHandle);
	}
}