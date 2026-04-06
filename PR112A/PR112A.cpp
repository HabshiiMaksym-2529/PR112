#include <iostream>
#include <fstream>
#include <iomanip>
#include <Windows.h>

using namespace std;

enum Kurs { I = 1, II, III, IV, V, VI };
enum Spec { ME, MF, FI, In, KN };

struct Student
{
    char prizv[64];
    Kurs kurs;
    Spec spec;
    int fiz_otsin;
    int mat_otsin;
    int inf_otsin;
};

void CreateBIN(const char* fname, int N);
void PrintBIN(const char* fname);
const char* SpecStr(Spec s);
const char* KursStr(Kurs k);
void CountExcellentPerSubject(const char* fname, int& kFiz, int& kMat, int& kInf);
int CountStudentsWith5PhysAndMath(const char* fname);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    int N;

    cout << "Введiть iм'я файлу: ";
    cin >> fname;

    cout << "Введiть кiлькiсть студентiв: ";
    cin >> N;

    CreateBIN(fname, N);
    PrintBIN(fname);

    int kFiz, kMat, kInf;
    CountExcellentPerSubject(fname, kFiz, kMat, kInf);

    cout << "------------------------------------------------------------\n";
    cout << "Кiлькiсть оцiнок \"вiдмiнно\" (5) з кожного предмету:\n";
    cout << "  Фiзика:      " << kFiz << endl;
    cout << "  Математика:  " << kMat << endl;
    cout << "  Iнформатика: " << kInf << endl;

    int k55 = CountStudentsWith5PhysAndMath(fname);
    cout << "\nКiлькiсть студентiв, якi мають з фiзики i математики оцiнки 5: "
        << k55 << endl;
    cout << "------------------------------------------------------------\n";

    return 0;
}

void CreateBIN(const char* fname, int N)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
    {
        cout << "Помилка вiдкриття файлу для запису." << endl;
        return;
    }

    Student s;
    int kurs, spec;

    for (int i = 0; i < N; i++)
    {
        cout << "\nСтудент № " << i + 1 << ":" << endl;

        cin.get();
        cin.sync();

        cout << "    Прiзвище: ";
        cin.getline(s.prizv, 64);

        cout << "    Курс (числом 1-6): ";
        cin >> kurs;

        cout << "    Спецiальнiсть (0 - ME, 1 - MF, 2 - FI, 3 - In, 4 - KN): ";
        cin >> spec;

        cout << "    Оцiнка з фiзики: ";
        cin >> s.fiz_otsin;

        cout << "    Оцiнка з математики: ";
        cin >> s.mat_otsin;

        cout << "    Оцiнка з iнформатики: ";
        cin >> s.inf_otsin;

        s.kurs = (Kurs)kurs;
        s.spec = (Spec)spec;

        fout.write((char*)&s, sizeof(Student));
    }

    fout.close();
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання." << endl;
        return;
    }

    Student s;
    int i = 1;

    cout << "\n==========================================================================================================\n";
    cout << "|  №  |    Прiзвище    |  Курс  | Спецiальнiсть | Оцiнка фiзика | Оцiнка математика | Оцiнка iнформатика |\n";
    cout << "----------------------------------------------------------------------------------------------------------\n";

    while (fin.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(2) << right << i << "  ";
        cout << "|  " << setw(14) << left << s.prizv
            << "|" << setw(4) << right << KursStr(s.kurs) << "    "
            << "|      " << setw(9) << left << SpecStr(s.spec)
            << "|" << setw(8) << right << s.fiz_otsin << "       "
            << "|" << setw(10) << right << s.mat_otsin << "         "
            << "|" << setw(11) << right << s.inf_otsin << "         |\n";
        i++;
    }

    cout << "==========================================================================================================\n";
    cout << endl;

    fin.close();
}

const char* SpecStr(Spec s)
{
    switch (s)
    {
    case ME: return "ME";
    case MF: return "MF";
    case FI: return "FI";
    case In: return "In";
    case KN: return "KN";
    default: return "?";
    }
}

const char* KursStr(Kurs k)
{
    switch (k)
    {
    case I:   return "I";
    case II:  return "II";
    case III: return "III";
    case IV:  return "IV";
    case V:   return "V";
    case VI:  return "VI";
    default:  return "?";
    }
}

void CountExcellentPerSubject(const char* fname, int& kFiz, int& kMat, int& kInf)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання." << endl;
        kFiz = kMat = kInf = 0;
        return;
    }

    Student s;
    kFiz = kMat = kInf = 0;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        if (s.fiz_otsin == 5) kFiz++;
        if (s.mat_otsin == 5) kMat++;
        if (s.inf_otsin == 5) kInf++;
    }

    fin.close();
}

int CountStudentsWith5PhysAndMath(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання." << endl;
        return 0;
    }

    Student s;
    int k = 0;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        if (s.fiz_otsin == 5 && s.mat_otsin == 5)
            k++;
    }

    fin.close();
    return k;
}