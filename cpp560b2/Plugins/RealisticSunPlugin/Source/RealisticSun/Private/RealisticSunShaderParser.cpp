// Copyright Epic Games, Inc. All Rights Reserved.

#include "RealisticSunShaderParser.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

// Regex patterns (simplified for parsing)
const FString URealisticSunShaderParser::FunctionPattern = TEXT(R"(^\s*(float|float2|float3|float4|int|uint|bool|void)\s+(\w+)\s*\(([^)]*)\))");
const FString URealisticSunShaderParser::UniformPattern = TEXT(R"(uniform\s+(float|float2|float3|float4|int)\s+(\w+)(?:\s*=\s*([^;]+))?;)");
const FString URealisticSunShaderParser::IncludePattern = TEXT(R"(#include\s+[<"]([^>"]+)[>"])");

// Vulkan reserved keywords that need special handling
const TSet<FString> URealisticSunShaderParser::VulkanReservedKeywords = {
    TEXT("dFdx"), TEXT("dFdy"), TEXT("fwidth"),
    TEXT("texture2D"), TEXT("texture3D"), TEXT("textureCube"),
    TEXT("texelFetch"), TEXT("mix"), TEXT("mod"),
    TEXT("atan2"), TEXT("frac"), TEXT("lerp")
};

TArray<FSunParsedShaderFile> URealisticSunShaderParser::ParseAllShaders(const FString& ShaderDirectory)
{
    TArray<FSunParsedShaderFile> ParsedShaders;

    TArray<FString> ShaderFiles;
    IFileManager::Get().FindFilesRecursive(ShaderFiles, *ShaderDirectory, TEXT("*.usf"), true, false, false);

    for (const FString& FilePath : ShaderFiles)
    {
        FSunParsedShaderFile Parsed = ParseShaderFile(FilePath);
        if (!Parsed.ShaderName.IsEmpty())
        {
            ParsedShaders.Add(Parsed);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Parsed %d shader files from %s"), ParsedShaders.Num(), *ShaderDirectory);

    return ParsedShaders;
}

FSunParsedShaderFile URealisticSunShaderParser::ParseShaderFile(const FString& FilePath)
{
    FSunParsedShaderFile Result;
    Result.FilePath = FilePath;
    Result.ShaderName = FPaths::GetBaseFilename(FilePath);

    FString FileContent;
    if (!FFileHelper::LoadFileToString(FileContent, *FilePath))
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load shader file: %s"), *FilePath);
        return Result;
    }

    // Strip UE includes first
    FString ProcessedContent = StripUEIncludes(FileContent);

    // Preprocess for Vulkan
    ProcessedContent = PreprocessForVulkan(ProcessedContent);

    // Extract uniforms
    Result.Uniforms = ExtractUniforms(ProcessedContent);

    // Extract functions
    Result.Functions = ExtractFunctions(ProcessedContent);

    // Find main evaluation function
    for (const FSunShaderFunctionDefinition& Func : Result.Functions)
    {
        if (Func.FunctionName.StartsWith(TEXT("Evaluate")))
        {
            Result.MainFunctionCode = Func.HLSLCode;
            break;
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Parsed shader '%s': %d functions, %d uniforms"),
        *Result.ShaderName, Result.Functions.Num(), Result.Uniforms.Num());

    return Result;
}

TArray<FSunShaderFunctionDefinition> URealisticSunShaderParser::ExtractFunctions(const FString& HLSLCode)
{
    TArray<FSunShaderFunctionDefinition> Functions;

    TArray<FString> Lines;
    HLSLCode.ParseIntoArrayLines(Lines);

    FString AccumulatedCode;
    FString CurrentFunctionName;
    FString CurrentReturnType;
    TArray<FString> CurrentParams;
    int32 BraceDepth = 0;
    bool bInFunction = false;
    bool bInMultiLineComment = false;

    for (int32 i = 0; i < Lines.Num(); i++)
    {
        FString Line = Lines[i];
        FString TrimmedLine = Line.TrimStartAndEnd();

        // Skip empty lines and comments
        if (TrimmedLine.IsEmpty()) continue;

        // Handle multi-line comments
        if (bInMultiLineComment)
        {
            if (TrimmedLine.Contains(TEXT("*/")))
            {
                bInMultiLineComment = false;
            }
            continue;
        }
        if (TrimmedLine.StartsWith(TEXT("/*")))
        {
            bInMultiLineComment = !TrimmedLine.Contains(TEXT("*/"));
            continue;
        }
        if (TrimmedLine.StartsWith(TEXT("//"))) continue;

        // Check for function signature
        if (!bInFunction)
        {
            FString ReturnType, FuncName;
            TArray<FString> Params;
            if (ParseFunctionSignature(TrimmedLine, ReturnType, FuncName, Params))
            {
                // Check if next non-empty line contains opening brace
                bool bHasBody = false;
                for (int32 j = i + 1; j < Lines.Num() && j < i + 3; j++)
                {
                    FString NextLine = Lines[j].TrimStartAndEnd();
                    if (!NextLine.IsEmpty() && !NextLine.StartsWith(TEXT("//")))
                    {
                        bHasBody = NextLine.Contains(TEXT("{"));
                        break;
                    }
                }

                if (bHasBody)
                {
                    bInFunction = true;
                    CurrentFunctionName = FuncName;
                    CurrentReturnType = ReturnType;
                    CurrentParams = Params;
                    AccumulatedCode = Line + TEXT("\n");
                    BraceDepth = 0;
                }
            }
        }
        else
        {
            AccumulatedCode += Line + TEXT("\n");

            // Count braces
            for (TCHAR Char : Line)
            {
                if (Char == TEXT('{')) BraceDepth++;
                else if (Char == TEXT('}')) BraceDepth--;
            }

            // Check if function ended
            if (BraceDepth == 0 && Line.Contains(TEXT("}")))
            {
                bInFunction = false;

                // Only add non-trivial functions (not just declarations)
                if (AccumulatedCode.Contains(TEXT("return")) || 
                    AccumulatedCode.Contains(TEXT("=") ) ||
                    CurrentReturnType != TEXT("void"))
                {
                    FSunShaderFunctionDefinition FuncDef;
                    FuncDef.FunctionName = CurrentFunctionName;
                    FuncDef.HLSLCode = ConvertToCustomNodeHLSL(AccumulatedCode, true);
                    FuncDef.OutputType = CurrentReturnType;

                    // Parse input parameters
                    for (const FString& Param : CurrentParams)
                    {
                        FString TrimmedParam = Param.TrimStartAndEnd();
                        if (TrimmedParam.IsEmpty()) continue;

                        // Split type and name
                        TArray<FString> Parts;
                        TrimmedParam.ParseIntoArrayWS(Parts);

                        if (Parts.Num() >= 2)
                        {
                            FString Type = Parts[0];
                            FString Name = Parts[1];

                            // Remove default value if present
                            int32 EqIdx;
                            if (Name.FindChar(TEXT('='), EqIdx))
                            {
                                Name = Name.Left(EqIdx).TrimEnd();
                            }

                            FuncDef.InputNames.Add(Name);
                            FuncDef.InputTypes.Add(Type);
                        }
                        else if (Parts.Num() == 1)
                        {
                            // Might be just a type (void parameter)
                            FuncDef.InputNames.Add(Parts[0]);
                            FuncDef.InputTypes.Add(TEXT("float"));
                        }
                    }

                    // Find dependencies
                    for (const FSunShaderFunctionDefinition& OtherFunc : Functions)
                    {
                        if (AccumulatedCode.Contains(OtherFunc.FunctionName + TEXT("(")))
                        {
                            FuncDef.Dependencies.Add(OtherFunc.FunctionName);
                        }
                    }

                    Functions.Add(FuncDef);
                }

                AccumulatedCode.Empty();
            }
        }
    }

    // Add common helper functions manually if not found
    bool bHasHash3 = false;
    for (const FSunShaderFunctionDefinition& F : Functions)
    {
        if (F.FunctionName == TEXT("Hash3"))
        {
            bHasHash3 = true;
            break;
        }
    }
    
    if (!bHasHash3)
    {
        FSunShaderFunctionDefinition Hash3Func;
        Hash3Func.FunctionName = TEXT("Hash3");
        Hash3Func.OutputType = TEXT("float3");
        Hash3Func.InputNames = { TEXT("p") };
        Hash3Func.InputTypes = { TEXT("float3") };
        Hash3Func.HLSLCode = ConvertToCustomNodeHLSL(
            TEXT("float3 Hash3(float3 p)\n"
                 "{\n"
                 "    p = float3(dot(p, float3(127.1, 311.7, 74.7)),\n"
                 "               dot(p, float3(269.5, 183.3, 246.1)),\n"
                 "               dot(p, float3(113.5, 271.9, 124.6)));\n"
                 "    return -1.0 + 2.0 * frac(sin(p) * 43758.5453123);\n"
                 "}\n"), true);
        Functions.Add(Hash3Func);
    }

    return Functions;
}

TArray<FSunShaderUniformParameter> URealisticSunShaderParser::ExtractUniforms(const FString& HLSLCode)
{
    TArray<FSunShaderUniformParameter> Uniforms;

    TArray<FString> Lines;
    HLSLCode.ParseIntoArrayLines(Lines);

    for (const FString& Line : Lines)
    {
        FString TrimmedLine = Line.TrimStartAndEnd();

        // Check for uniform declaration
        if (TrimmedLine.StartsWith(TEXT("uniform")))
        {
            // Parse: uniform float ParamName = DefaultValue;
            TArray<FString> Tokens;
            TrimmedLine.ParseIntoArrayWS(Tokens);

            if (Tokens.Num() >= 3)
            {
                FSunShaderUniformParameter Param;
                Param.ParameterType = Tokens[1];
                Param.ParameterName = Tokens[2];

                // Remove trailing semicolon
                Param.ParameterName.RemoveFromEnd(TEXT(";"));

                // Check for default value
                int32 EqIdx = INDEX_NONE;
                if (TrimmedLine.FindChar(TEXT('='), EqIdx))
                {
                    FString ValuePart = TrimmedLine.Mid(EqIdx + 1).TrimStart();
                    int32 SemiIdx;
                    if (ValuePart.FindChar(TEXT(';'), SemiIdx))
                    {
                        Param.DefaultValue = ValuePart.Left(SemiIdx).TrimEnd();
                    }
                }
                else
                {
                    Param.DefaultValue = GetDefaultValueForUniform(Param.ParameterName, Param.ParameterType);
                }

                // Set category based on name
                if (Param.ParameterName.Contains(TEXT("Granulation")) || Param.ParameterName.Contains(TEXT("Sunspot")))
                {
                    Param.Category = TEXT("Surface");
                }
                else if (Param.ParameterName.Contains(TEXT("Corona")))
                {
                    Param.Category = TEXT("Corona");
                }
                else if (Param.ParameterName.Contains(TEXT("Flare")))
                {
                    Param.Category = TEXT("Flares");
                }
                else if (Param.ParameterName.Contains(TEXT("Prominence")))
                {
                    Param.Category = TEXT("Prominences");
                }
                else if (Param.ParameterName.Contains(TEXT("Time")))
                {
                    Param.Category = TEXT("Animation");
                }
                else
                {
                    Param.Category = TEXT("General");
                }

                Uniforms.Add(Param);
            }
        }
    }

    return Uniforms;
}

FString URealisticSunShaderParser::ConvertToCustomNodeHLSL(const FString& OriginalCode, bool bIsVulkan)
{
    FString Result = OriginalCode;

    // Remove UE-specific macros and keywords
    Result = Result.Replace(TEXT("uniform"), TEXT("// uniform"));
    Result = Result.Replace(TEXT("TEXCOORD0"), TEXT(""));
    Result = Result.Replace(TEXT("SV_Position"), TEXT(""));
    Result = Result.Replace(TEXT("SV_Target0"), TEXT(""));

    // Vulkan-compatible type conversions
    if (bIsVulkan)
    {
        // Replace deprecated texture functions
        Result = Result.Replace(TEXT("tex2D("), TEXT("Texture2DSample("));

        // Replace mod with fmod for Vulkan compatibility
        Result = Result.Replace(TEXT("mod("), TEXT("fmod("));
    }

    // Remove redundant whitespace
    TArray<FString> Lines;
    Result.ParseIntoArrayLines(Lines);

    FString CleanedResult;
    for (const FString& Line : Lines)
    {
        FString Trimmed = Line.TrimStartAndEnd();
        if (!Trimmed.IsEmpty())
        {
            CleanedResult += Trimmed + TEXT("\n");
        }
    }

    return CleanedResult;
}

FString URealisticSunShaderParser::GetRequiredFunctionsCode(const FString& FunctionName, const TArray<FSunShaderFunctionDefinition>& AllFunctions)
{
    FString Result;
    TSet<FString> AddedFunctions;

    // Recursive helper to add function and its dependencies
    TFunctionRef<void(const FString&)> AddFunction = [&](const FString& Name)
    {
        if (AddedFunctions.Contains(Name))
            return;

        for (const FSunShaderFunctionDefinition& Func : AllFunctions)
        {
            if (Func.FunctionName == Name)
            {
                // First add dependencies
                for (const FString& Dep : Func.Dependencies)
                {
                    AddFunction(Dep);
                }

                // Then add this function
                Result += Func.HLSLCode + TEXT("\n");
                AddedFunctions.Add(Name);
                break;
            }
        }
    };

    AddFunction(FunctionName);
    return Result;
}

FString URealisticSunShaderParser::StripUEIncludes(const FString& HLSLCode)
{
    TArray<FString> Lines;
    HLSLCode.ParseIntoArrayLines(Lines);

    FString Result;

    for (const FString& Line : Lines)
    {
        FString Trimmed = Line.TrimStartAndEnd();

        // Skip UE engine includes
        if (Trimmed.StartsWith(TEXT("#include")))
        {
            if (Trimmed.Contains(TEXT("/Engine/")) || Trimmed.Contains(TEXT(".ush")))
            {
                continue; // Skip UE internal includes
            }
        }

        // Skip struct definitions that reference UE types
        if (Trimmed.StartsWith(TEXT("struct")) && 
            (Trimmed.Contains(TEXT("FPixelShaderInput")) || 
             Trimmed.Contains(TEXT("FPixelShaderOutput")) ||
             Trimmed.Contains(TEXT("FSurfaceOutput"))))
        {
            continue;
        }

        // Skip main pixel shader entry points
        if (Trimmed.StartsWith(TEXT("void MainPS")))
        {
            continue;
        }

        Result += Line + TEXT("\n");
    }

    return Result;
}

FString URealisticSunShaderParser::HLSLTypeToUEType(const FString& HLSLType)
{
    if (HLSLType == TEXT("float") || HLSLType == TEXT("float1"))
        return TEXT("float");
    if (HLSLType == TEXT("float2"))
        return TEXT("float2");
    if (HLSLType == TEXT("float3"))
        return TEXT("float3");
    if (HLSLType == TEXT("float4"))
        return TEXT("float4");
    if (HLSLType == TEXT("int"))
        return TEXT("int");
    if (HLSLType == TEXT("bool"))
        return TEXT("bool");

    return TEXT("float");
}

FString URealisticSunShaderParser::GetDefaultValueForUniform(const FString& ParamName, const FString& ParamType)
{
    // Surface parameters
    if (ParamName == TEXT("SurfaceTemperature")) return TEXT("5778.0");
    if (ParamName == TEXT("GranulationScale")) return TEXT("1.0");
    if (ParamName == TEXT("GranulationContrast")) return TEXT("0.3");
    if (ParamName == TEXT("ActivityLevel")) return TEXT("0.5");
    if (ParamName == TEXT("SunRadius")) return TEXT("1000.0");

    // Corona parameters
    if (ParamName == TEXT("CoronaIntensity")) return TEXT("1.0");
    if (ParamName == TEXT("CoronaExtent")) return TEXT("2.5");
    if (ParamName == TEXT("CoronaTemperature")) return TEXT("2000000.0");

    // Chromosphere parameters
    if (ParamName == TEXT("ChromosphereIntensity")) return TEXT("0.5");
    if (ParamName == TEXT("ProminenceHeight")) return TEXT("0.5");
    if (ParamName == TEXT("ProminenceIntensity")) return TEXT("1.0");

    // Flare parameters
    if (ParamName == TEXT("FlareIntensity")) return TEXT("0.0");
    if (ParamName == TEXT("FlareLatitude")) return TEXT("0.0");
    if (ParamName == TEXT("FlareLongitude")) return TEXT("0.0");

    // General
    if (ParamName == TEXT("Time")) return TEXT("0.0");
    if (ParamName == TEXT("SunIntensity")) return TEXT("1.0");

    // Type-based defaults
    if (ParamType == TEXT("float")) return TEXT("0.0");
    if (ParamType == TEXT("float2")) return TEXT("(0.0, 0.0)");
    if (ParamType == TEXT("float3")) return TEXT("(0.0, 0.0, 0.0)");
    if (ParamType == TEXT("float4")) return TEXT("(0.0, 0.0, 0.0, 1.0)");
    if (ParamType == TEXT("int")) return TEXT("0");

    return TEXT("0");
}

bool URealisticSunShaderParser::ValidateVulkanCompatibility(const FString& HLSLCode, TArray<FString>& OutErrors)
{
    bool bIsValid = true;

    // Check for texture sampling patterns that may not work on Vulkan
    if (HLSLCode.Contains(TEXT("tex2D(")))
    {
        OutErrors.Add(TEXT("Use Texture2DSample instead of tex2D for Vulkan compatibility"));
        bIsValid = false;
    }

    // Check for reserved keywords used as variable names
    TArray<FString> Lines;
    HLSLCode.ParseIntoArrayLines(Lines);

    for (const FString& Line : Lines)
    {
        FString Trimmed = Line.TrimStartAndEnd();
        if (Trimmed.StartsWith(TEXT("float")) || Trimmed.StartsWith(TEXT("int")))
        {
            for (const FString& Reserved : VulkanReservedKeywords)
            {
                if (Trimmed.Contains(Reserved + TEXT(" ")) || Trimmed.Contains(Reserved + TEXT("=")))
                {
                    OutErrors.Add(FString::Printf(TEXT("Reserved keyword '%s' used as variable name"), *Reserved));
                    bIsValid = false;
                }
            }
        }
    }

    // Check for proper attribute semantics
    if (HLSLCode.Contains(TEXT(": TEXCOORD")) && !HLSLCode.Contains(TEXT("TEXCOORD0")))
    {
        OutErrors.Add(TEXT("Vulkan requires explicit TEXCOORD indices"));
        bIsValid = false;
    }

    return bIsValid;
}

FString URealisticSunShaderParser::PreprocessForVulkan(const FString& HLSLCode)
{
    FString Result = HLSLCode;

    // Define PI if not present
    if (!Result.Contains(TEXT("#define PI")))
    {
        Result = TEXT("#define PI 3.14159265359\n") + Result;
    }

    // Define TWO_PI if not present
    if (!Result.Contains(TEXT("#define TWO_PI")))
    {
        Result = TEXT("#define TWO_PI 6.28318530718\n") + Result;
    }

    // Replace any Windows-specific intrinsics
    Result = Result.Replace(TEXT("__declspec"), TEXT(""));
    Result = Result.Replace(TEXT("inline"), TEXT("")); // inline is implicit in UE materials

    return Result;
}

bool URealisticSunShaderParser::ParseFunctionSignature(const FString& Line, FString& OutReturnType, FString& OutName, TArray<FString>& OutParams)
{
    // Pattern: ReturnType FunctionName(ParamType1 ParamName1, ParamType2 ParamName2, ...)

    // Find return type
    TArray<FString> ValidReturnTypes = {
        TEXT("float"), TEXT("float2"), TEXT("float3"), TEXT("float4"),
        TEXT("int"), TEXT("uint"), TEXT("bool"), TEXT("void")
    };

    FString Trimmed = Line.TrimStartAndEnd();

    FString ReturnType;
    for (const FString& Type : ValidReturnTypes)
    {
        if (Trimmed.StartsWith(Type + TEXT(" ")))
        {
            ReturnType = Type;
            break;
        }
    }

    if (ReturnType.IsEmpty())
        return false;

    // Find function name and parameters
    int32 NameStart = ReturnType.Len();
    FString Rest = Trimmed.Mid(NameStart).TrimStart();

    int32 ParenOpen;
    if (!Rest.FindChar(TEXT('('), ParenOpen))
        return false;

    FString NameAndParams = Rest.Left(ParenOpen);
    OutName = NameAndParams.TrimStartAndEnd();

    // Check for invalid characters in name
    if (OutName.Contains(TEXT(" ")) || OutName.Contains(TEXT("*")) || OutName.Contains(TEXT("&")))
        return false;

    // Extract parameters
    int32 ParenClose;
    if (!Rest.FindChar(TEXT(')'), ParenClose))
        return false;

    FString ParamsStr = Rest.Mid(ParenOpen + 1, ParenClose - ParenOpen - 1);

    if (!ParamsStr.IsEmpty())
    {
        ParamsStr.ParseIntoArray(OutParams, TEXT(","));
        for (FString& Param : OutParams)
        {
            Param = Param.TrimStartAndEnd();
        }
    }

    OutReturnType = ReturnType;
    return true;
}

int32 URealisticSunShaderParser::FindMatchingBrace(const FString& Code, int32 StartIndex)
{
    int32 Depth = 1;
    for (int32 i = StartIndex + 1; i < Code.Len(); i++)
    {
        if (Code[i] == TEXT('{'))
            Depth++;
        else if (Code[i] == TEXT('}'))
            Depth--;

        if (Depth == 0)
            return i;
    }
    return -1;
}

bool URealisticSunShaderParser::IsHelperFunction(const FString& FunctionName)
{
    TArray<FString> HelperNames = {
        TEXT("Hash"), TEXT("Hash2"), TEXT("Hash3"),
        TEXT("Noise"), TEXT("ValueNoise"), TEXT("FBM"), TEXT("Turbulence"),
        TEXT("WorleyNoise"), TEXT("VoronoiEdge"),
        TEXT("SphericalToCartesian"), TEXT("CartesianToSpherical"),
        TEXT("PlanckToRGB"), TEXT("HAlphaColor"),
        TEXT("Lerp"), TEXT("Clamp"), TEXT("Smoothstep")
    };

    for (const FString& Helper : HelperNames)
    {
        if (FunctionName.StartsWith(Helper))
            return true;
    }

    return false;
}
