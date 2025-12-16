// Lab 12.3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>      
#include <Windows.h>

using namespace std;

enum Specialty { CS, IT, ME, FI, LT };
const char* specialtyStr[] = { "КН", "ІНФ", "МЕ", "ФІ", "ТН" };

union ThirdMark {
    int prog;      
    int numMethods; // Чисельні методи
    int pedagogy;   
};

struct Student {
    char surname[50];
    int course;
    Specialty spec;
    int physics;
    int math;
    ThirdMark third;
};

struct IndexRecord {
    int originalIndex;
    int course;
    int math;
    char surname[50];
};

// --- Допоміжні функції ---
void fWrite(fstream& f, const int i, const Student& x) {
    f.seekp(i * (long)sizeof(Student));
    f.write((const char*)&x, sizeof(Student));
}

Student fRead(fstream& f, const int i) {
    Student x;
    f.seekg(i * (long)sizeof(Student));
    f.read((char*)&x, sizeof(Student));
    return x;
}

void fChange(fstream& f, const int i, const int j) {
    Student x = fRead(f, i);
    Student y = fRead(f, j);
    fWrite(f, i, y);
    fWrite(f, j, x);
}

void fWriteIdx(fstream& f, const int i, const IndexRecord& x) {
    f.seekp(i * (long)sizeof(IndexRecord));
    f.write((const char*)&x, sizeof(IndexRecord));
}

IndexRecord fReadIdx(fstream& f, const int i) {
    IndexRecord x;
    f.seekg(i * (long)sizeof(IndexRecord));
    f.read((char*)&x, sizeof(IndexRecord));
    return x;
}

void fChangeIdx(fstream& f, const int i, const int j) {
    IndexRecord x = fReadIdx(f, i);
    IndexRecord y = fReadIdx(f, j);
    fWriteIdx(f, i, y);
    fWriteIdx(f, j, x);
}

// --- Основні функції ---
void CreateBIN(char* fname) {
    ofstream fout(fname, ios::binary);
    if (!fout) { cout << "Помилка створення файлу!" << endl; return; }

    char ch;
    do {
        Student s;
        cout << "\n--- Новий студент ---\n";
        cin.ignore();
        cout << "Прізвище: "; cin.getline(s.surname, 50);
        cout << "Курс: "; cin >> s.course;
        cout << "Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ, 4-ТН): ";
        int sp; cin >> sp;
        s.spec = static_cast<Specialty>(sp);
        cout << "Фізика: "; cin >> s.physics;
        cout << "Математика: "; cin >> s.math;

        if (s.spec == CS) { cout << "Програмування: "; cin >> s.third.prog; }
        else if (s.spec == IT) { cout << "Чисельні методи: "; cin >> s.third.numMethods; }
        else { cout << "Педагогіка: "; cin >> s.third.pedagogy; }

        fout.write((char*)&s, sizeof(Student));
        cout << "Продовжити? (y/n/т/н): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y' || ch == 't' || ch == 'T' || ch == 'т');
    fout.close();
}

void PrintHeader() {
    cout << string(96, '-') << endl;
    cout << "| " << setw(3) << "No" << " | " << setw(15) << "Прізвище" << " | "
        << setw(4) << "Крс" << " | " << setw(6) << "Спец" << " | "
        << setw(4) << "Фіз" << " | " << setw(4) << "Мат" << " | "
        << setw(4) << "Прог" << " | " << setw(7) << "ЧисМет" << " | "
        << setw(5) << "Педаг" << " |" << endl;
    cout << string(96, '-') << endl;
}

void PrintStudentRow(Student s, int num) {
    cout << "| " << setw(3) << num << " | "
        << setw(15) << s.surname << " | "
        << setw(4) << s.course << " | "
        << setw(6) << specialtyStr[s.spec] << " | "
        << setw(4) << s.physics << " | "
        << setw(4) << s.math << " | ";
    if (s.spec == CS) cout << setw(4) << s.third.prog << " | " << setw(7) << "" << " | " << setw(5) << "" << " |";
    else if (s.spec == IT) cout << setw(4) << "" << " | " << setw(7) << s.third.numMethods << " | " << setw(5) << "" << " |";
    else cout << setw(4) << "" << " | " << setw(7) << "" << " | " << setw(5) << s.third.pedagogy << " |";
    cout << endl;
}

void PrintBIN(char* fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Файл не знайдено!" << endl; return; }
    PrintHeader();
    Student s;
    int i = 1;
    while (fin.read((char*)&s, sizeof(Student))) {
        PrintStudentRow(s, i++);
    }
    cout << string(96, '-') << endl;
    fin.close();
}

void SortPhysical(char* fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f) return;
    f.seekg(0, ios::end);
    int n = static_cast<int>(f.tellg() / sizeof(Student));

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student a = fRead(f, j);
            Student b = fRead(f, j + 1);

            bool must_swap = false;
            if (a.course > b.course) must_swap = true;
            else if (a.course == b.course) {
                if (a.math > b.math) must_swap = true;
                else if (a.math == b.math) {
                    // DESC (спадання) для прізвища
                    if (strcmp(a.surname, b.surname) < 0) must_swap = true;
                }
            }
            if (must_swap) fChange(f, j, j + 1);
        }
    }
    f.close();
}

void CreateIndex(char* fDataName, char* fIdxName) {
    ifstream fData(fDataName, ios::binary);
    ofstream fIdx(fIdxName, ios::binary);
    if (!fData || !fIdx) return;

    Student s;
    int index = 0;
    while (fData.read((char*)&s, sizeof(Student))) {
        IndexRecord r;
        r.originalIndex = index++;
        r.course = s.course;
        r.math = s.math;
        strcpy_s(r.surname, s.surname);
        fIdx.write((char*)&r, sizeof(IndexRecord));
    }
    fData.close();
    fIdx.close();
}

void SortIndex(char* fIdxName) {
    fstream f(fIdxName, ios::binary | ios::in | ios::out);
    if (!f) return;
    f.seekg(0, ios::end);
    int n = static_cast<int>(f.tellg() / sizeof(IndexRecord));

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            IndexRecord a = fReadIdx(f, j);
            IndexRecord b = fReadIdx(f, j + 1);

            bool must_swap = false;
            if (a.course > b.course) must_swap = true;
            else if (a.course == b.course) {
                if (a.math > b.math) must_swap = true;
                else if (a.math == b.math) {
                    // ASC (звичайний) для прізвища (A -> Z)
                    if (strcmp(a.surname, b.surname) > 0) must_swap = true;
                }
            }
            if (must_swap) fChangeIdx(f, j, j + 1);
        }
    }
    f.close();
}

void PrintByIndex(char* fDataName, char* fIdxName) {
    ifstream fData(fDataName, ios::binary);
    ifstream fIdx(fIdxName, ios::binary);
    if (!fData || !fIdx) return;

    cout << "\n--- Вивід через Індексний файл ---\n";
    PrintHeader();
    IndexRecord r;
    Student s;
    int i = 1;
    while (fIdx.read((char*)&r, sizeof(IndexRecord))) {
        fData.seekg(r.originalIndex * (long)sizeof(Student));
        fData.read((char*)&s, sizeof(Student));
        PrintStudentRow(s, i++);
    }
    cout << string(96, '-') << endl;
}

int BinarySearch(char* fname, const char* sname, int crs, int mth) {
    fstream f(fname, ios::binary | ios::in);
    if (!f) return -1;
    f.seekg(0, ios::end);
    int n = static_cast<int>(f.tellg() / sizeof(Student));
    int L = 0, R = n - 1;

    while (L <= R) {
        int m = (L + R) / 2;
        Student s = fRead(f, m);

        int res = 0;

        if (s.course < crs) res = 1;
        else if (s.course > crs) res = -1;
        else {
            if (s.math < mth) res = 1;
            else if (s.math > mth) res = -1;
            else {
                // Прізвища (порівняння перевернуте)
                int cmpS = strcmp(s.surname, sname);
                if (cmpS > 0) res = 1;
                else if (cmpS < 0) res = -1;
                else res = 0;
            }
        }

        if (res == 0) { f.close(); return m; }
        if (res == 1) L = m + 1;
        else R = m - 1;
    }
    f.close();
    return -1;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);  

    char fname[50];
    char iname[50] = "students.idx";
    cout << "Введіть ім'я файлу: "; cin >> fname;

    int choice;
    do {
        cout << "\n1. Створити файл\n2. Вивести файл\n3. Фізичне сортування\n4. Індексний файл (Створити, Сортувати, Вивести)\n5. Пошук\n0. Вихід\n> ";
        cin >> choice;

        switch (choice) {
        case 1: CreateBIN(fname); break;
        case 2: PrintBIN(fname); break;
        case 3: SortPhysical(fname); cout << "Відсортовано фізично.\n"; break;
        case 4: CreateIndex(fname, iname); SortIndex(iname); PrintByIndex(fname, iname); break;
        case 5: {
            char sn[50]; int c, m;
            cout << "Прізвище: "; cin >> sn;
            cout << "Курс: "; cin >> c;
            cout << "Математика: "; cin >> m;
            int pos = BinarySearch(fname, sn, c, m);
            if (pos != -1) cout << "Знайдено на позиції: " << pos + 1 << endl;
            else cout << "Не знайдено.\n";
            break;
        }
        }
    } while (choice != 0);
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
