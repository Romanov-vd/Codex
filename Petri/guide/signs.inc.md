# signs.inc · Вклад признаков в четыре суммы

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc) · [PDF, стр. 38–39](guide.pdf#page=38)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–15. Как читать матрицу совпадений

В записи {1, {1, 1, 1, 0}} первое число выбирает b1. Четыре числа внутри второй пары скобок дают вклад в суммы. Если флажок снят, вся строка пропускается.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L1) | <code>// По одному баллу за каждый «+» в таблице симптомов.</code> | Комментарий фиксирует принятое правило равных вкладов. Сам символ плюса в вычислениях заменён единицей. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L2) | <code>// Столбцы: эндометриоз, фибромиома, аденомиоз, аденокарцинома.</code> | Индексы от 0 до 3 соответствуют S1, S2, S3 и S4. Порядок должен совпасть с b43–b46. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L3) | <code>{ 1, {1, 1, 1, 0}}, // Проблемы с мочеиспусканием</code> | b1 → S1, S2, S3. Входит в пример 1. Меняет 3 суммы. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L4) | <code>{ 2, {1, 1, 0, 0}}, // Снижение фертильности</code> | b2 → S1, S2. Входит в пример 1. Меняет 2 суммы. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L5) | <code>{ 3, {1, 1, 1, 1}}, // Нарушение менструального цикла</code> | b3 → S1, S2, S3, S4. Входит в пример 1. Увеличивает все суммы одинаково. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L6) | <code>{ 4, {1, 1, 1, 0}}, // Боль в нижней части живота</code> | b4 → S1, S2, S3. Входит в пример 1. Меняет 3 суммы. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L7) | <code>{ 5, {1, 1, 1, 0}}, // Наличие мигрени</code> | b5 → S1, S2, S3. Входит в пример 1. Меняет 3 суммы. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L8) | <code>{ 6, {1, 1, 0, 0}}, // Слабость</code> | b6 → S1, S2. Входит в пример 1. Меняет 2 суммы. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L9) | <code>{ 7, {1, 1, 1, 0}}, // Перенесённые аборты</code> | b7 → S1, S2, S3. Меняет 3 суммы. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L10) | <code>{ 8, {0, 0, 0, 1}}, // Лихорадка неясного генеза</code> | b8 → S4. Прибавляет 1 только одному варианту. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L11) | <code>{ 9, {1, 1, 0, 0}}, // Признаки анемии</code> | b9 → S1, S2. Меняет 2 суммы. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L12) | <code>{10, {1, 1, 0, 1}}, // Кровянистые выделения вне цикла</code> | b10 → S1, S2, S4. Меняет 3 суммы. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L13) | <code>{11, {1, 1, 1, 1}}, // Наследственность</code> | b11 → S1, S2, S3, S4. Увеличивает все суммы одинаково. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L14) | <code>{16, {0, 1, 1, 1}}, // Увеличение матки при бимануальном осмотре</code> | b16 → S2, S3, S4. Меняет 3 суммы. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L15) | <code>{17, {0, 0, 0, 1}}, // Увеличение регионарных лимфоузлов</code> | b17 → S4. Прибавляет 1 только одному варианту. |

## Строки 16–31. Вклады осмотра, УЗИ и МРТ

Для b18 записано {1,0,1,0}. Первый и третий столбцы вырастут на один, второй и четвёртый сохранят значения. Веса переходов d12–d15 здесь не используются.

| № | Код | Пояснение |
|---:|---|---|
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L16) | <code>{18, {1, 0, 1, 0}}, // Болезненность матки при бимануальном осмотре</code> | b18 → S1, S3. Входит в пример 1. Меняет 2 суммы. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L17) | <code>{19, {0, 1, 0, 0}}, // Узловатая матка при пальпации</code> | b19 → S2. Прибавляет 1 только одному варианту. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L18) | <code>{20, {0, 1, 0, 0}}, // Подслизистый узел, пролабирующий через шейку матки</code> | b20 → S2. Прибавляет 1 только одному варианту. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L19) | <code>{21, {0, 1, 0, 0}}, // Бугристая поверхность матки</code> | b21 → S2. Прибавляет 1 только одному варианту. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L20) | <code>{26, {1, 1, 1, 0}}, // Увеличение размеров матки</code> | b26 → S1, S2, S3. Входит в пример 1. Меняет 3 суммы. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L21) | <code>{27, {1, 1, 0, 1}}, // Деформация наружного контура матки узлами</code> | b27 → S1, S2, S4. Входит в пример 1. Меняет 3 суммы. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L22) | <code>{28, {0, 1, 1, 0}}, // Неоднородная эхоструктура миометрия</code> | b28 → S2, S3. Меняет 2 суммы. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L23) | <code>{29, {1, 1, 1, 0}}, // Множественные узлы</code> | b29 → S1, S2, S3. Входит в пример 1. Меняет 3 суммы. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L24) | <code>{30, {1, 1, 0, 1}}, // Единичные узлы</code> | b30 → S1, S2, S4. Меняет 3 суммы. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L25) | <code>{31, {0, 1, 0, 0}}, // Кальцинаты в отграниченном узле миометрия</code> | b31 → S2. Прибавляет 1 только одному варианту. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L26) | <code>{32, {0, 1, 1, 0}}, // Асимметричное утолщение стенок матки</code> | b32 → S2, S3. Меняет 2 суммы. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L27) | <code>{33, {1, 0, 1, 1}}, // Эндометрий &gt; 4 мм при постменопаузальном кровотечении</code> | b33 → S1, S3, S4. Меняет 3 суммы. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L28) | <code>{34, {0, 0, 1, 0}}, // Гиперэхогенные островки в миометрии</code> | b34 → S3. Прибавляет 1 только одному варианту. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L29) | <code>{35, {0, 0, 0, 1}}, // Нечёткие контуры матки</code> | b35 → S4. Прибавляет 1 только одному варианту. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L30) | <code>{41, {0, 0, 0, 1}}, // Накопление контраста на МРТ</code> | b41 → S4. Прибавляет 1 только одному варианту. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/signs.inc#L31) | <code>{42, {1, 1, 1, 0}}, // Контраст не накапливается на МРТ</code> | b42 → S1, S2, S3. Меняет 3 суммы. |
