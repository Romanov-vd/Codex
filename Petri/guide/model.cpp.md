# model.cpp · Маркировка, проверка правил, баллы, выбор и ничья

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp) · [PDF, стр. 30–36](guide.pdf#page=30)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–16. Как описаны переходы

Для d36 первая пара содержит позицию 37 и вес 6, вторая — позицию 39 и вес 4. Обе проверки должны пройти. Даже 100 фишек в b37 не компенсируют недостающую фишку в b39.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L1) | <code>// Сеть из петри.vsdx. Нулевая ячейка не используется.</code> | Указывает источник структуры сети. Ноль как номер позиции или перехода зарезервирован. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L2) | <code>// Правила сети и оценка признаков для приложения Windows.</code> | Краткое описание роли файла. Комментарии не исполняются. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L3) | <code>#include "model.h"</code> | Включает объявления функций и тип Diagnosis, чтобы компилятор проверил согласованность определений. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L4) | <code>namespace {</code> | Начинает область внутренних имён модели. Она отдельна от такой же области в main.cpp. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L5) | <code>struct Input { int place, weight; };</code> | Один вход хранится парой целых. place указывает номер позиции, weight — требуемое и расходуемое количество фишек. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L6) | <code>struct Rule { Input in[2]; int out[4]; };</code> | В одном правиле есть место для двух входных пар и четырёх номеров выходов. Незаполненные элементы будут нулевыми. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L7) | <code>constexpr Rule rules[48] = {</code> | Создаёт неизменяемую таблицу на 48 ячеек. Для d47 нужно обратиться к rules[47]. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L8) | <code>{},</code> | Пустое правило занимает индекс 0. Поиск начинается с единицы и его пропускает. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L9) | <code>#include "rules.inc"</code> | Препроцессор вставляет сюда 47 строк инициализаторов. Во время запуска приложение не открывает файл. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L10) | <code>};</code> | Закрывает определение массива правил. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L11) | <code>int m[59], hits[48], peak[59], events[256], count, priority;</code> | m — остатки, hits — счётчики переходов, peak — максимумы, events — журнал из 256 мест. count задаёт длину, priority — порядок. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L12) | <code>bool enabled(int t) {</code> | Внутренняя функция проверяет разрешённость d[t]. Она только читает массивы. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L13) | <code>for (auto a : rules[t].in)</code> | Берёт по очереди две входные пары по значению. Тип a выводится как Input. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L14) | <code>if (a.place &amp;&amp; m[a.place] &lt; a.weight) return false;</code> | Пустой вход с place=0 игнорируется. Если реальному входу не хватает фишек, сразу возвращает false без списания. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L15) | <code>return true;</code> | Все реальные входы обеспечены. Равенства числу weight достаточно, поскольку проверялось строгое «меньше». |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L16) | <code>}</code> | Закрывает enabled. Само изменение разметки произойдёт в fire. |

## Строки 17–33. Как fire изменяет разметку

Если до d39 было m[36]=5 и m[43]=0, то после него m[36]=0 и m[43]=1. Максимум peak[36] остаётся равным пяти. Именно это различие позволяет восстановить историю.

| № | Код | Пояснение |
|---:|---|---|
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L17) | <code>void fire(int t) {</code> | Функция принимает номер уже разрешённого перехода. Повторно проверку не делает. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L18) | <code>for (auto a : rules[t].in)</code> | Перебирает входы того же правила, что проверяла enabled. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L19) | <code>if (a.place) m[a.place] -= a.weight;</code> | Для каждого настоящего входа вычитает вес дуги. Например, d36 одновременно требует 6 и 4, списывая оба количества за один шаг. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L20) | <code>for (int p : rules[t].out) {</code> | Начинает проход по четырём местам для номеров выходов. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L21) | <code>if (!p) continue;</code> | Нулевой номер обозначает незанятое место. continue переходит к следующей ячейке. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L22) | <code>++m[p];</code> | Добавляет одну фишку в очередную выходную позицию. d3 добавляет по одной сразу в четыре разные позиции. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L23) | <code>if (m[p] &gt; peak[p]) peak[p] = m[p];</code> | Если значение превысило прошлый рекорд, обновляет максимум. Списание фишек максимум не уменьшает. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L24) | <code>}</code> | Завершает обработку всех выходов одного срабатывания. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L25) | <code>++hits[t];</code> | Увеличивает число срабатываний именно перехода t на единицу независимо от числа выходов. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L26) | <code>events[count++] = t;</code> | Сохраняет t по старому индексу count и увеличивает count. При count=0 первая запись попадает в events[0]. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L27) | <code>}</code> | Конец fire. Все изменения доступны следующему поиску. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L28) | <code>int order(int i) {</code> | Переводит порядковый номер проверки i в фактический номер перехода. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L29) | <code>if ((priority &amp; 1) &amp;&amp; (i==37 &#124;&#124; i==38)) return 75-i;</code> | Если установлен младший бит режима, номера 37 и 38 меняются местами. Сумма 37+38 равна 75. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L30) | <code>if ((priority &amp; 2) &amp;&amp; (i==46 &#124;&#124; i==47)) return 93-i;</code> | Второй бит меняет порядок 46 и 47 по той же формуле. Сумма равна 93. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L31) | <code>return i;</code> | Для остальных номеров и для режима 0 сохраняет исходный номер. |
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L32) | <code>}</code> | Завершает order. Обычная форма всегда использует режим 0. |
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L33) | <code>}</code> | Закрывает область внутренних имён. Функции ниже пользуются этими переменными в том же файле. |

## Строки 34–53. Начальная разметка и порядок поиска

При нажатии «Выполнение» старое состояние сети сбрасывается, а отметки формы сохраняются. Поиск выбирает первый разрешённый переход. После каждого шага он начинается заново.

| № | Код | Пояснение |
|---:|---|---|
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L34) | <code>extern "C" {</code> | Начинает определения функций с тем же C-связыванием, которое указано в model.h. |
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L35) | <code>int source(int p) {</code> | Возвращает логический признак допустимости позиции в виде целого числа. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L36) | <code>return (p&gt;=1 &amp;&amp; p&lt;=11) &#124;&#124; (p&gt;=16 &amp;&amp; p&lt;=21) &#124;&#124; (p&gt;=26 &amp;&amp; p&lt;=35)</code> | Перечисляет интервалы анамнеза, осмотра и УЗИ. С обеих сторон границы включены. |
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L37) | <code>&#124;&#124; p==41 &#124;&#124; p==42 &#124;&#124; p==48 &#124;&#124; p==49;</code> | Добавляет два входа МРТ и два варианта планирования. Всего разрешён 31 номер. |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L38) | <code>}</code> | Конец проверки. В частности, b43 нельзя выбрать вручную как вход. |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L39) | <code>void petri_reset(int mode) {</code> | Начинает подготовку новой сети. Пользовательские элементы интерфейса здесь не меняются. |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L40) | <code>priority=mode &amp; 3; count=0;</code> | Оставляет два младших бита mode и обнуляет длину журнала. Старые записи больше нельзя получить через event_at. |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L41) | <code>for(int p=0;p&lt;=58;++p) m[p]=peak[p]=0;</code> | Один проход очищает текущие и максимальные значения 59 ячеек, включая запасной ноль. |
| [42](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L42) | <code>for(int t=0;t&lt;=47;++t) hits[t]=0;</code> | Обнуляет 48 счётчиков переходов, в том числе неиспользуемый индекс 0. |
| [43](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L43) | <code>}</code> | Закрывает сброс. Сеть готова принимать начальные отметки. |
| [44](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L44) | <code>void mark(int p,int value) {</code> | Функция получает номер позиции и значение отметки. |
| [45](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L45) | <code>if (source(p) &amp;&amp; count==0) m[p]=peak[p]=value?1:0;</code> | Только для входа до первого шага записывает 1 при ненулевом value и 0 иначе. Одновременно задаёт начальный peak. |
| [46](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L46) | <code>}</code> | Конец mark. Повторная отметка до запуска заменяет значение и не прибавляет вторую фишку. |
| [47](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L47) | <code>int next_transition() {</code> | Начинает поиск следующего перехода. Функция не расходует фишки. |
| [48](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L48) | <code>for(int i=1;i&lt;=47;++i) {</code> | Перебирает 47 порядковых номеров от 1 до 47. |
| [49](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L49) | <code>int t=order(i);</code> | Учитывает выбранный режим. При обычном запуске t совпадает с i. |
| [50](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L50) | <code>if(enabled(t)) return t;</code> | Возвращает первый подходящий номер. Дальнейшие правила в этом проходе уже не рассматриваются. |
| [51](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L51) | <code>}</code> | Завершает полный просмотр, если ни одна проверка не дала true. |
| [52](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L52) | <code>return 0;</code> | Ноль означает, что при текущей разметке разрешённых переходов нет. |
| [53](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L53) | <code>}</code> | Конец next_transition. |

## Строки 54–66. Один шаг, полный запуск и журнал

При двух фишках в b22 первый вызов petri_step может выполнить d22 и оставить одну фишку. Следующий вызов снова найдёт d22. Поэтому число шагов и число разных переходов могут различаться.

| № | Код | Пояснение |
|---:|---|---|
| [54](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L54) | <code>int petri_step() {</code> | Функция выполняет не более одного перехода за вызов. |
| [55](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L55) | <code>int t=next_transition();</code> | Запоминает результат поиска, включая возможный ноль. |
| [56](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L56) | <code>if(t) fire(t);</code> | Только при ненулевом t расходует входы, добавляет выходы и фиксирует событие. |
| [57](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L57) | <code>return t;</code> | Возвращает номер выполненного перехода. Если ничего выполнить нельзя, возвращает 0. |
| [58](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L58) | <code>}</code> | Конец одношагового режима. |
| [59](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L59) | <code>int petri_run() {</code> | Начало полного расчёта от текущего состояния. Здесь нет автоматического сброса. |
| [60](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L60) | <code>while(petri_step()) {}</code> | Вся работа совершается при вычислении условия while. Пока petri_step возвращает ненулевой номер, проверка повторяется. |
| [61](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L61) | <code>return count;</code> | Возвращает суммарную длину журнала со времени последнего сброса, включая ранее сделанные одиночные шаги. |
| [62](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L62) | <code>}</code> | Закрывает petri_run. |
| [63](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L63) | <code>int tokens(int p) { return p&gt;=1 &amp;&amp; p&lt;=58 ? m[p] : 0; }</code> | Тернарный оператор защищает доступ к m. Для p вне 1…58 возвращается ноль. |
| [64](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L64) | <code>int maximum(int p) { return p&gt;=1 &amp;&amp; p&lt;=58 ? peak[p] : 0; }</code> | Та же проверка индекса для пикового значения. maximum(43) остаётся 1 после расходования b43 в примере 1. |
| [65](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L65) | <code>int fired(int t) { return t&gt;=1 &amp;&amp; t&lt;=47 ? hits[t] : 0; }</code> | Для t от 1 до 47 читает число срабатываний. Например, fired(22) возвращает 2 в первом примере. |
| [66](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L66) | <code>int event_at(int k) { return k&gt;=0 &amp;&amp; k&lt;count ? events[k] : 0; }</code> | Проверяет 0≤k&lt;count. Значение за границами равно 0. Это позволяет тестам проверить длину журнала. |

## Строки 67–78. Как узнать вес дуги

Эти функции позволяют проверять таблицу сети извне. Они не запускают переходы. Для d36 можно запросить input_weight(36,37)=6, input_weight(36,39)=4, output_weight(36,40)=1.

| № | Код | Пояснение |
|---:|---|---|
| [67](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L67) | <code>int input_weight(int t,int p) {</code> | Функция получает сначала номер перехода, затем позицию. Ищет дугу, направленную в переход. |
| [68](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L68) | <code>if (t&gt;0 &amp;&amp; t&lt;=47 &amp;&amp; p&gt;0)</code> | Отсекает недопустимый номер правила и неположительные позиции. Индексирование массива выполняется по t. |
| [69](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L69) | <code>for(auto a:rules[t].in) if(a.place==p) return a.weight;</code> | Сравнивает p с каждым входом. При первом совпадении возвращает вес, записанный в соответствующей паре. |
| [70](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L70) | <code>return 0;</code> | Если номера не подошли или дуги нет, возвращает 0. |
| [71](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L71) | <code>}</code> | Конец input_weight. |
| [72](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L72) | <code>int output_weight(int t,int p) {</code> | Ищет связь в противоположном направлении, от перехода к позиции. |
| [73](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L73) | <code>if (t&gt;0 &amp;&amp; t&lt;=47 &amp;&amp; p&gt;0)</code> | Проверяет номер t и исключает нулевое заполнение выходов. |
| [74](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L74) | <code>for(int q:rules[t].out) if(q==p) return 1;</code> | Если позиция нашлась, возвращает 1. В этой реализации отдельного поля для величины выходного веса нет. |
| [75](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L75) | <code>return 0;</code> | Для отсутствующей выходной связи возвращает 0. |
| [76](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L76) | <code>}</code> | Конец output_weight. |
| [77](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L77) | <code>}</code> | Закрывает область extern "C". Следующая функция возвращает объект C++. |
| [78](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L78) | <code>⟨пусто⟩</code> | Визуально разделяет операции над сетью и высокоуровневую функцию расчёта. |

## Строки 79–93. Два вычисления из одной формы

Функция получает снимок всех флажков. Из него одновременно можно получить начальную разметку и четыре суммы. При движении фишек значения selected и scores сохраняются.

| № | Код | Пояснение |
|---:|---|---|
| [79](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L79) | <code>Diagnosis diagnose(const bool selected[59]) {</code> | Принимает указатель на логические отметки. const запрещает менять их через selected. Результат возвращается по значению. |
| [80](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L80) | <code>struct Sign { int place; int plus[4]; };</code> | Локальный тип строки таблицы. place задаёт номер b, plus хранит четыре вклада в порядке S1–S4. |
| [81](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L81) | <code>static constexpr Sign signs[] = {</code> | Создаёт общую для вызовов неизменяемую таблицу. Длина выводится из числа инициализаторов. |
| [82](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L82) | <code>#include "signs.inc"</code> | Вставляет 29 строк признаков из signs.inc. Планы b48 и b49 в таблице не участвуют. |
| [83](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L83) | <code>};</code> | Завершает объявление массива signs. |
| [84](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L84) | <code>Diagnosis result;</code> | Создаёт новый объект Diagnosis. Срабатывают начальные значения полей из model.h, в частности best=−1. |
| [85](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L85) | <code>petri_reset(0);</code> | Сбрасывает сеть и устанавливает обычный порядок проверки d1…d47. |
| [86](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L86) | <code>for (int p=1;p&lt;=58;++p) if (selected[p]) mark(p,1);</code> | Отмеченные позиции передаются mark. Эта функция дополнительно проверит допустимость номера входа. |
| [87](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L87) | <code>for (auto&amp; row : signs) {</code> | Перебирает строки таблицы по ссылке. Из-за constexpr данные нельзя менять через row. |
| [88](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L88) | <code>if (!selected[row.place]) continue;</code> | Если соответствующий флажок снят, пропускает все четыре сложения для этой строки. |
| [89](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L89) | <code>for (int j=0;j&lt;4;++j) result.scores[j]+=row.plus[j];</code> | Для каждого j прибавляет 0 или 1 к своей сумме. Один признак может увеличить сразу несколько столбцов. |
| [90](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L90) | <code>}</code> | Конец обработки матрицы признаков. Теперь четыре суммы полностью определены. |
| [91](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L91) | <code>petri_run();</code> | Выполняет сеть до остановки. Возвращаемое число шагов здесь не присваивается переменной. Нужны изменения состояния. |
| [92](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L92) | <code>// Переходы d41–d44 расходуют фишки диагноза, поэтому проверяем</code> | Комментарий напоминает, что d41–d44 забирают фишки из b43–b46. |
| [93](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L93) | <code>// достижение позиции за весь расчёт, а не только её остаток.</code> | Вторая часть комментария объясняет, почему проверяется максимум за весь запуск. |

## Строки 94–109. Отбор кандидатов и ничья

Возьмём reached={1,0,1,0} и scores={11,11,10,5}. Допущены только S1 и S3. Одинаковые 11 в первых двух столбцах не дают ничьей, потому что S2 пропускается на строке 96.

| № | Код | Пояснение |
|---:|---|---|
| [94](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L94) | <code>for (int j=0;j&lt;4;++j) {</code> | Перебор столбцов в порядке S1, S2, S3, S4. Индекс j начинается с 0. |
| [95](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L95) | <code>result.reached[j]=maximum(43+j)&gt;0;</code> | Связывает столбец с b43+j. Положительный максимум означает, что эта позиция была отмечена хотя бы раз. |
| [96](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L96) | <code>if (!result.reached[j]) continue;</code> | Если позиция не достигалась, сразу переходит к следующему j. Число баллов этого столбца в выборе не участвует. |
| [97](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L97) | <code>++result.candidates;</code> | Добавляет ровно одного кандидата за достигнутую позицию. |
| [98](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L98) | <code>if (result.scores[j]&gt;result.best) {</code> | Строгая проверка на новый рекорд среди допущенных кандидатов. При первом кандидате любая сумма больше −1. |
| [99](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L99) | <code>result.best=result.scores[j];</code> | Запоминает лучшую сумму, например 10 для b43 в первом примере. |
| [100](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L100) | <code>result.winner=43+j;</code> | Записывает именно номер позиции 43…46. Это не индекс столбца и не количество баллов. |
| [101](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L101) | <code>result.tie=false;</code> | Более сильный результат устраняет возможную предыдущую ничью. |
| [102](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L102) | <code>} else if (result.scores[j]==result.best) {</code> | Если нового рекорда нет, отдельно проверяет равенство с текущим максимумом. |
| [103](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L103) | <code>result.winner=0;</code> | Сбрасывает единственного победителя. Лучший балл остаётся прежним для следующих сравнений. |
| [104](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L104) | <code>result.tie=true;</code> | Фиксирует равенство лидеров. Оно сохранится, если никто позже не наберёт больше. |
| [105](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L105) | <code>}</code> | Завершает развилку. Меньшая сумма не меняет ни победителя, ни флаг. |
| [106](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L106) | <code>}</code> | Конец перебора четырёх столбцов. При пустом множестве вариантов best так и останется −1. |
| [107](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L107) | <code>result.awaitingMRI=tokens(40)&gt;0;</code> | Проверяет конечный остаток в b40. Если фишка перешла дальше, ожидания МРТ уже нет. |
| [108](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L108) | <code>return result;</code> | Возвращает заполненную структуру вызывающей функции. Данные сети сохраняются до следующего сброса. |
| [109](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/model.cpp#L109) | <code>}</code> | Конец diagnose и файла модели. |
