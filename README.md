# DISSONANCE BLACK EDITION — BETA 1.0 macOS

Universal VST3/AU beta candidate. Extract installer ZIP, place BETA-1.0 VST3/AU ZIPs beside the command, close hosts and select format. Validation and DAW QA pending.

<div align="center">

<img src="Assets/Branding/Signature.svg" width="120" alt="DISSONANCE Signature Symbol">

# D I S S O N A N C E

**ADVANCED VOCAL PROCESSOR**

**PRECISION EQ UPDATE**

### 1.2 ALPHA — BUILD 08.5.2 / BLACK EDITION

![Version](https://img.shields.io/badge/VERSION-1.2_ALPHA_BUILD_08.5.2-151515?style=for-the-badge)
![Format](https://img.shields.io/badge/FORMAT-VST3_x64-303030?style=for-the-badge)
![Platform](https://img.shields.io/badge/PLATFORM-macOS_UNIVERSAL-202020?style=for-the-badge)
![Status](https://img.shields.io/badge/STATUS-IN_DEVELOPMENT-505050?style=for-the-badge)

**Разработка: эти разногласия**

07.12.2026 — настоящее время

</div>

---

> **ACTIVE DEVELOPMENT / ALPHA SOFTWARE**
>
> Проект активно разрабатывается. Сборки экспериментальные: возможны ошибки, изменения интерфейса и несовместимость будущих версий. Успешная CI-сборка не означает завершённый звуковой QA.

## Скачать — DOWNLOADS

| Сборка | Загрузка |
|:---|:---|
| Windows · 08.5.2 · CI #117 | [GitHub Actions — Artifacts](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/49085337864) |
| macOS · 08.4.1 Preview · CI #14 | [GitHub Actions — Artifacts](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/48826672802) |

Артефакты CI имеют ограниченный срок хранения. Постоянные релизы будут доступны после публикации в [Releases](https://github.com/h2hreconnected-cmd/dissonancevst/releases).

**Связь / Contact:** [эти разногласия — SoundCloud](https://soundcloud.com/hollalottahash)

## Активация — ACTIVATION

**RU:** Для активации DISSONANCE — BLACK EDITION и получения ключа BETA ROOM CLEAN обращайтесь напрямую к разработчику в личные сообщения на [SoundCloud](https://soundcloud.com/hollalottahash). Ключи выдаются индивидуально.

**EN:** To activate DISSONANCE — BLACK EDITION or obtain a BETA ROOM CLEAN license key, please contact the developer directly via [SoundCloud DMs](https://soundcloud.com/hollalottahash). License keys are issued individually.

**DISSONANCE SERIES:** [BLACK EDITION](https://github.com/h2hreconnected-cmd/dissonancevst) · [WPE](https://github.com/h2hreconnected-cmd/dissonance-wpe)



---

## MODULE DEVELOPMENT STATUS

![Готовность модулей: ROOM CLEAN 95%; PRECISION EQ 90%; COMP CLEAN 100%; COMP FET 100%; DE-ESSER 85%; SATURATION 60%; LIMITER 50%; PRESET MANAGER (TEST) 90%; GLOBAL 90%](Assets/Branding/ModuleProgress.svg)

Предварительная оценка готовности, не процент пройденных тестов. Обновляется после QA.

## О проекте

**DISSONANCE** — локальный вокальный VST3-процессор, разрабатываемый для записи, сведения и творческой обработки голоса. Проект объединяет эквализацию, динамическую обработку и сатурацию в едином интерфейсе 1240 × 400 px с матовой чёрно-серой палитрой.

Основная целевая DAW — FL Studio 26. Проект находится на стадии ALPHA: функциональность и внешний вид продолжают развиваться.

## Платформы

| Платформа | Статус |
|---|---|
| Windows x64 / VST3 | main · Build 08.5.2, CI #117 SUCCESS; runtime QA pending |
| macOS Universal / VST3 + AU | macos-preview · 08.5.2 CI и runtime QA ожидаются |

## Возможности

| Модуль | Текущее состояние |
| :--- | :--- |
| Precision EQ | 24 полосы, 9 типов фильтров, каскады 12–48 dB/oct, SOLO BAND, индивидуальный bypass, PRE / POST / BOTH |
| Compressor | CLEAN / FET / OPTO; пользователь подтвердил характер режимов |
| De-Esser | Frequency / Threshold / Range, регулируемая ширина, Adaptive, Split / Wide, Listen |
| Saturation | Drive, Mix, Output |
| Limiter | Ceiling, Release; без lookahead |
| Bypass | Независимое отключение модулей |
| Presets | 30 новых заводских настроек; Preset Manager (TEST), пользовательские пресеты, избранное; beta QA |
| Low Latency | 0 семплов без ROOM CLEAN; 2048 при включении ROOM CLEAN |
| Activation | Локальная однократная активация; подтверждена в FL Studio в Build 04 |
| ROOM CLEAN | BETA-лицензия; ADAPTIVE SPECTRAL ENGINE, ручное и автоматическое обучение, три режима |
| GLOBAL | Input, Output, Mix |
| AI | Заблокирован |

## Научная и инженерная основа

DSP разработан на основе известных методов обработки сигналов. Выбор алгоритмов определяется сохранением естественного вокала, управляемой динамикой и возможностью локальной обработки в реальном времени.

| Модуль | Метод и причина выбора |
|---|---|
| ROOM CLEAN | STFT, оценка шума на принципах IMCRA и decision-directed Wiener gain: адаптация к фону и мягкое спектральное подавление. Собственная упрощённая реализация. |
| PRECISION EQ | Biquad IIR, каскады Butterworth для срезов, shelf/tilt и отдельный частотный мониторинг SOLO; точность TILT требует измерений. |
| COMPRESSOR | CLEAN — цифровая динамическая обработка; FET — обратная связь и нелинейное окрашивание по принципам 1176LN; OPTO — двухстадийное восстановление и память по принципам LA-2A. Аналоговые модели не являются точными схемотехническими эмуляциями. |
| DE-ESSER | Частотно-селективный детектор и адаптивный порог: подавление сибилянтов с ограничением глубины, Split/Wide. |
| LIMITER / SATURATION | Управление огибающей и нелинейная обработка: контроль динамики и тембра. |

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

## Последнее обновление

### 13.12.2026 — Build 08.5.2 · PRECISION EQ UPDATE

- Windows CI #117 SUCCESS. SOLO BAND, каскады, SLOPE, TILT, новые иконки и шкала dB; runtime QA ожидается.
- GATE удалён из интерфейса и активной обработки; legacy параметры сохранены.
- 30 новых заводских пресетов переданы на beta QA. SEND подтверждён разработчиком.

### 11.12.2026 — FACTORY PRESETS VISIBILITY

- ABOUT: HIDE FACTORY PRESETS [ON/OFF] скрывает заводские пресеты из поиска и избранного, отключает заводские категории. Пользовательские пресеты остаются доступны.
- Локальная настройка сохраняется между запусками и синхронизируется между экземплярами. По умолчанию OFF. Пресеты не удаляются, текущая обработка не сбрасывается.
- Компиляция и QA ожидают подтверждения.

### 11.12.2026 — ABOUT · CREDITS UPDATE

- В ABOUT добавлен единый раздел BETA TESTERS: ДЕЛИКЕЙТ, HNOEA, GOTHSCARE, СТАС YO YO.
- Имена открывают соответствующие профили SoundCloud или Instagram; добавлена кнопка DEVELOPER / SOUNDCLOUD для связи с разработчиком.
- Компоновка ABOUT обновлена без изменения размеров окна, DSP, лицензирования и номера версии.
- Статус: изменения исходников внесены; компиляция и визуальный QA ожидают подтверждения.


**11.12.2026 — Build 08.4.6 · SPECTRUM CONTROL UPDATE**

- Добавлены переключатели PRE / POST / BOTH для отображения входного и выходного спектров.
- BOTH выбран по умолчанию; активный режим подсвечивается.
- Переключение не меняет DSP, параметры EQ или маршрутизацию. Исправления Build 08.4.5 сохранены.

**Статус:** сборка и визуальное тестирование требуют подтверждения.

Полная история обновлений: [CHANGELOG](Docs/CHANGELOG.md).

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

### B E T A · T E S T E R S

**[ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea) · [GOTHSCARE](https://soundcloud.com/huntedmydreams) · [СТАС YO YO](https://instagram.com/yunowaitmepls)**

*Благодарность за участие в тестировании и развитии проекта.*

*Special thanks for testing and supporting the development of DISSONANCE.*

© 2026 РАЗНОГЛАСИЯ

</div>

## macOS Installer — FL Studio / Logic Pro

Extract the installer ZIP, place the selected VST3/AU ZIP beside Install-DISSONANCE.command, close both DAWs and run the script. Select 1 (VST3), 2 (AU), or 3 (both). Confirm local signing and quarantine removal for trusted bundles only. AU validation runs automatically; VST3 architecture and signature are verified, with host scanning required. Log: ~/Desktop/DISSONANCE-08.5.2-install.log. Installer runtime QA pending.
