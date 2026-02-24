#include <iostream>
#include <Windows.h>
#include <conio.h>
#include <ctime>

DWORD WINAPI SimulatePrint(LPVOID param) {
    std::cout << "Печать..." << std::endl;
    srand(time(NULL));
    Sleep((rand() % 11 + 5) * 1000);
    return 0;
}

int main() {
    setlocale(0, "rus");

    HANDLE mutexHandle = CreateMutex(NULL, FALSE, L"mmmutex");
    if (mutexHandle == NULL) return GetLastError();

    int idleCounter = 0;
    while (idleCounter <= 600) {
        std::cout << "В ожидании..." << std::endl;

        DWORD waitResult = WaitForSingleObject(mutexHandle, 0);

        if (waitResult != WAIT_OBJECT_0) {
            idleCounter = 0;
            system("cls");

            WaitForSingleObject(mutexHandle, INFINITE);

            HANDLE printThread;
            DWORD threadIdentifier;
            printThread = CreateThread(NULL, 0, SimulatePrint, NULL, 0, &threadIdentifier);
            if (printThread == NULL) return GetLastError();

            DWORD threadWait = WaitForSingleObject(printThread, 10000);
            if (threadWait == WAIT_OBJECT_0) {
                system("cls");
                std::cout << "Готово" << std::endl;
            }
            else {
                system("cls");
                std::cout << "Ошибка печати" << std::endl;
            }
            CloseHandle(printThread);
        }
        else idleCounter++;
        
        ReleaseMutex(mutexHandle);
        Sleep(1000);
        system("cls");
    }
    CloseHandle(mutexHandle);
    std::cout << "Принтер отключился" << std::endl;
    _getch();
    return 0;
}