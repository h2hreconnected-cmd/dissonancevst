## Changelog

### 11.12.2026 — FACTORY PRESETS VISIBILITY

- ABOUT: HIDE FACTORY PRESETS [ON/OFF] скрывает заводские пресеты из поиска и избранного, отключает заводские категории. Пользовательские пресеты остаются доступны.
- Локальная настройка сохраняется между запусками и синхронизируется между экземплярами. По умолчанию OFF. Пресеты не удаляются, текущая обработка не сбрасывается.
- Компиляция и QA ожидают подтверждения.

### 11.12.2026 — ABOUT · CREDITS UPDATE

- В ABOUT добавлен единый раздел BETA TESTERS: ДЕЛИКЕЙТ, HNOEA, GOTHSCARE, СТАС YO YO.
- Имена открывают соответствующие профили SoundCloud или Instagram; добавлена кнопка DEVELOPER / SOUNDCLOUD для связи с разработчиком.
- Компоновка ABOUT обновлена без изменения размеров окна, DSP, лицензирования и номера версии.
- Статус: изменения исходников внесены; компиляция и визуальный QA ожидают подтверждения.


### Build 08.4.2 — MODULAR ARCHITECTURE UPDATE

- DE-ESSER DSP и общие DSP-типы вынесены в отдельные файлы; операции хранения пресетов отделены от UI. ROOM CLEAN уже изолирован. Изменение звучания не планируется; CI и QA ожидаются.

### Build 08.4.1 — ACTIVATION HOTFIX

- Нормализация ввода лицензии, отдельные сообщения об ошибках записи и проверки, исправление расположения полей ABOUT. DSP без изменений. CI и QA ожидаются.

### Build 08.4 — FET CHARACTER UPDATE (09.12.2026)

- Отдельный FET-режим с обратной связью, независимыми параметрами Input, Output, Attack, Release, Mix и пятью режимами Ratio. CLEAN сохранён по умолчанию.
- Нелинейная окраска, программно-зависимый Release, плавное переключение CLEAN/FET. Самостоятельный алгоритм, вдохновлённый 1176, не аппаратная эмуляция.
- Oversampling и измерения временных характеристик, гармоник и алиасинга пока не реализованы/не подтверждены. Схема архитектуры будет опубликована после QA.
- Windows VST3 и FL Studio: проверка ожидается. macOS остаётся отдельной веткой.

### Build 08.3.3

### Build 08.3.2 — PRESET UI CLEANUP (09.12.2026)

- Убран дублирующий выпадающий список пресетов из верхней панели. PRESETS остаётся единственной точкой входа в менеджер; внутренний каталог и идентификаторы сохранены.
- Верхние кнопки выровнены по высоте.
- Текущая версия 1.2 ALPHA / BUILD 08.3.2 отображается в интерфейсе, окне активации и ABOUT.
- Номер билда, дата и статус QA обязательны для каждого патча; числовая версия VST3 остаётся 1.2.0.
- Windows VST3: проверка нового интерфейса ожидается.

### Build 08.3.1 — Stage 3 UI / UNDO Hotfix

- BUG-013: увеличен отступ между числовыми полями и подписью DE-ESSER; устранено отображение отрицательного нуля GR.
- BUG-014: добавлено наложение DS на существующий EQ при выборе DE-ESS, включая маркер без сигнала, зону детектора и приближённую кривую GR для Split/Wide.
- UNDO/REDO: история до 100 действий в открытом редакторе, группировка вращения регуляторов и изменений EQ, режимов и загрузки пресетов; Ctrl+Z / Ctrl+Shift+Z при доступном фокусе. Не распространяется на внешнюю автоматизацию, файловые операции и обучение шумового профиля. Ввод с клавиатуры требует отдельной проверки; прокрутка колёсиком подтверждена пользователем.
- Локальные DSP-тесты CTest 2/2; сборка Windows и проверка UI ожидаются.

### Build 08.3 — Stage 3 · DE-ESSER 2.0 / TYPOGRAPHY UPDATE

- ADAPTIVE SIBILANCE ENGINE: полосовой детектор, относительная оценка сибилянтов, адаптивный порог, Split/Wide Band, автоматическое восстановление, мониторинг остатка.
- Три регулятора справа; наложение DS на существующий EQ при открытом модуле. Кривая является приближённой визуализацией GR.
- Segoe UI Bold для кнопок; единицы и округление значений без изменения точности DSP. Логотип и порядок вкладок сохранены.
- Старые ID и диапазоны EssFreq (2–12 kHz), EssRange (0–30 dB) сохранены для автоматизации; EssAttack/EssRelease сохранены, но больше не управляют DSP.
- ROOM CLEAN DSP не изменён. Windows/JUCE и визуальное QA ожидаются.

### Build 08 — Stage 2 CI Hotfix (09.12.2026)

- GitHub Actions Windows x64: Build Release и dsp_tests прошли; room_tests не запущен, поскольку цель отсутствовала в команде сборки. Упаковка VST3 пропущена.
- В .github/workflows/build.yml добавлена цель room_tests в Build Release. CTest по-прежнему проверяет оба теста. DSP и UI не изменены.
- Повторная сборка Windows CI #61 (45ca601) успешна; запуск в FL Studio подтверждён пользователем.

### Build 08.2 — Stage 2 · ADAPTIVE SPECTRAL ENGINE (09.12.2026)
- ROOM CLEAN: автоматическая оценка шума, IMCRA-inspired minimum statistics (не полная реализация IMCRA), мягкая оценка присутствия сигнала, decision-directed Wiener gain, частотное и временное сглаживание.
- ADAPTIVE ANALYSIS ON/OFF: независимый переключатель; OFF замораживает профиль в памяти, LEARN NOISE доступен отдельно. Настройка сохраняется в проекте и пресете; сам спектральный профиль не сериализуется.
- UI: REDUCTION по центру панели, ROOM/LEARN слева, режимы справа, наушники сверху справа. Значение с одним десятичным знаком. Переключатель реализован текстовой кнопкой ON/OFF.
- Результаты тестирования и ограничения приведены в QA / Regression.

### Build 08 — Stage 1 UI Hotfix 2 (09.12.2026)

- ROOM ON/OFF и LEARN NOISE перенесены в левую часть панели, вертикально.
- Значок наушников перенесён в правый верхний угол под GR.
- REDUCTION: явное форматирование значения с одним десятичным знаком и единицей dB.
- DSP не изменён. Windows / FL Studio: повторная проверка ожидается.

### Build 08 — Stage 1 UI Hotfix (09.12.2026)

- ROOM REDUCTION: диапазон параметра 0–24 dB, отображение с одним десятичным знаком. ID сохранён; нормализованная автоматизация старых проектов может изменить масштаб.
- ROOM ON/OFF: динамическая надпись; компактная векторная иконка наушников рядом с LEARN NOISE.
- SOFT / STRONG / EXTREME: вертикально справа; REDUCTION по центру панели.
- ASCII-разделители заголовка спектра, версия BUILD 08 в интерфейсе.
- Windows / FL Studio: повторная проверка ожидается.

### Build 08.1 — Stage 1 · ROOM CLEAN 2.0 (09.12.2026)


- ROOM CLEAN: мягкая спектральная маска, сглаживание соседних частот, ограничение подавления 24 дБ, стартовые значения 6/12/18 дБ. Старый диапазон параметра сохранён для совместимости автоматизации.
- Скрыты Sensitivity, Smoothing, Mix и RESET PROFILE; обучение сбрасывает профиль. Прослушивание удаляемого сигнала обходит остальные DSP-модули. Значок наушников пока текстовый Unicode, требуется проверка отображения Windows.
- Добавлен базовый smoke-тест ROOM CLEAN. Качество звучания, Windows VST3 и FL Studio не проверены.
- SEND, FET и DE-ESSER остаются в плане; исправление SEND не заявлено.

### Build 08 — оставшиеся задачи

#### COMPRESSOR — FET CHARACTER

- Сохранить существующий CLEAN; добавить самостоятельный FET-алгоритм, вдохновлённый 1176, без заявления о точной аппаратной эмуляции.
- FET: Input, Output, Attack, Release, Mix; Ratio 4:1 / 8:1 / 12:1 / 20:1 и ALL BUTTONS. Ориентиры Attack 0,02–0,8 мс, Release 50–1100 мс.
- Проверить feedback-топологию, зависимое от сигнала восстановление, нелинейную компрессию и гармоническую окраску; оценить oversampling, алиасинг и задержку.

#### DE-ESSER

- Переработать детектор сибилянтов и восстановление усиления; рассмотреть Wide Band / Split Band, прослушивание через значок наушников и визуализацию зоны подавления. Конкретные параметры определить после тестов.

#### BUG-009 — SEND

- По сообщению пользователя, плагин работает на основном канале, но не на посыле. Причина не установлена.
- Проверить Audio Send и Sidechain Only в FL Studio, уровни IN/OUT, конфигурацию шин, processBlock(), isBusesLayoutSupported(), mono/stereo, GLOBAL MIX и компенсацию задержки.

### 08.12.2026 — Build 07.2 Patch

Выпуск патча отмечен пользователем. Точный перечень изменений относительно Build 07.2 в доступной документации отсутствует; результаты проверки пока не подтверждены.

### 08.12.2026 — Build 07.2 · Preset Stability Update

Кандидат на тестирование: поиск с количеством совпадений, подтверждение удаления, избранное по идентификатору без звёздочки, проверка дубликатов без учёта регистра, сохранение идентификатора пресета и исходных параметров в проекте, индикатор изменений, дата в ABOUT. DSP и идентификаторы параметров не изменены.

### 08.12.2026 — Build 07.1 · Compilation Hotfix

Исправлен захват SafePointer в асинхронных диалогах импорта и экспорта. Запуск подтверждён пользователем.

### 08.12.2026 — Build 07 · Preset Management Update

Встроенная панель PRESETS: поиск, категории, пользовательские пресеты, избранное, импорт и экспорт `.dspreset`. Файлы хранятся в `%APPDATA%/DISSONANCE/Presets`. Сохраняются параметры APVTS и состояние ROOM CLEAN ON/OFF, но не шумовой профиль или лицензия. DSP не изменён. Запуск в FL Studio подтверждён пользователем; полное QA ожидается.

### 08.12.2026 — Build 06.2 · Room Clean Visual Update

- SIGNATURE SYMBOL — единая геометрия в README, главном окне, ABOUT и активации.
- ABOUT: циклическая цитата справа налево, пауза при наведении.
- ROOM CLEAN: SOFT / STRONG / EXTREME, спектр входа, очищенного сигнала и профиля (первый канал, до остальных эффектов).
- FFT 2048; ручной захват шума; профиль сохраняется при переключении модуля, но не при закрытии проекта.
- Лицензии совместимы с Build 06.1. Ключи не публикуются в README.
- Автоматический захват, сохранение профиля в проекте и новый лимитер остаются в плане.
- Запуск в FL Studio подтверждён; пользовательский тест шумоподавления пройден. Полное QA ожидается.

### 08.12.2026 — Build 06.1 · Restoration Hotfix

- Усиленное подавление шума ROOM CLEAN.
- Запуск в FL Studio подтверждён.

### 08.12.2026 — Build 06 · Studio & Restoration

- Две лицензии и модуль ROOM CLEAN.
- Запуск в FL Studio подтверждён.

### 08.12.2026 — Build 05 Preview · Identity & Precision Update

**Изменения в подготовленном патче**

- Утверждённый логотип Vertical и перенос версии в нижнюю часть окна.
- Минималистичное окно активации с векторным треугольным знаком, цитатой и подтверждением через Enter.
- Русскоязычные подсказки для 27 параметров со значками вопроса рядом с названиями.
- Перенос выбора пресетов ближе к ABOUT.
- Усиление градиента спектра; исправление требует повторной визуальной проверки.
- Индикатор подавления GATE и панель GLOBAL (Input, Output, Mix).
- Сохранение прежнего механизма лицензирования.

**Статус:** по отчёту подготовки патча пройдены 32/32 существующих DSP-конфигураций. Запуск Build 05 в FL Studio подтверждён пользователем; полное QA не подтверждено. Новые типы фильтров, Dynamic EQ, объединённые кнопки модулей и автоматическое форматирование ключа остаются в планах.


### 08.12.2026 — Build 04 Preview · Visual & Precision Update

**Добавлено и изменено в исходниках**

- Значки питания вместо I/O, мягкая подсветка кнопок и регуляторов.
- Шкалы регуляторов и форматирование числовых значений.
- Градиентное заполнение спектра и выделение выбранной полосы EQ.
- Окно активации, проверка 16-символьного ключа и локальное сохранение лицензии.
- Пропуск необработанного сигнала до активации.
- Сохранены шесть модулей и заблокированный ROOM CLEAN.

**Ограничения:** локальная проверка хеша предназначена для ALPHA, не является надёжной коммерческой DRM. Ключ не публикуется в README. Сборка Windows и проверка правильного ключа в FL Studio подтверждены пользователем; отрицательные сценарии активации ещё не проверены.

### 08.12.2026 — Build 03 · Dynamics Update

- Исправлено отображение регуляторов при переключении модулей.
- Добавлены независимый Bypass шести эффектов и плавное переключение обработки.
- Расширены параметры компрессора, гейта, де-эссера, сатурации и лимитера.
- Добавлены индикаторы Gain Reduction; расширены параметры заводских пресетов.
- Лимитер использует управление усилением с регулируемым восстановлением вместо прежнего простого клиппинга.
- Предварительная проверка пользователем в FL Studio успешна; длительное тестирование продолжается.

### 08.12.2026 — Build 02 · Interface & Precision Update

- Интерактивный график EQ, перетаскивание точек и изменение Q колесом мыши.
- Спектр PRE / POST, индикаторы IN / OUT, переключение панелей модулей.
- Фирменные регуляторы, собственное ABOUT, исправление UTF-8.
- Добавлены 60 предварительных заводских пресетов.
- При проверке выявлена пустая панель эффектов и неполное применение пресетов; исправления внесены в Build 03.

### 08.12.2026 — Build 01 · Black Edition

- Переименование TRIADA в DISSONANCE; версия 1.2 ALPHA.
- Чёрно-серая палитра, окно 1240 × 400, кнопка ABOUT.
- Расширение EQ до 24 полос Bell; сохранение прежних идентификаторов параметров.
- Low Latency и блокировка ROOM CLEAN.
- При проверке выявлены недостатки интерфейса и кодировки кириллицы.

### 07–08.12.2026 — 1.1 ALPHA · First Working Build

- Рабочая сборка VST3 через GitHub Actions, установка и запуск в FL Studio.
- Базовая цепочка обработки вокала и сохранение параметров.

### 07.12.2026 — TRIADA 0.1 · Foundation

- Начальный проект C++ / JUCE / CMake, базовые DSP-модули и тесты.
- Подготовка автоматической сборки Windows x64.

## Build 08.4.3 — OPTO CHARACTER UPDATE
- Independent optical dynamics prototype, COMPRESS/LIMIT, gain and mix.
- Compressor GR overlay and five-second UI history. Calibration pending.

## Build 08.4.4 — Spectrum refinement
Frequency interpolation and asymmetric display smoothing, stronger spectrum fill. EQ and dynamics overlays retained. Windows visual QA pending.

## Build 08.4.5 — UI SYNC UPDATE
- Unified tooltip styling and Russian UTF-8 hints across modules.
- ROOM CLEAN reset icon uses the existing reset handler.
- Explicit FET/OPTO suffix handling; existing wordmark and spectrum preserved.
- DSP unchanged. Build and visual QA pending.

## Build 08.4.6 — SPECTRUM CONTROL UPDATE
- Добавлены PRE / POST / BOTH, активный режим подсвечивается; BOTH по умолчанию при открытии редактора.
- Переключатели скрыты в ROOM CLEAN, DYNAMICS и ABOUT. DSP и параметры не изменены.
- Windows CI и визуальная QA ожидаются.

## 08.5 — Precision & Identity (2026-12-12)
- Windows first implementation: ABOUT layout, larger cat, scrolling quote, branding, GATE suspended (legacy parameters retained), expanded EQ graph, adjustable de-esser frequency and Q. Advanced EQ filter types and contextual controls pending. Runtime QA pending.

## 08.5.1 — Precision Hotfix
- EQ contextual controls, seven filter types and per-band bypass; de-esser draggable width handles; ABOUT layout, cat and compact latency display; Room Clean spectrum gradient. Runtime QA pending. Solo, tilt and slope selection pending.

## 13.12.2026 — 08.5.2 / PRECISION EQ UPDATE

Windows CI #117 SUCCESS (`7ff70af`). GATE removed; 24-band EQ with 9 types, 12–48 dB/oct, SOLO, control bar and dB scale; ABOUT layout and cat tooltip; 30 new factory presets (beta QA). SEND PASS confirmed by developer. ROOM CLEAN and compressor character previously confirmed by users; latest EQ runtime QA pending. macOS parity pending.

## 16.12.2026 — Cross-platform release preparation

Windows #118 SUCCESS; macOS #28 SUCCESS after JUCE_WINDOWS platform guard fix. macOS #29 adds native AU validation for Logic Pro; result pending. Release assets planned separately for Windows VST3, macOS VST3 and macOS AU, plus installer and provenance. No DSP changes.

## 27.12.2026 — BETA 1.0 candidate
Five experimental DSP features integrated; seven CTest targets configured. Host QA pending.
