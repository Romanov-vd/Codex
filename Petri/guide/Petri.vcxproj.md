# Petri.vcxproj · Параметры компилятора и компоновщика

[К оглавлению](README.md) · [Открыть файл](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj) · [PDF, стр. 50–52](guide.pdf#page=50)

Нажмите на номер строки для перехода к исходнику. Строки в таблице приведены без начальных отступов.

## Строки 1–17. Платформа и тип проекта

Petri.vcxproj — XML для системы MSBuild. Открывающие и закрывающие теги группируют параметры. Выражение $(имя) подставляет значение свойства в момент сборки.

| № | Код | Пояснение |
|---:|---|---|
| [1](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L1) | <code>&lt;?xml version="1.0" encoding="utf-8"?&gt;</code> | Заголовок XML указывает версию формата и кодировку самого файла проекта. |
| [2](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L2) | <code>&lt;Project DefaultTargets="Build" xmlns="http://schemas.microsoft.com/developer/msbuild/2003"&gt;</code> | Корневой элемент MSBuild. По умолчанию выбирается цель Build, пространство имён описывает формат проекта. |
| [3](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L3) | <code>&lt;ItemGroup Label="ProjectConfigurations"&gt;</code> | Начало списка возможных конфигураций. |
| [4](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L4) | <code>&lt;ProjectConfiguration Include="Debug&#124;x64"&gt;&lt;Configuration&gt;Debug&lt;/Configuration&gt;&lt;Platform&gt;x64&lt;/Platform&gt;&lt;/ProjectConfiguration&gt;</code> | Связывает имя Debug с платформой x64. |
| [5](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L5) | <code>&lt;ProjectConfiguration Include="Release&#124;x64"&gt;&lt;Configuration&gt;Release&lt;/Configuration&gt;&lt;Platform&gt;x64&lt;/Platform&gt;&lt;/ProjectConfiguration&gt;</code> | Связывает имя Release с платформой x64. |
| [6](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L6) | <code>&lt;/ItemGroup&gt;</code> | Закрывает группу конфигураций. |
| [7](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L7) | <code>&lt;PropertyGroup Label="Globals"&gt;</code> | Открывает общие свойства проекта. |
| [8](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L8) | <code>&lt;ProjectGuid&gt;{C41D8E96-5A1C-462E-B8E7-594426C527A8}&lt;/ProjectGuid&gt;</code> | Идентификатор совпадает с последним GUID в строке 5 файла решения. Так среда узнаёт этот проект. |
| [9](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L9) | <code>&lt;Keyword&gt;Win32Proj&lt;/Keyword&gt;</code> | Тип проекта для среды Visual Studio. Название Win32Proj сохраняется и при платформе x64. |
| [10](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L10) | <code>&lt;RootNamespace&gt;Petri&lt;/RootNamespace&gt;</code> | Устанавливает корневое имя Petri в свойствах проекта. Код автоматически в namespace Petri не переносится. |
| [11](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L11) | <code>&lt;WindowsTargetPlatformVersion&gt;10.0&lt;/WindowsTargetPlatformVersion&gt;</code> | Выбирает установленный Windows SDK семейства 10.0. |
| [12](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L12) | <code>&lt;/PropertyGroup&gt;</code> | Конец общих свойств. |
| [13](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L13) | <code>&lt;Import Project="$(VCTargetsPath)\Microsoft.Cpp.Default.props" /&gt;</code> | Подключает стандартные исходные параметры сборки C++ по пути, заданному средой. |
| [14](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L14) | <code>&lt;PropertyGroup Label="Configuration"&gt;</code> | Начинает группу параметров конфигурации. |
| [15](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L15) | <code>&lt;ConfigurationType&gt;Application&lt;/ConfigurationType&gt;</code> | Задаёт приложение как результат сборки. Компоновщик создаст исполняемый файл. |
| [16](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L16) | <code>&lt;PlatformToolset&gt;$(DefaultPlatformToolset)&lt;/PlatformToolset&gt;</code> | Использует набор инструментов C++, выбранный средой по умолчанию. |
| [17](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L17) | <code>&lt;CharacterSet&gt;Unicode&lt;/CharacterSet&gt;</code> | Выбирает набор символов Unicode. В интерфейсе также явно вызываются функции с окончанием W. |

## Строки 18–34. Куда попадают результаты сборки

При выборе Release и x64 путь относительно папки проекта получается bin/x64/Release/Petri.exe. Промежуточные объектные файлы располагаются отдельно в obj.

| № | Код | Пояснение |
|---:|---|---|
| [18](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L18) | <code>&lt;UseDebugLibraries Condition="'$(Configuration)'=='Debug'"&gt;true&lt;/UseDebugLibraries&gt;</code> | В режиме Debug разрешает отладочные библиотеки. |
| [19](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L19) | <code>&lt;UseDebugLibraries Condition="'$(Configuration)'=='Release'"&gt;false&lt;/UseDebugLibraries&gt;</code> | Для Release отключает использование отладочных библиотек. |
| [20](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L20) | <code>&lt;/PropertyGroup&gt;</code> | Закрывает условные настройки конфигурации. |
| [21](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L21) | <code>&lt;Import Project="$(VCTargetsPath)\Microsoft.Cpp.props" /&gt;</code> | Подключает стандартные параметры C++ после выбора типа приложения и инструментов. |
| [22](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L22) | <code>&lt;PropertyGroup&gt;</code> | Открывает отдельную группу путей сборки. |
| [23](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L23) | <code>&lt;OutDir&gt;$(ProjectDir)bin\$(Platform)\$(Configuration)\&lt;/OutDir&gt;</code> | OutDir строит путь из папки проекта, платформы и конфигурации. Это папка готовой программы. |
| [24](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L24) | <code>&lt;IntDir&gt;$(ProjectDir)obj\$(Platform)\$(Configuration)\&lt;/IntDir&gt;</code> | IntDir собирает аналогичный путь под obj для временных результатов компиляции. |
| [25](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L25) | <code>&lt;TargetName&gt;Petri&lt;/TargetName&gt;</code> | Задаёт базовое имя выходного файла Petri. Расширение определяет тип приложения. |
| [26](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L26) | <code>&lt;/PropertyGroup&gt;</code> | Закрывает группу путей. |
| [27](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L27) | <code>&lt;ItemDefinitionGroup&gt;</code> | Начинает правила для инструментов, которые обрабатывают элементы проекта. |
| [28](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L28) | <code>&lt;ClCompile&gt;</code> | Открывает параметры компилятора исходного кода. |
| [29](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L29) | <code>&lt;LanguageStandard&gt;stdcpp17&lt;/LanguageStandard&gt;</code> | Выбирает стандарт C++17. |
| [30](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L30) | <code>&lt;AdditionalOptions&gt;/utf-8 %(AdditionalOptions)&lt;/AdditionalOptions&gt;</code> | Ключ /utf-8 задаёт кодировки компилятора, что важно для русского текста. %(AdditionalOptions) сохраняет унаследованные параметры. |
| [31](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L31) | <code>&lt;WarningLevel&gt;Level3&lt;/WarningLevel&gt;</code> | Устанавливает уровень предупреждений 3. |
| [32](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L32) | <code>&lt;PreprocessorDefinitions&gt;UNICODE;_UNICODE;%(PreprocessorDefinitions)&lt;/PreprocessorDefinitions&gt;</code> | Добавляет UNICODE и _UNICODE к унаследованным определениям препроцессора. |
| [33](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L33) | <code>&lt;RuntimeLibrary Condition="'$(Configuration)'=='Release'"&gt;MultiThreaded&lt;/RuntimeLibrary&gt;</code> | В Release выбирает статическую многопоточную библиотеку времени выполнения MSVC, режим /MT. |
| [34](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L34) | <code>&lt;RuntimeLibrary Condition="'$(Configuration)'=='Debug'"&gt;MultiThreadedDebug&lt;/RuntimeLibrary&gt;</code> | В Debug выбирает соответствующую отладочную библиотеку, режим /MTd. |

## Строки 35–52. Что войдёт в программу

Особенно важна разница между ClCompile и None. Для программы компилируются два файла .cpp. Наличие tests.cpp в обозревателе решения не добавляет тестовую функцию main в графическое приложение.

| № | Код | Пояснение |
|---:|---|---|
| [35](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L35) | <code>&lt;/ClCompile&gt;</code> | Заканчивает параметры компиляции. |
| [36](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L36) | <code>&lt;Link&gt;</code> | Открывает настройки компоновщика, который объединит объектные файлы и библиотеки. |
| [37](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L37) | <code>&lt;SubSystem&gt;Windows&lt;/SubSystem&gt;</code> | Указывает подсистему Windows для графического приложения с wWinMain. |
| [38](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L38) | <code>&lt;AdditionalDependencies&gt;user32.lib;gdi32.lib;comctl32.lib;%(AdditionalDependencies)&lt;/AdditionalDependencies&gt;</code> | user32 обслуживает окна, gdi32 даёт шрифты и кисти, comctl32 — общие элементы. Остальные зависимости наследуются. |
| [39](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L39) | <code>&lt;/Link&gt;</code> | Завершает настройки компоновщика. |
| [40](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L40) | <code>&lt;/ItemDefinitionGroup&gt;</code> | Закрывает группу общих настроек инструментов. |
| [41](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L41) | <code>&lt;ItemGroup&gt;</code> | Открывает перечень файлов проекта. |
| [42](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L42) | <code>&lt;ClCompile Include="main.cpp"/&gt;</code> | Компилирует интерфейс и точку входа main.cpp. |
| [43](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L43) | <code>&lt;ClCompile Include="model.cpp"/&gt;</code> | Компилирует модель в отдельный объектный файл из model.cpp. |
| [44](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L44) | <code>&lt;ClInclude Include="model.h"/&gt;</code> | Показывает model.h как заголовок. Содержимое используется через #include. |
| [45](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L45) | <code>&lt;None Include="rules.inc"/&gt;</code> | Добавляет rules.inc в проект. Его текст попадает в model.cpp при препроцессировании. |
| [46](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L46) | <code>&lt;None Include="transitions.csv"/&gt;</code> | Показывает справочную таблицу CSV. Приложение не читает её при запуске. |
| [47](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L47) | <code>&lt;None Include="signs.inc"/&gt;</code> | Добавляет signs.inc. Таблица становится частью программы благодаря #include. |
| [48](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L48) | <code>&lt;ClInclude Include="examples.h"/&gt;</code> | Объявляет examples.h заголовком проекта. |
| [49](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L49) | <code>&lt;None Include="tests.cpp"/&gt;</code> | Делает тесты доступными для просмотра без включения их в обычную сборку. |
| [50](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L50) | <code>&lt;/ItemGroup&gt;</code> | Закрывает перечень файлов. |
| [51](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L51) | <code>&lt;Import Project="$(VCTargetsPath)\Microsoft.Cpp.targets" /&gt;</code> | Подключает стандартные цели MSBuild для сборки C++. |
| [52](https://github.com/Romanov-vd/Codex/blob/881a4fcd28e56c22fbbc6ad13a67b6fc2b5039b9/Petri/source/Petri.vcxproj#L52) | <code>&lt;/Project&gt;</code> | Закрывает корневой элемент и завершает описание проекта. |
