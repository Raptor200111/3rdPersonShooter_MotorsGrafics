#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AtmosphereController.generated.h"

class ADirectionalLight;
class AExponentialHeightFog;
class ASkyLight;
class UNiagaraComponent;
class UNiagaraSystem;

UCLASS()
class MG_R1_API AAtmosphereController : public AActor
{
	GENERATED_BODY()

public:
	AAtmosphereController();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNiagaraComponent> RainComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	bool bEnableDayNightCycle = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.1"))
	float FullDayDurationSeconds = 180.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0", ClampMax = "24.0"))
	float StartTimeOfDayHours = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	float SunOrbitYaw = -30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float DayLightIntensity = 14.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float NightLightIntensity = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	FLinearColor DayLightColor = FLinearColor(1.f, 0.97f, 0.9f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	FLinearColor NightLightColor = FLinearColor(0.65f, 0.75f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float DayFogDensity = 0.008f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float NightFogDensity = 0.01f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	FLinearColor DayFogColor = FLinearColor(0.75f, 0.85f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight")
	FLinearColor NightFogColor = FLinearColor(0.35f, 0.42f, 0.65f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float DaySkyLightIntensity = 3.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|DayNight", meta = (ClampMin = "0.0"))
	float NightSkyLightIntensity = 5.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain")
	bool bEnableRandomRain = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain")
	TObjectPtr<UNiagaraSystem> RainSystem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "1.0"))
	float RainMinDurationSeconds = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "1.0"))
	float RainMaxDurationSeconds = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "1.0"))
	float DryMinDurationSeconds = 8.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "1.0"))
	float DryMaxDurationSeconds = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float RainStartChance = 0.7f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain", meta = (ClampMin = "0.0"))
	float RainFogDensity = 0.045f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Rain")
	float RainFollowHeight = 1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Refs")
	TObjectPtr<ADirectionalLight> DirectionalLightActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Refs")
	TObjectPtr<AExponentialHeightFog> HeightFogActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Refs")
	TObjectPtr<ASkyLight> SkyLightActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Atmosphere|Refs")
	bool bAutoFindActors = true;

private:
	float TimeOfDayHours = 10.f;
	bool bIsRaining = false;
	float WeatherTimer = 0.f;

	void ResolveActors();
	void ApplyTimeOfDay();
	void UpdateWeather(float DeltaTime);
	void SetRaining(bool bEnable);
	void ScheduleNextWeather();
	void UpdateRainFollow();
	float GetSunPitchDegrees() const;
	float GetDayFactor() const;
};
