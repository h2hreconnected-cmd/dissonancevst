## QA / Regression

### 27.12.2026 — BETA 1.0 перед сборкой

**Локально проверено** на Linux с g++ и C++17, прямой запуск тестовых программ без JUCE.

- [x] Engine, RoomClean, HarmonicEngine, DissonanceCompressor, SaturationEngine, TransientShaper, TruePeakLimiter.
- [x] PreviewResponseTests — 61 проверка изменения результата на тестовом сигнале, в том числе OPTO MIX и LIMIT с импульсом выше порога.
- [x] Повторный запуск с AddressSanitizer и UndefinedBehaviorSanitizer. LeakSanitizer отключён из-за ограничения ptrace. Утечки не проверялись.
- [x] Проверка PreviewResponseTests с -Wall -Wextra -Wpedantic -Werror.

**До выпуска** выполнить после сборки. Изменение массива отсчётов не гарантирует визуальной различимости каждой настройки.

- [ ] Windows VST3 в FL Studio, macOS Universal VST3 в FL Studio и AU в Logic Pro. Проверить установку, сканирование и auval.
- [ ] Загрузить старый проект, проверить состояние, автоматизацию, undo/redo и сохранение при повторном открытии.
- [ ] На паузе и при воспроизведении проверить каждый регулятор, смену пресета и возврат из временного RESPONSE. Измерить частоту кадров, CPU и задержку интерфейса.
- [ ] Проверить переключения COMP и POWER, режимы сатурации и лимитера, SPECTRUM, EQ SOLO, ROOM CLEAN и DE-ESSER LISTEN.
- [ ] Проверить фильтры, пустой поиск, двойной щелчок, Enter, Esc, импорт, экспорт, сохранение, переименование, удаление и избранное.
- [ ] Проверить все вкладки ABOUT, отмену смены ключа и сохранение настройки скрытия пресетов.
- [ ] Повторно открывать и закрывать редактор во время автоматизации, проверить несколько экземпляров, выгрузку и утечки.

### Build 08.4.1

- [ ] Windows CI и запуск.
- [ ] Активация с разделителями и без них; обычные лицензии; перезапуск.
- [ ] Неверный ключ, ошибки записи и расположение полей ABOUT.
- [ ] Регрессия FET / CLEAN.

### QA — Build 08.4

- [x] Локальные DSP-тесты: FET, конечность сигнала, стереосвязь, подавление, сухой Mix; регрессия EngineTests и RoomCleanTests.
- [ ] Windows CI и запуск FL Studio.
- [ ] Все Ratio, ALL BUTTONS, реальный вокал, Attack/Release, GR, переключение без щелчков, старые проекты и пресеты, UNDO/REDO.
- [ ] Измерить кривые, гармоники, алиасинг, CPU и задержку.
- [ ] Oversampling: отдельная реализация и проверка.

Для каждого нового macOS-билда обязателен установщик соответствующей версии.

### QA — Build 04 Preview (08.12.2026)

| Результат | Количество |
| :--- | ---: |
| Успешно | 37 |
| Ошибка | 1 |
| Не проверено | 34 |
| Всего | 72 |

Проверено 38 из 72 пунктов (52,8%). Ошибка: градиент спектра не отображается должным образом. Работа GATE вызывает сомнения, но неисправность ещё не подтверждена. Все 34 непроверенных пункта переносятся в следующий цикл; изменённые компоненты подлежат повторной проверке. Надпись 0 samples DSP подтверждена визуально, фактическая задержка ещё не измерена.

### Регрессионные проверки

- EngineTests: 32 конфигурации пройдены локально (g++ C++17).
- Windows / JUCE / FL Studio: не проверены для 07.2.
- Проверить поиск, удаление и отмену, избранное после перезапуска, дубликаты, импорт/экспорт, восстановление заводского и пользовательского пресета с ручными изменениями, независимость экземпляров, старые проекты, лицензию, все DSP-модули и ROOM CLEAN.

### Build 07.2 Patch — согласованный чек-лист
- [ ] Запуск в FL Studio.
- [ ] Открытие и закрытие PRESET MANAGER.
- [ ] Проверка исправления SafePointer.
- [ ] Создание, сохранение и загрузка пользовательских пресетов.
- [ ] Проверка сохранения пресетов после перезапуска.
- [ ] Проверка ROOM CLEAN и стабильности плагина.

### Build 08 — проверка ожидается

- [ ] Воспроизвести BUG-009 и проверить обычный посыл, основной канал и параллельную обработку.
- [ ] Проверить ROOM ON/OFF, обучение, повторное обучение, прослушивание остатка и REDUCTION во всех режимах.
- [ ] Сравнить старый и новый шумодав на одинаковом вокале и шуме; проверить грануляцию, сохранение согласных и гармоник, тишину и переключение режимов.
- [ ] Проверить CLEAN/FET, все Ratio, ALL BUTTONS, Attack/Release, Mix, гармоники, алиасинг и задержку.
- [ ] Проверить DE-ESSER на сибилянтах и обычных согласных, режимы и LISTEN при реализации.
- [ ] Проверить mono/stereo, разные частоты дискретизации, размеры блока, несколько экземпляров, старые проекты, пресеты, автоматизацию и лицензии.
- [ ] Собрать Windows VST3, проверить FL Studio 26 и провести пользовательское тестирование с ТЕМНАЯ ТРИАДА.
- [ ] Обновить статусы, технические характеристики и CHANGELOG по фактическим результатам.
- [ ] Проверить независимый ADAPTIVE ON/OFF, заморозку профиля, сохранение настройки и соответствие интерфейса концепту.

### Локальные результаты Build 08 Stage 2

- 32 конфигурации EngineTests, ROOM CLEAN smoke test, синтетический белый шум (около 7.1 dB при REDUCTION 12 dB), заморозка профиля — пройдены локально. Windows/JUCE/VST3 и FL Studio, реальный вокал, грануляция, переключение и сохранение — ожидают проверки. BUG-009 SEND не исправлялся.
- Windows CI: Build Release и dsp_tests прошли; room_tests не запущен. Повторный запуск CI #61 успешен; пользователь подтвердил работу ROOM CLEAN и адаптива в FL Studio.

### Stage 3 QA

- [x] Прокрутка регуляторов колёсиком.
- [x] Отображение статуса лицензии.
- [ ] Preset UI Cleanup: проверить открытие PRESETS, загрузку заводских и пользовательских пресетов, UNDO/REDO после загрузки.

- [x] UI Hotfix: BUG-013/014, визуализация DE-ESS, UNDO/REDO, горячие клавиши и отсутствие наложений — по пользовательскому чек-листу.
- [ ] Дополнительно проверить предел истории и ручной ввод значений.
- [ ] Проверить отображение BUILD 08.3.2 в интерфейсе и ABOUT.

- Локально: EngineTests (32 конфигурации и синтетические проверки DE-ESSER), room_tests.
- [ ] Windows VST3, реальный вокал, Split/Wide, адаптив, наушники, отображение и ввод значений, старые пресеты.

### Build 08.4.2

- [ ] CI / DSP tests.
- [ ] DE-ESSER Split / Wide / Adaptive / Listen.
- [ ] Preset save / load / import / export / favorites / undo.
- [ ] ROOM CLEAN and CLEAN / FET regression.

## Build 08.4.3
- [ ] Windows build and FL Studio launch
- [ ] CLEAN/FET legacy projects and presets
- [ ] OPTO attack, short/long release, stereo, mix, modes
- [ ] GR spectrum overlay and dynamics history
- [ ] Undo/redo and preset roundtrip

## Build 08.4.4
Pending: Windows build, FL Studio launch, PRE/POST spectrum, EQ nodes, DE-ESS overlay, COMP spectrum/dynamics, ROOM CLEAN regression.

## Build 08.4.5 — UI SYNC UPDATE
- [ ] Windows build and FL Studio launch
- [ ] Russian tooltips across GATE / EQ / CLEAN / FET / OPTO / DE-ESS / SATURATION / LIMITER / GLOBAL / ROOM CLEAN
- [ ] Tooltip contrast and clipping, including HNOEA theme
- [ ] ROOM CLEAN reset icon and existing reset behavior
- [ ] Numeric display and text entry: %, dB, Hz/kHz, ms/us, ratio and Q
- [ ] Wordmark, spectrum, preset roundtrip, latency and audio regression

## Build 08.4.6 — Spectrum control QA (NOT TESTED)
- PRE показывает только входной спектр; POST только выходной; BOTH оба.
- BOTH по умолчанию при открытии редактора, активная кнопка подсвечена.
- Переключатели не перекрывают заголовки и скрываются в ROOM CLEAN, DYNAMICS, ABOUT и до активации.
- EQ drag/Q, звук и пресеты не изменяются при переключении.
- Проверить кириллицу подсказок и возврат из DYNAMICS.

## User QA — 08.4.6 (2026-12-12)
- PASS (subjective): ROOM CLEAN (all beta testers), EQ basic controls, CLEAN/FET/OPTO character, saturation, limiter. PRE/POST/BOTH visible.
- GATE: threshold and attack initially PASS; release, GR, bypass untested; later reported ineffective, suspended by user decision.
- ABOUT layout and static quote reported; de-esser range/width enhancement requested.
- 08.5 changes require fresh runtime QA; no laboratory measurements claimed.

## 13.12.2026 — 08.5.2 / PRECISION EQ UPDATE

Windows CI #117 SUCCESS (`7ff70af`). GATE removed; 24-band EQ with 9 types, 12–48 dB/oct, SOLO, control bar and dB scale; ABOUT layout and cat tooltip; 30 new factory presets (beta QA). SEND PASS confirmed by developer. ROOM CLEAN and compressor character previously confirmed by users; latest EQ runtime QA pending. macOS parity pending.

## macOS / Logic Pro compatibility audit

Build #27: Clang rejected JUCE_WINDOWS as a C++ expression in two licensing checks. Build #28: platform guard fixed, CI SUCCESS. Source audit: platform macros in Processor and Editor; matching mono/stereo layouts supported. Added native auval gate for aufx Tv01 Tria; result pending. Logic Pro runtime, automation, state recall, latency compensation and Intel runtime remain unverified. No DSP or licensing policy changes in validation update.
