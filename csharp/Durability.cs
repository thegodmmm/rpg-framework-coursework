namespace Rpg.Lab03;

/// <summary>
/// Прочность предмета — маленькое значение без собственной «личности», поэтому структура:
/// присваивание копирует её целиком, как объект в C++.
/// </summary>
public struct Durability
{
    public double Current;
    public double Limit;

    public override string ToString() => FormattableString.Invariant($"{Current:F1}/{Limit:F1}");
}
