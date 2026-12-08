#include <iostream>
#include <iomanip>
#include <cmath>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, "");

    const int MaxIter = 1000;            // максимум слагаемых ряда
    double a, b, h, eps, x, t, s, y;
    int steps, i, k;
    bool ok;                             // достигнута ли точность eps

    cout << "Введите a, b (a <= b), шаг h (h > 0), точность eps (0 < eps < 1): ";
    cin >> a >> b >> h >> eps;

    if (a > b || h <= 0 || eps <= 0 || eps >= 1)
    {
        cout << "Некорректные данные" << endl;
        return 1;
    }

    steps = (int)((b - a) / h + 1e-9);   // число шагов по отрезку

    cout << fixed << setprecision(8);
    cout << setw(12) << "x" << setw(15) << "S(x)" << setw(15) << "Y(x)"
         << setw(13) << "|S-Y|" << setw(7) << "terms" << endl;

    for (i = 0; i <= steps; i++)         // внешний цикл: точки отрезка
    {
        x = a + i * h;

        t = 1;                           // слагаемое при k = 0
        s = 1;
        ok = false;

        for (k = 1; k <= MaxIter; k++)   // внутренний цикл: ряд Тейлора
        {
            t = -t * x * x / ((2.0 * k - 1) * (2.0 * k));
            if (fabs(t) < eps)
            {
                ok = true;
                break;                   // точность достигнута
            }
            s = s + t;
        }

        y = cos(x);
        cout << setw(12) << x << setw(15) << s << setw(15) << y
             << setw(13) << fabs(s - y) << setw(7) << k << endl;

        if (!ok)
            cout << "Предупреждение: при x = " << x << " достигнуто MaxIter = "
                 << MaxIter << ", точность eps не достигнута" << endl;
    }

    return 0;
}
