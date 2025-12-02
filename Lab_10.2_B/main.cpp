#include <iostream>
#include <Windows.h>
#include "functions.h"

using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int N;
    cout << u8"Введіть кількість студентів: ";
    cin >> N;

    Student* s = new Student[N];
    int menuItem;

    do
    {
        cout << u8"\nМеню:\n";
        cout << u8"[1] – Ввести дані\n";
        cout << u8"[2] – Вивести таблицю\n";
        cout << u8"[3] – Фізичне сортування\n";
        cout << u8"[4] – Індексне сортування\n";
        cout << u8"[5] – Бінарний пошук\n";
        cout << u8"[0] – Вихід\n";
        cout << u8"Ваш вибір: ";
        cin >> menuItem;

        switch (menuItem)
        {
        case 1:
            Create(s, N);
            break;

        case 2:
            Print(s, N);
            break;

        case 3:
            SortPhysical(s, N);
            cout << u8"Масив фізично відсортовано.\n";
            break;

        case 4:
        {
            int* index = new int[N];
            BuildIndexArray(index, s, N);

            cout << u8"Індексний масив: ";
            for (int i = 0; i < N; i++)
                cout << index[i] << " ";
            cout << endl;

            delete[] index;
            break;
        }

        case 5:
        {
            string prizv;
            cout << u8"Прізвище: ";
            cin >> prizv;

            double avg;
            cout << u8"Середній бал: ";
            cin >> avg;

            int third;
            cout << u8"Оцінка з третього предмету: ";
            cin >> third;

            int* index = new int[N];
            BuildIndexArray(index, s, N);

            int pos = BinSearch(index, s, N, prizv, avg, third);

            if (pos != -1)
                cout << u8"Студента знайдено! Позиція: " << pos + 1 << endl;
            else
                cout << u8"Студента НЕ знайдено.\n";

            delete[] index;
            break;
        }

        case 0:
            break;

        default:
            cout << u8"Невірний пункт меню!\n";
        }

    } while (menuItem != 0);

    delete[] s;
    return 0;
}