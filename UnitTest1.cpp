#include "pch.h"
#include "CppUnitTest.h"
#include "../lab7.1.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		TEST_METHOD(TestCalc)
		{
			const int r = 3, c = 3;
			int** a = new int* [r];
			for (int i = 0; i < r; i++)
				a[i] = new int[c];

			int data[r][c] = {
				{3, 5, -2},
				{7, 10, 0},
				{11, -5, 20}
			};
			for (int i = 0; i < r; i++)
				for (int j = 0; j < c; j++)
					a[i][j] = data[i][j];

			int S = 0, k = 0;
			Calc(a, r, c, S, k);

			Assert::AreEqual(21, S);
			Assert::AreEqual(3, k);

			for (int i = 0; i < r; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}