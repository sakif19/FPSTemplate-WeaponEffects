// Fill out your copyright notice in the Description page of Project Settings.


#include "TP_RayWeaponComponent.h"

#include "FPSTemplateCharacter.h"

void UTP_RayWeaponComponent::Fire()
{
	Super::Fire();

	
	UWorld* const World = GetWorld();
	if (World != nullptr)
	{
		APlayerController* PlayerController = Cast<APlayerController>(Character->GetController());

		if (PlayerController != nullptr)
		{
			FHitResult OutHit;
			const FRotator SpawnRotation = 
PlayerController->PlayerCameraManager->GetCameraRotation();
			// MuzzleOffset is in camera space, so transform it to world space before offsetting from the character location to find the final muzzle position
			const FVector Start = 
GetOwner()->GetActorLocation() + SpawnRotation.RotateVector(MuzzleOffset);
			const FVector Forward = SpawnRotation.Vector();
			const FVector End = Start + (Forward * WeaponRange);

			bool isHit = World->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility);
			FVector BeamEnd = End;

			AActor* OtherActor = OutHit.GetActor();
			UPrimitiveComponent* OtherComp = OutHit.GetComponent();
					
			if ((OtherActor != nullptr) 
			&& (OtherActor != GetOwner()) 
			&& (OtherComp != nullptr) 
			&& OtherComp->IsSimulatingPhysics())
			{
				ApplyWeaponEffects(OutHit);
				BeamEnd = OutHit.ImpactPoint;
				if (HitParticles != nullptr)
				{
					UNiagaraFunctionLibrary::SpawnSystemAtLocation(
							GetWorld(), 
							HitParticles, 
							OutHit.ImpactPoint, 
							OutHit.ImpactNormal.Rotation());
				}
			}

			if (BeamParticles != nullptr)
			{
				UNiagaraComponent* effect =
				UNiagaraFunctionLibrary::SpawnSystemAtLocation
				(
				GetWorld(),
				BeamParticles,
				Start
				);
				if (effect != nullptr)
				{
					effect->SetVariableVec3(TEXT("EndPoint"), BeamEnd);
				}
				
			}
		}

	}
}



