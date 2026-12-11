#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "ItemPickup.generated.h"

UCLASS()
class FPSTEMPLATE_API AItemPickup : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AItemPickup();

	// The name shown when picking up the item, and checked by doors later
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemName;

	// The 3D static mesh used to display the item in the level
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Model;

	// The box collider that detects when the player overlaps the item
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* Collider;

	// Defines what happens when the item is used; virtual so child classes can override it
	virtual void UseItem(class AFPSTemplateCharacter* User);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called automatically when another actor begins overlapping the collider
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};