<div align="center">

<img src="Assets/Branding/Signature.svg" width="92" alt="">

# D I S S O N A N C E

**ADVANCED VOCAL PROCESSOR**  
BLACK EDITION · BETA 1.0 · PRE-FINAL

[![Windows x64 · VST3](https://img.shields.io/badge/Windows_x64-VST3-c5a36d?style=for-the-badge&labelColor=181818)](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160731051/artifacts/17995299624)
[![macOS Universal · VST3 + AU](https://img.shields.io/badge/macOS_Universal-VST3_+_AU-c5a36d?style=for-the-badge&labelColor=181818)](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160728759/artifacts/17996735874)

[Установка](#установка) · [Первый трек](#первый-трек) · [Пресеты](#пресеты) · [Бета-тест](#бета-тест) · [История версий](Docs/CHANGELOG.md)

</div>

**DISSONANCE** объединяет шумоподавление, эквалайзер, динамическую обработку и сатурацию вокала в одном окне. Слева видно, как меняется сигнал, справа можно настроить выбранный эффект. График **RESPONSE** работает даже на паузе.

## Скачать

| Платформа | Комплект | Проверка сборки |
|---|---|---|
| [Windows x64 · скачать ZIP](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160731051/artifacts/17995299624) | VST3 для FL Studio | [#121](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160731051) · 8/8 тестов |
| [macOS Universal · скачать ZIP](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160728759/artifacts/17996735874) | VST3, AU и установщик для Intel и Apple Silicon | [#35](https://github.com/h2hreconnected-cmd/dissonancevst/actions/runs/52160728759) · 8/8 тестов · AU прошёл `auval` |

Для скачивания из GitHub Actions войдите в GitHub. У архивов ограниченный срок хранения. Опубликованные версии ищите в [Releases](https://github.com/h2hreconnected-cmd/dissonancevst/releases).

> **Предфинальная бета** · 27 декабря 2026  
> Проверка в FL Studio и Logic Pro продолжается. Перед открытием старой сессии сохраните копию проекта.

## Установка

### Windows · FL Studio

1. Закройте FL Studio. Распакуйте архив GitHub, затем вложенный ZIP с плагином.
2. Скопируйте папку `DISSONANCE.vst3` целиком в `C:\Program Files\Common Files\VST3\`.
3. В FL Studio откройте **Options → Manage plugins → Find installed plugins**. Добавьте DISSONANCE в слот микшера.

### macOS · FL Studio и Logic Pro

1. Закройте обе DAW. Распакуйте архив GitHub и вложенный архив **Beta-Installer**.
2. Положите `Install-DISSONANCE.command` рядом с архивами **VST3** и **AU**. Оба архива с плагинами оставьте запакованными.
3. Запустите установщик. Выберите **1** для FL Studio, **2** для Logic Pro, **3** для обоих форматов или **0** для отмены.
4. В FL Studio запустите **Find installed plugins**. В Logic Pro откройте **Plug-in Manager** и при необходимости выполните **Reset & Rescan Selection**.

<details>
<summary>Пути установки, подпись и журнал macOS</summary>

- Целевая система — macOS 11 и новее. Используется локальная подпись ad-hoc без нотарификации Apple.
- VST3 — `~/Library/Audio/Plug-Ins/VST3/`
- AU — `~/Library/Audio/Plug-Ins/Components/`
- Журнал — `~/Desktop/DISSONANCE-BETA-1.0-install.log`

При установке AU скрипт запускает проверку `auval`. Отмена сохраняет уже установленные форматы.

</details>

### Активация

Напишите разработчику в [SoundCloud](https://soundcloud.com/hollalottahash) за персональным ключом **BLACK EDITION** или **BETA ROOM CLEAN**. Введите его при первом запуске. Для смены ключа откройте **ABOUT → LICENSE**.

*For a personal beta key, [message the developer on SoundCloud](https://soundcloud.com/hollalottahash).*

## Первый трек

Поставьте на повтор короткую фразу с тихим началом, громким словом и заметной «с». На ней удобно проверить сразу три вещи.

| Что слышно | Что попробовать | Куда смотреть |
|---|---|---|
| Начало слова теряется | В **COMP → TRANSIENT SHAPER** включите **POWER** и немного поднимите **ATTACK** | В **RESPONSE** сравните начало серой и золотой кривых |
| Громкое слово выпрыгивает из микса | В **COMP → CLEAN** опускайте **THRESHOLD**, затем подстройте **RELEASE** | В **DYNAMICS** проверьте, успевает ли компрессор отпустить сигнал до следующего слова |
| «С» режет слух | В **DE-ESSER** включите **LISTEN**, найдите частоту свиста и выключите прослушивание | В **SPECTRUM** сравните **PRE** и **POST**, затем подберите **RANGE** на слух |

**RESPONSE** показывает вход серым, выход золотым. Отдельный экземпляр движка обрабатывает тестовый сигнал 48 кГц. Так можно настроить эффект даже при включённом обходе. **GLOBAL** показывает цепочку с текущими переключателями и EQ без ROOM CLEAN.

**SPECTRUM** показывает звук проекта. Выберите **BOTH**, чтобы наложить вход и выход. При вращении ручки в режиме спектра или динамики временно появляется **RESPONSE**.

### Ещё четыре инструмента

- **ROOM CLEAN** · Найдите паузу с фоновым шумом и используйте **LEARN NOISE**. Линия **REDUCTION** показывает заданное ослабление. Модуль доступен с ключом BETA ROOM CLEAN.
- **PRECISION EQ** · 24 полосы. Перетаскивайте точку по частоте и усилению, колесом меняйте Q. **SOLO** помогает услышать выбранную полосу.
- **SATURATION** · Сравните LEGACY, TUBE, TAPE, TRANS, SOFT, HARD и DM при одинаковой громкости. **HARMONIC BALANCE** доступен в TUBE, TAPE, TRANS, SOFT и DM.
- **LIMITER** · Выберите LEGACY или TRUE PEAK. В режиме TRUE PEAK ограничитель работает после глобального MIX. Алгоритм пока не сертифицирован по BS.1770.

**DM** означает Dissonance Mode. В компрессоре это автоматическая обработка динамики, в сатурации — адаптивная окраска сигнала.

## Пресеты

Откройте **PRESETS** на всё окно. Слева выберите категорию, в центре найдите пресет по имени и загрузите двойным щелчком или **Enter**. Справа видно имя загруженного пресета. Звёздочка рядом с именем означает, что настройки изменились.

- **SAVE AS** сохраняет копию под новым именем. **SAVE** обновляет пользовательский пресет.
- **FAVORITE** добавляет загруженный пресет в избранное или убирает его оттуда.
- **ABOUT → SETTINGS** позволяет скрыть 30 заводских пресетов. Пользовательская библиотека останется на месте.
- **Esc** закрывает библиотеку.

## Бета-тест

- [ ] Открыть копию старого проекта и сверить настройки и автоматизацию.
- [ ] Покрутить ручки на паузе и при воспроизведении. Проверить возврат к спектру.
- [ ] Переключить CLEAN, FET, OPTO и DM. Проверить независимое включение TRANSIENT SHAPER.
- [ ] Сохранить свой пресет, перезапустить DAW и загрузить его снова.
- [ ] Открыть несколько экземпляров плагина и по очереди закрыть их окна.

[Сообщить об ошибке](https://github.com/h2hreconnected-cmd/dissonancevst/issues) · Укажите номер сборки, ОС, DAW, формат плагина, частоту дискретизации и размер буфера. Опишите, что нажали, чего ожидали и что произошло. Ключ активации на скриншоте закройте.

## Под капотом

<details>
<summary>Маршрут сигнала и алгоритмы</summary>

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

| Технология | Реализация |
|---|---|
| [HARMONIC ENGINE](Docs/HARMONIC-ENGINE.md) | Адаптивный waveshaping, ADAA, DC blocker |
| [DISSONANCE MODE](Docs/DISSONANCE-MODE.md) | Однокнопочный компрессор FAST / BODY / SLOW, гармоники, ограниченная компенсация уровня |
| [SATURATION 2.0](Docs/SATURATION-2.md) | LEGACY, TUBE, TAPE, TRANSISTOR, SOFT CLIP, HARD CLIP, DISSONANCE; Harmonic Balance |
| [TRANSIENT SHAPER](Docs/TRANSIENT-SHAPER.md) | ATTACK / SUSTAIN / MIX, независимое включение |
| [TRUE PEAK LIMITER](Docs/TRUE-PEAK-LIMITER.md) | 4-фазная FIR интерполяция, консервативное ограничение без lookahead |

Все пять разработок требуют измерений и прослушивания. TUBE/TAPE — математические модели, не точные эмуляции. True Peak не сертифицирован по BS.1770. Auto Gain не является LUFS-нормализацией.

</details>

<details>
<summary>Сборка и тесты для разработчиков</summary>

Внутренняя версия **1.3.0** сохраняет последовательность обновлений после 1.2.0. Ветка Windows — `development/harmonic-engine`, ветка macOS — `macos-preview`.

Windows: Visual Studio 2022 x64. macOS: Xcode, Universal x86_64/arm64. JUCE 8.0.6, CMake 3.22+.

Для запуска восьми тестовых программ без сборки плагина выполните\n\n```sh
cmake -S . -B build-dsp -DTRIADA_DSP_ONLY=ON
cmake --build build-dsp --config Release
ctest --test-dir build-dsp -C Release --output-on-failure
```

</details>

<details>
<summary>Документация и инженерные источники</summary>

- [HISTORY](Docs/HISTORY.md)
- [CHANGELOG](Docs/CHANGELOG.md)
- [BUG-TRACKER](Docs/BUG-TRACKER.md)
- [QA-REGRESSION](Docs/QA-REGRESSION.md)
- [ROADMAP](Docs/ROADMAP.md)
- [DSP-ARCHITECTURE](Docs/DSP-ARCHITECTURE.md)
- [TECHNICAL-SPECS](Docs/TECHNICAL-SPECS.md)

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

</details>

---

<div align="center">

**DISSONANCE · эти разногласия**

Спасибо за тестирование  
**[ДЕЛИКЕЙТ](https://soundcloud.com/ecchisoulja) · [HNOEA](https://soundcloud.com/hnoea) · [GOTHSCARE](https://soundcloud.com/huntedmydreams)**

[BLACK EDITION](https://github.com/h2hreconnected-cmd/dissonancevst) · [WPE](https://github.com/h2hreconnected-cmd/dissonance-wpe) · [SoundCloud](https://soundcloud.com/hollalottahash)

© 2026 РАЗНОГЛАСИЯ

</div>
