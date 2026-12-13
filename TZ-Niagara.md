# ТЗ — Niagara для Hellion: NS_CME_Particles и NS_SolarWind

> Составлено: 2026-12-10. Сборка — **руками в редакторе UE5.6** (ассетов в Content нет,
> Content не версионился). Подключение кода (`USunParticleEffects`) — после появления ассетов.
> Источники параметров: sandbox `RealisticSun/` (SunMaterialManager, CME/Wind-хелперы),
> решения R2.1a, материалы Mat_CME / Mat_SolarWind.

---

## 0. Общее

| Система | Материал | Назначение |
|---|---|---|
| **NS_CME_Particles** | `M_SunCME` | Корональный выброс: фронт ударной волны + канат плазмы |
| **NS_SolarWind** | `M_SunSolarWind` | Солнечный ветер: непрерывный поток частиц от звезды |

Материалы **генерируются автоматически** при запуске редактора (`GenerateAllMaterials`,
Start.cpp → `BuildStar`) в `/Game/Materials/Sun/` — назначать их на Renderer системы.
Не «чистить» материал в ассете: параметры MID перезаписываются кодом при старте.

Позиция систем: центр — центр звезды (компонент `USunStarVisual` /
`Hellion` — позже будет `SpawnSystemAttached` на корне звезды).

---

## 1. NS_CME_Particles

### 1.1 Эмиттер (Emitters → Add → Fountain/Static Mesh спрайтовый)

- **Spawn**: burst или rate — см. Mass ниже;lifetime частиц ~10–30 с (за время CME
  фронт успевает разойтись на `FrontRadius`).
- **Округлая оболочка**: частицы спавнятся на сфере радиуса `SunRadius`
  (в песочнице 1000 uu) в узком конусе направления `CMEDirection` (по умолчанию (1,0,0)).

### 1.2 Движение (Particle Update)

| Параметр | Формула / диапазон | Комментарий |
|---|---|---|
| Скорость фронта | **500–2500 uu/s** (рандом на частицу / по классу мощности) | sandbox CME Speed |
| Направление | из центра звезды + разброс **30–120°** (Width) | CMESpread |
| Радиус фронта | `FrontRadius(t) = t · Speed · 0.01` (масштаб sandbox) | учитывает масштаб uu |
| Масса события | **0.5–5** (класс мощности, константа системы) | |
| Число частиц | **Count = Mass × 5000** (2500–25000) | под массу |
| Демпфирование | лёгкое (drag ~0.1) — фронт сохраняет направление | |

### 1.3 Визуал / Renderer

- **Sprite Renderer** (или Mesh Renderer, если нужен объём) → Material = **`M_SunCME`**.
- Blend: Additive (материал уже эмиссивный).
- Размер частиц: растёт с возрастом (Size By Life: ×1 → ×3), базовый ~2–10 uu.
- Опция: два слоя частиц — «фронт» (плотный, яркий) + «канат» (разреженный, вдоль оси).

### 1.4 Параметры MID материала M_SunCME (задаются кодом, для ручной отладки)

| Параметр | Дефолт | Диапазон слайдера (панель MaterialBuilder → CME) |
|---|---|---|
| `CMEColor` | (1, 0.8, 0.5) | векторный (в редакторе) |
| `CMEIntensity` | 25 | 0–100 |
| `CMEPhase` | 0 | 0–1 (анимация фронта) |
| `CMESpeed` | 1 | 0–5 |
| `CMESpread` | 0.5 | 0–3 |
| `ShockFrontIntensity` | 2 | 0–10 |
| `FluxRopeVisibility` | 1 | 0–1 |
| `CMEDirection` | (1,0,0) | векторный |
| `SunRadius` | 1000 | пишет код (не слайдер) |

### 1.5 User Parameters системы (для будущего кода)

- `Mass` (float) — класс мощности;
- `SunRadius` (float) — радиус звезды, uu.

---

## 2. NS_SolarWind

### 2.1 Эмиттер

- Непрерывный **Spawn Rate** (не burst): постоянный поток от поверхности звезды
  во все направления (сфера) или в полусферу поверхности.
- Lifetime: до выхода за дальность (см. пресеты) ~10–40 с.

### 2.2 Пресеты скорости (из sandbox; константы системы или User Params)

| Пресет | Скорость (uu/s) | Плотность (частиц/с) | Примечание |
|---|---|---|---|
| **Default** | 10000 | 450 | «средний» ветер, дальность ~30 AU (в масштабе игры) |
| **Fast** | 8000 | 3 | быстрый, разреженный, ~50 AU |
| **Slow** | 15000 | 300 | медленный, плотный, ~20 AU |

- **Плотность падает как 1/r²** — либо через Size By Life/Alpha By Life (спад),
  либо через Spawn Rate с дистанцией (если эмиттер движется).
- Частицы: маленькие спрайты (0.5–2 uu), медленное мерцание (Alpha волна).

### 2.3 Renderer

- **Sprite Renderer** → Material = **`M_SunSolarWind`** (Additive).
- Параметры MID (для отладки): `ParticleColor` = (1, 0.9, 0.7, 1),
  `Intensity` = 1 (слайдер панели 0–5).

### 2.4 User Parameters системы (контракт USunParticleEffects)

Код уже вызывает (SunParticleEffects.cpp): `SunRadius`, `ActivityLevel`, `Time`,
`WindIntensity` — сделать одноимённые User Parameters в системе (типы float),
чтобы `SetFloatParameter` находил их.

---

## 3. Порядок сборки в редакторе UE5.6

1. **Content Browser** → `/Game/Effects/` (создать).
2. `Add → Niagara System → New system from selected emitter(s)` → шаблон **Fountain**
   → имя **NS_CME_Particles**; повторить для **NS_SolarWind**.
3. В системе: Emitters → Renderer → **Material** → `/Game/Materials/Sun/M_SunCME`
   (соответственно `M_SunSolarWind`).
4. Прописать формулы Spawn/Update из §1.2/§2.2 (Cascade/Niagara Graph).
5. User Parameters (§1.5, §2.4).
6. Сохранить, проверить Preview: система в центре, фронт разлетается от звезды.
7. **Не подключать** к актору — подключение (USunParticleEffects + пути загрузки)
   делает агент отдельным шагом после проверки ассетов.

## 4. Критерии приёмки

- [ ] Обе системы собираются без ошибок, рендерятся назначенными материалами.
- [ ] CME: фронт разлетается от звезды в конусе; при Mass=5 — ~25000 частиц.
- [ ] SolarWind: непрерывный поток; пресеты переключаются (Default/Fast/Slow).
- [ ] User Parameters именованы §1.5/§2.4 (для будущего SetFloatParameter).
- [ ] Ассеты сохранены в `/Game/Effects/`.
