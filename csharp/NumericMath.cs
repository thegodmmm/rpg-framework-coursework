using System.Numerics;

namespace Rpg.Lab06;

/// <summary>
/// Обобщённый метод с ограничением типа (аналог шаблонной функции с концептом Numeric).
/// Ограничение where T : INumber&lt;T&gt; доступно с .NET 7 и разрешает обобщённую арифметику.
/// </summary>
public static class NumericMath
{
    // Доля загрузки в процентах.
    public static double Percent<T>(T part, T whole) where T : INumber<T>
    {
        if (T.IsZero(whole))
        {
            throw new ArgumentOutOfRangeException(nameof(whole), "Percent: целое не может быть нулём.");
        }
        return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
    }
}
