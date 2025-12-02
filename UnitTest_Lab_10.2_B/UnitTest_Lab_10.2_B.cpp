#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10.2_B/functions.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab102B
{
	TEST_CLASS(UnitTestLab102B)
	{
	public:
		
        TEST_METHOD(TestLess)
        {
            Student a, b;

            a.prizv = "Ivanov"; a.kurs = 2; a.spec = KN; a.grades.fiz = 5; a.grades.mat = 4; a.grades.prog = 5;
            b.prizv = "Petrov"; b.kurs = 2; b.spec = KN; b.grades.fiz = 5; b.grades.mat = 4; b.grades.prog = 3;

            Assert::IsFalse(Less(a, b));

            b.grades.prog = 6;
            Assert::IsTrue(Less(a, b));
        }

        TEST_METHOD(TestSortPhysical)
        {
            Student s[3];

            s[0].prizv = "B"; s[0].spec = KN; s[0].grades.fiz = 5; s[0].grades.mat = 5; s[0].grades.prog = 3;
            s[1].prizv = "A"; s[1].spec = KN; s[1].grades.fiz = 5; s[1].grades.mat = 5; s[1].grades.prog = 5;
            s[2].prizv = "C"; s[2].spec = KN; s[2].grades.fiz = 5; s[2].grades.mat = 5; s[2].grades.prog = 4;

            SortPhysical(s, 3);

            Assert::AreEqual(3, s[0].grades.prog);
            Assert::AreEqual(4, s[1].grades.prog);
            Assert::AreEqual(5, s[2].grades.prog);
        }

        TEST_METHOD(TestBuildIndexArray)
        {
            Student s[3];

            s[0].prizv = "B"; s[0].spec = KN; s[0].grades.fiz = 5; s[0].grades.mat = 5; s[0].grades.prog = 3;
            s[1].prizv = "A"; s[1].spec = KN; s[1].grades.fiz = 5; s[1].grades.mat = 5; s[1].grades.prog = 5;
            s[2].prizv = "C"; s[2].spec = KN; s[2].grades.fiz = 5; s[2].grades.mat = 5; s[2].grades.prog = 4;

            int index[3];
            BuildIndexArray(index, s, 3);

            Assert::AreEqual(0, index[0]);
            Assert::AreEqual(2, index[1]);
            Assert::AreEqual(1, index[2]);
        }

        TEST_METHOD(TestBinSearch)
        {
            Student s[3];

            s[0].prizv = "B"; s[0].spec = KN; s[0].grades.fiz = 5; s[0].grades.mat = 5; s[0].grades.prog = 3;
            s[1].prizv = "A"; s[1].spec = KN; s[1].grades.fiz = 5; s[1].grades.mat = 5; s[1].grades.prog = 5;
            s[2].prizv = "C"; s[2].spec = KN; s[2].grades.fiz = 5; s[2].grades.mat = 5; s[2].grades.prog = 4;

            int index[3];
            BuildIndexArray(index, s, 3);

            double avg = (5 + 5 + 4) / 3.0;
            int pos = BinSearch(index, s, 3, "C", avg, 4);
            Assert::AreEqual(2, pos);
		}
	};
}