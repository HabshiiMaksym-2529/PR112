#include <iostream>
#include <fstream>
#include <iomanip>
#include <Windows.h>

using namespace std;

enum Kurs { I = 1, II, III, IV, V, VI };
enum Spec { MF, FI, In, KN };

struct Student
{
    char prizv[64];
    Kurs kurs;
    Spec spec;
    int fiz_otsin;
    int mat_otsin;
    union
    {
        int prog_otsin;
        int chys_otsin;
        int peda_otsin;
    };
};

void CreateBIN(const char* fname, int N);
void PrintBIN(const char* fname);
const char* SpecStr(Spec s);
const char* KursStr(Kurs k);
void CountExcellentPerSubject(const char* fname, int& kFiz, int& kMat, int& kProg, int& kChys, int& kPeda);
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

    int kFiz, kMat, kProg, kChys, kPeda;
    CountExcellentPerSubject(fname, kFiz, kMat, kProg, kChys, kPeda);

    cout << "-------------------------------------------------------------------\n";
    cout << "Кiлькiсть оцiнок \"вiдмiнно\" (5) з кожного предмету:\n";
    cout << "  Фiзика:          " << kFiz << "\n";
    cout << "  Математика:      " << kMat << "\n";
    cout << "  Програмування:   " << kProg << "\n";
    cout << "  Чисельнi методи: " << kChys << "\n";
    cout << "  Педагогiка:      " << kPeda << "\n";

    int k55 = CountStudentsWith5PhysAndMath(fname);
    cout << "\nКiлькiсть студентiв, якi мають з фiзики i математики оцiнки 5: "
        << k55 << "\n";
    cout << "-------------------------------------------------------------------\n";

    return 0;
}

void CreateBIN(const char* fname, int N)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
    {
        cout << "Помилка вiдкриття файлу для запису.\n";
        return;
    }

    Student s;
    int kurs, spec;

    for (int i = 0; i < N; i++)
    {
        cout << "\nСтудент № " << i + 1 << ":\n";

        cin.get();
        cin.sync();

        cout << "    прiзвище: ";
        cin.getline(s.prizv, 64);

        cout << "    курс (числом): ";
        cin >> kurs;

        cout << "    спецiальнiсть (0 - MF, 1 - FI, 2 - In, 3 - KN): ";
        cin >> spec;

        cout << "    оцiнка фiзика: ";
        cin >> s.fiz_otsin;

        cout << "    оцiнка математика: ";
        cin >> s.mat_otsin;

        s.kurs = (Kurs)kurs;
        s.spec = (Spec)spec;

        if (s.spec == KN)
        {
            cout << "    оцiнка програмування: ";
            cin >> s.prog_otsin;
        }
        else if (s.spec == MF)
        {
            cout << "    оцiнка чисельнi методи: ";
            cin >> s.chys_otsin;
        }
        else
        {
            cout << "    оцiнка педагогiка: ";
            cin >> s.peda_otsin;
        }

        fout.write((char*)&s, sizeof(Student));
    }

    fout.close();
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання.\n";
        return;
    }

    Student s;
    int i = 1;

    cout << "\n====================================================================================================================\n";
    cout << "|  №  |    Прiзвище    | Курс | Спецiальнiсть | фiзика | математика | програмування | чисельнi мет. | педагогiка |\n";
    cout << "--------------------------------------------------------------------------------------------------------------------\n";

    while (fin.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(2) << right << i << "  ";
        cout << "| " << setw(15) << left << s.prizv
            << "| " << setw(4) << right << KursStr(s.kurs)
            << " | " << setw(13) << left << SpecStr(s.spec)
            << "| " << setw(6) << right << s.fiz_otsin
            << " | " << setw(10) << right << s.mat_otsin
            << " | ";

        if (s.spec == KN) cout << setw(13) << right << s.prog_otsin;
        else              cout << setw(13) << right << "-";

        cout << " | ";

        if (s.spec == MF) cout << setw(13) << right << s.chys_otsin;
        else              cout << setw(13) << right << "-";

        cout << " | ";

        if (s.spec == FI || s.spec == In) cout << setw(10) << right << s.peda_otsin;
        else                              cout << setw(10) << right << "-";

        cout << " |\n";
        i++;
    }

    cout << "====================================================================================================================\n\n";

    fin.close();
}

const char* SpecStr(Spec s)
{
    switch (s)
    {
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

void CountExcellentPerSubject(const char* fname, int& kFiz, int& kMat, int& kProg, int& kChys, int& kPeda)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання.\n";
        kFiz = kMat = kProg = kChys = kPeda = 0;
        return;
    }

    Student s;
    kFiz = kMat = kProg = kChys = kPeda = 0;

    while (fin.read((char*)&s, sizeof(Student)))
    {
        if (s.fiz_otsin == 5) kFiz++;
        if (s.mat_otsin == 5) kMat++;

        if (s.spec == KN && s.prog_otsin == 5) kProg++;
        if (s.spec == MF && s.prog_otsin == 5) kChys++;
        if ((s.spec == FI || s.spec == In) && s.prog_otsin == 5) kPeda++;
    }

    fin.close();
}

int CountStudentsWith5PhysAndMath(const char* fname)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
    {
        cout << "Помилка вiдкриття файлу для читання.\n";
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