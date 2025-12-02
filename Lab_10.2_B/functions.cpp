#include "pch.h"
#include "functions.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

string specShort[5] = { u8"KN", u8"INF", u8"ME", u8"PI", u8"TN" };

// Підрахунок видимих символів UTF-8
int VisibleLength(const string& s) {
    int len = 0;
    for (size_t i = 0; i < s.length(); i++)
        if ((s[i] & 0xC0) != 0x80) len++;
    return len;
}

// Введення даних студентів
void Create(Student* s, const int N) {
    int ispec;
    for (int i = 0; i < N; i++) {
        cout << u8"\nСтудент №" << i + 1 << ":\n";
        cin.get(); 
        cin.sync();

        cout << u8" Прізвище: "; 
        getline(cin, s[i].prizv);

        cout << u8" Курс (1–4): "; 
        cin >> s[i].kurs;

        cout << u8" Спеціальність (0-KN, 1-INF, 2-ME, 3-PI, 4-TN): "; 
        cin >> ispec;
        
        if (ispec < 0 || ispec > 4) ispec = 0;
        s[i].spec = (Spec)ispec;

        cout << u8" Оцінка з фізики: "; 
        cin >> s[i].grades.fiz;

        cout << u8" Оцінка з математики: "; 
        cin >> s[i].grades.mat;

        switch (s[i].spec) {
        case KN: 
            cout << u8" Оцінка з програмування: "; 
            cin >> s[i].grades.prog; 
            break;
        case INF: 
            cout << u8" Оцінка з чисельних методів: "; 
            cin >> s[i].grades.numMet; 
            break;
        default: 
            cout << u8" Оцінка з педагогіки: "; 
            cin >> s[i].grades.ped; 
            break;
        }
    }
}

// Вивід таблиці студентів
void Print(Student* s, const int N) {
    cout << u8"==================================================================================================\n";
    cout << u8"| № | Прізвище     | Курс | Спец. | Фізика | Математика | Програмування | Числ. мет | Педагогіка |\n";
    cout << u8"--------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++) {
        // Поправка на кирилицю
        int padName = (int)s[i].prizv.length() - VisibleLength(s[i].prizv);
        int padSpec = (int)specShort[s[i].spec].length() - VisibleLength(specShort[s[i].spec]);

        cout << "| " << setw(1) << i + 1 << " | "
             << setw(12 + padName) << left << s[i].prizv << " | "
             << setw(4) << left << s[i].kurs << " | "
             << setw(5 + padSpec) << left << specShort[s[i].spec] << " | "
             << setw(6) << right << s[i].grades.fiz << " | "
             << setw(10) << right << s[i].grades.mat << " | ";

        // Виведення останніх трьох стовпців залежно від спеціальності
        if (s[i].spec == KN) {
            cout << setw(13) << right << s[i].grades.prog << " | "
                 << setw(9) << right << "-" << " | "
                 << setw(10) << right << "-" << " |\n";
        }
        else if (s[i].spec == INF) {
            cout << setw(13) << right << "-" << " | "
                 << setw(9) << right << s[i].grades.numMet << " | "
                 << setw(10) << right << "-" << " |\n";
        }
        else {
            cout << setw(13) << right << "-" << " | "
                 << setw(9) << right << "-" << " | "
                 << setw(10) << right << s[i].grades.ped << " |\n";
        }
    }

    cout << u8"==================================================================================================\n";
}

// Порівняння студентів для сортування
bool Less(const Student& a, const Student& b) {
    int thirdA = (a.spec == KN) ? a.grades.prog :
                 (a.spec == INF) ? a.grades.numMet : a.grades.ped;

    int thirdB = (b.spec == KN) ? b.grades.prog :
                 (b.spec == INF) ? b.grades.numMet : b.grades.ped;

    if (thirdA < thirdB) return true;
    if (thirdA > thirdB) return false;

    double avgA = (a.grades.fiz + a.grades.mat + thirdA) / 3.0;
    double avgB = (b.grades.fiz + b.grades.mat + thirdB) / 3.0;

    if (avgA < avgB) return true;
    if (avgA > avgB) return false;

    return a.prizv < b.prizv;
}

// Фізичне сортування
void SortPhysical(Student* s, int N) {
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (!Less(s[j], s[j + 1]))
                swap(s[j], s[j + 1]);
}

// Індексне сортування
void BuildIndexArray(int* index, Student* s, int N) {
    for (int i = 0; i < N; i++)
        index[i] = i;

    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++) {
            int a = index[j];
            int b = index[j + 1];
            if (!Less(s[a], s[b]))
                swap(index[j], index[j + 1]);
        }
}

// Бінарний пошук студента
int BinSearch(int* index, Student* s, int N, string prizv, double avg, int third) {
    int L = 0, R = N - 1;

    while (L <= R) {
        int mid = (L + R) / 2;
        Student& st = s[index[mid]];

        int thirdM = (st.spec == KN) ? st.grades.prog :
                     (st.spec == INF) ? st.grades.numMet : st.grades.ped;
        double avgM = (st.grades.fiz + st.grades.mat + thirdM) / 3.0;

        if (third == thirdM && fabs(avg - avgM) < 0.0001 && prizv == st.prizv)
            return index[mid];

        if (third < thirdM ||
            (third == thirdM && avg < avgM) ||
            (third == thirdM && fabs(avg - avgM) < 0.0001 && prizv < st.prizv))
            R = mid - 1;
        else
            L = mid + 1;
    }
    return -1;
}