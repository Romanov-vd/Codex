# Учебная модель диагностики на основе сети Петри

[Скачать программу для Windows x64](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/Petri.exe) · [Весь комплект в ZIP](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/petri.zip) · [Проект Visual Studio](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/cpp.zip)

## Запуск

Откройте **Petri.exe**, нажмите **«Пример 1»**, затем **«Выполнение»**. Программа работает без установки и подключения к интернету. В отдельном окне появятся баллы по четырём заболеваниям, вероятный диагноз, методы лечения и рекомендации. Закройте окно клавишей Esc, чтобы вернуться к вводу.

| Пример | Эндометриоз | Фибромиома | Аденомиоз | Аденокарцинома |
|---|---:|---:|---:|---:|
| 1 | **10** | 9 | 7 | 2 |
| 2 | 4 | **8** | 5 | 5 |
| 3 | 6 | 8 | **10** | 2 |
| 4 | 4 | 7 | 5 | **8** |

Каждое совпадение с «+» в таблице даёт один балл. Сеть определяет, какие диагнозы участвуют в сравнении. Если вариантов нет или несколько из них делят первое место, программа сообщает об этом. [Подробнее о расчёте и сборке](readme.txt).

## Материалы курсовой

- Разделы 2.6 и 2.7 в [Word](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/report.docx) и [PDF](report.pdf)
- Блок-схема программы в [Visio](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/diagram.vsdx) и [PDF](diagram.pdf)
- Отдельные страницы Visio — [рисунок 9](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/figures/fig9.vsdx) и [рисунок 10](https://github.com/Romanov-vd/Codex/raw/refs/heads/petri-coursework/Petri/figures/fig10.vsdx)
- [Рисунки 9–13](figures) и [исходный код на C++](source)

Примеры иллюстрируют работу алгоритма. Клиническая точность модели не исследовалась. Диагноз и лечение определяет врач.

![Результат выполнения примера 1](figures/fig13.png)
