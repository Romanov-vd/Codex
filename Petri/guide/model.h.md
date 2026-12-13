# model.h · Функции и структура Diagnosis

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h) · [PDF, стр. 28–29](guide.pdf#page=28)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–15. Какие функции доступны другим файлам

Заголовок сообщает компилятору типы аргументов и возвращаемых значений. Тела этих функций находятся в model.cpp. Точка с запятой после объявления означает, что здесь тела нет.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L1) | <code>#pragma once</code> | Защищает от повторного включения заголовка в одну единицу трансляции. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L2) | <code>extern "C" {</code> | Вводит C-связывание имён для группы функций. Их реализация всё равно может использовать синтаксис C++. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L3) | <code>int source(int p);</code> | Проверяет, разрешено ли задавать позицию p непосредственно через начальную разметку. Возвращает 1 или 0. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L4) | <code>void petri_reset(int mode);</code> | Сбрасывает состояние сети и выбирает режим порядка переходов. void означает отсутствие возвращаемого значения. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L5) | <code>void mark(int p,int value);</code> | Помечает допустимый вход нулём или единицей до первого срабатывания. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L6) | <code>int next_transition();</code> | Ищет разрешённый переход без изменения сети. При отсутствии возвращает 0. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L7) | <code>int petri_step();</code> | Выполняет максимум одно срабатывание и возвращает номер перехода либо 0. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L8) | <code>int petri_run();</code> | Продолжает до остановки и возвращает общее число срабатываний после сброса. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L9) | <code>int tokens(int p);</code> | Читает текущее количество фишек в b[p]. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L10) | <code>int maximum(int p);</code> | Читает наибольшее число фишек, которое находилось в позиции с начала расчёта. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L11) | <code>int fired(int t);</code> | Показывает, сколько раз сработал d[t]. Для d22 в первом примере вернёт 2. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L12) | <code>int event_at(int k);</code> | Читает номер перехода из журнала. Индекс k начинается с нуля, поэтому шаг 20 имеет индекс 19. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L13) | <code>int input_weight(int t,int p);</code> | Возвращает входной вес дуги b[p] → d[t] или 0. Например, input_weight(39,36) даёт 5. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L14) | <code>int output_weight(int t,int p);</code> | Возвращает 1 для существующей выходной дуги d[t] → b[p]. В этой сети все выходные веса единичны. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L15) | <code>}</code> | Завершает область C-связывания. Следующие типы и функция diagnose относятся к интерфейсу C++. |

## Строки 16–27. Что находится в Diagnosis

Для первого примера получаем scores={10,9,7,2}, reached={true,false,false,false}, candidates=1, best=10, winner=43. Оба логических флага в конце равны false.

| № | Код | Пояснение |
|---:|---|---|
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L16) | <code>⟨пусто⟩</code> | Визуально отделяет низкоуровневые операции от результата всей задачи. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L17) | <code>// Баллы по столбцам таблицы, достигнутые позиции b43–b46 и итог.</code> | Комментарий перечисляет три вида информации внутри структуры. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L18) | <code>struct Diagnosis {</code> | Определяет тип. В struct поля по умолчанию открыты для чтения и записи. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L19) | <code>int scores[4]{};</code> | Массив четырёх целых сумм. Пустые фигурные скобки инициализируют все элементы нулями. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L20) | <code>bool reached[4]{};</code> | Четыре булевых флага достижения b43–b46. Исходно все ложны. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L21) | <code>int candidates=0;</code> | Количество различных достигнутых позиций диагноза, независимо от количества фишек. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L22) | <code>int best=-1;</code> | Лучшая допустимая сумма. Начальные −1 меньше любого возможного балла, поэтому первый кандидат устанавливает максимум. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L23) | <code>int winner=0; // 43..46, 0 при отсутствии единственного решения</code> | Номер позиции выбранного диагноза. Ноль оставляют при отсутствии кандидатов и при равенстве лучших сумм. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L24) | <code>bool tie=false;</code> | Истина при разделённом первом месте. Если позднее найден больший результат, флаг снимается. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L25) | <code>bool awaitingMRI=false;</code> | Фиксирует остаток в b40. Флаг может быть истинным одновременно с результатом другой ветви. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L26) | <code>};</code> | Конец определения типа. После закрывающей скобки объявления структуры нужна точка с запятой. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.h#L27) | <code>Diagnosis diagnose(const bool selected[59]);</code> | Объявляет функцию, которая читает входы и возвращает структуру по значению. В параметре [59] не проверяет размер автоматически. |
