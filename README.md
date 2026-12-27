<div align="center">

<img src="Assets/Branding/Signature.svg" width="120" alt="DISSONANCE Signature Symbol">

# D I S S O N A N C E

**ADVANCED VOCAL PROCESSOR**

### BETA 1.0 / BLACK EDITION

**BETA 1.0 · Предварительная версия интерфейса**

![Version](https://img.shields.io/badge/VERSION-BETA_1.0-151515?style=for-the-badge)
![Format](https://img.shields.io/badge/FORMAT-VST3%20%2F%20AU-303030?style=for-the-badge)
![Platform](https://img.shields.io/badge/PLATFORM-WINDOWS%20%2F%20macOS-202020?style=for-the-badge)
![Status](https://img.shields.io/badge/STATUS-BETA_CANDIDATE-505050?style=for-the-badge)

**Разработка: эти разногласия**

07.12.2026 — настоящее время

</div>

---

> **ACTIVE DEVELOPMENT / BETA CANDIDATE**
>
> BETA 1.0 — экспериментальное обновление. Исходники интегрированы; успешная компиляция, DSP QA и проверка в DAW необходимы до публикации. Внутренняя версия плагина 1.3.0 сохраняет последовательность обновлений после 1.2.0.

## О проекте / About

DISSONANCE — локальный вокальный процессор для записи, сведения и творческой обработки голоса. Эквализация, динамика, спектральное подавление шума и гармоническое окрашивание объединены в одном интерфейсе. C++17 / JUCE, mono/stereo. Целевые DAW: FL Studio 26 и Logic Pro.

## Скачать / Downloads

Следующие ссылки относятся к предыдущей итерации. Новый интерфейс пока доступен только в исходниках.

| Платформа | BETA 1.0 — CI |
|---|---|
| Windows x64 / VST3 | [Build #120](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52149431890) |
| macOS Universal / VST3 + AU + Installer | [Build #34](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52149477085) |

Ссылки ведут на запуски CI, а не гарантированно готовые архивы. Скачивайте артефакты только успешных запусков. Постоянные релизы: [Releases](https://github.com/h2hreconnected-cmd/dissonancevst/releases). BETA 1.0 ещё не объявлена опубликованным релизом.

## Что нового / What's new

### Как настроить обработку

- **RESPONSE** показывает реакцию эффекта на тестовый сигнал 48 кГц даже на паузе. Серый график показывает вход, золотой показывает выход. При вращении ручки из SPECTRUM или DYNAMICS предпросмотр появляется временно. Кнопка RESPONSE оставляет его открытым.
- Для COMP, TRANSIENT SHAPER, DE-ESSER, SATURATION и LIMITER моделируется выбранный эффект отдельно, даже при его обходе. GLOBAL показывает цепочку с текущими переключателями и EQ без ROOM CLEAN. Для звука самого проекта откройте SPECTRUM и выберите PRE, POST или BOTH.
- В EQ перетаскивайте точку частоты и усиления, колесом меняйте Q. В ROOM CLEAN линия REDUCTION показывает заданное ослабление. Реальное подавление зависит от сигнала и профиля шума.
- В COMP кнопка TRANSIENT SHAPER открывает панель. POWER включает обработку транзиентов независимо от выбора компрессора. DM означает Dissonance Mode. В SATURATION доступны семь кнопок. Harmonic Balance работает в TUBE, TAPE, TRANS, SOFT и DM.
- **PRESETS** открывает библиотеку на всё окно. Выберите категорию, введите часть названия и загрузите пресет двойным щелчком или Enter. Справа указано имя загруженного пресета. SAVE AS создаёт копию, FAVORITE меняет избранное для загруженного пресета. Esc закрывает библиотеку.
- В ABOUT откройте LICENSE для смены ключа или SETTINGS для скрытия заводских пресетов. Пользовательские пресеты останутся видны.

### Движок обработки

| Технология | Реализация |
|---|---|
| [HARMONIC ENGINE](Docs/HARMONIC-ENGINE.md) | Адаптивный waveshaping, ADAA, DC blocker |
| [DISSONANCE MODE](Docs/DISSONANCE-MODE.md) | Однокнопочный компрессор FAST / BODY / SLOW, гармоники, ограниченная компенсация уровня |
| [SATURATION 2.0](Docs/SATURATION-2.md) | LEGACY, TUBE, TAPE, TRANSISTOR, SOFT CLIP, HARD CLIP, DISSONANCE; Harmonic Balance |
| [TRANSIENT SHAPER](Docs/TRANSIENT-SHAPER.md) | ATTACK / SUSTAIN / MIX, независимое включение |
| [TRUE PEAK LIMITER](Docs/TRUE-PEAK-LIMITER.md) | 4-фазная FIR интерполяция, консервативное ограничение без lookahead |

Все пять разработок требуют измерений и прослушивания. TUBE/TAPE — математические модели, не точные эмуляции. True Peak не сертифицирован по BS.1770. Auto Gain не является LUFS-нормализацией.

## MODULE DEVELOPMENT STATUS

| Модуль | Статус BETA 1.0 |
|---|---|
| ROOM CLEAN | Ранее проверен тестерами; регрессия ожидается |
| PRECISION EQ | 24 полосы, 9 типов, 12–48 dB/oct, SOLO, PRE/POST/BOTH |
| COMPRESSOR | CLEAN / FET / OPTO + экспериментальный DISSONANCE |
| DE-ESSER | Frequency / Threshold / Range, Adaptive, Split/Wide, Listen |
| TRANSIENT SHAPER | Новый код; QA ожидается |
| SATURATION 2.0 | Новый код; QA ожидается |
| LIMITER | LEGACY / TRUE PEAK; QA ожидается |
| PRESET LIBRARY | 30 заводских пресетов, пользовательские пресеты и избранное |
| GLOBAL | Input / Output / Mix; LOW LATENCY |
| AI | Не активирован |

Новые режимы по умолчанию не заменяют legacy-обработку. Совместимость старых проектов необходимо подтвердить тестами. Проценты готовности ALPHA не переносятся автоматически на BETA.

## DSP signal flow

```mermaid
flowchart TD
 A[INPUT] --> B[ROOM CLEAN]
 B --> C[PRECISION EQ]
 C --> D[TRANSIENT SHAPER]
 D --> E[COMPRESSOR]
 E --> F[DE-ESSER]
 F --> G[SATURATION 2.0]
 G --> H[GLOBAL MIX]
 H --> I[TRUE PEAK]
 I --> J[OUTPUT]
```

Схема показывает основной тракт с включённым TRUE PEAK; LEGACY limiter расположен до глобального MIX. Режимы прослушивания имеют отдельную маршрутизацию. Новые алгоритмы не добавляют целочисленной задержки по архитектуре; фактическая задержка и фазовый отклик требуют QA. ROOM CLEAN может добавлять задержку.

## Установка / Installation

### Windows x64 — FL Studio

1. Скачайте успешный Windows artifact и распакуйте ZIP.
2. Закройте DAW. Скопируйте полный пакет DISSONANCE.vst3 в `C:\Program Files\Common Files\VST3\`.
3. FL Studio → Manage plugins → Find installed plugins.
4. Откройте DISSONANCE и активируйте при необходимости.

### macOS Universal — FL Studio / Logic Pro

Требуется macOS 11+ (целевой deployment target), Intel или Apple Silicon.

1. Для FL Studio скачайте VST3, для Logic Pro — AU. Добавьте Beta-Installer ZIP из того же успешного запуска.
2. Распакуйте installer, оставьте ZIP выбранных форматов рядом с Install-DISSONANCE.command.
3. Закройте FL Studio и Logic Pro, запустите installer.
4. Выберите 1 — VST3, 2 — AU, 3 — BOTH, 0 — CANCEL.
5. Подтвердите установку доверенных пакетов. Инсталлер проверяет архитектуры, локальную подпись и выполняет AU validation.
6. Повторно просканируйте плагины в FL Studio или Logic Pro Plug-in Manager.

Пути: `~/Library/Audio/Plug-Ins/VST3/` и `~/Library/Audio/Plug-Ins/Components/`. Лог: `~/Desktop/DISSONANCE-BETA-1.0-install.log`. Подпись ad-hoc, без нотарификации Apple. Отмена не удаляет уже завершённые установки других форматов. Runtime QA инсталлера ожидается.

## Активация / Activation

**RU:** Ключи BLACK EDITION и BETA ROOM CLEAN выдаются индивидуально разработчиком через [SoundCloud DM](https://soundcloud.com/hollalottahash).

**EN:** Contact the developer via [SoundCloud DMs](https://soundcloud.com/hollalottahash) for individual BLACK EDITION and BETA ROOM CLEAN license keys.

**DISSONANCE SERIES:** [BLACK EDITION](https://github.com/h2hreconnected-cmd/dissonancevst) · [WPE](https://github.com/h2hreconnected-cmd/dissonance-wpe)

## Engineering / QA

В CTest зарегистрированы восемь тестовых программ, включая 61 проверку графиков PreviewResponse. CI проверяет сборку и упаковку; macOS дополнительно проверяет AU. Отдельно необходимы DAW QA, измерения алиасинга, задержки, CPU, переключения режимов и миграция пресетов.

**Основные референсы для проверки и развития:**

- [Cohen, 2003 — Improved Minima Controlled Recursive Averaging](https://doi.org/10.1109/TSA.2003.811544).
- [Martin, 2001 — Noise Power Spectral Density Estimation Based on Optimal Smoothing and Minimum Statistics](https://doi.org/10.1109/89.928915).
- [Giannoulis, Massberg, Reiss, 2012 — Digital Dynamic Range Compressor Design](https://doi.org/10.17743/jaes.2012.0013).
- [Audio EQ Cookbook — biquad filters](https://www.w3.org/TR/audio-eq-cookbook/).
- [Universal Audio](https://www.uaudio.com/) — инженерные референсы 1176LN и LA-2A.

- [Ephraim & Malah, 1984 — MMSE spectral amplitude estimation](https://doi.org/10.1109/TASSP.1984.1164453).
- [Boll, 1979 — Spectral subtraction](https://doi.org/10.1109/TASSP.1979.1163209).
- [Julius O. Smith — Introduction to Digital Filters](https://ccrma.stanford.edu/~jos/filters/).
- [JUCE documentation](https://docs.juce.com/).

Референсы описывают принципы, а не доказывают качество конкретной реализации. Калибровка, измерения и QA ведутся отдельно: [DSP Architecture](Docs/DSP-ARCHITECTURE.md), [QA](Docs/QA-REGRESSION.md).


## Документация

- [HISTORY](Docs/HISTORY.md)
- [CHANGELOG](Docs/CHANGELOG.md)
- [BUG-TRACKER](Docs/BUG-TRACKER.md)
- [QA-REGRESSION](Docs/QA-REGRESSION.md)
- [ROADMAP](Docs/ROADMAP.md)
- [DSP-ARCHITECTURE](Docs/DSP-ARCHITECTURE.md)
- [TECHNICAL-SPECS](Docs/TECHNICAL-SPECS.md)

## Сборка / Build

Windows: Visual Studio 2022 x64. macOS: Xcode, Universal x86_64/arm64. JUCE 8.0.6, CMake 3.22+.

```sh
cmake -S . -B build-dsp -DTRIADA_DSP_ONLY=ON
cmake --build build-dsp --config Release
ctest --test-dir build-dsp -C Release --output-on-failure
```

История ALPHA сохранена в CHANGELOG и Git.

---

<div align="center">

## Авторы

**Developer: эти разногласия**

### B E T A · T E S T E R S

**[ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea) · [GOTHSCARE](https://soundcloud.com/huntedmydreams)**

*Благодарность за участие в тестировании и развитии проекта.*

*Special thanks for testing and supporting the development of DISSONANCE.*

© 2026 РАЗНОГЛАСИЯ

</div>
