#include "Actors/AtmosphereController.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

AAtmosphereController::AAtmosphereController()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	RainComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RainComponent"));
	SetRootComponent(RainComponent);
	RainComponent->SetAutoActivate(false);
	RainComponent->SetAbsolute(false, false, true);
}

void AAtmosphereController::BeginPlay()
{
	Super::BeginPlay();
	TimeOfDayHours = FMath::Fmod(StartTimeOfDayHours, 24.f);
	if (TimeOfDayHours < 0.f)
	{
		TimeOfDayHours += 24.f;
	}

	ResolveActors();

	if (!RainSystem)
	{
		RainSystem = LoadObject<UNiagaraSystem>(nullptr, TEXT("/Game/MyGame/FX/NG_Rain.NG_Rain"));
	}

	if (RainSystem && RainComponent)
	{
		RainComponent->SetAsset(RainSystem);
		RainComponent->DeactivateImmediate();
	}

	bIsRaining = false;
	ScheduleNextWeather();
	ApplyTimeOfDay();
}

void AAtmosphereController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bEnableDayNightCycle && FullDayDurationSeconds > KINDA_SMALL_NUMBER)
	{
		TimeOfDayHours += (24.f / FullDayDurationSeconds) * DeltaTime;
		if (TimeOfDayHours >= 24.f)
		{
			TimeOfDayHours = FMath::Fmod(TimeOfDayHours, 24.f);
		}
	}

	UpdateWeather(DeltaTime);
	UpdateRainFollow();
	ApplyTimeOfDay();
}

void AAtmosphereController::ResolveActors()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (bAutoFindActors)
	{
		if (!DirectionalLightActor)
		{
			for (TActorIterator<ADirectionalLight> It(World); It; ++It)
			{
				DirectionalLightActor = *It;
				break;
			}
		}

		if (!HeightFogActor)
		{
			for (TActorIterator<AExponentialHeightFog> It(World); It; ++It)
			{
				HeightFogActor = *It;
				break;
			}
		}

		if (!SkyLightActor)
		{
			for (TActorIterator<ASkyLight> It(World); It; ++It)
			{
				SkyLightActor = *It;
				break;
			}
		}
	}
}

float AAtmosphereController::GetSunPitchDegrees() const
{
	const float OrbitFromNoon = ((TimeOfDayHours - 12.f) / 24.f) * 360.f;
	return -90.f - OrbitFromNoon;
}

float AAtmosphereController::GetDayFactor() const
{
	const float PitchRad = FMath::DegreesToRadians(GetSunPitchDegrees());
	const float DownAmount = FMath::Clamp(-FMath::Sin(PitchRad), 0.f, 1.f);
	return FMath::SmoothStep(0.f, 0.65f, DownAmount);
}

void AAtmosphereController::ScheduleNextWeather()
{
	if (bIsRaining)
	{
		WeatherTimer = FMath::FRandRange(RainMinDurationSeconds, RainMaxDurationSeconds);
	}
	else
	{
		WeatherTimer = FMath::FRandRange(DryMinDurationSeconds, DryMaxDurationSeconds);
	}
}

void AAtmosphereController::SetRaining(bool bEnable)
{
	bIsRaining = bEnable;
	if (!RainComponent)
	{
		return;
	}

	if (bIsRaining)
	{
		if (RainSystem && RainComponent->GetAsset() != RainSystem)
		{
			RainComponent->SetAsset(RainSystem);
		}
		RainComponent->Activate(true);
	}
	else
	{
		RainComponent->Deactivate();
	}
}

void AAtmosphereController::UpdateWeather(float DeltaTime)
{
	if (!bEnableRandomRain || !RainSystem)
	{
		return;
	}

	WeatherTimer -= DeltaTime;
	if (WeatherTimer > 0.f)
	{
		return;
	}

	if (bIsRaining)
	{
		SetRaining(false);
	}
	else if (FMath::FRand() <= RainStartChance)
	{
		SetRaining(true);
	}

	ScheduleNextWeather();
}

void AAtmosphereController::UpdateRainFollow()
{
	if (!bIsRaining || !RainComponent)
	{
		return;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	APawn* Pawn = PC ? PC->GetPawn() : nullptr;
	if (!Pawn)
	{
		return;
	}

	const FVector Target = Pawn->GetActorLocation() + FVector(0.f, 0.f, RainFollowHeight);
	SetActorLocation(Target);
}

void AAtmosphereController::ApplyTimeOfDay()
{
	const float DayFactor = GetDayFactor();
	const float SunPitch = GetSunPitchDegrees();

	if (DirectionalLightActor)
	{
		DirectionalLightActor->SetActorRotation(FRotator(SunPitch, SunOrbitYaw, 0.f));

		if (UDirectionalLightComponent* LightComp = DirectionalLightActor->GetComponent())
		{
			LightComp->SetIntensity(FMath::Lerp(NightLightIntensity, DayLightIntensity, DayFactor));
			LightComp->SetLightColor(FLinearColor::LerpUsingHSV(NightLightColor, DayLightColor, DayFactor));
			LightComp->SetAtmosphereSunLight(true);
		}
	}

	if (HeightFogActor)
	{
		if (UExponentialHeightFogComponent* FogComp = HeightFogActor->GetComponent())
		{
			const float BaseFog = FMath::Lerp(NightFogDensity, DayFogDensity, DayFactor);
			const float FogNow = bIsRaining ? FMath::Max(BaseFog, RainFogDensity) : BaseFog;
			FogComp->SetFogDensity(FogNow);
			FogComp->SetFogInscatteringColor(FLinearColor::LerpUsingHSV(NightFogColor, DayFogColor, DayFactor));
		}
	}

	if (SkyLightActor)
	{
		if (USkyLightComponent* SkyComp = SkyLightActor->GetLightComponent())
		{
			SkyComp->SetIntensity(FMath::Lerp(NightSkyLightIntensity, DaySkyLightIntensity, DayFactor));
			if (SkyComp->IsRealTimeCaptureEnabled())
			{
				SkyComp->SetCaptureIsDirty();
			}
		}
	}
}
