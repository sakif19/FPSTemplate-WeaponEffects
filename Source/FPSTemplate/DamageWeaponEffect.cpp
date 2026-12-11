// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageWeaponEffect.h"
#include "TP_WeaponComponent.h"
#include "FPSTemplateCharacter.h"
#include "Kismet/GameplayStatics.h"

void UDamageWeaponEffect::ApplyEffect(UTP_WeaponComponent* OwningWeapon, FHitResult HitResult)
{
	Super::ApplyEffect(OwningWeapon, HitResult);

	if (OwningWeapon)
	{
		AFPSTemplateCharacter* Character = OwningWeapon->GetCharacter();
		AActor* OtherActor = HitResult.GetActor();
		UPrimitiveComponent* OtherComp = HitResult.GetComponent();
		if ((OtherActor != nullptr) 
		&& (OtherActor != OwningWeapon->GetOwner()) 
		&& (OtherComp != nullptr) 
		&& OtherComp->IsSimulatingPhysics())
		{
			TSubclassOf<UDamageType> DamageType;
			UGameplayStatics::ApplyDamage(OtherActor,Damage, Character->GetController(), Character,DamageType);
		}
	}
	
}
