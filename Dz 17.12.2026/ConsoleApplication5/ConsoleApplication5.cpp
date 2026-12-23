#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

using Number = long long;

const string TASKS_FILE = "tasks.txt";
const string ANSWERS_FILE = "answers.txt";

Number sum(Number a, Number b)
{
    const Number maxValue = numeric_limits<Number>::max();
    const Number minValue = numeric_limits<Number>::min();
    if ((b > 0 && a > maxValue - b) || (b < 0 && a < minValue - b))
        throw runtime_error("overflow");
    return a + b;
}

Number divide(Number a, Number b)
{
    if (b == 0)
        throw runtime_error("division_by_zero");
    return a / b;
}

Number gcd(Number a, Number b)
{
    while (b != 0)
    {
        const Number rest = a % b;
        a = b;
        b = rest;
    }
    return a < 0 ? -a : a;
}

Number fibonacci(Number n)
{
    if (n < 0 || n > 92)
        throw runtime_error("out_of_range");
    Number previous = 1;
    Number current = 0;
    for (Number i = 0; i < n; ++i)
    {
        const Number next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

Number countPrimes(Number limit)
{
    if (limit > 100000000)
        throw runtime_error("out_of_range");
    if (limit < 2)
        return 0;
    vector<char> composite(static_cast<size_t>(limit) + 1, 0);
    Number count = 0;
    for (Number i = 2; i <= limit; ++i)
    {
        if (composite[static_cast<size_t>(i)])
            continue;
        ++count;
        for (Number j = i * i; j <= limit; j += i)
            composite[static_cast<size_t>(j)] = 1;
    }
    return count;
}

Number execute(const string& operation, const vector<Number>& args)
{
    if (operation == "sum" && args.size() == 2)
        return sum(args[0], args[1]);
    if (operation == "div" && args.size() == 2)
        return divide(args[0], args[1]);
    if (operation == "gcd" && args.size() == 2)
        return gcd(args[0], args[1]);
    if (operation == "fib" && args.size() == 1)
        return fibonacci(args[0]);
    if (operation == "primes" && args.size() == 1)
        return countPrimes(args[0]);
    throw runtime_error("bad_task");
}

string processTask(istringstream& task)
{
    string operation;
    task >> operation;

    vector<Number> args;
    Number value = 0;
    while (task >> value)
        args.push_back(value);
    const bool parsed = task.eof();

    ostringstream answer;
    const auto start = chrono::steady_clock::now();
    try
    {
        if (!parsed)
            throw runtime_error("bad_task");
        const Number result = execute(operation, args);
        answer << "OK " << result;
    }
    catch (const runtime_error& error)
    {
        answer << "ERROR " << error.what();
    }
    const chrono::duration<double, milli> elapsed = chrono::steady_clock::now() - start;
    answer << ' ' << fixed << setprecision(4) << elapsed.count();
    return answer.str();
}

set<string> readAnsweredIds(const string& path)
{
    set<string> ids;
    ifstream file(path);
    string line;
    while (getline(file, line))
    {
        istringstream stream(line);
        string id;
        if (stream >> id)
            ids.insert(id);
    }
    return ids;
}

bool findTasksDirectory(string& directory)
{
    const vector<string> candidates = {
        "", "ConsoleApplication5/", "../ConsoleApplication5/", "../../ConsoleApplication5/"
    };
    for (const string& candidate : candidates)
    {
        if (ifstream(candidate + TASKS_FILE))
        {
            directory = candidate;
            return true;
        }
    }
    return false;
}

int main(int argc, char* argv[])
{
    string tasksPath;
    string answersPath;

    if (argc == 3)
    {
        tasksPath = argv[1];
        answersPath = argv[2];
    }
    else
    {
        string directory;
        if (!findTasksDirectory(directory))
        {
            cerr << TASKS_FILE << " not found, run producer.py first\n";
            return 1;
        }
        tasksPath = directory + TASKS_FILE;
        answersPath = directory + ANSWERS_FILE;
    }

    ifstream tasks(tasksPath);
    if (!tasks)
    {
        cerr << "Cannot open " << tasksPath << '\n';
        return 1;
    }

    set<string> answered = readAnsweredIds(answersPath);
    ofstream answers(answersPath, ios::app);
    if (!answers)
    {
        cerr << "Cannot open " << answersPath << '\n';
        return 1;
    }

    int processed = 0;
    int skipped = 0;
    string line;
    while (getline(tasks, line))
    {
        istringstream stream(line);
        string id;
        if (!(stream >> id))
            continue;
        if (!answered.insert(id).second)
        {
            ++skipped;
            continue;
        }
        const string answer = processTask(stream);
        answers << id << ' ' << answer << '\n';
        cout << line << " -> " << answer << " ms\n";
        ++processed;
    }

    cout << "Processed: " << processed << ", skipped: " << skipped << '\n';
    return 0;
}
