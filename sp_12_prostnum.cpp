#include <Windows.h>
#include <iostream>
#include <algorithm>

using namespace std;

bool isPrime(long long n)
{
    if (n <= 1)
        return false;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
            return false;
    return true;
}

int main(int argc, char* argv[])
{
    setlocale(0, "rus");

    if (argc < 3)
    {
        cout << "no args" << endl;
        return 1;
    }

    long long start = atoll(argv[1]);
    long long end = atoll(argv[2]);

    if (start > end)
    {
        swap(start, end);
    }

    long long count = 0;
    long long sum = 0;

    for (long long n = start; n <= end; ++n)
        if (isPrime(n))
        {
            cout << n << " ";
            count++;
            sum += n;
            Sleep(2000);
        }

    cout << "count " << count << endl;
    cout << "summ " << sum << endl;

    cin.get();

    return 0;
}
