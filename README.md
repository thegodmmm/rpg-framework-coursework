# Курсовой проект: «Фреймворк для реализации ролевых компьютерных игр»

Максимов Максим Максимович, ПИ-51.

- Задание 3. UML-диаграммы — `docs/diagrams/`, отчёт `docs/Отчёт_Задание_3_UML.pdf` и `.docx`.
- Лабораторная работа 2. Классы, агрегация и композиция — `README-lab-02.md`.
- Лабораторная работа 3. Управляемая память и умные указатели:
  - часть 1 (C#) — `csharp/`, описание в `README-lab-03-csharp.md`;
  - часть 2 (C++) — `include/`, `src/`, описание в `README-lab-03-cpp.md`;
  - отчёт — `docs/Отчёт_ЛР3.pdf`.

## Сборка и запуск

### Часть 1. C# (.NET SDK 9)

Из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```

### Часть 2. C++ (g++)

```
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Iinclude src/*.cpp -o lab03
./lab03
```
