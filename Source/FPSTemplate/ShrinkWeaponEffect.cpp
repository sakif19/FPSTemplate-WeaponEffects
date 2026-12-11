// Fill out your copyright notice in the Description page of Project Settings.


#include "ShrinkWeaponEffect.h"

#include "FPSTemplateCharacter.h"
#include "TP_WeaponComponent.h"


void UShrinkWeaponEffect::ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult)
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
			OtherActor->SetActorScale3D(OtherActor->GetActorScale3D() * 0.666f);
			OtherComp->SetMassScale( NAME_None, OtherComp->GetMassScale() * (1/0.666f));
		}
	}
}
