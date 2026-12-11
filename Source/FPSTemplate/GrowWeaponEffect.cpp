// Fill out your copyright notice in the Description page of Project Settings.


#include "GrowWeaponEffect.h"

#include "TP_WeaponComponent.h"

void UGrowWeaponEffect::ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult)
{
	Super::ApplyEffect(OwningWeapon, HitResult);
	
	if (OwningWeapon)
	{
		AActor* OtherActor = HitResult.GetActor();
		UPrimitiveComponent* OtherComp = HitResult.GetComponent();

		if ((OtherActor != nullptr) 
		&& (OtherActor != OwningWeapon->GetOwner()) 
		&& (OtherComp != nullptr) 
		&& OtherComp->IsSimulatingPhysics())
		{
			OtherActor->SetActorScale3D(OtherActor->GetActorScale3D() * GrowAmount);
			//OtherComp->SetMassScale( NAME_None, OtherComp->GetMassScale() * (1/GrowAmount));
		}
	}
}
