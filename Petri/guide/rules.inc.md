# rules.inc · Правила всех 47 переходов

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc) · [PDF, стр. 40–42](guide.pdf#page=40)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–15. Анамнез и первые пороги

В левой вложенной группе указаны пары «позиция, вес». Справа перечислены выходы. У d12 число 6 задаёт расход фишек за один шаг. Это одна дуга с весом 6.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L1) | <code>{{{1, 1}}, {12, 13, 14}}, // d1</code> | d1 расходует 1 из b1. Добавляет по 1 в b12, b13, b14. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L2) | <code>{{{2, 1}}, {12, 13}}, // d2</code> | d2 расходует 1 из b2. Добавляет по 1 в b12, b13. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L3) | <code>{{{3, 1}}, {12, 13, 14, 15}}, // d3</code> | d3 расходует 1 из b3. Добавляет по 1 в b12, b13, b14, b15. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L4) | <code>{{{4, 1}}, {12, 13, 14}}, // d4</code> | d4 расходует 1 из b4. Добавляет по 1 в b12, b13, b14. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L5) | <code>{{{5, 1}}, {12, 13, 14}}, // d5</code> | d5 расходует 1 из b5. Добавляет по 1 в b12, b13, b14. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L6) | <code>{{{6, 1}}, {12, 13}}, // d6</code> | d6 расходует 1 из b6. Добавляет по 1 в b12, b13. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L7) | <code>{{{7, 1}}, {12, 13, 14}}, // d7</code> | d7 расходует 1 из b7. Добавляет по 1 в b12, b13, b14. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L8) | <code>{{{8, 1}}, {15}}, // d8</code> | d8 расходует 1 из b8. Добавляет 1 в b15. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L9) | <code>{{{9, 1}}, {12, 13}}, // d9</code> | d9 расходует 1 из b9. Добавляет по 1 в b12, b13. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L10) | <code>{{{10, 1}}, {12, 13, 15}}, // d10</code> | d10 расходует 1 из b10. Добавляет по 1 в b12, b13, b15. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L11) | <code>{{{11, 1}}, {12, 13, 14, 15}}, // d11</code> | d11 расходует 1 из b11. Добавляет по 1 в b12, b13, b14, b15. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L12) | <code>{{{12, 6}}, {22}}, // d12</code> | d12 расходует 6 из b12. Добавляет 1 в b22. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L13) | <code>{{{13, 6}}, {23}}, // d13</code> | d13 расходует 6 из b13. Добавляет 1 в b23. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L14) | <code>{{{14, 4}}, {24}}, // d14</code> | d14 расходует 4 из b14. Добавляет 1 в b24. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L15) | <code>{{{15, 2}}, {25}}, // d15</code> | d15 расходует 2 из b15. Добавляет 1 в b25. |

## Строки 16–31. Входы осмотра и накопители УЗИ

Сравните d18 и d22. Первый даёт по фишке в b22 и b24. Второй берёт одну фишку из b22. Поэтому несколько разных путей могут увеличить одну и ту же позицию.

| № | Код | Пояснение |
|---:|---|---|
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L16) | <code>{{{16, 1}}, {23, 24, 25}}, // d16</code> | d16 расходует 1 из b16. Добавляет по 1 в b23, b24, b25. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L17) | <code>{{{17, 1}}, {25}}, // d17</code> | d17 расходует 1 из b17. Добавляет 1 в b25. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L18) | <code>{{{18, 1}}, {22, 24}}, // d18</code> | d18 расходует 1 из b18. Добавляет по 1 в b22, b24. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L19) | <code>{{{19, 1}}, {23}}, // d19</code> | d19 расходует 1 из b19. Добавляет 1 в b23. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L20) | <code>{{{20, 1}}, {23}}, // d20</code> | d20 расходует 1 из b20. Добавляет 1 в b23. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L21) | <code>{{{21, 1}}, {23}}, // d21</code> | d21 расходует 1 из b21. Добавляет 1 в b23. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L22) | <code>{{{22, 1}}, {36}}, // d22</code> | d22 расходует 1 из b22. Добавляет 1 в b36. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L23) | <code>{{{23, 4}}, {37}}, // d23</code> | d23 расходует 4 из b23. Добавляет 1 в b37. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L24) | <code>{{{24, 2}}, {38}}, // d24</code> | d24 расходует 2 из b24. Добавляет 1 в b38. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L25) | <code>{{{25, 2}}, {39}}, // d25</code> | d25 расходует 2 из b25. Добавляет 1 в b39. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L26) | <code>{{{26, 1}}, {36, 37, 38}}, // d26</code> | d26 расходует 1 из b26. Добавляет по 1 в b36, b37, b38. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L27) | <code>{{{27, 1}}, {36, 37, 39}}, // d27</code> | d27 расходует 1 из b27. Добавляет по 1 в b36, b37, b39. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L28) | <code>{{{28, 1}}, {37, 38}}, // d28</code> | d28 расходует 1 из b28. Добавляет по 1 в b37, b38. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L29) | <code>{{{29, 1}}, {36, 37, 38}}, // d29</code> | d29 расходует 1 из b29. Добавляет по 1 в b36, b37, b38. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L30) | <code>{{{30, 1}}, {36, 37, 39}}, // d30</code> | d30 расходует 1 из b30. Добавляет по 1 в b36, b37, b39. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L31) | <code>{{{31, 1}}, {37}}, // d31</code> | d31 расходует 1 из b31. Добавляет 1 в b37. |

## Строки 32–47. От результатов обследований до выходов

У d36 два одновременных условия. Для d37 и d38 нужен общий вход b40. Правила d41–d44 расходуют позиции диагноза, и поэтому их достижение запоминается заранее.

| № | Код | Пояснение |
|---:|---|---|
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L32) | <code>{{{32, 1}}, {37, 38}}, // d32</code> | d32 расходует 1 из b32. Добавляет по 1 в b37, b38. |
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L33) | <code>{{{33, 1}}, {36, 38, 39}}, // d33</code> | d33 расходует 1 из b33. Добавляет по 1 в b36, b38, b39. |
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L34) | <code>{{{34, 1}}, {38}}, // d34</code> | d34 расходует 1 из b34. Добавляет 1 в b38. |
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L35) | <code>{{{35, 1}}, {39}}, // d35</code> | d35 расходует 1 из b35. Добавляет 1 в b39. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L36) | <code>{{{37, 6}, {39, 4}}, {40}}, // d36</code> | d36 расходует 6 из b37, 4 из b39. Добавляет 1 в b40. |
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L37) | <code>{{{40, 1}, {41, 1}}, {46}}, // d37</code> | d37 расходует 1 из b40, 1 из b41. Добавляет 1 в b46. |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L38) | <code>{{{40, 1}, {42, 1}}, {44}}, // d38</code> | d38 расходует 1 из b40, 1 из b42. Добавляет 1 в b44. |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L39) | <code>{{{36, 5}}, {43}}, // d39</code> | d39 расходует 5 из b36. Добавляет 1 в b43. |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L40) | <code>{{{38, 5}}, {45}}, // d40</code> | d40 расходует 5 из b38. Добавляет 1 в b45. |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L41) | <code>{{{44, 1}}, {47, 52, 55}}, // d41</code> | d41 расходует 1 из b44. Добавляет по 1 в b47, b52, b55. |
| [42](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L42) | <code>{{{46, 1}}, {55, 56, 57, 58}}, // d42</code> | d42 расходует 1 из b46. Добавляет по 1 в b55, b56, b57, b58. |
| [43](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L43) | <code>{{{43, 1}}, {47, 52, 55}}, // d43</code> | d43 расходует 1 из b43. Добавляет по 1 в b47, b52, b55. |
| [44](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L44) | <code>{{{45, 1}}, {47, 52, 55}}, // d44</code> | d44 расходует 1 из b45. Добавляет по 1 в b47, b52, b55. |
| [45](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L45) | <code>{{{52, 1}}, {53, 54}}, // d45</code> | d45 расходует 1 из b52. Добавляет по 1 в b53, b54. |
| [46](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L46) | <code>{{{47, 1}, {49, 1}}, {51}}, // d46</code> | d46 расходует 1 из b47, 1 из b49. Добавляет 1 в b51. |
| [47](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/rules.inc#L47) | <code>{{{47, 1}, {48, 1}}, {50}}, // d47</code> | d47 расходует 1 из b47, 1 из b48. Добавляет 1 в b50. |
