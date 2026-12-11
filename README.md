<div align="center">

<img src="Assets/Branding/Signature.svg" width="120" alt="DISSONANCE Signature Symbol">

# D I S S O N A N C E

**ADVANCED VOCAL PROCESSOR**

**SONIC CHARACTER UPDATE · FET CHARACTER UPDATE**

### 1.2 ALPHA — BUILD 08.4.1 / BLACK EDITION

![Version](https://img.shields.io/badge/VERSION-1.2_ALPHA_BUILD_08.4.1-151515?style=for-the-badge)
![Format](https://img.shields.io/badge/FORMAT-VST3_AU_Universal-303030?style=for-the-badge)
![Platform](https://img.shields.io/badge/PLATFORM-macOS-202020?style=for-the-badge)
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
| macOS · 08.4.1 Preview · CI #14 | [GitHub Actions — Artifacts](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/48826672802) |

Артефакты CI имеют ограниченный срок хранения. Постоянные релизы будут доступны после публикации в [Releases](https://github.com/h2hreconnected-cmd/dissonancevst/releases).

**Связь / Contact:** [эти разногласия — SoundCloud](https://soundcloud.com/hollalottahash)

## Активация — ACTIVATION

**RU:** Для активации DISSONANCE — BLACK EDITION и получения ключа BETA ROOM CLEAN обращайтесь напрямую к разработчику в личные сообщения на [SoundCloud](https://soundcloud.com/hollalottahash). Ключи выдаются индивидуально.

**EN:** To activate DISSONANCE — BLACK EDITION or obtain a BETA ROOM CLEAN license key, please contact the developer directly via [SoundCloud DMs](https://soundcloud.com/hollalottahash). License keys are issued individually.

**DISSONANCE SERIES:** [BLACK EDITION](https://github.com/h2hreconnected-cmd/dissonancevst) · [WPE](https://github.com/h2hreconnected-cmd/dissonance-wpe)



---

## MODULE DEVELOPMENT STATUS

![Готовность модулей: ROOM CLEAN 85%; GATE 50%; PRECISION EQ 75%; COMP — CLEAN 75%; COMP — FET 60%; DE-ESSER 85%; SATURATION 60%; LIMITER 50%; PRESET MANAGER 90%; GLOBAL 75%](Assets/Branding/ModuleProgress.svg)

Предварительная оценка готовности, не процент пройденных тестов. Обновляется после QA.

## О проекте

**DISSONANCE** — локальный вокальный VST3-процессор, разрабатываемый для записи, сведения и творческой обработки голоса. Проект объединяет эквализацию, динамическую обработку и сатурацию в едином интерфейсе 1240 × 400 px с матовой чёрно-серой палитрой.

Основная целевая DAW — FL Studio 26. Проект находится на стадии ALPHA: функциональность и внешний вид продолжают развиваться.

## Платформы

| Платформа | Статус |
|---|---|
| Windows x64 / VST3 | main · Build 08.4.1, QA ожидается |
| macOS Universal / VST3 + AU | macos-preview · Build 08.4.1, CI / QA ожидаются |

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

### 11.12.2026 — FACTORY PRESETS VISIBILITY

- ABOUT: HIDE FACTORY PRESETS [ON/OFF] скрывает заводские пресеты из поиска и избранного, отключает заводские категории. Пользовательские пресеты остаются доступны.
- Локальная настройка сохраняется между запусками и синхронизируется между экземплярами. По умолчанию OFF. Пресеты не удаляются, текущая обработка не сбрасывается.
- Компиляция и QA ожидают подтверждения.

### 11.12.2026 — ABOUT · CREDITS UPDATE

- В ABOUT добавлен единый раздел BETA TESTERS: ДЕЛИКЕЙТ, HNOEA, GOTHSCARE, СТАС YO YO.
- Имена открывают соответствующие профили SoundCloud или Instagram; добавлена кнопка DEVELOPER / SOUNDCLOUD для связи с разработчиком.
- Компоновка ABOUT обновлена без изменения размеров окна, DSP, лицензирования и номера версии.
- Статус: изменения исходников внесены; компиляция и визуальный QA ожидают подтверждения.


- [HISTORY](Docs/HISTORY.md)
- [CHANGELOG](Docs/CHANGELOG.md)
- [BUG-TRACKER](Docs/BUG-TRACKER.md)
- [QA-REGRESSION](Docs/QA-REGRESSION.md)
- [ROADMAP](Docs/ROADMAP.md)
- [DSP-ARCHITECTURE](Docs/DSP-ARCHITECTURE.md)
- [TECHNICAL-SPECS](Docs/TECHNICAL-SPECS.md)

## Сборка

1. Откройте вкладку **Actions** репозитория.
2. Выберите workflow сборки и дождитесь завершения macOS Universal.
3. Скачайте архив из раздела **Artifacts** успешного запуска.
4. Распакуйте установщик, поместите его рядом с архивами VST3 и AU и запустите Install-DISSONANCE.command при закрытой FL Studio.

Подробности: [GitHub-Build.md](GitHub-Build.md).

---

<div align="center">

## Авторы

**Developer: эти разногласия**

*При поддержке*

**ТЕМНАЯ ТРИАДА · [ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea)**

### B E T A · T E S T E R S

**[ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea) · [GOTHSCARE](https://soundcloud.com/huntedmydreams) · [СТАС YO YO](https://instagram.com/yunowaitmepls)**

*Благодарность за участие в тестировании и развитии проекта.*

*Special thanks for testing and supporting the development of DISSONANCE.*

© 2026 РАЗНОГЛАСИЯ

</div>
