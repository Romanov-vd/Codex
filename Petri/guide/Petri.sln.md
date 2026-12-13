# Petri.sln · Решение Visual Studio

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln) · [PDF, стр. 49](guide.pdf#page=49)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–18. Как Visual Studio находит проект

Файл решения связывает имя проекта, путь к нему и варианты сборки. Его читает среда разработки. Эти строки не исполняются при нажатии «Выполнение».

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L1) | <code>Microsoft Visual Studio Solution File, Format Version 12.00</code> | Сигнатура файла решения и номер версии формата 12.00. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L2) | <code># Visual Studio Version 17</code> | Комментарий о поколении среды. Версия 17 соответствует Visual Studio 2022. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L3) | <code>VisualStudioVersion = 17.0.31903.59</code> | Версия Visual Studio, указанная в заголовке решения. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L4) | <code>MinimumVisualStudioVersion = 10.0.40219.1</code> | Нижняя граница чтения формата решения. Для фактической сборки нужны поддержка C++17 и подходящий SDK. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L5) | <code>Project("{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}") = "Petri", "Petri.vcxproj", "{C41D8E96-5A1C-462E-B8E7-594426C527A8}"</code> | Первый GUID обозначает тип проекта C++. Далее следуют имя Petri, относительный путь к проекту и его уникальный GUID. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L6) | <code>EndProject</code> | Закрывает запись единственного проекта решения. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L7) | <code>Global</code> | Начинает общие настройки решения. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L8) | <code>GlobalSection(SolutionConfigurationPlatforms) = preSolution</code> | Секция перечисляет доступные комбинации конфигураций и платформ до загрузки проектов. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L9) | <code>Debug&#124;x64 = Debug&#124;x64</code> | Предлагает отладочную сборку для 64-разрядной Windows. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L10) | <code>Release&#124;x64 = Release&#124;x64</code> | Предлагает обычную сборку Release для той же платформы. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L11) | <code>EndGlobalSection</code> | Завершает перечень вариантов. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L12) | <code>GlobalSection(ProjectConfigurationPlatforms) = postSolution</code> | Задаёт соответствие конфигураций решения и конкретного проекта после его загрузки. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L13) | <code>{C41D8E96-5A1C-462E-B8E7-594426C527A8}.Debug&#124;x64.ActiveCfg = Debug&#124;x64</code> | В режиме Debug выбирается Debug проекта Petri для x64. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L14) | <code>{C41D8E96-5A1C-462E-B8E7-594426C527A8}.Debug&#124;x64.Build.0 = Debug&#124;x64</code> | Build.0 включает этот проект в сборку решения Debug. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L15) | <code>{C41D8E96-5A1C-462E-B8E7-594426C527A8}.Release&#124;x64.ActiveCfg = Release&#124;x64</code> | В режиме Release назначается конфигурация Release проекта Petri для x64. |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L16) | <code>{C41D8E96-5A1C-462E-B8E7-594426C527A8}.Release&#124;x64.Build.0 = Release&#124;x64</code> | Build.0 включает Petri в сборку решения Release. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L17) | <code>EndGlobalSection</code> | Заканчивает таблицу соответствий. |
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.sln#L18) | <code>EndGlobal</code> | Конец общей части и файла решения. |
