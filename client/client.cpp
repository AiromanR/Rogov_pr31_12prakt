#include <iostream>
#include <Windows.h>
#include <conio.h>

int main() {
	setlocale(0, "rus");
	while (true) {
		system("cls");
		HANDLE mutexHandle = OpenMutex(SYNCHRONIZE, FALSE, L"mmmutex");
		if (mutexHandle == NULL) {
			system("cls");
			std::cout << "Принтер выключен" << std::endl;
			_getch();
			continue;
		}
		else {
			std::cout << "Нажмите чтобы начать печать либо поменять приоритет (q, w, e)..." << std::endl;
			char inputKey = _getch();
			if (inputKey == 'q') {
				SetPriorityClass(GetCurrentProcess(), IDLE_PRIORITY_CLASS);
				std::cout << "Задан фоновый приоритет" << std::endl;
			}
			else if (inputKey == 'w') {
				SetPriorityClass(GetCurrentProcess(), NORMAL_PRIORITY_CLASS);
				std::cout << "Задан нормальный приоритет" << std::endl;
			}
			else if (inputKey == 'e') {
				SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
				std::cout << "Задан высокий приоритет" << std::endl;
			}
			else {
				system("cls");
				std::cout << "Ожидание доступа к принтеру..." << std::endl;
				WaitForSingleObject(mutexHandle, INFINITE);
				system("cls");
				std::cout << "Задание отправлено на печать" << std::endl;
				Sleep(1000);
				ReleaseMutex(mutexHandle);
				Sleep(1000);
				system("cls");
				std::cout << "Ожидание завершения печати..." << std::endl;
				WaitForSingleObject(mutexHandle, INFINITE);
				system("cls");
				std::cout << "Печать завершена" << std::endl;
				ReleaseMutex(mutexHandle);
			}
			CloseHandle(mutexHandle);
			Sleep(1000);
		}
	}
	return 0;
}