

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <clocale>

using namespace std;

struct DistanceUnit
{
    string name;
    double meters;
};

struct TimeUnit
{
    string name;
    double seconds;
};

const DistanceUnit distanceUnits[] = {
    { "км", 1000.0 },
    { "м",  1.0    }
};
const int distanceCount = sizeof(distanceUnits) / sizeof(distanceUnits[0]);

const TimeUnit timeUnits[] = {
    { "ч",   3600.0 },
    { "мин", 60.0   },
    { "с",   1.0    }
};
const int timeCount = sizeof(timeUnits) / sizeof(timeUnits[0]);

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readChoice(const string& prompt, int minValue, int maxValue)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            clearInput();
            return value;
        }
        cout << "Ошибка: введите число от " << minValue << " до " << maxValue << ".\n";
        clearInput();
    }
}

double readSpeed(const string& unitName)
{
    double value;
    while (true)
    {
        cout << "Введите скорость (" << unitName << "): ";
        if (!(cin >> value))
        {
            cout << "Ошибка: нужно ввести число.\n";
            clearInput();
            continue;
        }
        clearInput();
        if (value < 0)
        {
            cout << "Ошибка: скорость не может быть отрицательной.\n";
            continue;
        }
        return value;
    }
}

int chooseDistance(const string& title)
{
    cout << title << '\n';
    for (int i = 0; i < distanceCount; ++i)
        cout << "  " << i + 1 << ") " << distanceUnits[i].name << '\n';
    return readChoice("Ваш выбор: ", 1, distanceCount) - 1;
}

int chooseTime(const string& title)
{
    cout << title << '\n';
    for (int i = 0; i < timeCount; ++i)
        cout << "  " << i + 1 << ") " << timeUnits[i].name << '\n';
    return readChoice("Ваш выбор: ", 1, timeCount) - 1;
}

double convert(double value, int fromDist, int fromTime, int toDist, int toTime)
{
    double metersPerSecond = value * distanceUnits[fromDist].meters / timeUnits[fromTime].seconds;
    return metersPerSecond * timeUnits[toTime].seconds / distanceUnits[toDist].meters;
}

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "Russian");

    cout << "===== Конвертер скорости =====\n";

    while (true)
    {
        cout << "\n--- Исходные единицы ---\n";
        int fromDist = chooseDistance("Расстояние:");
        int fromTime = chooseTime("Время:");
        string fromName = distanceUnits[fromDist].name + "/" + timeUnits[fromTime].name;

        cout << "\n--- В какие единицы перевести ---\n";
        int toDist = chooseDistance("Расстояние:");
        int toTime = chooseTime("Время:");
        string toName = distanceUnits[toDist].name + "/" + timeUnits[toTime].name;

        cout << '\n';
        double speed = readSpeed(fromName);
        double result = convert(speed, fromDist, fromTime, toDist, toTime);

        cout << "\nРезультат: " << setprecision(10) << speed << " " << fromName
             << " = " << result << " " << toName << '\n';

        cout << "\n1) Ещё раз\n2) Выход\n";
        if (readChoice("Ваш выбор: ", 1, 2) == 2)
            break;
    }

    return 0;
}
