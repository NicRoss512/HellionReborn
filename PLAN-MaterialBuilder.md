# PLAN — MaterialBuilder: адаптация Mat_* + переделка панели

> Рабочий документ агента. Обновляется по ходу. Дата создания: 2026-12-13.
> Репо: /home/user/HellionReborn, HEAD = `9c36fc2` (main), ветка-бэкап `pre-mat-adaptation` = `9c36fc2`.

---

## 1. Сделано (до начала этапа)

- [x] **Этап A** (`9c36fc2`): HLSL5 custom-нод на диске — `Plugins/RealisticSunPlugin/Shaders/Private/Custom/*.ush` (Surface/Corona/Chromosphere/Prominence/Optical), читается через `LoadShaderSnippet` (IPluginManager), правки без перекомпиляции C++; пересборка материалов при запуске (`GenerateAllMaterials`, Start.cpp:61, editor-only).
- [x] **Фикс масштаба фотосферы** (`9c36fc2`): `SurfaceShellScale` в `FSunStarVisualConfig` (.h действует — SetupVisual не затирает), `SetShellScales(4 аргумента)`, слайдер «Фотосфера: масштаб» 0.1–2.0× в панели.
- [x] Ветка-бэкап `pre-mat-adaptation` на `9c36fc2` (текущая реализация «вдруг пригодится»).
- [x] Разведка sandbox (`RealisticSun/Plugins/Plugins/RealisticSun/`): Mat_* (15 usf), архитектура (7 master materials из Content, MID, MPC, presets, ProceduralMesh), helper'ы CME/SolarWind.
- [x] Факт: **Niagara-ассетов нет нигде** (NS_CME_Particles, NS_SolarWind — только ссылки в коде; Content не версионился). Сборка Niagara = руками в редакторе.

## 2. Принятые решения (design decisions)

### Раунд 1
- **D1. Объём**: адаптируем **все15 Mat_* сразу** (включая Mat_CME, Mat_SolarWind — «чтобы не оставлять»).
- **D2. Фотосфера**: **полная замена** текущего оттюненного `Surface.ush` на сборку из `Mat_Granulation + Mat_Sunspots + Mat_LimbDarkening + Mat_BlackbodyColor`; старый код → в ветку; тюнинг дальше слайдерами.
- **D3. Источник истины**: **C++ собирает на лету из `Shaders/Private/Materials/Mat_*.usf`** при каждом запуске (LoadShaderSnippet → LoadMatSnippet с трансформациями). Custom/*.ush отходят (остаются как референс/бэкап).
- **D4. Панель**: все изменяемые параметры → ScalarParameter (MID) + в панель. Дизайн: **вкладки по слоям,2 колонки на всю ширину, слайдер во всю ширину столбца + текстовый ввод**, **индекс вкладки переживает F1** (член виджета).
- **D5. Имена**: панель → **MaterialBuilder**; hellion-специфика → отдельная папка в плагине.

### Раунд 2
- **R2.1a**: Niagara — **ручками в редакторе** + я пишу **ТЗ** (параметры из sandbox: CME Speed500–2500/Width30–120°/Mass0.5–5/Particles=Mass×5000; SolarWind-пресеты Default10000/450/7, Fast8000/750/3, Slow15000/300/12, спад 1/r²). Материалы Mat_CME/Mat_SolarWind — кодом сейчас.
- **R2.2a**: **Glow =5-я сфера-оболочка** в BuildStar (масштаб ~2.5–4×, слайдер); **Flare = отдельная сфера** ~1.001× фотосферы (Additive, UV-based); CME/SolarWind — без меша (частицы, позже).
- **R2.3a**: структура панели — **дерево `MaterialBuilder > Hellion > [слои]`**, каждый слой = вкладка = 1:1 с `Mat_*.usf`, плюс вкладка **«Система»** (свет/геометрия/PP/чекбоксы). Задел на будущие планеты/спутники: `MaterialBuilder > ПланетаX > [слои]`.
- **R2.4**: ⚠️ **ОБСУДИТЬ ОТДЕЛЬНО** — переименовать **плагин** `RealisticSunPlugin` → `MaterialBuilderPlugin` (детали: пути, Content-пути, маппинг шейдеров `/Plugin/RealisticSun`).
- **R2.5a**: индекс вкладки — только между F1-открытиями (не между сессиями).
- **R2.6a**: включаем **Mat_DistanceLOD** (вставка в начало сборок слоёв) и **Mat_Debug** (вкладка-переключатель режимов0–6).
- **R2.7**: реестр `[объект → слои → параметры]` заложен структурой вкладок (R2.3a).

### Раунд 3
- **R3.1a**: процесс — **всё разом**, коммиты по блокам, проверка пользователем по готовому целиком.
- **R3.2a**: **Оптика → замена** на сборку `Mat_GodRays + Mat_LensFlare` (старый Optical.ush → в ветку).
- **R3.3a**: каркас MaterialBuilder — **сейчас в `Source/cpp560b2`** (переименование класса/файлов); **про переименование плагина забыли на потом** (не блокирует).
- **R3.4b**: селектор объектов — **рисуем сразу** (Hellion + пункты-заглушки планет, неактивные).
- **R3.5b**: дефолты параметров — **по sandbox** (включая существующие — откат к их значениям), **кроме СВЕТА — свет остаётся как есть** (наши оттюненные значения). Масштабы оболочек/геометрия — не материальные параметры, остаются текущие.
- **R3.6a**: вкладка «Система» = Свет (как есть) + Геометрия (масштабы сфер, вращение) + PP + чекбоксы (4+2 оболочки, свет, PP); GodRayIntensity → вкладка Оптика.

## 3. Открытые вопросы

- [x] Раунд 3 — закрыт (R3.1a–R3.6a выше). Frontier пуст — жду подтверждения shared understanding перед стартом.
- [ ] **Переименование плагина** (R2.4) — отложено, детальное обсуждение позже.
- [ ] Niagara-сборка — руками пользователя по ТЗ (после материалов).
- [ ] Подключение `USunParticleEffects` под CME/SolarWind — после появления Niagara-ассетов.

## 4. План работ (этапы)

1. [x] Раунд 3 grilling — закрыт (все решения приняты).
2. [x] **Ядро сборки на лету** в C++: `LoadMat` (чтение `Mat_*.usf`, вырезание `#include` → `IncludeFilePaths` нод), `ReplaceOrWarn`-трансформации return→переменные, конкатенация частей — **`55675ea`**.
3. [x] **Сборки слоёв** — все10 (коммит `55675ea`, паттерны проверены против файлов: ALL OK):
   - [x] Фотосфера = Granulation + Sunspots + LimbDarkening + Blackbody + Debug-ветка + склейка
   - [x] Корона/Хромосфера/Протуберанцы = Mat_* + return-хвост
   - [x] Оптика = GodRays + LensFlare (скоупы, общий sceneColor)
   - [x] Glow, Flare, CME, SolarWind
   - [x] DistanceLOD-prepend (WorldPos-слои), подмена октав FBM (Granulation/Corona/CME)
4. [x] **Генератор/билдеры** (`55675ea`): все9 Build* с полными входами Mat_* + параметры (дефолты sandbox), GenerateAllMaterials=9, IncludeFilePaths в AddCustomNode, GlowMesh+FlareMesh в BuildStar, +4 MID, SetShellScales(6), SetMaterialScalar по всем MID.
5. [x] **Панель MaterialBuilder** — `598a1fe`: дерево (MaterialBuilder > Hellion > [10 слоёв + Система]), селектор объектов с заглушками планет,11 страниц Visibility (индекс переживает F1),2 колонки, слайдер+числовой ввод (общий стейт), дефолты из AddScalarParameter/конфига; **переименование класса/файлов**: UMaterialBuilderPanel, MaterialBuilderPanel.h/.cpp (Start.cpp+Build.cs обновлены; переименование ПЛАГИНА отложено — R2.4).
6. [x] **ТЗ Niagara** — `TZ-Niagara.md` (NS_CME_Particles/M_SunCME + NS_SolarWind/M_SunSolarWind, пресеты ветра, контракт User Params USunParticleEffects, порядок сборки, критерии).
7. [ ] Финальные статические проверки, сборка пользователя, коммиты по блокам.
8. [ ] Отложено: переименование плагина (R2.4), Niagara (руками), USunParticleEffects.

## 5. Карта Mat_* → слои/вкладки

| Файл Mat_*.usf | Вкладка | Статус |
|---|---|---|
| Mat_Granulation + Mat_Sunspots + Mat_LimbDarkening + Mat_BlackbodyColor | Hellion > Фотосфера | замена Surface |
| Mat_Corona | Hellion > Корона | замена |
| Mat_Chromosphere | Hellion > Хромосфера | замена |
| Mat_Prominences | Hellion > Протуберанцы | замена |
| Mat_GodRays + Mat_LensFlare | Hellion > Оптика | замена Optical (取决于 раунд3) |
| Mat_Glow | Hellion > Glow | новый слой (5-я сфера) |
| Mat_Flare | Hellion > Flare | новый слой (сфера 1.001×) |
| Mat_CME | Hellion > CME | новый слой (без меша) |
| Mat_SolarWind | Hellion > SolarWind | новый слой (материал частиц) |
| Mat_DistanceLOD | вставка во все сборки | новый |
| Mat_Debug | Hellion > Debug | новый |

## 6. Ключевые факты (проверено)

- Include-пути в Mat_* сломаны: пишут `/Plugin/RealisticSun/SunNoise.ush`, а лежит `Shaders/Private/SunNoise.ush` → надо `/Plugin/RealisticSun/Private/...` (маппинг `/Plugin/RealisticSun` → `Shaders/`).
- Blend: Surface=Opaque, Corona/Chromo/Prom=Additive, `Opacity=const1.0`, `.w` float4 не читается → `return float4(EmissiveOut, OpacityOut);` безопасен.
- `GenerateAllMaterials` (Start.cpp:61) = editor-only; в shipping материалы сварены.
- Панель: `SetMaterialScalar(FName, V)` + helper `Scalar(TEXT("имя"))`; сейчас17 слайдеров,8 чекбоксов.
- Параметры фотосферы из sandbox (SunMaterialManager): Temperature, GranulationScale/Speed/Contrast/Displacement, SunspotCount/Size/Darkness, PenumbraRatio, FaculaeIntensity, LimbDarkeningStrength, EmissiveIntensity, RotationSpeed, SolarActivity.
- Flare MID (sandbox): FlareColor, FlareIntensity=100, FlarePhase, FlareSize=0.05, FlareRibbonLength=0.15. CME MID: CMEColor, CMEIntensity=25, CMEPhase, CMESpeed=1.
- Слои в sandbox рисуются отдельными UMeshComponent (GlowMeshComponent, FlareMeshComponent); CME-меша нет (Niagara).
- Движок в песочнице не смонтирован; `IncludeFilePaths` custom-ноды — по докам Epic.
