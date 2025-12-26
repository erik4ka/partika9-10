#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>

using namespace std;

/*
========================
ЗАВДАННЯ 1
Демонстрація assert і NDEBUG
========================
*/

void criticalDivision(int a, int b)
{
    // Критична точка: ділення
    assert(b != 0); // перевірка допущення

    cout << "Result: " << a / b << endl;
}

/*
========================
ЗАВДАННЯ 2
Клас "безпечний вектор"
========================
*/

class SafeVector
{
private:
    vector<int> data;

public:
    SafeVector(initializer_list<int> init)
    {
        for (int x : init)
            data.push_back(x);
    }

    int at(int index)
    {
        // Критична точка: перевірка індексу
        if (index < 0 || index >= data.size())
        {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }
};

int main()
{
    cout << "=== Task 1: assert example ===" << endl;

    int x = 10;
    int y = 0;

    cout << "Trying division..." << endl;

    // У debug-збірці assert спрацює
    // У release-збірці з NDEBUG assert буде вимкнено
    // criticalDivision(x, y);

    cout << "Division test finished" << endl;

    cout << "\n=== Task 2: SafeVector example ===" << endl;

    SafeVector sv = { 1, 2, 3 };

    try
    {
        cout << "Element: " << sv.at(1) << endl;   // коректно
        cout << "Element: " << sv.at(10) << endl;  // error
    }
    catch (const out_of_range& e)
    {
        cout << "Exception caught: " << e.what() << endl;

        // Альтернатива 1: аварійне завершення
        // exit(1);

        // Альтернатива 2: продовження роботи
        cout << "Program continues safely" << endl;
    }

    return 0;
}
