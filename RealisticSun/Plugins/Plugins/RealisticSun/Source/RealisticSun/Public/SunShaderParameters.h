#pragma once

#include "CoreMinimal.h"
#include "RenderResource.h"
#include "ShaderParameters.h"
#include "GlobalShader.h"
#include "ShaderParameterStruct.h"

// ============================================================
// Uniform Buffer для передачи параметров в GPU
// ============================================================
BEGIN_GLOBAL_SHADER_PARAMETER_STRUCT(FSunUniformParameters, REALISTICSUN_API)
    // Фотосфера
    SHADER_PARAMETER(float, SurfaceTemperature)
    SHADER_PARAMETER(float, GranulationIntensity)
    SHADER_PARAMETER(float, GranulationScale)
    SHADER_PARAMETER(float, ConvectionSpeed)
    SHADER_PARAMETER(float, LimbDarkeningCoeff)
    SHADER_PARAMETER(float, FaculaeIntensity)
    SHADER_PARAMETER(float, EmissiveIntensity)
    SHADER_PARAMETER(float, SunRadius)

    // Время и вращение
    SHADER_PARAMETER(float, Time)
    SHADER_PARAMETER(float, DeltaTime)
    SHADER_PARAMETER(float, RotationAngle)
    SHADER_PARAMETER(float, DiffRotationFactor)

    // Солнечные пятна (до 16 штук)
    SHADER_PARAMETER(int32, SunspotCount)
    SHADER_PARAMETER_ARRAY(FVector4f, SunspotPositions, [16])   // xy = lat/lon, z = umbraR, w = penumbraR
    SHADER_PARAMETER_ARRAY(FVector4f, SunspotParams, [16])      // x = temperature, y = magneticField, z = age/lifetime, w = active

    // Корона
    SHADER_PARAMETER(float, CoronaIntensity)
    SHADER_PARAMETER(float, CoronaSize)
    SHADER_PARAMETER(float, CoronaTemperature)
    SHADER_PARAMETER(int32, StreamerCount)
    SHADER_PARAMETER(float, StreamerLength)

    // Протуберанцы (до 8 штук)
    SHADER_PARAMETER(int32, ProminenceCount)
    SHADER_PARAMETER_ARRAY(FVector4f, ProminenceParams, [8])    // x = angle, y = height, z = width, w = type
    SHADER_PARAMETER_ARRAY(FVector4f, ProminenceAnim, [8])      // x = phase, y = speed, z = temperature, w = active

    // Вспышки (до 4 одновременных)
    SHADER_PARAMETER(int32, FlareCount)
    SHADER_PARAMETER_ARRAY(FVector4f, FlareParams, [4])         // xy = position, z = intensity, w = progress (0-1)

    // Активность
    SHADER_PARAMETER(float, ActivityLevel)

    // Камера
    SHADER_PARAMETER(FVector3f, CameraPosition)
    SHADER_PARAMETER(FVector3f, SunPosition)
END_GLOBAL_SHADER_PARAMETER_STRUCT()

// Typedef для использования
typedef TUniformBufferRef<FSunUniformParameters> FSunUniformBufferRef;

// ============================================================
// Global Shader: Vertex
// ============================================================
class FSunVertexShader : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FSunVertexShader);
    SHADER_USE_PARAMETER_STRUCT(FSunVertexShader, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_STRUCT_REF(FSunUniformParameters, SunParams)
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

// ============================================================
// Global Shader: Photosphere Pixel
// ============================================================
class FSunPhotospherePS : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FSunPhotospherePS);
    SHADER_USE_PARAMETER_STRUCT(FSunPhotospherePS, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_STRUCT_REF(FSunUniformParameters, SunParams)
        RENDER_TARGET_BINDING_SLOTS()
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

// ============================================================
// Global Shader: Corona Pixel
// ============================================================
class FSunCoronaPS : public FGlobalShader
{
    DECLARE_GLOBAL_SHADER(FSunCoronaPS);
    SHADER_USE_PARAMETER_STRUCT(FSunCoronaPS, FGlobalShader);

    BEGIN_SHADER_PARAMETER_STRUCT(FParameters, )
        SHADER_PARAMETER_STRUCT_REF(FSunUniformParameters, SunParams)
        RENDER_TARGET_BINDING_SLOTS()
    END_SHADER_PARAMETER_STRUCT()

    static bool ShouldCompilePermutation(const FGlobalShaderPermutationParameters& Parameters)
    {
        return IsFeatureLevelSupported(Parameters.Platform, ERHIFeatureLevel::SM5);
    }
};

// Implementation macros (в .cpp)
// IMPLEMENT_GLOBAL_SHADER(FSunVertexShader, "/Plugin/RealisticSun/Private/SunPhotosphere.usf", "MainVS", SF_Vertex);
// IMPLEMENT_GLOBAL_SHADER(FSunPhotospherePS, "/Plugin/RealisticSun/Private/SunPhotosphere.usf", "MainPS", SF_Pixel);
// IMPLEMENT_GLOBAL_SHADER(FSunCoronaPS, "/Plugin/RealisticSun/Private/SunCorona.usf", "MainPS", SF_Pixel);
