#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

using namespace std;


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> numbers;
    int value;
    while (cin >> value)
    {
        numbers.push_back(value);
    }

    if (!cin.eof())
    {
        cerr << "Invalid input\n";
        return 1;
    }

    auto start = chrono::steady_clock::now();
    sort(numbers.begin(), numbers.end());
    auto finish = chrono::steady_clock::now();

    for (int number : numbers)
    {
        cout << number << '\n';
    }

    chrono::duration<double> elapsed = finish - start;
    cerr << elapsed.count() << '\n';
    return 0;
}
