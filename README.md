# Курсовой проект: «Фреймворк для реализации ролевых компьютерных игр»

Максимов Максим Максимович, ПИ-51.

- Задание 3. UML-диаграммы — `docs/diagrams/`, отчёт `docs/Отчёт_Задание_3_UML.pdf` и `.docx`.
- Лабораторная работа 2. Классы, агрегация и композиция — `README-lab-02.md`.
- Лабораторная работа 3. Управляемая память и умные указатели:
  - часть 1 (C#) — `csharp/`, описание в `README-lab-03-csharp.md`;
  - часть 2 (C++) — `include/`, `src/`, описание в `README-lab-03-cpp.md`;
  - отчёт — `docs/Отчёт_ЛР3.pdf`.
- Лабораторная работа 4. Наследование:
  - часть 1 (C++) — `include/`, `src/`, описание в `README-lab-04-cpp.md`;
  - часть 2 (C#) — `csharp/`, описание в `README-lab-04-csharp.md`;
  - отчёт — `docs/Отчёт_ЛР4.pdf` и `docs/Отчёт_ЛР4.docx`, диаграмма классов — `docs/lr4-class-diagram.png`.
- Лабораторная работа 5. Полиморфизм:
  - часть 1 (C++) — `include/`, `src/`, описание в `README-lab-05-cpp.md`;
  - часть 2 (C#) — `csharp/`, описание в `README-lab-05-csharp.md`;
  - отчёт — `docs/Отчёт_ЛР5.pdf` и `docs/Отчёт_ЛР5.docx`, диаграмма классов — `docs/lr5-class-diagram.png`;
  - выводы программ — `docs/output-cpp.txt`, `docs/output-csharp.txt`.
- Лабораторная работа 6. Статический полиморфизм:
  - часть 1 (C++) — `include/`, `src/`, описание в `README-lab-06-cpp.md`;
  - часть 2 (C#) — `csharp/`, описание в `README-lab-06-csharp.md`;
  - отчёт — `docs/Отчёт_ЛР6.pdf` и `docs/Отчёт_ЛР6.docx`, диаграмма классов — `docs/lr6-class-diagram.png`;
  - выводы программ — `docs/output-cpp.txt`, `docs/output-csharp.txt`.
- Лабораторная работа 7. Контейнеры, алгоритмы и лямбда-функции:
  - часть 1 (C++) — `include/`, `src/`, описание в `README-lab-07-cpp.md`;
  - часть 2 (C#) — `csharp/`, описание в `README-lab-07-csharp.md`;
  - отчёт — `docs/Отчёт_ЛР7.pdf` и `docs/Отчёт_ЛР7.docx`, диаграмма классов — `docs/lr7-class-diagram.png`;
  - выводы программ — `docs/output-cpp.txt`, `docs/output-csharp.txt`.

## Сборка и запуск

### Часть 1. C++ (g++, стандарт C++20)

Из корня репозитория:

```
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Iinclude src/*.cpp -o lab07
./lab07
```

### Часть 2. C# (.NET SDK 9)

```
dotnet build csharp
dotnet run --project csharp
```
