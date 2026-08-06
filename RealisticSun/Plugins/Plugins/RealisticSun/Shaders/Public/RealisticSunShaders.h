// =============================================================================
// RealisticSunShaders.h — Документация всех шейдерных файлов
// =============================================================================
//
// === Общие библиотеки (include headers) ===
//
// SunCommon.ush — Общие функции:
//   - BlackbodyColor(TempKelvin) → float3 sRGB
//   - PlanckRadiance(wavelength_nm, TempK) → float
//   - LimbDarkening(mu, wavelength_nm) → float (Neckel & Labs 1994)
//   - LimbDarkeningSimple(mu) → float (среднее по спектру)
//   - FresnelCustom(Normal, ViewDir, Power, Bias) → float
//   - WorldToSpherical(WorldPos, Center) → float2 UV
//   - Rotate2D(uv, angle) → float2
//   - Remap(value, fromLow, fromHigh, toLow, toHigh) → float
//   - SmoothMin(a, b, k) → float
//   + Физические константы: PI, STEFAN_BOLTZMANN, WIEN, PLANCK_H/C, BOLTZMANN_K
//
// SunNoise.ush — Шумовые функции:
//   - Hash11, Hash21, Hash33 — хеш-функции
//   - SimplexNoise3D(v) → float [-1,1]
//   - FBM(p, octaves, lacunarity, gain) → float
//   - Voronoi3D(p, jitter) → VoronoiResult {dist1, dist2, cell, edge}
//   - CurlNoise3D(p, epsilon) → float3
//   - DomainWarpedNoise(p, warpStrength, time) → float
//
// === Физические шейдеры поверхности ===
//
// SunGranulation.usf  — Voronoi конвективные ячейки + супергрануляция + displacement
// SunSunspots.usf     — Умбра/пенумбра/волокна/umbral dots/факелы
// SunPhotosphere.usf  — Главный композитный шейдер фотосферы
// SunChromosphere.usf — Hα свечение + спикулы (Fresnel rim)
// SunCorona.usf       — K/F-корона + стримеры + магнитные петли + протуберанцы
// SunFlare.usf        — Lens flare post-process
// SunCME.usf          — CME bubble + shock front + flux rope
// SunLimbDarkening.usf — Neckel & Labs 5-параметрическая модель по λ
// SunComposite.usf    — Финальный ACES Filmic tone mapping
//
// === Material Editor Custom HLSL ноды ===
//
// Materials/Mat_Granulation.usf   — Custom HLSL для грануляции
// Materials/Mat_Sunspots.usf      — Custom HLSL для солнечных пятен
// Materials/Mat_LimbDarkening.usf — Custom HLSL для потемнения к краю
// Materials/Mat_BlackbodyColor.usf— Custom HLSL для blackbody цвета
// Materials/Mat_Chromosphere.usf  — Custom HLSL для хромосферы
// Materials/Mat_Corona.usf        — Custom HLSL для короны
// Materials/Mat_Prominences.usf   — Custom HLSL для протуберанцев
// Materials/Mat_Flare.usf         — Custom HLSL для вспышек
// Materials/Mat_CME.usf           — Custom HLSL для CME
// Materials/Mat_SolarWind.usf     — Custom HLSL для частиц солнечного ветра
// Materials/Mat_GodRays.usf       — Post-Process God Rays (radial blur, 64 samples)
// Materials/Mat_LensFlare.usf     — Post-Process Lens Flare (ghosts, halo, starburst, chromatic)
// Materials/Mat_Glow.usf          — Atmospheric glow / scattering
// Materials/Mat_Debug.usf         — Debug visualization (8 modes)
// Materials/Mat_DistanceLOD.usf   — Distance-based LOD для оптимизации
//
// === Использование в Material Editor ===
//
// 1. Custom HLSL Expression → #include "/Plugin/RealisticSun/SunNoise.ush"
// 2. Или скопируйте содержимое Mat_*.usf в Custom HLSL ноду
// 3. MPC (MPC_SunParameters) для глобальной синхронизации параметров
// 4. Material Functions: MF_SunNoise, MF_Voronoi3D, MF_BlackbodyColor, MF_LimbDarkening
//
// === Требования ===
// Shader Model 5+ (SM5), UE 5.6
// Project Settings → Allow Custom HLSL Expressions = ON
// =============================================================================
