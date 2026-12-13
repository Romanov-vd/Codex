# transitions.csv · Связь строк с дугами Visio

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv) · [PDF, стр. 43–45](guide.pdf#page=43)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–16. Как сверить код с Visio

В CSV есть заголовок, поэтому d1 лежит в строке 2, а d15 в строке 16. Для d1 связь с Visio задают четыре номера. По ним можно найти вход и три выхода в исходной схеме сети.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L1) | <code>Переход;Входы (вес × позиция);Выходы;Номера дуг в Visio</code> | Заголовок. Четыре поля разделяются точкой с запятой. В последнем поле через запятую перечислены номера фигур соединителей в Visio. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L2) | <code>d1;b1;b12 + b13 + b14;47, 641, 642, 643</code> | d1 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L3) | <code>d2;b2;b12 + b13;48, 644, 645</code> | d2 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L4) | <code>d3;b3;b12 + b13 + b14 + b15;49, 646, 647, 648, 649</code> | d3 · Входных дуг 1, выходных 4. Один вход с единичным весом. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L5) | <code>d4;b4;b12 + b13 + b14;50, 650, 651, 652</code> | d4 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L6) | <code>d5;b5;b12 + b13 + b14;51, 653, 654, 655</code> | d5 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L7) | <code>d6;b6;b12 + b13;52, 656, 657</code> | d6 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L8) | <code>d7;b7;b12 + b13 + b14;53, 658, 659, 660</code> | d7 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L9) | <code>d8;b8;b15;54, 661</code> | d8 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L10) | <code>d9;b9;b12 + b13;611, 662, 663</code> | d9 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L11) | <code>d10;b10;b12 + b13 + b15;615, 664, 665, 666</code> | d10 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L12) | <code>d11;b11;b12 + b13 + b14 + b15;619, 667, 668, 669, 670</code> | d11 · Входных дуг 1, выходных 4. Один вход с единичным весом. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L13) | <code>d12;6 × b12;b22;623, 720</code> | d12 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 6. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L14) | <code>d13;6 × b13;b23;627, 721</code> | d13 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 6. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L15) | <code>d14;4 × b14;b24;631, 722</code> | d14 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 4. |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L16) | <code>d15;2 × b15;b25;635, 723</code> | d15 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 2. |

## Строки 17–32. Дуги осмотра и УЗИ

Знак «+» между выходами означает создание фишки в каждой указанной позиции. Между входами он требует одновременного наличия всех указанных фишек.

| № | Код | Пояснение |
|---:|---|---|
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L17) | <code>d16;b16;b23 + b24 + b25;681, 711, 712, 713</code> | d16 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L18) | <code>d17;b17;b25;673, 714</code> | d17 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L19) | <code>d18;b18;b22 + b24;677, 715, 716</code> | d18 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L20) | <code>d19;b19;b23;685, 717</code> | d19 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L21) | <code>d20;b20;b23;689, 718</code> | d20 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L22) | <code>d21;b21;b23;693, 719</code> | d21 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L23) | <code>d22;b22;b36;697, 803</code> | d22 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L24) | <code>d23;4 × b23;b37;701, 804</code> | d23 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 4. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L25) | <code>d24;2 × b24;b38;705, 805</code> | d24 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 2. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L26) | <code>d25;2 × b25;b39;709, 806</code> | d25 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 2. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L27) | <code>d26;b26;b36 + b37 + b38;754, 780, 781, 782</code> | d26 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L28) | <code>d27;b27;b36 + b37 + b39;730, 784, 785, 786</code> | d27 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L29) | <code>d28;b28;b37 + b38;746, 783, 787</code> | d28 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L30) | <code>d29;b29;b36 + b37 + b38;726, 788, 789, 790</code> | d29 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L31) | <code>d30;b30;b36 + b37 + b39;734, 792, 793, 794</code> | d30 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L32) | <code>d31;b31;b37;738, 795</code> | d31 · Входных дуг 1, выходных 1. Один вход с единичным весом. |

## Строки 33–48. Последние дуги и контроль количества

В сети 52 входные и 91 выходная дуга. Вместе их 143. Больший вес входной дуги меняет число расходуемых фишек, но не количество соединителей. Этот CSV служит для сверки. Программа использует rules.inc.

| № | Код | Пояснение |
|---:|---|---|
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L33) | <code>d32;b32;b37 + b38;742, 796, 797</code> | d32 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L34) | <code>d33;b33;b36 + b38 + b39;750, 798, 799, 800</code> | d33 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L35) | <code>d34;b34;b38;758, 801</code> | d34 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L36) | <code>d35;b35;b39;762, 802</code> | d35 · Входных дуг 1, выходных 1. Один вход с единичным весом. |
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L37) | <code>d36;6 × b37 + 4 × b39;b40;766, 778, 1243</code> | d36 · Входных дуг 2, выходных 1. Суммарный расход за одно срабатывание равен 10. |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L38) | <code>d37;b40 + b41;b46;826, 836, 854</code> | d37 · Входных дуг 2, выходных 1. Суммарный расход за одно срабатывание равен 2. |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L39) | <code>d38;b40 + b42;b44;809, 830, 853</code> | d38 · Входных дуг 2, выходных 1. Суммарный расход за одно срабатывание равен 2. |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L40) | <code>d39;5 × b36;b43;774, 1250</code> | d39 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 5. |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L41) | <code>d40;5 × b38;b45;770, 1249</code> | d40 · Входных дуг 1, выходных 1. Суммарный расход за одно срабатывание равен 5. |
| [42](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L42) | <code>d41;b44;b47 + b52 + b55;855, 863, 886, 1265</code> | d41 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [43](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L43) | <code>d42;b46;b55 + b56 + b57 + b58;857, 904, 905, 906, 1266</code> | d42 · Входных дуг 1, выходных 4. Один вход с единичным весом. |
| [44](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L44) | <code>d43;b43;b47 + b52 + b55;817, 864, 884, 1263</code> | d43 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [45](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L45) | <code>d44;b45;b47 + b52 + b55;821, 862, 885, 1264</code> | d44 · Входных дуг 1, выходных 3. Один вход с единичным весом. |
| [46](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L46) | <code>d45;b52;b53 + b54;887, 889, 1292</code> | d45 · Входных дуг 1, выходных 2. Один вход с единичным весом. |
| [47](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L47) | <code>d46;b47 + b49;b51;874, 875, 877</code> | d46 · Входных дуг 2, выходных 1. Суммарный расход за одно срабатывание равен 2. |
| [48](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/transitions.csv#L48) | <code>d47;b47 + b48;b50;872, 873, 876</code> | d47 · Входных дуг 2, выходных 1. Суммарный расход за одно срабатывание равен 2. |
