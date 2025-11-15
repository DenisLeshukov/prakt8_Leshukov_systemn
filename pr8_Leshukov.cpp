#include <iostream>
#include <Windows.h>

using namespace std;



volatile int numberOfFinish = 0;

volatile int map[50] = { 0 };

const int turtles = 10;

volatile int delay = 0;

volatile int finished[turtles] = { 0 };
DWORD WINAPI Step_Turtle(LPVOID iNum) {

    srand(time(NULL) + (int)iNum);
    int step = 0;
    while (step < 50)
    {
        map[step] = 0;
        delay = 1000 + rand() % 3000;
        step += rand() % 3;
        map[step] = (int)iNum;
        Sleep(700);
    }
    finished[(int)iNum] += numberOfFinish;
    numberOfFinish++;
    return 0;
}


int main()
{
    setlocale(0, "rus");
    HANDLE thread[turtles];
    DWORD IDThread[turtles];

    int count = 0;
    for (int i = 0; i < turtles; i++)
    {
        thread[i] = CreateThread(NULL, 0, Step_Turtle, (void*)count, 0, &IDThread[i]);
        if (thread == NULL)
        {
            return GetLastError();
        }
        count++;
    }
    while (turtles != numberOfFinish)
    {
        for (int i = 0; i < 50; i++) {
            cout << map[i] << " ";
        }
        system("CLS");
    }

    for (int i = 0; i < turtles; i++) {
        CloseHandle(thread[i]);
    }

    for (int i = 0; i < turtles; i++) {
        cout << "Черепаха № " << i + 1 << "- прибежала " << finished[i] + 1 << "й" << endl;
    }
    return 0;
}