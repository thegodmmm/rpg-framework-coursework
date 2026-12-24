namespace Rpg.Lab07;

/// <summary>
/// Журнал выдач напрокат: хранит выдачи в List&lt;Rental&gt; и считает должников по числу
/// льготных дней. Лямбда в CountDebtors() обращается к полю _graceDays, то есть захватывает
/// this (в C# это делается неявно).
/// </summary>
public sealed class RentalRegistry
{
    private readonly int _graceDays;
    private readonly List<Rental> _rentals;

    public RentalRegistry(int graceDays, IEnumerable<Rental> rentals)
    {
        ArgumentNullException.ThrowIfNull(rentals);

        if (graceDays < 0)
        {
            throw new InvalidItemException("RentalRegistry: число льготных дней не может быть отрицательным.");
        }

        _graceDays = graceDays;
        _rentals = rentals.ToList();
    }

    public int GraceDays => _graceDays;

    // Сколько невозвращённых выдач просрочено сильнее льготного срока
    public int CountDebtors() => _rentals.Count(rental => !rental.Returned && rental.OverdueDays > _graceDays);
}
