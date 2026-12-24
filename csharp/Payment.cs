namespace Rpg.Lab07;

/// <summary>
/// Способ погашения штрафа. В C# нет std::variant: аналог — абстрактная запись-предок
/// и наследники-записи. Набор способов фиксирован, операции добавляются в switch-выражениях.
/// </summary>
public abstract record Payment;

public sealed record Cash(Rubles Amount) : Payment;

public sealed record Card(Rubles Amount, string LastDigits) : Payment;

public sealed record Waiver(string Reason) : Payment;

/// <summary>
/// Обработка платежа: switch-выражение с веткой _ — в отличие от std::visit и Java sealed,
/// компилятор C# не проверяет, что обработаны все наследники.
/// </summary>
public static class PaymentInfo
{
    public static string Describe(Payment payment) => payment switch
    {
        Cash cash => $"наличными {cash.Amount}",
        Card card => $"картой *{card.LastDigits} {card.Amount}",
        Waiver waiver => $"списано: {waiver.Reason}",
        _ => throw new ArgumentOutOfRangeException(nameof(payment)),
    };

    // Сколько денег реально поступило: у списания суммы нет
    public static Rubles PaidAmount(Payment payment) => payment switch
    {
        Cash cash => cash.Amount,
        Card card => card.Amount,
        Waiver => new Rubles(0),
        _ => throw new ArgumentOutOfRangeException(nameof(payment)),
    };
}
