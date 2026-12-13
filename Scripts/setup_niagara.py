# setup_niagara.py — подготовка Niagara-систем для Hellion (NS_CME_Particles, NS_SolarWind).
#
# ЗАПУСК В РЕДАКТОРЕ UE5.6:
#   Меню Tools [Инструменты] → Execute Python Script [Выполнить Python-скрипт] → выбрать этот файл.
#   (Любой Python работает и из Output Log: exec(open(r'<путь>').read()))
#
# ЧТО ДЕЛАЕТ (пошагово, каждый шаг с логом OK/FAIL):
#   1. Создаёт ассеты систем NS_CME_Particles и NS_SolarWind в /Game/Effects
#      (если уже есть — пропускает, скрипт идемпотентный).
#   2. Пытается назначить материалы M_SunCME / M_SunSolarWind на Sprite Renderer
#      (сработает, если эмиттер уже добавлен; иначе — см. ручные шаги в логе).
#   3. Выводит в Output Log чек-лист: что сделать руками (эмиттер Fountain,
#      Spawn Rate, Lifetime — по TZ-Niagara.md §3.5–3.6).
#
# Шаблон-эмиттер Fountain добавляется ТОЛЬКО руками: C++ FNiagaraEditorUtilities::
# AddEmitterToSystem не экспортирован в Python (штатный UE5.6).

import unreal


LOG_PREFIX = "[setup_niagara] "


def log(msg):
    unreal.log(LOG_PREFIX + str(msg))


def ensure_system(name):
    """Создать папку/систему, если нет. Возвращает asset-объект или None."""
    path = "/Game/Effects"
    full = path + "/" + name
    existing = unreal.load_asset(full)
    if existing:
        log("уже существует: " + full)
        return existing
    try:
        factory = unreal.NiagaraSystemFactoryNew()
        asset = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
            name, path, None, factory)
        if asset:
            log("СОЗДАНО: " + full)
        else:
            log("FAIL создания: " + full)
        return asset
    except Exception as e:
        log("ИСКЛЮЧЕНИЕ при создании " + name + ": " + repr(e))
        return None


def find_material(name):
    """Найти материал по имени в /Game/Materials/Sun/ (генерируется при старте редактора)."""
    path = "/Game/Materials/Sun/" + name
    mat = unreal.load_asset(path)
    if not mat:
        # резервный поиск по всему /Game (на случай другой папки)
        registry = unreal.AssetRegistryHelpers.get_asset_registry()
        hits = registry.get_assets_by_path("/Game/Materials", recursive=True)
        for h in hits:
            if str(h.asset_name) == name:
                mat = unreal.load_asset(str(h.package_name))
                break
    if mat:
        log("материал найден: " + path)
    else:
        log("МАТЕРИАЛ НЕ НАЙДЕН: " + path +
            " — перезапусти редактор (генерация при старте), потом перезапусти скрипт")
    return mat


def try_assign_material(system, mat, label):
    """Попытка пройти emitter_handles -> emitter -> renderers -> material.
    Возвращает True, если материал назначен. При недоступности API — False."""
    if not system or not mat:
        return False
    try:
        handles = system.get_editor_property("emitter_handles")
    except Exception as e:
        log(label + ": нет доступа к emitter_handles (" + repr(e) + ")")
        return False

    if not handles:
        log(label + ": эмиттеров пока нет — добавь Fountain вручную, "
            "потом перезапусти скрипт для назначения материала")
        return False

    assigned = 0
    for h in handles:
        try:
            emitter = h.get_emitter()  # UNiagaraEmitter (handle -> копия)
            if not emitter:
                continue
            renderers = emitter.get_editor_property("renderers")
            for r in renderers:
                if isinstance(r, unreal.NiagaraSpriteRendererProperties):
                    r.set_editor_property("material", mat)
                    assigned += 1
        except Exception as e:
            log(label + ": renderer-обход не удался: " + repr(e))
    if assigned:
        log(label + ": материал назначен в " + str(assigned) + " renderer(ов)")
        try:
            unreal.EditorAssetLibrary.save_loaded_asset(system)
            log(label + ": система сохранена")
        except Exception as e:
            log(label + ": сохранение не удалось: " + repr(e))
    return assigned > 0


def main():
    log("=== старт ===")

    cme = ensure_system("NS_CME_Particles")
    wind = ensure_system("NS_SolarWind")

    mat_cme = find_material("M_SunCME")
    mat_wind = find_material("M_SunSolarWind")

    ok_cme = try_assign_material(cme, mat_cme, "CME")
    ok_wind = try_assign_material(wind, mat_wind, "SolarWind")

    log("=== ЧЕК-ЛИСТ (ручные шаги по TZ-Niagara.md §3.5–3.6) ===")
    if not ok_cme:
        log("1) Открыть NS_CME_Particles → System Overview → ПКМ по графу → "
            "Add Emitter → шаблон Fountain; потом перезапусти этот скрипт "
            "(материал назначится сам) или назначь M_SunCME руками: "
            "Renderers → Sprite Renderer → Details → Material.")
    else:
        log("1) CME: материал назначен. Далее вручную: Emitter Update → Spawn Rate 2500; "
            "Particle Spawn → Initialize Particle → Lifetime 20, Sprite Size 2–8.")
    if not ok_wind:
        log("2) Открыть NS_SolarWind → Add Emitter → Fountain; перезапусти скрипт "
            "или назначь M_SunSolarWind руками (см. выше).")
    else:
        log("2) SolarWind: материал назначен. Далее вручную: Spawn Rate 450; "
            "Lifetime 30, Sprite Size 0.5–2.")
    log("3) User Parameters (§3.7): Wind: SunRadius/ActivityLevel/Time/WindIntensity; "
        "CME: Mass/SunRadius.")
    log("4) Ctrl+S по обоим ассетам.")
    log("=== готово ===")


if __name__ == "__main__":
    main()
