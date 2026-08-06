#pragma once

#include "CoreMinimal.h"
#include "CelestialBodyData.h"
#include "UObject/NoExportTypes.h"
#include "JsonLoader.generated.h"

UCLASS()
class CPP560B2_API UJsonLoader : public UObject
{
    GENERATED_BODY()

public:
    // Загрузка данных из JSON-файла
    UFUNCTION(BlueprintCallable, Category = "JsonLoader")
    bool LoadJSONData(const FString& FilePath, TArray<FCelestialBodyData>& OutCelestialBodies);

    // Сохранение данных в JSON-файл
    UFUNCTION(BlueprintCallable, Category = "JsonLoader")
    bool SaveDataToJSON(const FString& FilePath, const TArray<FCelestialBodyData>& CelestialBodies);

private:
    void LogMessage(const FString& Message, bool bIsError = false);
};