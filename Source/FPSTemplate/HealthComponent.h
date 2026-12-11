#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FPSTEMPLATE_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

	// Reduces CurrentHealth by the given amount and checks for death
	void ReduceHealth(float Amount);

	// Increases CurrentHealth by the given amount up to MaxHealth
	void Heal(float Amount);

	// Exposes GetHealthPercent to Blueprints (for example, to drive a UI health bar)
	// Returns the remaining health as a percentage between 0.0 and 1.0
	UFUNCTION(BlueprintCallable)
	float GetHealthPercent() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// The maximum health this actor can have
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxHealth = 100.f;

	// The actor's current health value at runtime
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurrentHealth = 0.f;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	// Handles what happens when the actor's health reaches zero
	void HandleDeath();
};