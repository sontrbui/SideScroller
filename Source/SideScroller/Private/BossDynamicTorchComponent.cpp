// Fill out your copyright notice in the Description page of Project Settings.


#include "BossDynamicTorchComponent.h"
#include "Components/PointLightComponent.h"

// Sets default values for this component's properties
UBossDynamicTorchComponent::UBossDynamicTorchComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBossDynamicTorchComponent::BeginPlay()
{
	Super::BeginPlay();

	if (const AActor* Owner = GetOwner())
	{
		OwnerBossLight = Owner->FindComponentByClass<UPointLightComponent>();
		if (!OwnerBossLight)
		{
			UE_LOG(LogTemp, Warning, TEXT("UBossDynamicTorchComponent: Owner '%s' has no UPointLightComponent"), *Owner->GetName());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UBossDynamicTorchComponent: No owner found"));
	}
	
}


// Called every frame
void UBossDynamicTorchComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

void UBossDynamicTorchComponent::ChangeLightSettings(float NewIntensity, FLinearColor NewColor, float NewAttenuationRadius)
{
	if (!OwnerBossLight)
	{
		UE_LOG(LogTemp, Warning, TEXT("UBossDynamicTorchComponent::ChangeLightSettings - No PointLightComponent found to modify."));
		return;
	}

	// Apply the provided settings safely.
	// Intensity should be non-negative; clamp to zero minimum.
	const float ClampedIntensity = FMath::Max(0.0f, NewIntensity);
	OwnerBossLight->SetIntensity(ClampedIntensity);

	OwnerBossLight->SetLightColor(NewColor);

	// Attenuation radius should also be non-negative; clamp to small positive if zero requested.
	const float ClampedAttenuation = FMath::Max(0.0f, NewAttenuationRadius);
	OwnerBossLight->SetAttenuationRadius(ClampedAttenuation);
}
