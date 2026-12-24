namespace Rpg.Lab07;

/// <summary>
/// Денежная сумма для штрафов и залогов: хранит копейки и ведёт себя как число.
/// readonly struct — значимый тип: присваивание копирует сумму целиком.
/// </summary>
public readonly struct Rubles : IEquatable<Rubles>, IComparable<Rubles>
{
    private readonly long _kopecks;

    public Rubles(long rubles, int kopecks = 0)
    {
        _kopecks = rubles * 100 + kopecks;
    }

    public long Kopecks => _kopecks;

    private static Rubles FromKopecks(long kopecks) => new(kopecks / 100, (int)(kopecks % 100));

    // Арифметические операторы: статические методы; += и *= компилятор выводит из + и *.
    public static Rubles operator +(Rubles left, Rubles right) =>
        FromKopecks(left._kopecks + right._kopecks);

    public static Rubles operator *(Rubles price, int count) =>
        FromKopecks(price._kopecks * count);

    public static Rubles operator *(int count, Rubles price) => price * count;

    // == и != перегружаются только парой и опираются на Equals/GetHashCode.
    public static bool operator ==(Rubles left, Rubles right) => left._kopecks == right._kopecks;

    public static bool operator !=(Rubles left, Rubles right) => !(left == right);

    // < и > тоже перегружаются парой; <= и >= выражены через них.
    public static bool operator <(Rubles left, Rubles right) => left._kopecks < right._kopecks;

    public static bool operator >(Rubles left, Rubles right) => left._kopecks > right._kopecks;

    public static bool operator <=(Rubles left, Rubles right) => !(left > right);

    public static bool operator >=(Rubles left, Rubles right) => !(left < right);

    public bool Equals(Rubles other) => _kopecks == other._kopecks;

    public override bool Equals(object? obj) => obj is Rubles other && Equals(other);

    public override int GetHashCode() => _kopecks.GetHashCode();

    public int CompareTo(Rubles other) => _kopecks.CompareTo(other._kopecks);

    public override string ToString()
    {
        long absolute = Math.Abs(_kopecks);
        string sign = _kopecks < 0 ? "-" : string.Empty;
        return FormattableString.Invariant($"{sign}{absolute / 100},{absolute % 100:D2} руб.");
    }
}
