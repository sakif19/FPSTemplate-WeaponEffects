// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponEffect.generated.h"

/**
 * 
 */
UCLASS(config=Game, Abstract, Blueprintable,BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSTEMPLATE_API UWeaponEffect : public UActorComponent
{
	GENERATED_BODY()

public:
	virtual void ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult);
	
	
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Magnitude;



	
};
