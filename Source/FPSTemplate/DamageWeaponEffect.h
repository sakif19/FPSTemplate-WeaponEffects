// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponEffect.h"
#include "DamageWeaponEffect.generated.h"

/**
 * 
 */
UCLASS(config=Game, Blueprintable,BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSTEMPLATE_API UDamageWeaponEffect : public UWeaponEffect
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Damage =10;
	
	virtual void ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult) override;
	
};
