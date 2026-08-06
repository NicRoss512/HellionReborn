#!/bin/bash
# BuildShipping.sh - Сборка и упаковка Shipping версии для UE 5.6.0
# Использование: ./BuildShipping.sh [--clean] [--distribution]
#
# Версия: 4.0 (исправлена ошибка циклической архивации)

set -e

# ========================================
# КОНФИГУРАЦИЯ
# ========================================

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$SCRIPT_DIR"
PROJECT_NAME="cpp560b2"
UPROJECT="$PROJECT_DIR/$PROJECT_NAME.uproject"

# Имя таргета (проверьте Source/*.Target.cs)
TARGET_NAME="${PROJECT_NAME}Game"

# Путь к движку (автоопределение)
if [ -d "/home/ross/mnt/2t/unrealengine/Linux_Unreal_Engine_5.6.0" ]; then
    ENGINE_DIR="/home/ross/mnt/2t/unrealengine/Linux_Unreal_Engine_5.6.0"
elif [ -n "$UNREAL_ENGINE_PATH" ]; then
    ENGINE_DIR="$UNREAL_ENGINE_PATH"
else
    echo "❌ Ошибка: Не найден путь к Unreal Engine"
    echo "Установите переменную окружения UNREAL_ENGINE_PATH или отредактируйте скрипт"
    exit 1
fi

UAT="$ENGINE_DIR/Engine/Build/BatchFiles/RunUAT.sh"

# Выходной каталог (staged build будет здесь)
OUTPUT_DIR="$PROJECT_DIR/Saved/StagedBuilds"

# ========================================
# ПАРСИНГ АРГУМЕНТОВ
# ========================================

CLEAN_BUILD=false
DISTRIBUTION=false

for arg in "$@"; do
    case $arg in
        --clean)
            CLEAN_BUILD=true
            shift
            ;;
        --distribution)
            DISTRIBUTION=true
            shift
            ;;
        --help|-h)
            echo "Использование: $0 [опции]"
            echo ""
            echo "Опции:"
            echo "  --clean        Очистить промежуточные файлы перед сборкой"
            echo "  --distribution Сборка для распространения (включает пререквизиты)"
            echo "  --help, -h     Показать эту справку"
            exit 0
            ;;
        *)
            echo "❌ Неизвестный аргумент: $arg"
            echo "Используйте --help для просмотра доступных опций"
            exit 1
            ;;
    esac
done

# ========================================
# ИНФОРМАЦИЯ О СБОРКЕ
# ========================================

echo "========================================"
echo "🚀 Сборка Shipping версии (UE 5.6.0)"
echo "========================================"
echo "Проект:           $PROJECT_DIR"
echo "Имя проекта:      $PROJECT_NAME"
echo "Таргет:           $TARGET_NAME"
echo "Движок:           $ENGINE_DIR"
echo "Выходной каталог: $OUTPUT_DIR/Linux"
echo "Distribution:     $DISTRIBUTION"
echo ""

# ========================================
# ПРОВЕРКИ
# ========================================

# Проверка существования .uproject
if [ ! -f "$UPROJECT" ]; then
    echo "❌ Ошибка: Файл проекта не найден: $UPROJECT"
    exit 1
fi

# Проверка UAT
if [ ! -f "$UAT" ]; then
    echo "❌ Ошибка: UAT не найден: $UAT"
    exit 1
fi

# Автоопределение имени таргета из .Target.cs файлов
if [ -d "$PROJECT_DIR/Source" ]; then
    FOUND_TARGET=$(find "$PROJECT_DIR/Source" -maxdepth 1 -name "*Game.Target.cs" -type f 2>/dev/null | head -1)
    if [ -n "$FOUND_TARGET" ]; then
        DETECTED_TARGET=$(basename "$FOUND_TARGET" .Target.cs)
        if [ "$DETECTED_TARGET" != "$TARGET_NAME" ]; then
            echo "ℹ️  Обнаружен таргет: $DETECTED_TARGET"
            TARGET_NAME="$DETECTED_TARGET"
        fi
    else
        FOUND_TARGET=$(find "$PROJECT_DIR/Source" -maxdepth 1 -name "*.Target.cs" ! -name "*Editor.Target.cs" -type f 2>/dev/null | head -1)
        if [ -n "$FOUND_TARGET" ]; then
            DETECTED_TARGET=$(basename "$FOUND_TARGET" .Target.cs)
            echo "ℹ️  Обнаружен таргет: $DETECTED_TARGET"
            TARGET_NAME="$DETECTED_TARGET"
        fi
    fi
else
    TARGET_NAME="Game"
    echo "ℹ️  Blueprint-проект, используется таргет: Game"
fi

echo ""

# Проверка запущенного редактора
if pgrep -f "UnrealEditor.*$PROJECT_NAME" > /dev/null; then
    echo "⚠️  Внимание: Обнаружен запущенный редактор Unreal Editor!"
    echo "Рекомендуется закрыть редактор перед упаковкой."
    echo ""
    read -p "Продолжить? (y/N): " -n 1 -r
    echo ""
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "Отменено пользователем"
        exit 1
    fi
fi

# ========================================
# ОЧИСТКА (ОПЦИОНАЛЬНО)
# ========================================

if [ "$CLEAN_BUILD" = true ]; then
    echo "🧹 Очистка промежуточных файлов..."
    rm -rf "$PROJECT_DIR/Intermediate"
    rm -rf "$PROJECT_DIR/Binaries/Linux"
    rm -rf "$PROJECT_DIR/Saved/Logs"
    rm -rf "$PROJECT_DIR/Saved/StagedBuilds"
    rm -rf "$PROJECT_DIR/DerivedDataCache"
    rm -rf "$PROJECT_DIR/Script"
    echo "✅ Очистка завершена"
    echo ""
fi

# ========================================
# СБОРКА
# ========================================

echo ""
echo "🚀 Запуск сборки..."
echo ""

# ОСНОВНОЕ ИСПРАВЛЕНИЕ:
# - Убран -archive (вызывает циклическую архивацию в ту же директорию)
# - Staged build уже создаёт готовую к запуску сборку в Saved/StagedBuilds/Linux/
# - Для distribution используем -stagingdirectory явно

BUILD_PARAMS=(
    BuildCookRun
    -project="$UPROJECT"
    -target="$TARGET_NAME"
    -targetplatform=Linux
    -clientconfig=Shipping
    -build
    -cook
    -stage
    -pak
    -iostore
    -stagingdirectory="$OUTPUT_DIR"
)

# Для distribution-сборки добавляем пререквизиты
if [ "$DISTRIBUTION" = true ]; then
    BUILD_PARAMS+=(-prereqs)
    BUILD_PARAMS+=(-distribution)
    echo "📋 Режим: Distribution (с пререквизитами)"
else
    echo "📋 Режим: Standard (без пререквизитов)"
fi

echo ""
echo "⚙️  Параметры сборки:"
echo "    Target: $TARGET_NAME"
echo "    Platform: Linux"
echo "    Config: Shipping"
echo "    Output: $OUTPUT_DIR/Linux"
echo ""

# Запуск BuildCookRun
"$UAT" "${BUILD_PARAMS[@]}"

BUILD_RESULT=$?

if [ $BUILD_RESULT -ne 0 ]; then
    echo ""
    echo "❌ Ошибка сборки! (код: $BUILD_RESULT)"
    echo ""
    echo "📝 Проверьте логи:"
    echo "   $HOME/Library/Logs/Unreal Engine/LocalBuildLogs/"
    exit $BUILD_RESULT
fi

# ========================================
# ПРОВЕРКА РЕЗУЛЬТАТА
# ========================================

echo ""
echo "🔍 Проверка результата..."

FINAL_OUTPUT="$OUTPUT_DIR/Linux"

# Поиск исполняемого файла
POSSIBLE_PATHS=(
    "$FINAL_OUTPUT/$PROJECT_NAME/Binaries/Linux/$PROJECT_NAME-Linux-Shipping"
    "$FINAL_OUTPUT/Binaries/Linux/$PROJECT_NAME-Linux-Shipping"
)

EXECUTABLE=""
for path in "${POSSIBLE_PATHS[@]}"; do
    if [ -f "$path" ]; then
        EXECUTABLE="$path"
        break
    fi
done

# Fallback: поиск любого Shipping бинарника
if [ -z "$EXECUTABLE" ]; then
    EXECUTABLE=$(find "$FINAL_OUTPUT" -name "*-Linux-Shipping" -type f -executable 2>/dev/null | head -1)
fi

# ========================================
# ИТОГОВАЯ ИНФОРМАЦИЯ
# ========================================

echo ""
echo "========================================"
echo "✅ Сборка Shipping завершена успешно!"
echo "========================================"
echo ""

if [ -n "$EXECUTABLE" ] && [ -f "$EXECUTABLE" ]; then
    echo "📁 Выходной каталог:"
    echo "   $FINAL_OUTPUT"
    echo ""
    echo "🎮 Исполняемый файл:"
    echo "   $EXECUTABLE"
    echo ""
    echo "🚀 Запуск игры:"
    echo "   cd \"$(dirname "$EXECUTABLE")\" && ./$(basename "$EXECUTABLE")"
    echo ""

    # Размер сборки
    BUILD_SIZE=$(du -sh "$FINAL_OUTPUT" 2>/dev/null | cut -f1)
    echo "📊 Размер сборки: $BUILD_SIZE"
    echo ""

    # Для distribution - подсказка об архивации
    if [ "$DISTRIBUTION" = true ]; then
        ARCHIVE_NAME="${PROJECT_NAME}-Linux-Shipping-$(date +%Y%m%d-%H%M%S).tar.gz"
        echo "📦 Для распространения создайте архив:"
        echo "   tar -czf ~/$ARCHIVE_NAME -C \"$FINAL_OUTPUT\" ."
    fi
else
    echo "⚠️  Исполняемый файл не найден"
    echo "Проверьте содержимое:"
    echo "   ls -la $FINAL_OUTPUT"
fi

echo ""
echo "========================================"