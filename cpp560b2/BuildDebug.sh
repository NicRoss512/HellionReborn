#!/bin/bash
# BuildDebug.sh - Сборка отладочной (Development) версии Solar System Simulator
# Использование: ./BuildDebug.sh [--clean]

set -e

# Пути
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$SCRIPT_DIR"
PROJECT_NAME="cpp560b2"
UPROJECT="$PROJECT_DIR/$PROJECT_NAME.uproject"

# Путь к движку (автоопределение)
if [ -d "/home/ross/mnt/2t/unrealengine/Linux_Unreal_Engine_5.6.0" ]; then
    ENGINE_DIR="/home/ross/mnt/2t/unrealengine/Linux_Unreal_Engine_5.6.0"
elif [ -n "$UNREAL_ENGINE_PATH" ]; then
    ENGINE_DIR="$UNREAL_ENGINE_PATH"
else
    echo "Ошибка: Не найден путь к Unreal Engine"
    echo "Установите переменную окружения UNREAL_ENGINE_PATH или отредактируйте скрипт"
    exit 1
fi

UAT="$ENGINE_DIR/Engine/Build/BatchFiles/RunUAT.sh"

echo "========================================"
echo "Сборка Development версии"
echo "========================================"
echo "Проект: $PROJECT_DIR"
echo "Движок: $ENGINE_DIR"
echo ""

# Проверка существования файлов
if [ ! -f "$UPROJECT" ]; then
    echo "Ошибка: Файл проекта не найден: $UPROJECT"
    exit 1
fi

if [ ! -f "$UAT" ]; then
    echo "Ошибка: UAT не найден: $UAT"
    exit 1
fi

# Очистка (опционально)
if [ "$1" == "--clean" ]; then
    echo "Очистка промежуточных файлов..."
    rm -rf "$PROJECT_DIR/Intermediate"
    rm -rf "$PROJECT_DIR/Binaries/Linux"
    rm -rf "$PROJECT_DIR/Saved/Logs"
    echo "Очистка завершена"
    echo ""
fi

# Генерация файлов проекта (если нужно)
echo "Генерация файлов проекта..."
if [ -f "$ENGINE_DIR/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh" ]; then
    "$ENGINE_DIR/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh" -project="$UPROJECT" -game -engine
fi

echo ""
echo "Компиляция Development версии..."
echo ""

# Сборка
"$UAT" BuildTarget \
    -project="$UPROJECT" \
    -target="$PROJECT_NAME" \
    -platform=Linux \
    -configuration=Development \
    -build

BUILD_RESULT=$?

echo ""
if [ $BUILD_RESULT -eq 0 ]; then
    echo "========================================"
    echo "✅ Сборка Development завершена успешно!"
    echo "========================================"
    echo ""
    echo "Бинарные файлы:"
    echo "  $PROJECT_DIR/Binaries/Linux/"
    echo ""
    echo "Запуск редактора:"
    echo "  $ENGINE_DIR/Engine/Binaries/Linux/UnrealEditor \"$UPROJECT\""
    echo ""
    echo "Запуск игры (standalone):"
    echo "  $ENGINE_DIR/Engine/Binaries/Linux/UnrealEditor \"$UPROJECT\" NewWorld -game -log"
else
    echo "========================================"
    echo "❌ Ошибка сборки!"
    echo "========================================"
    exit $BUILD_RESULT
fi