#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\PR11.x\PR11.2\PR112B\PR112B\PR112B.cpp"
#include <fstream>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab11B
{
	TEST_CLASS(UnitTestLab11B)
	{
	public:

		TEST_METHOD(TestCountStudentsWith5PhysAndMath)
		{
			const char* fname = "test_students_b.bin";

			std::ofstream fout(fname, std::ios::binary);

			Student s1 = { "Ivanenko", II, MF, 5, 5 };
			s1.chys_otsin = 4;

			Student s2 = { "Petrenko", III, KN, 5, 4 };
			s2.prog_otsin = 5;

			Student s3 = { "Shevchenko", I, In, 5, 5 };
			s3.peda_otsin = 3;

			Student s4 = { "Melnyk", IV, FI, 4, 5 };
			s4.peda_otsin = 5;

			fout.write((char*)&s1, sizeof(Student));
			fout.write((char*)&s2, sizeof(Student));
			fout.write((char*)&s3, sizeof(Student));
			fout.write((char*)&s4, sizeof(Student));

			fout.close();

			int result = CountStudentsWith5PhysAndMath(fname);

			Assert::AreEqual(2, result);
		}
	};
}