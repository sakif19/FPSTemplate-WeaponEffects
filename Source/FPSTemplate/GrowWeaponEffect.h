// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponEffect.h"
#include "GrowWeaponEffect.generated.h"

/**
 * 
 */
UCLASS(config=Game, Blueprintable,BlueprintType, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSTEMPLATE_API UGrowWeaponEffect : public UWeaponEffect
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GrowAmount = 2.f;
	virtual void ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult) override;
};
