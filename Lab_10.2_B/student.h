#pragma once
#include <string>

enum Spec {
    KN,  // Комп'ютерні науки
    INF, // Інформатика
    ME,  // Математика та економіка
    PI,  // Фізика та інформатика
    TN   // Трудове навчання
};

struct Grades {
    int fiz;
    int mat;
    union {
        int prog;   // KN
        int numMet; // INF
        int ped;    // ME, PI, TN
    };
};

struct Student {
    std::string prizv;
    int kurs;
    Spec spec;
    Grades grades;
};