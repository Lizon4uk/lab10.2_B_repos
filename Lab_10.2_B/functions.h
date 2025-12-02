#pragma once
#include "student.h"
#include <string>

void Create(Student* s, int N);
void Print(Student* s, int N);

int VisibleLength(const std::string& s);

bool Less(const Student& a, const Student& b);
void SortPhysical(Student* s, int N);

void BuildIndexArray(int* index, Student* s, int N);

int BinSearch(int* index, Student* s, int N,
    std::string prizv, double avg, int third);