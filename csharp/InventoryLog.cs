namespace Rpg.Lab04;

/// <summary>
/// Журнал операций инвентаря — ресурс, который освобождается явно через IDisposable.
/// В C# нет деструктора в смысле C++: закрытие журнала выполняет Dispose() в конце блока using.
/// </summary>
public sealed class InventoryLog : IDisposable
{
    private readonly string _title;
    private bool _disposed;

    public InventoryLog(string title)
    {
        _title = title;
        Console.WriteLine($"[+] журнал открыт: {_title}");
    }

    public void Write(string line) => Console.WriteLine($"    {line}");

    public void Dispose()
    {
        if (_disposed)
        {
            return;
        }

        _disposed = true;
        Console.WriteLine($"[-] журнал закрыт: {_title}");
    }
}
