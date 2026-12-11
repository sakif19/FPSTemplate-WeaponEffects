// Fill out your copyright notice in the Description page of Project Settings.


#include "GravityWeaponEffect.h"


// Sets default values for this component's properties
UGravityWeaponEffect::UGravityWeaponEffect()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UGravityWeaponEffect::ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult)
{
	Super::ApplyEffect(OwningWeapon, HitResult);
	
	if (HitResult.GetComponent() != nullptr && HitResult.GetComponent()->IsSimulatingPhysics())
	{
		
		HitResult.GetComponent()->SetEnableGravity(false);
	}
}

