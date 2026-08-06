// Copyright Epic Games, Inc. All Rights Reserved.

#include "SunPhysicsLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"

// ============== Temperature Calculations ==============

FLinearColor USunPhysicsLibrary::TemperatureToColorRGB(float TemperatureKelvin)
{
        float temp = TemperatureKelvin / 100.0f;
        FLinearColor Color;

        // Red channel
        if (temp <= 66.0f)
        {
                Color.R = 1.0f;
        }
        else
        {
                Color.R = FMath::Pow(temp - 60.0f, -0.1332047592f) * 329.698727446f;
                Color.R = FMath::Clamp(Color.R / 255.0f, 0.0f, 1.0f);
        }

        // Green channel
        if (temp <= 66.0f)
        {
                Color.G = FMath::Loge(temp) * 99.47095288f - 161.1195681661f;
                Color.G = FMath::Clamp(Color.G / 255.0f, 0.0f, 1.0f);
        }
        else
        {
                Color.G = FMath::Pow(temp - 60.0f, -0.0755148492f) * 288.1221695283f;
                Color.G = FMath::Clamp(Color.G / 255.0f, 0.0f, 1.0f);
        }

        // Blue channel
        if (temp >= 66.0f)
        {
                Color.B = 1.0f;
        }
        else if (temp <= 19.0f)
        {
                Color.B = 0.0f;
        }
        else
        {
                Color.B = FMath::Loge(temp - 10.0f) * 138.5177312231f - 305.0447927307f;
                Color.B = FMath::Clamp(Color.B / 255.0f, 0.0f, 1.0f);
        }

        Color.A = 1.0f;
        return Color;
}

float USunPhysicsLibrary::WiensDisplacementLaw(float TemperatureKelvin)
{
        return WIEN_CONSTANT / TemperatureKelvin;
}

float USunPhysicsLibrary::StefanBoltzmannRadiance(float TemperatureKelvin)
{
        return STEFAN_BOLTZMANN * FMath::Pow(TemperatureKelvin, 4.0f);
}

float USunPhysicsLibrary::PlanckSpectralRadiance(float TemperatureKelvin, float WavelengthNm)
{
        float WavelengthM = WavelengthNm * 1e-9f;
        float Exponent = (PLANCK_CONSTANT * SPEED_OF_LIGHT) / (WavelengthM * BOLTZMANN_K * TemperatureKelvin);

        if (Exponent > 700.0f)
        {
                return 0.0f;
        }

        float Denominator = FMath::Exp(Exponent) - 1.0f;
        if (Denominator < 1e-10f)
        {
                return 0.0f;
        }

        float Wavelength5 = FMath::Pow(WavelengthM, 5.0f);
        float Numerator = 2.0f * PLANCK_CONSTANT * SPEED_OF_LIGHT * SPEED_OF_LIGHT / Wavelength5;

        return Numerator / Denominator;
}

// ============== Solar Geometry ==============

FVector USunPhysicsLibrary::SphericalToCartesian(float Latitude, float Longitude, float Radius)
{
        float LatRad = FMath::DegreesToRadians(Latitude);
        float LonRad = FMath::DegreesToRadians(Longitude);

        return FVector(
                Radius * FMath::Cos(LatRad) * FMath::Cos(LonRad),
                Radius * FMath::Sin(LatRad),
                Radius * FMath::Cos(LatRad) * FMath::Sin(LonRad)
        );
}

void USunPhysicsLibrary::CartesianToSpherical(FVector Position, float& OutLatitude, float& OutLongitude)
{
        float Radius = Position.Size();
        if (Radius < KINDA_SMALL_NUMBER)
        {
                OutLatitude = 0.0f;
                OutLongitude = 0.0f;
                return;
        }

        FVector Normalized = Position / Radius;
        OutLatitude = FMath::RadiansToDegrees(FMath::Asin(Normalized.Y));
        OutLongitude = FMath::RadiansToDegrees(FMath::Atan2(Normalized.Z, Normalized.X));
}

float USunPhysicsLibrary::AngularDistance(float Lat1, float Lon1, float Lat2, float Lon2)
{
        float Lat1Rad = FMath::DegreesToRadians(Lat1);
        float Lat2Rad = FMath::DegreesToRadians(Lat2);
        float DeltaLat = FMath::DegreesToRadians(Lat2 - Lat1);
        float DeltaLon = FMath::DegreesToRadians(Lon2 - Lon1);

        float a = FMath::Sin(DeltaLat / 2.0f) * FMath::Sin(DeltaLat / 2.0f) +
                FMath::Cos(Lat1Rad) * FMath::Cos(Lat2Rad) *
                FMath::Sin(DeltaLon / 2.0f) * FMath::Sin(DeltaLon / 2.0f);

        float c = 2.0f * FMath::Atan2(FMath::Sqrt(a), FMath::Sqrt(1.0f - a));
        return FMath::RadiansToDegrees(c);
}

float USunPhysicsLibrary::DifferentialRotationRate(float Latitude, float RotationPeriodEquator)
{
        // Sidereal rotation rate: ω = 14.713° - 2.396°·sin²φ - 1.787°·sin⁴φ per day
        float SinLat = FMath::Sin(FMath::DegreesToRadians(Latitude));
        float SinLat2 = SinLat * SinLat;
        float SinLat4 = SinLat2 * SinLat2;

        float AngularVelocity = 14.713f - 2.396f * SinLat2 - 1.787f * SinLat4; // degrees per day

        // Convert to local rotation rate
        return AngularVelocity * 360.0f / (RotationPeriodEquator / 24.0f);
}

// ============== Solar Activity ==============

int32 USunPhysicsLibrary::ExpectedSunspotCount(ERealisticSunActivityLevel ActivityLevel)
{
        switch (ActivityLevel)
        {
        case ERealisticSunActivityLevel::Minimum:
                return FMath::RandRange(0, 15);
        case ERealisticSunActivityLevel::Low:
                return FMath::RandRange(15, 50);
        case ERealisticSunActivityLevel::Moderate:
                return FMath::RandRange(50, 100);
        case ERealisticSunActivityLevel::High:
                return FMath::RandRange(100, 175);
        case ERealisticSunActivityLevel::Maximum:
                return FMath::RandRange(150, 250);
        default:
                return 50;
        }
}

float USunPhysicsLibrary::FlareProbabilityMultiplier(ERealisticSunActivityLevel ActivityLevel)
{
        switch (ActivityLevel)
        {
        case ERealisticSunActivityLevel::Minimum:
                return 0.1f;
        case ERealisticSunActivityLevel::Low:
                return 0.3f;
        case ERealisticSunActivityLevel::Moderate:
                return 1.0f;
        case ERealisticSunActivityLevel::High:
                return 2.5f;
        case ERealisticSunActivityLevel::Maximum:
                return 5.0f;
        default:
                return 1.0f;
        }
}

float USunPhysicsLibrary::ProminenceOccurrenceRate(ERealisticSunActivityLevel ActivityLevel)
{
        switch (ActivityLevel)
        {
        case ERealisticSunActivityLevel::Minimum:
                return 2.0f;
        case ERealisticSunActivityLevel::Low:
                return 5.0f;
        case ERealisticSunActivityLevel::Moderate:
                return 10.0f;
        case ERealisticSunActivityLevel::High:
                return 20.0f;
        case ERealisticSunActivityLevel::Maximum:
                return 40.0f;
        default:
                return 10.0f;
        }
}

// ============== Sunspot Physics ==============

float USunPhysicsLibrary::SunspotMagneticField(float RelativeSize)
{
        float BaseField = 2500.0f;
        float SizeFactor = RelativeSize / 0.01f;
        return BaseField * FMath::Sqrt(SizeFactor);
}

float USunPhysicsLibrary::SunspotLifetime(float RelativeSize)
{
        float BaseLifetime = 14.0f;
        float AreaFactor = RelativeSize / 0.01f;
        return BaseLifetime * FMath::Sqrt(AreaFactor);
}

float USunPhysicsLibrary::SunspotArea(float RelativeSize)
{
        float SunRadiusKm = 696340.0f;
        float SpotRadiusKm = RelativeSize * SunRadiusKm;
        float SpotAreaKm2 = PI * SpotRadiusKm * SpotRadiusKm;
        float HemisphereAreaKm2 = 2.0f * PI * SunRadiusKm * SunRadiusKm;
        return (SpotAreaKm2 / HemisphereAreaKm2) * 1e6f;
}

// ============== Prominence Physics ==============

float USunPhysicsLibrary::ProminenceTemperature(float HeightExtent)
{
        float BaseTemp = 6000.0f;
        float HeightFactor = FMath::Clamp(HeightExtent, 0.0f, 1.0f);
        return BaseTemp + 9000.0f * HeightFactor;
}

float USunPhysicsLibrary::ProminenceStability(float HeightExtent, float MagneticFieldStrength)
{
        float RequiredField = 100.0f * HeightExtent * 10.0f;
        return FMath::Clamp(MagneticFieldStrength / RequiredField, 0.0f, 1.0f);
}

// ============== Flare Physics ==============

float USunPhysicsLibrary::FlareEnergyRelease(float IntensityClass)
{
        float BaseEnergy = 1e23f;
        return BaseEnergy * FMath::Pow(10.0f, IntensityClass - 1.0f);
}

float USunPhysicsLibrary::FlareDuration(float IntensityClass)
{
        float BaseDuration = 300.0f;
        return BaseDuration * FMath::Pow(2.0f, IntensityClass - 1.0f);
}

// ============== Utility Functions ==============

void USunPhysicsLibrary::RandomSunspotPosition(int32 Seed, float& OutLatitude, float& OutLongitude)
{
        FRandomStream RandomStream(Seed);

        float Hemisphere = RandomStream.FRand() > 0.5f ? 1.0f : -1.0f;
        float BeltPosition = RandomStream.FRand();

        OutLatitude = Hemisphere * (5.0f + 30.0f * BeltPosition);
        OutLongitude = RandomStream.FRandRange(-180.0f, 180.0f);
}

float USunPhysicsLibrary::InterpolateActivityLevel(ERealisticSunActivityLevel Level)
{
        switch (Level)
        {
        case ERealisticSunActivityLevel::Minimum:
                return 0.0f;
        case ERealisticSunActivityLevel::Low:
                return 0.25f;
        case ERealisticSunActivityLevel::Moderate:
                return 0.5f;
        case ERealisticSunActivityLevel::High:
                return 0.75f;
        case ERealisticSunActivityLevel::Maximum:
                return 1.0f;
        default:
                return 0.5f;
        }
}

float USunPhysicsLibrary::LimbDarkeningCoefficient(float WavelengthNm)
{
        if (WavelengthNm < 400.0f)
                return 0.8f;
        else if (WavelengthNm < 500.0f)
                return 0.6f;
        else if (WavelengthNm < 600.0f)
                return 0.5f;
        else if (WavelengthNm < 700.0f)
                return 0.4f;
        else
                return 0.3f;
}

// ============== Material Factory ==============

UMaterialInstanceDynamic* USunMaterialFactory::CreateSurfaceMaterial(
        UObject* WorldContext,
        float SurfaceTemperature,
        float GranulationScale,
        float GranulationContrast,
        float ActivityLevel,
        UTexture2D* NoiseTexture)
{
        // Placeholder - would load master material and create instance
        return nullptr;
}

UMaterialInstanceDynamic* USunMaterialFactory::CreateCoronaMaterial(
        UObject* WorldContext,
        float CoronaIntensity,
        float CoronaExtent,
        float CoronaTemperature,
        float ActivityLevel)
{
        return nullptr;
}

UMaterialInstanceDynamic* USunMaterialFactory::CreateChromosphereMaterial(
        UObject* WorldContext,
        float Intensity,
        float Temperature)
{
        return nullptr;
}

UMaterialInstanceDynamic* USunMaterialFactory::CreateProminenceMaterial(
        UObject* WorldContext,
        float Temperature,
        float Intensity)
{
        return nullptr;
}

void USunMaterialFactory::UpdateSunspotData(
        UMaterialInstanceDynamic* Material,
        const TArray<FRealisticSunspotData>& Sunspots)
{
        if (!Material || Sunspots.Num() == 0)
                return;

        Material->SetScalarParameterValue(FName("SunspotCount"), Sunspots.Num());

        int32 MaxSpots = FMath::Min(Sunspots.Num(), 8);
        for (int32 i = 0; i < MaxSpots; i++)
        {
                FString Prefix = FString::Printf(TEXT("Sunspot%d_"), i);
                Material->SetScalarParameterValue(FName(*(Prefix + "Latitude")), Sunspots[i].Latitude);
                Material->SetScalarParameterValue(FName(*(Prefix + "Longitude")), Sunspots[i].Longitude);
                Material->SetScalarParameterValue(FName(*(Prefix + "Size")), Sunspots[i].RelativeSize);
                Material->SetScalarParameterValue(FName(*(Prefix + "Twist")), Sunspots[i].TwistAngle);
        }
}

void USunMaterialFactory::UpdateProminenceData(
        UMaterialInstanceDynamic* Material,
        const TArray<FRealisticProminenceData>& Prominences)
{
        if (!Material || Prominences.Num() == 0)
                return;

        Material->SetScalarParameterValue(FName("ProminenceCount"), Prominences.Num());

        int32 MaxProms = FMath::Min(Prominences.Num(), 4);
        for (int32 i = 0; i < MaxProms; i++)
        {
                FString Prefix = FString::Printf(TEXT("Prominence%d_"), i);
                Material->SetScalarParameterValue(FName(*(Prefix + "Latitude")), Prominences[i].BaseLatitude);
                Material->SetScalarParameterValue(FName(*(Prefix + "Longitude")), Prominences[i].BaseLongitude);
                Material->SetScalarParameterValue(FName(*(Prefix + "Height")), Prominences[i].HeightExtent);
                Material->SetScalarParameterValue(FName(*(Prefix + "Intensity")), Prominences[i].Intensity);
        }
}
