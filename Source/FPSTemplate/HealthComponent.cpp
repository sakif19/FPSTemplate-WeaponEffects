#include "HealthComponent.h"
// Needed for GEngine->AddOnScreenDebugMessage
#include "Engine/Engine.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// This component only changes when damage or healing happens, so it doesn't need to update every frame.
	// Turning tick off saves performance.
	PrimaryComponentTick.bCanEverTick = false;
}

// Called when the game starts
void UHealthComponent::BeginPlay()
{
	// Call the base class BeginPlay first
	Super::BeginPlay();

	// Initialize current health to full health when the game starts
	CurrentHealth = MaxHealth;
}

// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	// Call the base class TickComponent
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// Subtracts damage from CurrentHealth, clamps it, checks for death, and prints health on screen
void UHealthComponent::ReduceHealth(float Amount)
{
	// Subtract the incoming damage from current health
	CurrentHealth -= Amount;

	// Keep CurrentHealth within the valid range of 0 to MaxHealth
	CurrentHealth = FMath::Clamp(CurrentHealth, 0.f, MaxHealth);

	// If health has dropped to zero or below, trigger death handling
	if (CurrentHealth <= 0.f)
	{
		HandleDeath();
	}

	// Display the updated health on screen if the engine pointer is valid
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, FString::Printf(TEXT("Health: %.1f / %.1f"), CurrentHealth, MaxHealth));
	}
}

// Adds health to CurrentHealth, clamps it, and prints health on screen
void UHealthComponent::Heal(float Amount)
{
	// Add the healing amount to current health
	CurrentHealth += Amount;

	// Keep CurrentHealth within the valid range of 0 to MaxHealth
	CurrentHealth = FMath::Clamp(CurrentHealth, 0.f, MaxHealth);

	// Display the updated health on screen if the engine pointer is valid
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, FString::Printf(TEXT("Health: %.1f / %.1f"), CurrentHealth, MaxHealth));
	}
}

// Returns the current health divided by maximum health (0.0 to 1.0)
float UHealthComponent::GetHealthPercent() const
{
	return CurrentHealth / MaxHealth;
}

// Destroys the actor that owns this health component
void UHealthComponent::HandleDeath()
{
	// Check that the owning actor is valid before destroying it
	if (GetOwner())
	{
		GetOwner()->Destroy();
	}
}