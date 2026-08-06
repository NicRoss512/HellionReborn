#include "JsonLoader.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "JsonObjectConverter.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonReader.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"

bool UJsonLoader::LoadJSONData(const FString& FilePath, TArray<FCelestialBodyData>& OutCelestialBodies)
{
    FString JsonString;

    if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
    {
        LogMessage(FString::Printf(TEXT("Failed to load JSON file: %s"), *FilePath), true);
        return false;
    }

    // 1. Пробуем как массив
    {
        TArray<TSharedPtr<FJsonValue>> JsonArray;
        TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(JsonString);

        if (FJsonSerializer::Deserialize(JsonReader, JsonArray) && JsonArray.Num() > 0)
        {
            OutCelestialBodies.Empty();
            for (const TSharedPtr<FJsonValue>& CelestialBodyValue : JsonArray)
            {
                FCelestialBodyData BodyData;
                if (FJsonObjectConverter::JsonObjectToUStruct(CelestialBodyValue->AsObject().ToSharedRef(), &BodyData))
                {
                    OutCelestialBodies.Add(BodyData);
                    LogMessage(FString::Printf(TEXT("Parsed body: %s (GUID: %d) mass: %.6g"), *BodyData.Name, BodyData.GUID, BodyData.Mass));
                }
                else
                {
                    LogMessage(TEXT("Failed to parse JSON for body!"), true);
                }
            }
            return true;
        }
    }

    // 2. Пробуем как объект с массивом "CelestialBodies"
    {
        TSharedPtr<FJsonObject> JsonObject;
        TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(JsonString);

        if (FJsonSerializer::Deserialize(JsonReader, JsonObject) && JsonObject.IsValid())
        {
            const TArray<TSharedPtr<FJsonValue>>* CelestialBodiesArray = nullptr;
            if (JsonObject->TryGetArrayField(TEXT("CelestialBodies"), CelestialBodiesArray) && CelestialBodiesArray)
            {
                OutCelestialBodies.Empty();
                for (const TSharedPtr<FJsonValue>& CelestialBodyValue : *CelestialBodiesArray)
                {
                    FCelestialBodyData BodyData;
                    if (FJsonObjectConverter::JsonObjectToUStruct(CelestialBodyValue->AsObject().ToSharedRef(), &BodyData))
                    {
                        OutCelestialBodies.Add(BodyData);
                        LogMessage(FString::Printf(TEXT("Parsed body: %s (GUID: %d) mass: %.6g"), *BodyData.Name, BodyData.GUID, BodyData.Mass));
                    }
                    else
                    {
                        LogMessage(TEXT("Failed to parse JSON for body!"), true);
                    }
                }
                return true;
            }
        }
    }

    LogMessage(TEXT("Failed to parse JSON file!"), true);
    return false;
}

bool UJsonLoader::SaveDataToJSON(const FString& FilePath, const TArray<FCelestialBodyData>& CelestialBodies)
{
    // Сохраняем как массив (универсально)
    TArray<TSharedPtr<FJsonValue>> JsonArray;
    for (const FCelestialBodyData& BodyData : CelestialBodies)
    {
        TSharedPtr<FJsonObject> BodyObject = FJsonObjectConverter::UStructToJsonObject(BodyData);
        JsonArray.Add(MakeShared<FJsonValueObject>(BodyObject));
    }

    FString OutputString;
    TSharedRef<TJsonWriter<>> JsonWriter = TJsonWriterFactory<>::Create(&OutputString);
    FJsonSerializer::Serialize(JsonArray, JsonWriter);

    if (!FFileHelper::SaveStringToFile(OutputString, *FilePath))
    {
        LogMessage(TEXT("Failed to save data to JSON!"), true);
        return false;
    }

    LogMessage(TEXT("Data saved to JSON successfully!"));
    return true;
}

void UJsonLoader::LogMessage(const FString& Message, bool bIsError)
{
    if (bIsError)
    {
        UE_LOG(LogTemp, Error, TEXT("%s"), *Message);
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
    }
}