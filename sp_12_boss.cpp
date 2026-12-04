#include <Windows.h>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct ProcInfo
{
    HANDLE hProcess;
    HANDLE hThread;
    DWORD pid;
    string name;
};

vector<ProcInfo> processes;

bool launchProcess(const string& cmdLine, const string& displayName, DWORD flags = CREATE_NEW_CONSOLE)
{
    vector<char> buf(cmdLine.begin(), cmdLine.end());
    buf.push_back('\0');

    STARTUPINFOA si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);

    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));

    BOOL ok = CreateProcessA(NULL, buf.data(), NULL, NULL, FALSE, flags, NULL, NULL, &si, &pi);

    if (!ok)
    {
        DWORD err = GetLastError();
        cout << "Ошибка: не удалось создать процесс. Код ошибки: " << err << endl;
        return false;
    }

    ProcInfo info;
    info.hProcess = pi.hProcess;
    info.hThread = pi.hThread;
    info.pid = pi.dwProcessId;
    info.name = displayName;
    processes.push_back(info);

    cout << "Процесс запущен: " << displayName << " (PID: " << info.pid << ")" << endl;
    return true;
}

bool isRunning(HANDLE hProcess)
{
    DWORD exitCode = 0;
    if (!GetExitCodeProcess(hProcess, &exitCode))
    {
        DWORD err = GetLastError();
        cout << "Ошибка GetExitCodeProcess. Код ошибки: " << err << endl;
        return false;
    }
    return (exitCode == STILL_ACTIVE);
}

void showProcesses()
{
    cout << endl;
    cout << "===== СПИСОК ПРОЦЕССОВ =====" << endl;
    cout << " №  | PID      | Состояние   | Программа" << endl;
    cout << "----+----------+-------------+----------------------------" << endl;

    int active = 0;
    for (size_t i = 0; i < processes.size(); ++i)
    {
        

        bool running = isRunning(processes[i].hProcess);
        if (running) {
            ++active;
        }
            

        cout << " " << (i + 1)
             << "  | " << processes[i].pid
             << "   | " << (running ? "выполняется" : "завершен   ")
             << " | " << processes[i].name << endl;
    }
    cout << "--------------------------------------------" << endl;
    cout << "Всего процессов: " << processes.size()
         << ", активных (выполняется): " << active << endl;
    cout << endl;
}

void killProcess()
{
    if (processes.empty())
    {
        cout << "Список процессов пуст." << endl;
        return;
    }

    showProcesses();
    cout << "Введите номер процесса для завершения (0 — отмена): ";
    int num = 0;
    cin >> num;
    cin.ignore(10000, '\n');

    if (num <= 0 || num > (int)processes.size())
    {
        cout << "Неверный номер." << endl;
        return;
    };

    cout << "Если уверены что готовы завершить процесс" << endl;
    int yn_ = 0;
    cin >> yn_;

    if (yn_ != 1) return;

    ProcInfo& p = processes[num - 1];

    if (!isRunning(p.hProcess))
    {
        cout << "Процесс уже завершен. Удалить его из списка и освободить дескрипторы? (1 — да, 0 — нет): ";
        int del = 0;
        cin >> del;
        cin.ignore(10000, '\n');
        if (del == 1)
        {
            CloseHandle(p.hProcess);
            CloseHandle(p.hThread);
            processes.erase(processes.begin() + (num - 1));
            cout << "Запись удалена, дескрипторы освобождены." << endl;
        }
        return;
    }

    if (!TerminateProcess(p.hProcess, 1))
    {
        DWORD err = GetLastError();
        cout << "Ошибка TerminateProcess. Код ошибки: " << err << endl;
        return;
    }

    WaitForSingleObject(p.hProcess, INFINITE);

    DWORD exitCode = 0;
    GetExitCodeProcess(p.hProcess, &exitCode);

    cout << "Процесс " << p.name << " (PID: " << p.pid
         << ") принудительно завершен. Код выхода: " << exitCode << endl;
}

void menuPing()
{
    cout << endl << "Запуск ping.exe" << endl;


    int mode = 3;

    if (mode < 1 || mode > 3)
    {
        cout << "Отменено." << endl;
        return;
    }

    cout << "Введите IP-адрес: ";
    string ip;
    cin >> ip;

    string cmd;
    if (mode == 1)
        cmd = "ping.exe " + ip;
    else if (mode == 2)
    {
        cout << "Введите число запросов N: ";
        int n = 0;
        cin >> n;
        cmd = "ping.exe -n " + to_string(n) + " " + ip;
    }
    else
        cmd = "ping.exe -t " + ip;
    cin.ignore(10000, '\n');

    launchProcess(cmd, cmd);
}

void menuProstnum()
{
    cout << "Введите начало диапазона (start): ";
    long long start = 0;
    cin >> start;
    cout << "Введите конец диапазона (end): ";
    long long end = 0;
    cin >> end;
    cin.ignore(10000, '\n');

    string cmd = "sp_12_prostnum.exe " + to_string(start) + " " + to_string(end);
    launchProcess(cmd, cmd);
}

void cleanup()
{
    for (size_t i = 0; i < processes.size(); ++i)
    {
        CloseHandle(processes[i].hProcess);
        CloseHandle(processes[i].hThread);
    }
    processes.clear();
}

int main()
{
    setlocale(0, "rus");
    int choice = 0;
    do
    {
        cout << endl;
        cout << "===== МЕНЮ =====" << endl;
        cout << " 1 — Запустить taskmgr.exe" << endl;
        cout << " 2 — Запустить ping.exe" << endl;
        cout << " 3 — Запустить sp_12_prostnum.exe" << endl;
        cout << " 4 — Список процессов" << endl;
        cout << " 5 — Завершить процесс" << endl;
        cout << " 0 — Выход" << endl;
        cout << "Ваш выбор: ";

        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice)
        {
        case 1:
            launchProcess("taskmgr.exe", "taskmgr.exe");
            break;
        case 2:
            menuPing();
            break;
        case 3:
            menuProstnum();
            break;
        case 4:
            showProcesses();
            break;
        case 5:
            
                killProcess();
            
            
            
            break;
        case 0:
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    } while (choice != 0);

    cleanup();
    return 0;
}
