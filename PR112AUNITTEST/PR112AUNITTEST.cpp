#include "pch.h"
#include "CppUnitTest.h"
#include "E:\Документи\навчання\PR11.x\PR11.2\PR112A\PR112A\PR112A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PR112AUNITTEST
{
	TEST_CLASS(PR112AUNITTEST)
	{
	public:
		
        TEST_METHOD(Counts_StudentsWith5And5_AreCorrect)
        {
            const char* fname = "test_students.bin";

            std::ofstream fout(fname, std::ios::binary);

            Student s1 = { "Ivanenko", II, KN, 5, 5, 4 };
            Student s2 = { "Petrenko", I, FI, 5, 4, 5 };
            Student s3 = { "Shevchenko", III, MF, 5, 5, 5 };
            Student s4 = { "Melnyk", IV, In, 4, 5, 3 };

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
