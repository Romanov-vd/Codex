# main.cpp · Окна, флажки, обработка нажатий и текст результата

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp) · [PDF, стр. 10–27](guide.pdf#page=10)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–20. Что нужно до создания окон

Компилятор сначала получает объявления из заголовков. Главное окно создаст wWinMain, а окно результата — calculate. Здесь программа только подготавливает имена и общие переменные.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L1) | <code>// Windows x64, Unicode. Сборка в Visual Studio или с помощью Zig.</code> | Комментарий о платформе. Сборку определяют настройки проекта и компилятора. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L2) | <code>#define WIN32_LEAN_AND_MEAN</code> | Просит windows.h пропустить часть редко используемых объявлений Win32. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L3) | <code>#include &lt;windows.h&gt;</code> | Подключает типы и функции Windows, включая HWND и CreateWindowW. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L4) | <code>#include &lt;commctrl.h&gt;</code> | Объявляет функции стандартных элементов управления, включая InitCommonControls. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L5) | <code>#include &lt;stdio.h&gt;</code> | Подключает стандартные объявления форматированного ввода и вывода. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L6) | <code>#include &lt;wchar.h&gt;</code> | Даёт функции широких строк, например wcslen для измерения длины. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L7) | <code>#include &lt;stdarg.h&gt;</code> | Даёт va_list, va_start и va_end для функции с переменным числом аргументов. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L8) | <code>#include "model.h"</code> | Подключает объявления расчётных функций и типа Diagnosis. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L9) | <code>#include "examples.h"</code> | Подключает массив examples для кнопок «Пример» и «Сбросить». |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L10) | <code>#ifdef _MSC_VER</code> | Начало условия препроцессора. Следующая директива нужна при наличии макроса _MSC_VER. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L11) | <code>#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")</code> | Передаёт компоновщику зависимость от Common Controls версии 6 для оформления элементов Windows. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L12) | <code>#endif</code> | Закрывает условие. Дальнейший код компилируется при любом из двух вариантов. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L13) | <code>⟨пусто⟩</code> | Разделяет настройки компиляции и переменные интерфейса. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L14) | <code>namespace {</code> | Безымянное пространство имён скрывает внутренние имена в этом файле до строки 245. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L15) | <code>HINSTANCE instance;</code> | Хранит дескриптор экземпляра программы. Его передадут при создании окон. |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L16) | <code>HWND win,box[59],report,results;</code> | win — форма, box — флажки, report — поле текста, results — окно результата. Нулевой индекс свободен. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L17) | <code>HFONT body,bold,printFont;</code> | Три дескриптора шрифтов для текста формы, выделений и отчёта. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L18) | <code>HBRUSH lavender,pink,white;</code> | Кисти фона главного окна, рамки результата и белого поля. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L19) | <code>int scale=100;</code> | Начальное значение масштаба 100 %. Его уточнят при запуске. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L20) | <code>int px(int n){return MulDiv(n,scale,100);}</code> | Переводит размер в пиксели с округлением. При scale=125 функция px(20) вернёт 25. |

## Строки 21–36. Анамнез и первые накопители

В этом массиве номер строки минус 21 даёт номер позиции. Наличие названия ещё не создаёт флажок. На форме видны только диапазоны из init().

| № | Код | Пояснение |
|---:|---|---|
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L21) | <code>const wchar_t* labels[]={L"",</code> | Начало таблицы labels. Пустая строка под индексом 0 позволяет обращаться к b1 как к labels[1]. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L22) | <code>L"Нарушения мочеиспускания",</code> | b1 · Флажок с ID 101. Вход d1. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 3). |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L23) | <code>L"Снижение фертильности",</code> | b2 · Флажок с ID 102. Вход d2. Прибавляет 1 к S1, S2 (signs.inc, стр. 4). |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L24) | <code>L"Нарушение менструального цикла",</code> | b3 · Флажок с ID 103. Вход d3. Прибавляет 1 к S1, S2, S3, S4 (signs.inc, стр. 5). |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L25) | <code>L"Боль внизу живота",</code> | b4 · Флажок с ID 104. Вход d4. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 6). |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L26) | <code>L"Мигрень",</code> | b5 · Флажок с ID 105. Вход d5. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 7). |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L27) | <code>L"Слабость",</code> | b6 · Флажок с ID 106. Вход d6. Прибавляет 1 к S1, S2 (signs.inc, стр. 8). |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L28) | <code>L"Перенесённые аборты",</code> | b7 · Флажок с ID 107. Вход d7. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 9). |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L29) | <code>L"Лихорадка неясного генеза",</code> | b8 · Флажок с ID 108. Вход d8. Прибавляет 1 к S4 (signs.inc, стр. 10). |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L30) | <code>L"Признаки анемии",</code> | b9 · Флажок с ID 109. Вход d9. Прибавляет 1 к S1, S2 (signs.inc, стр. 11). |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L31) | <code>L"Кровянистые выделения вне цикла",</code> | b10 · Флажок с ID 110. Вход d10. Прибавляет 1 к S1, S2, S4 (signs.inc, стр. 12). |
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L32) | <code>L"Наследственная предрасположенность",</code> | b11 · Флажок с ID 111. Вход d11. Прибавляет 1 к S1, S2, S3, S4 (signs.inc, стр. 13). |
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L33) | <code>L"Симптомы, похожие на эндометриоз матки",</code> | b12 · Пополнение через d1, d2, d3, d4, d5, d6, d7, d9, d10, d11. Расходует d12, порог 6. |
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L34) | <code>L"Симптомы, похожие на фибромиому матки",</code> | b13 · Пополнение через d1, d2, d3, d4, d5, d6, d7, d9, d10, d11. Расходует d13, порог 6. |
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L35) | <code>L"Симптомы, похожие на аденомиоз матки",</code> | b14 · Пополнение через d1, d3, d4, d5, d7, d11. Расходует d14, порог 4. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L36) | <code>L"Симптомы, похожие на аденокарциному матки",</code> | b15 · Пополнение через d3, d8, d10, d11. Расходует d15, порог 2. |

## Строки 37–52. Осмотр и первые признаки УЗИ

От b16 до b21 идут отметки врача. Значения b22–b25 появляются в ходе вычислений. С b26 снова идут пользовательские флажки.

| № | Код | Пояснение |
|---:|---|---|
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L37) | <code>L"Увеличение матки при осмотре",</code> | b16 · Флажок с ID 116. Вход d16. Прибавляет 1 к S2, S3, S4 (signs.inc, стр. 14). |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L38) | <code>L"Увеличение регионарных лимфоузлов",</code> | b17 · Флажок с ID 117. Вход d17. Прибавляет 1 к S4 (signs.inc, стр. 15). |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L39) | <code>L"Болезненность матки при осмотре",</code> | b18 · Флажок с ID 118. Вход d18. Прибавляет 1 к S1, S3 (signs.inc, стр. 16). |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L40) | <code>L"Узловатость матки при пальпации",</code> | b19 · Флажок с ID 119. Вход d19. Прибавляет 1 к S2 (signs.inc, стр. 17). |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L41) | <code>L"Подслизистый узел в канале шейки матки",</code> | b20 · Флажок с ID 120. Вход d20. Прибавляет 1 к S2 (signs.inc, стр. 18). |
| [42](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L42) | <code>L"Бугристая поверхность матки",</code> | b21 · Флажок с ID 121. Вход d21. Прибавляет 1 к S2 (signs.inc, стр. 19). |
| [43](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L43) | <code>L"Осмотр врача при подозрении на эндометриоз матки",</code> | b22 · Пополнение через d12, d18. Расходует d22, порог 1. |
| [44](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L44) | <code>L"Осмотр врача при подозрении на фибромиому матки",</code> | b23 · Пополнение через d13, d16, d19, d20, d21. Расходует d23, порог 4. |
| [45](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L45) | <code>L"Осмотр врача при подозрении на аденомиоз матки",</code> | b24 · Пополнение через d14, d16, d18. Расходует d24, порог 2. |
| [46](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L46) | <code>L"Осмотр врача при подозрении на аденокарциному матки",</code> | b25 · Пополнение через d15, d16, d17. Расходует d25, порог 2. |
| [47](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L47) | <code>L"Увеличение размеров матки",</code> | b26 · Флажок с ID 126. Вход d26. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 20). |
| [48](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L48) | <code>L"Деформация контура матки узлами",</code> | b27 · Флажок с ID 127. Вход d27. Прибавляет 1 к S1, S2, S4 (signs.inc, стр. 21). |
| [49](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L49) | <code>L"Неоднородная эхоструктура миометрия",</code> | b28 · Флажок с ID 128. Вход d28. Прибавляет 1 к S2, S3 (signs.inc, стр. 22). |
| [50](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L50) | <code>L"Множественные узлы",</code> | b29 · Флажок с ID 129. Вход d29. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 23). |
| [51](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L51) | <code>L"Единичные узлы",</code> | b30 · Флажок с ID 130. Вход d30. Прибавляет 1 к S1, S2, S4 (signs.inc, стр. 24). |
| [52](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L52) | <code>L"Кальцинаты в узле миометрия",</code> | b31 · Флажок с ID 131. Вход d31. Прибавляет 1 к S2 (signs.inc, стр. 25). |

## Строки 53–66. УЗИ, МРТ и первые кандидаты

У b36–b39 накапливаются фишки из разных источников. Например, d36 проверяет сразу b37 и b39. Одиночной отметки МРТ недостаточно.

| № | Код | Пояснение |
|---:|---|---|
| [53](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L53) | <code>L"Асимметричное утолщение стенок матки",</code> | b32 · Флажок с ID 132. Вход d32. Прибавляет 1 к S2, S3 (signs.inc, стр. 26). |
| [54](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L54) | <code>L"Эндометрий &gt; 4 мм при кровотечении после менопаузы",</code> | b33 · Флажок с ID 133. Вход d33. Прибавляет 1 к S1, S3, S4 (signs.inc, стр. 27). |
| [55](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L55) | <code>L"Гиперэхогенные островки в миометрии",</code> | b34 · Флажок с ID 134. Вход d34. Прибавляет 1 к S3 (signs.inc, стр. 28). |
| [56](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L56) | <code>L"Нечёткие контуры матки",</code> | b35 · Флажок с ID 135. Вход d35. Прибавляет 1 к S4 (signs.inc, стр. 29). |
| [57](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L57) | <code>L"УЗИ, характерное для эндометриоза матки",</code> | b36 · Пополнение через d22, d26, d27, d29, d30, d33. Расходует d39, порог 5. |
| [58](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L58) | <code>L"УЗИ, характерное для фибромиомы матки",</code> | b37 · Пополнение через d23, d26, d27, d28, d29, d30, d31, d32. Расходует d36, порог 6. |
| [59](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L59) | <code>L"УЗИ, характерное для аденомиоза матки",</code> | b38 · Пополнение через d24, d26, d28, d29, d32, d33, d34. Расходует d40, порог 5. |
| [60](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L60) | <code>L"УЗИ, характерное для аденокарциномы матки",</code> | b39 · Пополнение через d25, d27, d30, d33, d35. Расходует d36, порог 4. |
| [61](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L61) | <code>L"Подозрение на опухоль",</code> | b40 · Пополнение через d36. Участвует в d37, d38 с дополнительным входом. |
| [62](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L62) | <code>L"Контраст накапливается",</code> | b41 · Флажок с ID 141. Вход d37. Прибавляет 1 к S4 (signs.inc, стр. 30). |
| [63](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L63) | <code>L"Контраст не накапливается",</code> | b42 · Флажок с ID 142. Вход d38. Прибавляет 1 к S1, S2, S3 (signs.inc, стр. 31). |
| [64](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L64) | <code>L"Эндометриоз матки",</code> | b43 · Кандидат S1. Появляется после d39. Далее d43 расходует фишку. Подпись попадает в отчёт. |
| [65](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L65) | <code>L"Фибромиома матки",</code> | b44 · Кандидат S2. Появляется после d38. Далее d41 расходует фишку. Подпись попадает в отчёт. |
| [66](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L66) | <code>L"Аденомиоз матки",</code> | b45 · Кандидат S3. Появляется после d40. Далее d44 расходует фишку. Подпись попадает в отчёт. |

## Строки 67–80. Решения и конечные позиции

Текст labels хранит имена всех позиций для удобства чтения. Для методов в formatResult написаны отдельные фразы. Замена строки labels[50] сама по себе их не изменит.

| № | Код | Пояснение |
|---:|---|---|
| [67](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L67) | <code>L"Аденокарцинома матки",</code> | b46 · Кандидат S4. Появляется после d37. Далее d42 расходует фишку. Подпись попадает в отчёт. |
| [68](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L68) | <code>L"Использование гормональной терапии",</code> | b47 · Пополнение через d41, d43, d44. Участвует в d46, d47 с дополнительным входом. |
| [69](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L69) | <code>L"Планируется",</code> | b48 · Флажок 148. Вместе с b47 разрешает d47. Меняет ветвь тактики, баллы сохраняются. |
| [70](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L70) | <code>L"Не планируется",</code> | b49 · Флажок 149. Вместе с b47 разрешает d46. Меняет ветвь тактики, баллы сохраняются. |
| [71](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L71) | <code>L"Приём прогестагенов",</code> | b50 · Конечный выход d47. Проверяется в строке 119. |
| [72](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L72) | <code>L"Снижение гормональной стимуляции (ВМС, КОК, аГнРГ)",</code> | b51 · Конечный выход d46. Проверяется в строке 120. |
| [73](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L73) | <code>L"Симптоматическая помощь",</code> | b52 · Пополнение через d41, d43, d44. Расходует d45, порог 1. |
| [74](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L74) | <code>L"Приём НПВС",</code> | b53 · Конечный выход d45. Пункт 2 выводится по ветви кода. |
| [75](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L75) | <code>L"Приём препаратов железа",</code> | b54 · Конечный выход d45. Пункт 3 выводится по ветви кода. |
| [76](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L76) | <code>L"УЗИ и осмотр гинеколога каждые 6–12 месяцев",</code> | b55 · Конечный выход d41, d42, d43, d44. Проверяется в строке 124. |
| [77](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L77) | <code>L"Проведение оперативного вмешательства",</code> | b56 · Конечный выход d42. В отчёте используется готовый список при winner=46. |
| [78](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L78) | <code>L"Проведение лучевой терапии",</code> | b57 · Конечный выход d42. В отчёте используется готовый список при winner=46. |
| [79](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L79) | <code>L"Проведение химиотерапии"};</code> | b58 · Конечный выход d42. В отчёте используется готовый список при winner=46. Здесь закрывается labels. |
| [80](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L80) | <code>⟨пусто⟩</code> | Пустая строка отделяет справочник от настроек отчёта. |

## Строки 81–93. Как программа пишет «1 балл» и «12 баллов»

Функция append дописывает фрагменты в один массив text. Функция points подбирает окончание. Обе работают с широкими строками, которые понимают функции Windows с суффиксом W.

| № | Код | Пояснение |
|---:|---|---|
| [81](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L81) | <code>constexpr COLORREF inputBG=RGB(198,199,251);</code> | Цвет формы задают три компонента RGB. Значение известно при компиляции. |
| [82](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L82) | <code>const wchar_t* upper[]={L"ЭНДОМЕТРИОЗ МАТКИ",L"ФИБРОМИОМА МАТКИ",L"АДЕНОМИОЗ МАТКИ",L"АДЕНОКАРЦИНОМА МАТКИ"};</code> | Четыре заглавных названия в порядке S1–S4. Индекс 0 соответствует b43. |
| [83](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L83) | <code>wchar_t text[16384];</code> | Общий буфер на 16 384 элемента wchar_t, включая завершающий ноль. В Windows каждый элемент занимает 2 байта. |
| [84](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L84) | <code>void append(const wchar_t* fmt,...){</code> | fmt задаёт шаблон, многоточие позволяет передать дополнительные значения под его спецификаторы. |
| [85](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L85) | <code>size_t i=wcslen(text);va_list args;va_start(args,fmt);</code> | i получает длину записанного текста. va_list описывает аргументы, va_start начинает их чтение после fmt. |
| [86](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L86) | <code>vswprintf(text+i,16384-i,fmt,args);va_end(args);</code> | Запись начинается с text+i. Остаётся 16384−i мест. va_end завершает работу со списком. Код не проверяет ошибку форматирования. |
| [87](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L87) | <code>}</code> | Закрывает append. Вызывающий код получает результат через общий буфер. |
| [88](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L88) | <code>const wchar_t* points(int n){</code> | Функция возвращает указатель на строковый литерал. n — неотрицательное количество баллов. |
| [89](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L89) | <code>if(n%100&gt;=11 &amp;&amp; n%100&lt;=14)return L"баллов";</code> | Сначала проверяются последние две цифры. Для 11–14 всегда нужно «баллов», даже если последняя цифра 1. |
| [90](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L90) | <code>if(n%10==1)return L"балл";</code> | При последней цифре 1 после исключений получаем «балл». Например, 21 балл. |
| [91](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L91) | <code>if(n%10&gt;=2 &amp;&amp; n%10&lt;=4)return L"балла";</code> | При последней цифре от 2 до 4 выбирается «балла». Например, 4 балла. |
| [92](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L92) | <code>return L"баллов";</code> | Все остальные случаи, включая 0, 5 и 10, получают «баллов». |
| [93](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L93) | <code>}</code> | Завершает выбор формы слова. Каждый путь уже вернул результат. |

## Строки 94–111. Четыре суммы и строка результата

Сначала на экран попадают все четыре суммы. Решение же уже записано в d.winner. Поэтому здесь нет поиска наибольшего числа среди четырёх строк.

| № | Код | Пояснение |
|---:|---|---|
| [94](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L94) | <code>void formatResult(const Diagnosis&amp; d){</code> | Получает результат по константной ссылке. Объект не копируется и не изменяется через d. |
| [95](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L95) | <code>text[0]=0;</code> | Нулевой символ в начале делает старый текст пустой строкой. Очищать весь массив не требуется. |
| [96](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L96) | <code>append(L"=== РЕЗУЛЬТАТЫ ДИАГНОСТИКИ ===\r\n\r\n");</code> | Печатает заголовок. Одна пара символов \r\n переводит строку в Windows, две оставляют интервал. |
| [97](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L97) | <code>for(int j=0;j&lt;4;++j)</code> | Индексы j от 0 до 3 перебирают четыре столбца. Телом цикла служит только следующая строка. |
| [98](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L98) | <code>append(L"%ls: %d %ls\r\n",labels[43+j],d.scores[j],points(d.scores[j]));</code> | Для j=0 подставляет labels[43], число scores[0] и его окончание. %ls принимает широкую строку, %d — int. |
| [99](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L99) | <code>append(L"\r\nВероятный диагноз: ");</code> | Один раз после цикла печатает начало итоговой строки. |
| [100](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L100) | <code>if (d.winner) append(L"%ls\r\n",upper[d.winner-43]);</code> | Положительный winner равен 43–46. Вычитание 43 превращает его в индекс 0–3 для upper. |
| [101](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L101) | <code>else if(d.tie) append(L"НЕОДНОЗНАЧНЫЙ РЕЗУЛЬТАТ\r\n");</code> | При winner=0 и tie=true пишет о нескольких равных лучших вариантах. |
| [102](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L102) | <code>else append(L"НЕДОСТАТОЧНО ДАННЫХ\r\n");</code> | Когда победителя и ничьей нет, показывает нехватку данных. |
| [103](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L103) | <code>if (d.candidates&gt;1){</code> | Полный список нужен только тогда, когда сеть достигла более одной позиции диагноза. |
| [104](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L104) | <code>append(L"Варианты по сети: ");</code> | Добавляет начало списка. |
| [105](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L105) | <code>bool first=true;</code> | Флаг первой записи нужен, чтобы не поставить запятую перед первым названием. |
| [106](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L106) | <code>for(int j=0;j&lt;4;++j) if(d.reached[j]){</code> | Перебирает четыре индекса. Внутренний блок выполняется только для достигнутых позиций. |
| [107](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L107) | <code>append(L"%ls%ls",first?L"":L", ",labels[43+j]);first=false;</code> | Тернарный оператор выбирает пустой префикс либо запятую с пробелом. После первой записи first становится false. |
| [108](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L108) | <code>}</code> | Закрывает условие внутри цикла. Далее проверяется следующий j. |
| [109](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L109) | <code>append(L".\r\n");</code> | Завершает список точкой и переводом строки. |
| [110](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L110) | <code>}</code> | Закрывает ветвь нескольких кандидатов. |
| [111](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L111) | <code>if (d.awaitingMRI) append(L"Для уточнения опухолевой ветви нужны сведения о контрастировании на МРТ.\r\n");</code> | Если в b40 осталась фишка, добавляет замечание о МРТ независимо от результата остальных ветвей. |

## Строки 112–125. Как выбирается текст о тактике

У этой части три ветви. Полезно поставить точку останова на строке 113 и посмотреть d.winner. У первого примера значение 43 приводит к строке 119.

| № | Код | Пояснение |
|---:|---|---|
| [112](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L112) | <code>append(L"\r\nМЕТОДЫ ЛЕЧЕНИЯ:\r\n");</code> | Добавляет общий заголовок раздела для любого исхода расчёта. |
| [113](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L113) | <code>if (!d.winner){</code> | Логическое отрицание ! даёт истину, когда winner равен нулю. |
| [114](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L114) | <code>append(L"Методы лечения не определены. Требуется уточнение диагноза.\r\n");</code> | Для ничьей и отсутствия кандидатов выводит одно сообщение об уточнении данных. |
| [115](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L115) | <code>} else if (d.winner==46){</code> | Если победитель есть, проверяет специальный случай b46. |
| [116](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L116) | <code>append(L"1. Хирургическое лечение.\r\n2. Лучевая терапия.\r\n3. Химиотерапия.\r\n");</code> | Выводит заранее составленный перечень для этой ветви. Позиции b56–b58 здесь по отдельности не читаются. |
| [117](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L117) | <code>append(L"Тактику определяет онколог после подтверждения диагноза и уточнения стадии.\r\n");</code> | Поясняет, кто принимает решение. Строка не меняет ни маркировку, ни баллы. |
| [118](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L118) | <code>} else {</code> | Оставшиеся возможные победители — b43, b44 и b45. Они используют общий шаблон. |
| [119](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L119) | <code>if(tokens(50))append(L"1. Гормональная терапия прогестагенами с учётом планирования беременности.\r\n");</code> | Если конечный остаток b50 ненулевой, выбирается первый вариант пункта 1. В примере 1 его создаёт d47. |
| [120](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L120) | <code>else if(tokens(51))append(L"1. Гормональная терапия с учётом противопоказаний и репродуктивных планов.\r\n");</code> | Если b50 пусто, проверяется b51. Он появляется после d46 с входом b49. |
| [121](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L121) | <code>else append(L"1. Выбор гормональной терапии после уточнения планов беременности.\r\n");</code> | Если ни одна из двух позиций не отмечена, текст предлагает уточнить планы. |
| [122](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L122) | <code>append(L"2. Симптоматическая помощь при боли, в том числе НПВС по назначению врача.\r\n");</code> | Второй пункт общий для трёх победителей. Отдельной проверки tokens(53) в строке нет. |
| [123](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L123) | <code>append(L"3. Препараты железа при подтверждённом дефиците.\r\n");</code> | Третий пункт также берётся из текста шаблона. Число фишек b54 не задаёт дозу. |
| [124](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L124) | <code>if(tokens(55))append(L"4. Наблюдение у гинеколога и контрольное УЗИ по плану врача.\r\n");</code> | Четвёртый пункт появляется при наличии фишки в b55. Количество больше единицы не повторит строку. |
| [125](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L125) | <code>}</code> | Завершает разветвление. Дальше все варианты переходят к общему тексту. |

## Строки 126–141. Рекомендации и шрифты

Примечание выбирается по первому истинному условию. Если кандидатов два и у них ничья, срабатывает строка 132, а строка 133 пропускается.

| № | Код | Пояснение |
|---:|---|---|
| [126](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L126) | <code>append(L"\r\n\r\nОБЩИЕ РЕКОМЕНДАЦИИ:\r\n");</code> | Начинает общий раздел и оставляет отступ после предыдущей группы. |
| [127](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L127) | <code>append(L"• Обратиться к гинекологу для уточнения диагноза.\r\n");</code> | Первый пункт печатается при любом результате. |
| [128](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L128) | <code>if(d.reached[3] &#124;&#124; d.awaitingMRI)append(L"• Обсудить с врачом консультацию онкогинеколога и гистологическое исследование.\r\n");</code> | Или достигнута b46, или осталась b40. Достаточно одного условия, даже если итоговый победитель другой. |
| [129](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L129) | <code>append(L"• Взять на консультацию результаты обследований.\r\n");</code> | Ещё одна постоянная строка. Программа не загружает файлы обследования. |
| [130](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L130) | <code>append(L"• При обильном кровотечении или резкой боли обратиться за неотложной помощью.\r\n");</code> | Общее предупреждение напечатано для всех примеров. Тяжесть симптомов программа здесь не вычисляет. |
| [131](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L131) | <code>append(L"\r\n\r\nПРИМЕЧАНИЕ: ");</code> | Ставит заголовок примечания после пустых строк. |
| [132](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L132) | <code>if(d.tie)append(L"У нескольких вариантов одинаковая сумма баллов.\r\n");</code> | Ничья имеет высший приоритет среди примечаний. |
| [133](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L133) | <code>else if(d.candidates&gt;1)append(L"Совпали признаки нескольких заболеваний. Нужна оценка специалиста.\r\n");</code> | При нескольких кандидатах без ничьей сообщает о совпадении признаков. |
| [134](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L134) | <code>else if(!d.winner)append(L"Отсутствие результата не исключает заболевания.\r\n");</code> | Если нет победителя и предыдущие условия ложны, поясняет смысл пустого итога. |
| [135](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L135) | <code>else append(L"Баллы отражают число совпадений с таблицей признаков.\r\n");</code> | Для единственного кандидата напоминает о природе баллов. |
| [136](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L136) | <code>append(L"Это учебная модель. Вывод программы не заменяет диагноз и назначения врача.");</code> | Всегда завершает текст предупреждением об учебном назначении. |
| [137](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L137) | <code>}</code> | Заканчивает formatResult. Содержимое text теперь можно передавать полю окна. |
| [138](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L138) | <code>⟨пусто⟩</code> | Пустая строка отделяет форматирование от функций интерфейса. |
| [139](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L139) | <code>HFONT font(int size,int weight){</code> | Вспомогательная функция принимает размер и насыщенность шрифта, возвращает его дескриптор. |
| [140](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L140) | <code>return CreateFontW(-px(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Arial");</code> | CreateFontW создаёт Arial. Отрицательная высота задаёт высоту символов без внутреннего интервала. 400 и 700 означают обычный и полужирный. |
| [141](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L141) | <code>}</code> | Закрывает font. Шрифты освобождаются в конце wWinMain. |

## Строки 142–157. Из чего состоит флажок

Для b18 вызов group использует a=16, y=344. Получаем y=344+26+(18−16)×25=420 до масштабирования. У флажка ID 118, а дескриптор лежит в box[18].

| № | Код | Пояснение |
|---:|---|---|
| [142](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L142) | <code>HWND item(const wchar_t* type,const wchar_t* name,int x,int y,int w,int h,DWORD style,int id,HFONT f){</code> | Создаёт элемент формы. Параметры задают класс, текст, положение, размеры, стиль, номер и шрифт. |
| [143](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L143) | <code>HWND control=CreateWindowExW(0,type,name,WS_CHILD&#124;WS_VISIBLE&#124;style,px(x),px(y),px(w),px(h),</code> | Создаёт видимый дочерний элемент. Побитовое ИЛИ объединяет стили. px масштабирует все четыре координаты и размера. |
| [144](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L144) | <code>win,(HMENU)(INT_PTR)id,instance,nullptr);</code> | win — родитель. У дочернего окна место параметра меню занимает числовой ID, приведённый через INT_PTR. |
| [145](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L145) | <code>SendMessageW(control,WM_SETFONT,(WPARAM)f,TRUE);</code> | Синхронно назначает шрифт. TRUE просит Windows перерисовать элемент. |
| [146](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L146) | <code>return control;</code> | Возвращает дескриптор, чтобы элемент можно было найти позже. |
| [147](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L147) | <code>}</code> | Конец item. Отдельной обработки неудачи создания дочернего элемента здесь нет. |
| [148](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L148) | <code>bool checked(HWND h){return SendMessageW(h,BM_GETCHECK,0,0)==BST_CHECKED;}</code> | Чтение. Сообщение BM_GETCHECK возвращает состояние. Истина получается только при BST_CHECKED. |
| [149](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L149) | <code>void check(HWND h,bool v){SendMessageW(h,BM_SETCHECK,v?BST_CHECKED:BST_UNCHECKED,0);}</code> | Запись. BM_SETCHECK программно ставит или снимает отметку согласно v. |
| [150](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L150) | <code>void group(const wchar_t* name,int a,int b,int x,int y){</code> | Начало группы с заголовком name. Диапазон позиций a…b включает обе границы. |
| [151](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L151) | <code>item(L"STATIC",name,x,y,460,24,SS_LEFT,0,bold);</code> | STATIC создаёт подпись без ввода. SS_LEFT выравнивает её влево, bold задаёт шрифт. |
| [152](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L152) | <code>for(int p=a;p&lt;=b;++p)</code> | Один проход на каждую позицию группы. |
| [153](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L153) | <code>box[p]=item(L"BUTTON",labels[p],x,y+26+(p-a)*25,470,24,WS_TABSTOP&#124;BS_AUTOCHECKBOX,100+p,body);</code> | Создаёт флажок с автоматическим переключением и переходом по Tab. Номер команды равен 100+p, шаг по высоте 25. |
| [154](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L154) | <code>}</code> | Завершает group. Промежуточные позиции между группами остаются без элемента. |
| [155](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L155) | <code>void button(const wchar_t* name,int x,int w,int id){</code> | Вспомогательная функция для кнопки с собственной шириной, абсциссой и ID. |
| [156](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L156) | <code>item(L"BUTTON",name,x,584,w,38,WS_TABSTOP&#124;(id==7?BS_DEFPUSHBUTTON:BS_PUSHBUTTON),id,id==7?bold:body);</code> | У всех кнопок y=584. При id=7 используется вид основной кнопки и полужирный текст. Остальные получают обычный стиль. |
| [157](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L157) | <code>}</code> | Закрывает button. Реакцию на нажатие определяет proc. |

## Строки 158–171. Загрузка примера и пять групп

load заменяет все видимые отметки. При переключении с примера 1 на пример 2 старые флажки не останутся включёнными, если их номеров нет в новой строке examples.

| № | Код | Пояснение |
|---:|---|---|
| [158](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L158) | <code>void load(int k){</code> | k выбирает строку массива examples. Ноль соответствует сбросу. |
| [159](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L159) | <code>for(int p=1;p&lt;=58;++p)if(box[p]){</code> | Проверяет номера 1…58. Условие box[p] пропускает позиции, для которых интерфейс не создавал флажок. |
| [160](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L160) | <code>bool v=false;</code> | Для каждого нового p начинает со значения «снято». |
| [161](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L161) | <code>for(int j:examples[k])if(j==p)v=true;</code> | Перебирает 16 ячеек выбранного примера. Совпадение включает v. Нули дополнения никогда не совпадут с p≥1. |
| [162](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L162) | <code>check(box[p],v);</code> | Применяет вычисленное значение к флажку, включая false для старых отметок. |
| [163](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L163) | <code>}</code> | Завершает цикл по позициям с существующим элементом. |
| [164](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L164) | <code>}</code> | Закрывает load. Расчёт начнётся только по отдельной команде. |
| [165](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L165) | <code>void init(){</code> | Начало создания содержимого формы. Функцию вызывает WM_CREATE. |
| [166](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L166) | <code>bold=font(17,700);body=font(16,400);printFont=font(18,400);</code> | Создаёт три шрифта. Аргументы 17, 16 и 18 задают размеры до масштабирования. |
| [167](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L167) | <code>group(L"Анамнез пациентки",1,11,26,21);</code> | Слева вверху размещает 11 признаков анамнеза, от b1 до b11. |
| [168](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L168) | <code>group(L"Осмотр гинеколога",16,21,26,344);</code> | Слева внизу создаёт 6 отметок осмотра, от b16 до b21. |
| [169](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L169) | <code>group(L"УЗИ",26,35,521,21);</code> | Справа вверху создаёт 10 отметок УЗИ, от b26 до b35. |
| [170](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L170) | <code>group(L"МРТ",41,42,521,317);</code> | Два варианта контрастирования занимают b41 и b42. |
| [171](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L171) | <code>group(L"Планирование беременности",48,49,521,421);</code> | Две отметки планирования занимают b48 и b49. Всего 11+6+10+2+2=31 флажок. |

## Строки 172–190. Кнопки и создание поля результата

В строке 180 закончилась инициализация формы. Со строки 181 начинается другая функция. Windows вызовет её, когда calculate создаст второе окно.

| № | Код | Пояснение |
|---:|---|---|
| [172](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L172) | <code>item(L"STATIC",L"Отметьте выявленные признаки или выберите учебный пример.",26,547,920,24,SS_LEFT,0,body);</code> | Статическая подсказка находится между группами полей и кнопками. |
| [173](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L173) | <code>for(int i=1;i&lt;=4;++i){</code> | Цикл создаёт четыре кнопки. Нумерация начинается с единицы, как в examples. |
| [174](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L174) | <code>wchar_t s[24];swprintf(s,24,L"Пример %d",i);</code> | Локальный буфер на 24 элемента получает текст с номером примера. %d заменяется числом i. |
| [175](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L175) | <code>button(s,26+(i-1)*115,105,i);</code> | Координата x принимает значения 26, 141, 256, 371. Номер кнопки совпадает с индексом примера. |
| [176](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L176) | <code>}</code> | Завершает создание кнопок примеров. |
| [177](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L177) | <code>button(L"Сбросить",608,136,5);</code> | Создаёт кнопку сброса с ID 5. Её обработчик вызовет load(0). |
| [178](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L178) | <code>button(L"Выполнение",763,220,7);</code> | Создаёт основную кнопку с ID 7. Именно этот номер проверяет строка 230. |
| [179](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L179) | <code>load(0);</code> | При открытии приводит все флажки к состоянию пустого примера. |
| [180](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L180) | <code>}</code> | Завершает init. Форма готова принимать команды. |
| [181](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L181) | <code>LRESULT CALLBACK resultProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){</code> | Оконная процедура результата получает окно, тип события и два параметра. CALLBACK задаёт соглашение вызова Windows. |
| [182](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L182) | <code>switch(msg){</code> | Выбирает обработчик по номеру сообщения msg. |
| [183](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L183) | <code>case WM_CREATE:</code> | Обработка момента создания второго окна. |
| [184](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L184) | <code>report=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",text,</code> | Поле EDIT получает отформатированный text и утопленную рамку WS_EX_CLIENTEDGE. |
| [185](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L185) | <code>WS_CHILD&#124;WS_VISIBLE&#124;WS_TABSTOP&#124;ES_MULTILINE&#124;ES_READONLY&#124;ES_AUTOVSCROLL&#124;WS_VSCROLL,</code> | Стили делают поле многострочным, доступным только для чтения, с вертикальной прокруткой и фокусом по Tab. |
| [186](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L186) | <code>0,0,0,0,h,(HMENU)80,instance,nullptr);</code> | Начальные размеры нулевые. Поле принадлежит h, имеет номер 80 и получит размеры при WM_SIZE. |
| [187](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L187) | <code>SendMessageW(report,WM_SETFONT,(WPARAM)printFont,TRUE);</code> | Назначает шрифт для вывода отчёта. |
| [188](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L188) | <code>SendMessageW(report,EM_SETMARGINS,EC_LEFTMARGIN&#124;EC_RIGHTMARGIN,MAKELPARAM(px(6),px(6)));</code> | Устанавливает левый и правый внутренние отступы по 6 единиц. MAKELPARAM объединяет их в одно значение. |
| [189](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L189) | <code>SendMessageW(report,EM_SETSEL,0,0);</code> | Ставит начало и конец выделения в позицию 0. Выделенных символов нет. |
| [190](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L190) | <code>return 0;</code> | Возвращает 0 в ответ на WM_CREATE, сообщая об успешной обработке. |

## Строки 191–204. Изменение размера и закрытие

Второе окно можно растянуть. Когда пользователь его закрывает, главное окно снова принимает ввод, а выбранные флажки остаются на месте.

| № | Код | Пояснение |
|---:|---|---|
| [191](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L191) | <code>case WM_SIZE:</code> | Обработка изменения клиентской области окна результата. |
| [192](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L192) | <code>if(wp!=SIZE_MINIMIZED)MoveWindow(report,px(12),px(12),LOWORD(lp)-px(24),HIWORD(lp)-px(24),TRUE);</code> | Если окно не свёрнуто, ширина и высота берутся из двух половин lp. Поле получает по 12 единиц внешнего отступа с каждой стороны. |
| [193](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L193) | <code>return 0;</code> | Сообщение обработано. Дальше Windows может перерисовать поле. |
| [194](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L194) | <code>case WM_GETMINMAXINFO:{</code> | Запрос ограничений изменения размера. Фигурная скобка даёт локальную область для m. |
| [195](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L195) | <code>MINMAXINFO* m=(MINMAXINFO*)lp;m-&gt;ptMinTrackSize={px(420),px(310)};return 0;</code> | Приводит lp к указателю на структуру Windows и записывает минимальный размер окна 420×310 с учётом масштаба. |
| [196](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L196) | <code>}</code> | Закрывает локальный блок ограничений. |
| [197](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L197) | <code>case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:</code> | Оба сообщения окраски ведут в одну ветвь. Поле только для чтения может запрашивать цвет как статический элемент. |
| [198](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L198) | <code>SetTextColor((HDC)wp,RGB(14,14,18));SetBkColor((HDC)wp,RGB(255,255,255));return (LRESULT)white;</code> | wp здесь хранит контекст рисования. Устанавливаются почти чёрный текст, белый фон и белая кисть. |
| [199](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L199) | <code>case WM_COMMAND: if(LOWORD(wp)==IDCANCEL){SendMessageW(h,WM_CLOSE,0,0);return 0;} break;</code> | Команда отмены приводит к WM_CLOSE. Для прочих команд break выходит из switch к стандартной обработке. |
| [200](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L200) | <code>case WM_CLOSE:EnableWindow(win,TRUE);DestroyWindow(h);SetActiveWindow(win);return 0;</code> | Вновь разрешает ввод в главном окне, уничтожает окно результата и активирует форму. |
| [201](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L201) | <code>case WM_DESTROY:results=nullptr;report=nullptr;return 0;</code> | Обнуляет оба дескриптора. Главное приложение продолжает работать. |
| [202](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L202) | <code>}</code> | Завершает выбор обработчика по msg. |
| [203](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L203) | <code>return DefWindowProcW(h,msg,wp,lp);</code> | Передаёт сообщения, которые программа не взяла на себя, стандартной процедуре Windows. |
| [204](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L204) | <code>}</code> | Конец resultProc. |

## Строки 205–219. Кнопка «Выполнение» и calculate

Ключевая строка 208 связывает интерфейс с моделью. Сначала завершается diagnose(input). Её результат получает formatResult. Только потом создаётся окно.

| № | Код | Пояснение |
|---:|---|---|
| [205](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L205) | <code>void calculate(){</code> | Функция начинает новый расчёт. Её вызывают кнопка с ID 7 и клавиша Enter. |
| [206](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L206) | <code>bool input[59]{};</code> | Создаёт 59 логических значений, изначально false. Позициям b1…b58 соответствуют индексы 1…58. |
| [207](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L207) | <code>for(int p=1;p&lt;=58;++p)input[p]=box[p] &amp;&amp; checked(box[p]);</code> | Короткое замыкание &amp;&amp; не даёт вызвать checked для пустого дескриптора. Видимый отмеченный флажок даёт true. |
| [208](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L208) | <code>formatResult(diagnose(input));</code> | Вычисляет Diagnosis и сразу превращает его вместе с выходами сети в текст. Временный объект живёт до конца выражения. |
| [209](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L209) | <code>RECT r{0,0,px(910),px(650)},parent{};</code> | Задаёт желаемый внутренний размер 910×650 и пустой прямоугольник для координат родителя. |
| [210](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L210) | <code>GetWindowRect(win,&amp;parent);</code> | Получает границы главной формы в экранных координатах. |
| [211](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L211) | <code>AdjustWindowRect(&amp;r,WS_OVERLAPPEDWINDOW,FALSE);</code> | Добавляет рамку и заголовок, чтобы внутренняя область сохранила заданный размер. Меню отсутствует. |
| [212](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L212) | <code>int w=r.right-r.left,h=r.bottom-r.top;</code> | Вычитает координаты левого и верхнего краёв из правого и нижнего. Получаются внешние размеры. |
| [213](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L213) | <code>results=CreateWindowW(L"PetriReport",L"Результаты диагностики и рекомендации",WS_OVERLAPPEDWINDOW,</code> | Начинает создание обычного изменяемого окна зарегистрированного класса PetriReport. |
| [214](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L214) | <code>(parent.left+parent.right-w)/2,(parent.top+parent.bottom-h)/2,w,h,win,nullptr,instance,nullptr);</code> | Центрирует окно над главной формой. win передаётся как владелец, h здесь означает высоту. При создании вызывается resultProc. |
| [215](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L215) | <code>if(!results){MessageBoxW(win,L"Не удалось открыть результаты.",L"Ошибка",MB_ICONERROR);return;}</code> | При ошибке показывает сообщение и завершает calculate. Главное окно остаётся доступным. |
| [216](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L216) | <code>EnableWindow(win,FALSE);ShowWindow(results,SW_SHOW);SetFocus(report);</code> | Блокирует главную форму, показывает результат и передаёт фокус полю. Оба окна используют один цикл сообщений. |
| [217](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L217) | <code>SendMessageW(report,EM_SETSEL,0,0);</code> | После получения фокуса ещё раз убирает выделение и возвращает курсор в начало. |
| [218](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L218) | <code>SendMessageW(report,EM_SCROLLCARET,0,0);</code> | Прокручивает содержимое к курсору. Пользователь сразу видит заголовок. |
| [219](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L219) | <code>}</code> | Завершает расчёт и показ окна. Цикл приложения продолжает обрабатывать сообщения. |

## Строки 220–236. Как нажатие попадает в программу

Одинаковое сообщение WM_COMMAND приходит от многих элементов. Верхняя часть wp говорит о событии, нижняя даёт ID элемента. Например, 141 означает флажок b41.

| № | Код | Пояснение |
|---:|---|---|
| [220](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L220) | <code>LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){</code> | Главная оконная процедура. Windows вызывает её при событиях формы win. |
| [221](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L221) | <code>switch(msg){</code> | Выбирает ветвь по сообщению. |
| [222](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L222) | <code>case WM_CREATE:win=h;init();return 0;</code> | При создании запоминает h до вызова init. Создаваемым элементам уже нужен родитель win. |
| [223](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L223) | <code>case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:</code> | Две метки используют общий обработчик оформления подписей и кнопок. |
| [224](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L224) | <code>SetTextColor((HDC)wp,RGB(16,17,46));SetBkColor((HDC)wp,inputBG);return (LRESULT)lavender;</code> | Применяет тёмный цвет текста и лавандовый фон. Возвращает кисть для окраски. |
| [225](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L225) | <code>case WM_COMMAND:{</code> | Начинает локальный блок обработки команд от элементов формы. |
| [226](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L226) | <code>if(HIWORD(wp)!=BN_CLICKED)break;</code> | Если код уведомления отличается от BN_CLICKED, прекращает эту ветвь. Стандартную обработку выполнит строка 243. |
| [227](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L227) | <code>int id=LOWORD(wp);</code> | Из младших 16 бит wp получает числовой идентификатор команды. |
| [228](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L228) | <code>if(id&gt;=1&amp;&amp;id&lt;=4)load(id);</code> | ID 1–4 выбирают соответствующий пример. Отметки меняются без запуска модели. |
| [229](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L229) | <code>else if(id==5)load(0);</code> | ID 5 загружает пустой набор и сбрасывает флажки. |
| [230](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L230) | <code>else if(id==7)calculate();</code> | ID 7 передаёт управление calculate. Здесь начинается путь от кнопки к модели. |
| [231](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L231) | <code>else if(id&gt;=101&amp;&amp;id&lt;=158){</code> | Проверяет диапазон идентификаторов флажков. Не всем номерам в нём соответствуют созданные элементы. |
| [232](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L232) | <code>int p=id-100;</code> | Вычитает базовое смещение. Например, 141−100=41. |
| [233](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L233) | <code>if(checked(box[p])){</code> | Исключать вторую отметку нужно только при включении. Можно снять обе и оставить данные неизвестными. |
| [234](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L234) | <code>if(p==41&#124;&#124;p==42)check(box[83-p],false);</code> | 41+42=83. При p=41 сбрасывается 42, при p=42 сбрасывается 41. Это варианты МРТ. |
| [235](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L235) | <code>if(p==48&#124;&#124;p==49)check(box[97-p],false);</code> | 48+49=97. Для планирования беременности снимается противоположный флажок. |
| [236](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L236) | <code>if(p==29&#124;&#124;p==30)check(box[59-p],false);</code> | 29+30=59. Выбор множественных узлов снимает отметку единичных и наоборот. |

## Строки 237–253. Окончание proc и запуск wWinMain

Код запуска расположен почти в конце файла. При старте Windows передаёт управление через библиотеку времени выполнения в wWinMain, а не в первую функцию в тексте файла.

| № | Код | Пояснение |
|---:|---|---|
| [237](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L237) | <code>}</code> | Закрывает условие для только что включённого флажка. |
| [238](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L238) | <code>}</code> | Закрывает проверку диапазона ID 101–158. |
| [239](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L239) | <code>return 0;</code> | Завершает обработку уведомления о нажатии. |
| [240](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L240) | <code>}</code> | Конец локальной области WM_COMMAND. |
| [241](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L241) | <code>case WM_DESTROY:PostQuitMessage(0);return 0;</code> | При уничтожении главной формы помещает WM_QUIT в очередь. Цикл GetMessageW сможет завершиться. |
| [242](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L242) | <code>}</code> | Закрывает switch основной формы. |
| [243](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L243) | <code>return DefWindowProcW(h,msg,wp,lp);</code> | Передаёт прочие сообщения Windows, включая стандартную реакцию на крестик главного окна. |
| [244](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L244) | <code>}</code> | Закрывает proc. |
| [245](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L245) | <code>}</code> | Завершает безымянное пространство имён, начатое в строке 14. |
| [246](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L246) | <code>int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR,int show){</code> | Точка входа графического приложения. hi — экземпляр, show — начальный режим показа. Два неиспользуемых параметра оставлены без имён. |
| [247](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L247) | <code>instance=hi;SetProcessDPIAware();InitCommonControls();</code> | Сохраняет hi, объявляет системную DPI-осведомлённость процесса и инициализирует общие элементы управления. |
| [248](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L248) | <code>HDC dc=GetDC(nullptr);scale=GetDeviceCaps(dc,LOGPIXELSY)*100/96;ReleaseDC(nullptr,dc);</code> | Запрашивает экранный контекст, вычисляет масштаб от базовых 96 DPI и освобождает контекст. При 144 DPI получается 150 %. |
| [249](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L249) | <code>RECT desk{};SystemParametersInfoW(SPI_GETWORKAREA,0,&amp;desk,0);</code> | Получает рабочую область основного экрана, как правило без панели задач. |
| [250](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L250) | <code>if(desk.bottom&gt;desk.top+80 &amp;&amp; px(650)&gt;desk.bottom-desk.top-80)scale=(desk.bottom-desk.top-80)*100/650;</code> | Если по высоте не хватает места, уменьшает масштаб для высоты 650 с запасом 80 пикселей. Деление целочисленное. |
| [251](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L251) | <code>if(desk.right&gt;desk.left+40 &amp;&amp; px(1010)&gt;desk.right-desk.left-40)scale=(desk.right-desk.left-40)*100/1010;</code> | Аналогичная проверка ширины 1010 с запасом 40 пикселей. Может ещё уменьшить масштаб. |
| [252](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L252) | <code>lavender=CreateSolidBrush(inputBG);</code> | Создаёт сплошную кисть главного окна из inputBG. |
| [253](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L253) | <code>white=CreateSolidBrush(RGB(255,255,255));pink=CreateSolidBrush(RGB(250,198,211));</code> | Создаёт белую кисть текста и розовую кисть фона окна результатов. |

## Строки 254–266. Регистрация двух окон

Класс окна Windows — набор параметров, по которым система создаёт окно. Программа регистрирует два класса, используя одну структуру w. Их отличают имя, процедура и фон.

| № | Код | Пояснение |
|---:|---|---|
| [254](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L254) | <code>WNDCLASSW w{};w.lpfnWndProc=proc;w.hInstance=hi;w.lpszClassName=L"PetriNet58";</code> | Обнуляет WNDCLASSW. Устанавливает proc, экземпляр и имя класса главного окна PetriNet58. |
| [255](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L255) | <code>w.hCursor=LoadCursorW(nullptr,IDC_ARROW);w.hbrBackground=lavender;</code> | Выбирает стандартную стрелку курсора и светло-фиолетовую кисть. |
| [256](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L256) | <code>if(!RegisterClassW(&amp;w))return 1;</code> | Регистрирует класс главной формы. При ошибке завершает программу с кодом 1. |
| [257](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L257) | <code>w.lpfnWndProc=resultProc;w.lpszClassName=L"PetriReport";w.hbrBackground=pink;</code> | Переиспользует структуру. Для PetriReport меняет процедуру на resultProc, имя класса и фон. Курсор и экземпляр сохраняются. |
| [258](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L258) | <code>if(!RegisterClassW(&amp;w))return 1;</code> | Регистрирует класс результата с тем же кодом ошибки. Само окно создастся только в calculate. |
| [259](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L259) | <code>DWORD style=WS_CAPTION&#124;WS_SYSMENU&#124;WS_MINIMIZEBOX;</code> | Объединяет заголовок, системное меню и сворачивание. Изменяемая рамка и разворачивание не запрошены. |
| [260](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L260) | <code>RECT r{0,0,px(1010),px(650)};AdjustWindowRect(&amp;r,style,FALSE);</code> | Из требуемого размера клиентской области 1010×650 рассчитывает внешний прямоугольник. |
| [261](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L261) | <code>int width=r.right-r.left,height=r.bottom-r.top;</code> | Определяет ширину и высоту всего окна, включая оформление. |
| [262](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L262) | <code>HWND h=CreateWindowW(L"PetriNet58",L"Диагностика гинекологических заболеваний  •  Учебная модель",style,</code> | Просит Windows создать главную форму с заданными заголовком и стилем. WM_CREATE вызовет proc ещё до возврата функции. |
| [263](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L263) | <code>(desk.left+desk.right-width)/2,(desk.top+desk.bottom-height)/2,width,height,nullptr,nullptr,hi,nullptr);</code> | Вычисляет координаты центра рабочей области с поправкой на размеры формы. Нет владельца и меню. |
| [264](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L264) | <code>if(!h)return 2;</code> | Если дескриптор не получен, завершает работу с кодом 2. |
| [265](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L265) | <code>ShowWindow(h,show);UpdateWindow(h);</code> | Показывает форму в запрошенном режиме и инициирует обновление требующей перерисовки области. |
| [266](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L266) | <code>MSG msg{};</code> | Готовит структуру MSG, куда система будет помещать сообщения. |

## Строки 267–280. Цикл сообщений и горячие клавиши

В программе два разных цикла. Этот цикл ждёт действий человека до закрытия приложения. Цикл petri_run выполняется только во время одного расчёта.

| № | Код | Пояснение |
|---:|---|---|
| [267](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L267) | <code>while(GetMessageW(&amp;msg,nullptr,0,0)&gt;0){</code> | Получает сообщение из очереди потока и ждёт при её пустоте. Для WM_QUIT результат 0. Ошибка −1 здесь также завершит цикл. |
| [268](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L268) | <code>if(msg.message==WM_KEYDOWN){</code> | Проверяет нажатие клавиши до обычной диспетчеризации. |
| [269](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L269) | <code>if(results &amp;&amp; msg.wParam==VK_ESCAPE){SendMessageW(results,WM_CLOSE,0,0);continue;}</code> | Когда результат открыт, Esc отправляет ему WM_CLOSE. continue исключает повторную обработку этой клавиши. |
| [270](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L270) | <code>if(results &amp;&amp; msg.wParam=='A' &amp;&amp; (GetKeyState(VK_CONTROL)&amp;0x8000)){</code> | При открытом результате проверяет клавишу A и старший бит состояния Ctrl. Маска 0x8000 означает удержание клавиши. |
| [271](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L271) | <code>SendMessageW(report,EM_SETSEL,0,-1);continue;</code> | Выделяет текст от начала до конца. Копирование Ctrl+C выполняет само стандартное поле EDIT. |
| [272](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L272) | <code>}</code> | Закрывает специальную обработку Ctrl+A. |
| [273](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L273) | <code>if(!results &amp;&amp; msg.wParam==VK_RETURN){calculate();continue;}</code> | Если второго окна нет, Enter вызывает calculate независимо от текущего фокуса. continue начинает следующий проход. |
| [274](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L274) | <code>}</code> | Конец блока клавиатурных сокращений. |
| [275](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L275) | <code>if(!IsDialogMessageW(results?results:h,&amp;msg)){TranslateMessage(&amp;msg);DispatchMessageW(&amp;msg);}</code> | IsDialogMessageW даёт активной форме обработать навигацию. Остальные события переводятся в символьные сообщения и направляются оконной процедуре. |
| [276](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L276) | <code>}</code> | Завершает тело цикла. Следующая итерация ждёт новое сообщение. |
| [277](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L277) | <code>DeleteObject(body);DeleteObject(bold);DeleteObject(printFont);</code> | После выхода из цикла освобождает три созданных шрифта GDI. |
| [278](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L278) | <code>DeleteObject(white);DeleteObject(pink);DeleteObject(lavender);</code> | Освобождает три кисти. Это парная операция к CreateSolidBrush. |
| [279](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L279) | <code>return 0;</code> | Обычное завершение возвращает код 0. |
| [280](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/main.cpp#L280) | <code>}</code> | Закрывает wWinMain и завершает файл. |
