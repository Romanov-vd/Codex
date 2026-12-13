# examples.h · Кнопки примеров и сброс

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h) · [PDF, стр. 37](guide.pdf#page=37)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–8. Готовые наборы флажков

Каждая строка — список номеров, которые нужно включить. Оставшиеся из 16 ячеек автоматически получают нули. При загрузке примера пользователь может менять любые отметки.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L1) | <code>#pragma once</code> | Защищает определение массива от повторного включения в пределах одного компилируемого файла. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L2) | <code>constexpr int examples[5][16] = {</code> | Целочисленная таблица из пяти строк по 16 номеров. constexpr позволяет задать её при компиляции. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L3) | <code>{},</code> | Нулевая строка состоит из нулей. load(0) не найдёт ни одной позиции с номером от 1 до 58. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L4) | <code>{1, 2, 3, 4, 5, 6, 18, 26, 27, 29, 48},</code> | Пример 1. Шесть отметок анамнеза, b18, три признака УЗИ и b48. После 20 шагов получаем b43 и выбор b50. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L5) | <code>{16, 17, 26, 27, 28, 30, 31, 32, 35, 42, 49},</code> | Пример 2. Сочетание b40 и b42 разрешает d38 к b44. Из-за b49 сработает d46, создавая b51. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L6) | <code>{1, 3, 4, 5, 16, 18, 26, 28, 32, 34, 48},</code> | Пример 3. Фишки b38 открывают d40 к b45. План b48 вместе с b47 разрешит d47. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L7) | <code>{8, 16, 17, 26, 27, 28, 30, 31, 32, 33, 35, 41},</code> | Пример 4. Здесь есть b41. Вместе с b40 он откроет d37 к b46 и затем d42. Планы не заданы. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/examples.h#L8) | <code>};</code> | Завершает массив. Если добавить шестую строку, потребуется поменять размеры, цикл кнопок и диапазон обрабатываемых ID. |
