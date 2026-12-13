## История разработки

| Дата | Версия | Название обновления | Статус |
| :--- | :--- | :--- | :--- |
| 07.12.2026 | TRIADA 0.1 | Foundation | Первоначальный прототип |
| 07–08.12.2026 | 1.1 ALPHA | First Working Build | Запуск в FL Studio подтверждён |
| 08.12.2026 | 1.2 ALPHA / Build 01 | Black Edition | Запуск в FL Studio подтверждён |
| 08.12.2026 | 1.2 ALPHA / Build 02 | Interface & Precision Update | Запуск в FL Studio подтверждён |
| 08.12.2026 | 1.2 ALPHA / Build 03 | Dynamics Update | Предварительная проверка в FL Studio, запуск в FL Studio подтверждён |
| 08.12.2026 | 1.2 ALPHA / Build 04 Preview | Visual & Precision Update | CI подтверждён; частичное QA, запуск в FL Studio подтверждён |
| 08.12.2026 | 1.2 ALPHA / Build 05 Preview | Identity & Precision Update | Патч подготовлен Windows / запуск в FL Studio подтверждён |
| 08.12.2026 | Build 06 | Studio & Restoration | Две лицензии, ROOM CLEAN, запуск в FL Studio подтверждён |
| 08.12.2026 | Build 06.1 | Restoration Hotfix | Усиленное подавление, запуск в FL Studio подтверждён |
| 08.12.2026 | Build 06.2 | Room Clean Visual Update | Пользовательский тест шумоподавления пройден, запуск в FL Studio подтверждён |
| 08.12.2026 | Build 07 | Preset Management Update | Preset Manager, запуск в FL Studio подтверждён |
| 08.12.2026 | Build 07.1 | Compilation Hotfix | Запуск в FL Studio подтверждён пользователем |
| 08.12.2026 | Build 07.2 | Preset Stability Update | QA ожидается |
| 08.12.2026 | Build 07.2 Patch | Patch | Чек-лист согласован; QA ожидается |
| 09.12.2026 | Build 08 | Sonic Character Update | В разработке |
| 09.12.2026 | Build 08.1 (Stage 1) | ROOM CLEAN 2.0 | Исходники готовы |
| 09.12.2026 | Build 08 UI Hotfix | Interface Correction | QA ожидается |
| 09.12.2026 | Build 08 UI Hotfix 2 | Layout Correction | QA ожидается |
| 09.12.2026 | Build 08.2 (Stage 2) | Adaptive Spectral Engine | Пользовательское тестирование пройдено, запуск в FL Studio подтверждён |
| 09.12.2026 | Build 08 Stage 2 CI Hotfix | Compilation Hotfix | Windows CI #61 пройден |
| 09.12.2026 | Build 08.3 (Stage 3) | DE-ESSER 2.0 / Typography Update | Локальные DSP-тесты пройдены; Windows QA ожидается |
| 09.12.2026 | Build 08.3.1 | UI / UNDO Hotfix | Пользовательский чек-лист пройден |
| 09.12.2026 | Build 08.3.2 | Preset UI Cleanup | Windows QA ожидается |
|  | Build 08.3.3 |  |  |
| 09.12.2026 | Build 08.4 | FET Character Update | Локальные DSP-тесты; Windows QA ожидается |

| 09.12.2026 | Build 08.4.1 | Activation Hotfix | CI / QA ожидаются |

> Дата начала разработки основана на раннем доступном архиве. Названия Foundation, First Working Build и Interface & Precision Update — ретроспективные обозначения для журнала.

## Достигнутые результаты

- Подтверждены сборка Windows x64 через GitHub Actions, обнаружение и запуск VST3 в FL Studio.
- Подтверждены офлайн-активация правильным ключом и сохранение активации после перезапуска.
- Подтверждены интерактивный EQ, живой спектр, переключение пресетов с изменением параметров нескольких эффектов, новый внешний вид и корректная кириллица.
- Несколько экземпляров и длительное воспроизведение прошли первичную пользовательскую проверку.

## macOS

09.12.2026 — первый запуск в FL Studio подтверждён пользователем; установщик и локальная подпись Ad Hoc.

## 13.12.2026 — 08.5.2 / PRECISION EQ UPDATE

Windows CI #117 SUCCESS (`7ff70af`). GATE removed; 24-band EQ with 9 types, 12–48 dB/oct, SOLO, control bar and dB scale; ABOUT layout and cat tooltip; 30 new factory presets (beta QA). SEND PASS confirmed by developer. ROOM CLEAN and compressor character previously confirmed by users; latest EQ runtime QA pending. macOS parity pending.
