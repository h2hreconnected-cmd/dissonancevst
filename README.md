<div align="center">

<img src="Assets/Branding/Signature.svg" width="120" alt="DISSONANCE Signature Symbol">

# D I S S O N A N C E

**ADVANCED VOCAL PROCESSOR**

**SONIC CHARACTER UPDATE · FET CHARACTER UPDATE**

### 1.2 ALPHA — BUILD 08.4.1 / BLACK EDITION

![Version](https://img.shields.io/badge/VERSION-1.2_ALPHA_BUILD_08.4.1-151515?style=for-the-badge)
![Format](https://img.shields.io/badge/FORMAT-VST3_x64-303030?style=for-the-badge)
![Platform](https://img.shields.io/badge/PLATFORM-WINDOWS-202020?style=for-the-badge)
![Status](https://img.shields.io/badge/STATUS-IN_DEVELOPMENT-505050?style=for-the-badge)

**Разработка: эти разногласия**

07.12.2026 — настоящее время

</div>

---

## MODULE DEVELOPMENT STATUS

| Модуль | Готовность |
|---|---|
| ROOM CLEAN | `█████████████████░░░` 85% |
| GATE | `██████████░░░░░░░░░░` 50% |
| PRECISION EQ | `███████████████░░░░░` 75% |
| COMP — CLEAN | `███████████████░░░░░` 75% |
| COMP — FET | `████████████░░░░░░░░` 60% |
| DE-ESSER | `█████████████████░░░` 85% |
| SATURATION | `████████████░░░░░░░░` 60% |
| LIMITER | `██████████░░░░░░░░░░` 50% |
| PRESET MANAGER | `██████████████████░░` 90% |
| GLOBAL | `███████████████░░░░░` 75% |

Предварительная оценка готовности, не процент пройденных тестов. Обновляется после QA.

## О проекте

**DISSONANCE** — локальный вокальный VST3-процессор, разрабатываемый для записи, сведения и творческой обработки голоса. Проект объединяет эквализацию, динамическую обработку и сатурацию в едином интерфейсе 1240 × 400 px с матовой чёрно-серой палитрой.

Основная целевая DAW — FL Studio 26. Проект находится на стадии ALPHA: функциональность и внешний вид продолжают развиваться.

## Платформы

| Платформа | Статус |
|---|---|
| Windows x64 / VST3 | main · Build 08.4.1, QA ожидается |
| macOS Universal / VST3 + AU | macos-preview · первый запуск подтверждён |

## Возможности

| Модуль | Текущее состояние |
| :--- | :--- |
| Precision EQ | 24 полосы Bell, интерактивный график, Frequency / Gain / Q, спектр PRE / POST |
| Compressor | CLEAN / FET; FET ожидает QA |
| De-Esser | Frequency / Threshold / Range, Adaptive, Split / Wide, Listen |
| Saturation | Drive, Mix, Output |
| Gate | Threshold, Attack, Release, Range |
| Limiter | Ceiling, Release; без lookahead |
| Bypass | Независимое отключение шести модулей |
| Presets | 60 предварительных заводских настроек всей цепочки; Preset Manager, пользовательские пресеты |
| Low Latency | 0 семплов без ROOM CLEAN; 2048 при включении ROOM CLEAN |
| Activation | Локальная однократная активация; подтверждена в FL Studio в Build 04 |
| ROOM CLEAN | BETA-лицензия; ADAPTIVE SPECTRAL ENGINE, ручное и автоматическое обучение, три режима |
| GLOBAL | Input, Output, Mix |
| AI | Заблокирован |

## Документация

- [HISTORY](Docs/HISTORY.md)
- [CHANGELOG](Docs/CHANGELOG.md)
- [BUG-TRACKER](Docs/BUG-TRACKER.md)
- [QA-REGRESSION](Docs/QA-REGRESSION.md)
- [ROADMAP](Docs/ROADMAP.md)
- [DSP-ARCHITECTURE](Docs/DSP-ARCHITECTURE.md)
- [TECHNICAL-SPECS](Docs/TECHNICAL-SPECS.md)

## Сборка

1. Откройте вкладку **Actions** репозитория.
2. Выберите workflow сборки и дождитесь завершения Windows Release.
3. Скачайте архив из раздела **Artifacts** успешного запуска.
4. Установите VST3 и выполните повторное сканирование плагинов в FL Studio.

Подробности: [GitHub-Build.md](GitHub-Build.md).

---

<div align="center">

## Авторы

**Developer: эти разногласия**

*При поддержке*

**ТЕМНАЯ ТРИАДА · ДЕЛИКЕЙТ · hnoea**

© 2026 РАЗНОГЛАСИЯ

</div>
