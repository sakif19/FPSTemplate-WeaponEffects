// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponEffect.h"
#include "GravityWeaponEffect.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSTEMPLATE_API UGravityWeaponEffect : public UWeaponEffect
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UGravityWeaponEffect();

protected:

	virtual void ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult) override;


	
};
