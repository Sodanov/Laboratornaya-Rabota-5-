#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, "");

    long long n = 0, d, j;
    bool isPrime;
    int count = 0;

    cout << "Введите натуральное число n: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "n должно быть натуральным числом" << endl;
        return 1;
    }

    cout << "Простые делители числа " << n << ":";

    for (d = 2; d <= n; d++)             // перебираем возможные делители
    {
        if (n % d != 0)
            continue;                    // d не делитель - берём следующее

        isPrime = true;
        for (j = 2; j * j <= d; j++)     // проверяем, простое ли d
        {
            if (d % j == 0)
            {
                isPrime = false;
                break;                   // нашли делитель - d составное
            }
        }

        if (isPrime)
        {
            cout << " " << d;
            count++;
        }
    }

    if (count == 0)
        cout << " нет";
    cout << endl;

    return 0;
}
