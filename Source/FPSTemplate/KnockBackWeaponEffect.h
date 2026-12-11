// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponEffect.h"
#include "KnockBackWeaponEffect.generated.h"

/**
 * 
 */
UCLASS(config=Game, Blueprintable,BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSTEMPLATE_API UKnockBackWeaponEffect : public UWeaponEffect
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float KnockBackForce = 1000;
	virtual void ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult) override;
	
};
