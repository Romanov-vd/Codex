# tests.cpp · Тестовые наборы и проверки

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp) · [PDF, стр. 46–48](guide.pdf#page=46)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–20. Проверки одного контрольного набора

Эти функции относятся к тестам, а не к кнопкам. Функция check в main.cpp устанавливает флажок. Здесь одноимённая функция проверяет модель. Файлы собираются в разные программы.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L1) | <code>// Запуск отдельно от GUI: g++ -std=c++17 tests.cpp model.cpp -o check</code> | Пример отдельной сборки консольных тестов. main.cpp с графическим окном для неё не нужен. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L2) | <code>#include "model.h"</code> | Делает доступными Diagnosis, diagnose и функции чтения состояния сети. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L3) | <code>#include "examples.h"</code> | Подключает те же входные наборы, что использует графическая форма. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L4) | <code>#include &lt;cassert&gt;</code> | Даёт макрос assert. При определённом NDEBUG эти проверки отключены, поэтому для проверки их нужно оставить включёнными. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L5) | <code>#include &lt;initializer_list&gt;</code> | Подключает тип списка целых значений, передаваемых в фигурных скобках. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L6) | <code>void check(int id,int n,int diagnosis,std::initializer_list&lt;int&gt; scores,std::initializer_list&lt;int&gt; outputs){</code> | Получает индекс примера, число шагов, ожидаемого победителя, суммы и список ожидаемых конечных позиций b50–b58. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L7) | <code>bool selected[59]{};</code> | Изначально все флажки сняты. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L8) | <code>for(int p:examples[id]) if(p)selected[p]=true;</code> | Каждый ненулевой номер из выбранной строки превращается в true в массиве отметок. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L9) | <code>auto d=diagnose(selected);</code> | Выполняет тот же расчёт, что и кнопка «Выполнение». Тип d компилятор выводит как Diagnosis. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L10) | <code>assert(d.winner==diagnosis &amp;&amp; !d.tie);</code> | Одновременно проверяет номер победителя и отсутствие ничьей. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L11) | <code>int j=0;</code> | Устанавливает начальный индекс для сравнения сумм. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L12) | <code>for(int s:scores){assert(d.scores[j]==s);++j;}</code> | Сверяет каждое переданное число с соответствующим элементом результата и сдвигает индекс. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L13) | <code>assert(!next_transition() &amp;&amp; event_at(n)==0 &amp;&amp; (!n&#124;&#124;event_at(n-1)));</code> | Проверяет остановку, отсутствие шага с индексом n и наличие последнего шага n−1 для непустого случая. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L14) | <code>for(int p=43;p&lt;=46;++p)assert(maximum(p)==int(p==diagnosis));</code> | Проверяет максимум каждой позиции диагноза. У заданного победителя ожидается 1, у остальных 0. Для пустого случая все нули. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L15) | <code>for(int p=50;p&lt;=58;++p){</code> | По очереди проверяет девять позиций от b50 до b58. Остатки в более ранних накопителях допустимы. |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L16) | <code>int value=0;</code> | Сбрасывает ожидаемое количество фишек для текущего p. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L17) | <code>for(int q:outputs)if(q==p)++value;</code> | Считает вхождения p в ожидаемом списке. Повтор номера означал бы две фишки. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L18) | <code>assert(tokens(p)==value);</code> | Сравнивает реальный остаток с ожидаемым, включая нули для неуказанных позиций. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L19) | <code>}</code> | Конец проверки выходов. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L20) | <code>}</code> | Конец check. Если все активные утверждения истинны, управление возвращается в main. |

## Строки 21–32. Нормальные случаи

После check можно сразу прочитать журнал. После очередного вызова diagnose он уже будет относиться к другому набору. Поэтому проверка d22 стоит непосредственно после примера 1.

| № | Код | Пояснение |
|---:|---|---|
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L21) | <code>Diagnosis trial(std::initializer_list&lt;int&gt; inputs){</code> | Вспомогательная функция для произвольного набора. Ей не нужен дополнительный номер в examples. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L22) | <code>bool selected[59]{};</code> | Новый локальный массив начинается с 59 значений false. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L23) | <code>for(int p:inputs)selected[p]=true;</code> | Включает все переданные позиции. Этот тестовый помощник рассчитывает на корректные индексы входного списка. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L24) | <code>return diagnose(selected);</code> | Возвращает готовый объект Diagnosis. Состояние глобальной модели тоже обновилось. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L25) | <code>}</code> | Завершает trial. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L26) | <code>int main(){</code> | Точка входа именно консольной проверки. Для графической программы служит wWinMain. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L27) | <code>check(0,0,0,{0,0,0,0},{});</code> | Пустая форма не даёт ни баллов, ни переходов, ни конечных выходов. Ничья отсутствует. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L28) | <code>check(1,20,43,{10,9,7,2},{50,53,54,55});</code> | Для примера 1 требует 20 шагов, b43, четыре указанные суммы и четыре выхода. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L29) | <code>assert(fired(22)==2 &amp;&amp; maximum(36)==5 &amp;&amp; event_at(19)==47);</code> | Проверяет двойной запуск d22, пять фишек в максимуме b36 и d47 на двадцатом шаге. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L30) | <code>check(2,15,44,{4,8,5,5},{51,53,54,55});</code> | Пример 2 должен закончиться за 15 шагов, выбрать b44 и вывести b51 вместо b50. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L31) | <code>check(3,17,45,{6,8,10,2},{50,53,54,55});</code> | Пример 3 ожидает 17 шагов, b45 и выход b50. Третий столбец имеет 10 баллов. |
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L32) | <code>check(4,15,46,{4,7,5,8},{55,56,57,58});</code> | Пример 4 ожидает 15 шагов, b46 и четыре конечных выхода специальной ветви. |

## Строки 33–41. Что проверяется помимо четырёх примеров

Эти случаи важны для объяснения результата. Равные числа в окне ещё не означают ничью. Строки 35 и 37 отличаются только отметкой b6, но множество лидеров изменяется.

| № | Код | Пояснение |
|---:|---|---|
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L33) | <code>auto pending=trial({16,17,26,27,28,30,31,32,35});</code> | Создаёт набор, который достигает b40 без выбора b41 или b42. |
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L34) | <code>assert(!pending.winner &amp;&amp; pending.awaitingMRI);</code> | Проверяет два факта. Победителя нет, ожидание МРТ установлено. |
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L35) | <code>auto tie=trial({1,2,3,4,5,8,16,18,26,27,29,31,33,34});</code> | Создаёт набор с суммами 10, 10, 10, 5. Сеть достигает только b43 и b45. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L36) | <code>assert(tie.tie &amp;&amp; !tie.winner &amp;&amp; tie.candidates==2 &amp;&amp; tie.best==10);</code> | У обоих допущенных кандидатов по 10. Проверяются ничья, нулевой winner, число кандидатов 2 и максимум 10. |
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L37) | <code>auto multi=trial({1,2,3,4,5,8,16,18,26,27,29,31,33,34,6});</code> | Добавляет b6, увеличивая S1 и S2. Суммы теперь 11, 11, 10, 5. Кандидаты по-прежнему b43 и b45. |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L38) | <code>assert(!multi.tie &amp;&amp; multi.winner==43 &amp;&amp; multi.candidates==2 &amp;&amp; multi.best==11);</code> | Среди двух допущенных лидирует b43. Проверяется сброс ничьей и новая лучшая сумма 11. |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L39) | <code>assert(!trial({3}).winner);</code> | У одной b3 все четыре суммы равны единице, но ни одна позиция диагноза не достигнута. Проверяется отсутствие победителя. |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L40) | <code>return 0;</code> | Код завершения 0 означает, что выполнение прошло до конца. Убедитесь, что assert действительно включён. |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/tests.cpp#L41) | <code>}</code> | Завершает консольную проверку. |
