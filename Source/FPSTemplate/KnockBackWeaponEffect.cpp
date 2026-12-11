// Fill out your copyright notice in the Description page of Project Settings.


#include "KnockBackWeaponEffect.h"

#include "FPSTemplateCharacter.h"
#include "TP_WeaponComponent.h"

void UKnockBackWeaponEffect::ApplyEffect(class UTP_WeaponComponent* OwningWeapon, FHitResult HitResult)
{
	Super::ApplyEffect(OwningWeapon, HitResult);

	APlayerController* PlayerController = Cast<APlayerController>(OwningWeapon->GetCharacter()->GetController());
	AActor* OtherActor = HitResult.GetActor();
	UPrimitiveComponent* OtherComp = HitResult.GetComponent();
	const FRotator SpawnRotation = 
	PlayerController->PlayerCameraManager->GetCameraRotation();

	const FVector Forward = SpawnRotation.Vector();
	if ((OtherActor != nullptr) 
		&& (OtherActor != OwningWeapon->GetOwner()) 
		&& (OtherComp != nullptr) 
		&& OtherComp->IsSimulatingPhysics())
	{
		
		OtherComp->AddImpulseAtLocation(Forward*KnockBackForce*1000.f, HitResult.ImpactPoint);
	}
}
