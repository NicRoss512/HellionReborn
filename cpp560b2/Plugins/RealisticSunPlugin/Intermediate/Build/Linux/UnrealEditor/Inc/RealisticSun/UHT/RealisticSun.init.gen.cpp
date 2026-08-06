// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeRealisticSun_init() {}
	REALISTICSUN_API UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature();
	REALISTICSUN_API UFunction* Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature();
	static FPackageRegistrationInfo Z_Registration_Info_UPackage__Script_RealisticSun;
	FORCENOINLINE UPackage* Z_Construct_UPackage__Script_RealisticSun()
	{
		if (!Z_Registration_Info_UPackage__Script_RealisticSun.OuterSingleton)
		{
			static UObject* (*const SingletonFuncArray[])() = {
				(UObject* (*)())Z_Construct_UDelegateFunction_RealisticSun_OnRealisticProminenceEvent__DelegateSignature,
				(UObject* (*)())Z_Construct_UDelegateFunction_RealisticSun_OnRealisticSolarFlareEvent__DelegateSignature,
			};
			static const UECodeGen_Private::FPackageParams PackageParams = {
				"/Script/RealisticSun",
				SingletonFuncArray,
				UE_ARRAY_COUNT(SingletonFuncArray),
				PKG_CompiledIn | 0x00000000,
				0x1296EA3E,
				0xCA4159E2,
				METADATA_PARAMS(0, nullptr)
			};
			UECodeGen_Private::ConstructUPackage(Z_Registration_Info_UPackage__Script_RealisticSun.OuterSingleton, PackageParams);
		}
		return Z_Registration_Info_UPackage__Script_RealisticSun.OuterSingleton;
	}
	static FRegisterCompiledInInfo Z_CompiledInDeferPackage_UPackage__Script_RealisticSun(Z_Construct_UPackage__Script_RealisticSun, TEXT("/Script/RealisticSun"), Z_Registration_Info_UPackage__Script_RealisticSun, CONSTRUCT_RELOAD_VERSION_INFO(FPackageReloadVersionInfo, 0x1296EA3E, 0xCA4159E2));
PRAGMA_ENABLE_DEPRECATION_WARNINGS
