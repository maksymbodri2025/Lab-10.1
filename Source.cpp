#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>

using namespace std;

// перелік для спеціальностей
enum Specialty {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

//  об'єднання для третьої оцінки
union ElectiveGrade {
    int programming;
    int numMethods;
    int pedagogy;
};

// 3. Структура студента
struct Student {
    string surname;
    int course;
    Specialty specialty;
    int physics;
    int math;
    ElectiveGrade thirdGrade;
};

// Прототипи функцій
void inputStudent(Student& s);
Student* createArray(int n);
void fillArray(Student* arr, int n);
void printTable(const Student* arr, int n);
string getSpecialtyName(Specialty s);
int getThirdGrade(const Student& s);

// Функції обчислення
int countGoodStudents(const Student* arr, int n);
double calculateLowAveragePercent(const Student* arr, int n);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;
    cout << "Введіть кількість студентів: ";
    cin >> n;

    if (n <= 0) {
        cout << "Некоректна кількість." << endl;
        return 1;
    }

    Student* students = createArray(n);

    fillArray(students, n);

    printTable(students, n);

    // завдання 1
    int goodStudentsCount = countGoodStudents(students, n);
    cout << "\nКількість студентів, які вчаться без трійок: " << goodStudentsCount << endl;

    // завдання 2
    double lowAvgPercent = calculateLowAveragePercent(students, n);
    cout << "Процент студентів, у яких середній бал менший 4: " << fixed << setprecision(2) << lowAvgPercent << "%" << endl;

    // Звільнення пам'яті
    delete[] students;

    return 0;
}

// --- Реалізація функцій ---

Student* createArray(int n) {
    return new Student[n];
}

void inputStudent(Student& s) {
    cout << "Прізвище: ";
    cin >> s.surname;
    cout << "Курс: ";
    cin >> s.course;

    cout << "Спеціальність (0-КН, 1-Інформ, 2-МатЕкон, 3-ФізІнф, 4-Труд): ";
    int specIndex;
    cin >> specIndex;
    s.specialty = static_cast<Specialty>(specIndex);

    cout << "Оцінка з Фізики: ";
    cin >> s.physics;
    cout << "Оцінка з Математики: ";
    cin >> s.math;

    // Логіка для третьої оцінки (Union)
    switch (s.specialty) {
    case COMPUTER_SCIENCE:
        cout << "Оцінка з Програмування: ";
        cin >> s.thirdGrade.programming;
        break;
    case INFORMATICS:
        cout << "Оцінка з Чисельних методів: ";
        cin >> s.thirdGrade.numMethods;
        break;
    default:
        cout << "Оцінка з Педагогіки: ";
        cin >> s.thirdGrade.pedagogy;
        break;
    }
    cout << "----------------------" << endl;
}

void fillArray(Student* arr, int n) {
    for (int i = 0; i < n; ++i) {
        cout << "Студент #" << (i + 1) << endl;
        inputStudent(arr[i]);
    }
}

string getSpecialtyName(Specialty s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "Комп. Науки";
    case INFORMATICS: return "Інформатика";
    case MATH_ECONOMICS: return "Мат. та Екон.";
    case PHYSICS_INFORMATICS: return "Фіз. та Інф.";
    case LABOR_TRAINING: return "Труд. Навч.";
    default: return "Невідомо";
    }
}

int getThirdGrade(const Student& s) {
    switch (s.specialty) {
    case COMPUTER_SCIENCE: return s.thirdGrade.programming;
    case INFORMATICS: return s.thirdGrade.numMethods;
    default: return s.thirdGrade.pedagogy;
    }
}

void printTable(const Student* arr, int n) {
    cout << endl << "=====================================================================================================" << endl;
    cout << "| № | Прізвище    | Курс | Спеціальність | Фіз | Мат | Прог | ЧисМ | Пед |" << endl;
    cout << "=====================================================================================================" << endl;

    for (int i = 0; i < n; ++i) {
        cout << "| " << setw(2) << (i + 1) << "| "
            << setw(11) << left << arr[i].surname << " | "
            << setw(4) << right << arr[i].course << " | "
            << setw(13) << left << getSpecialtyName(arr[i].specialty) << " | "
            << setw(3) << right << arr[i].physics << " | "
            << setw(3) << right << arr[i].math << " | ";

        // Вивід специфічних оцінок (клітинки 7, 8, 9)
        if (arr[i].specialty == COMPUTER_SCIENCE) {
            cout << setw(4) << arr[i].thirdGrade.programming << " | "
                << "    | "
                << "   |";
        }
        else if (arr[i].specialty == INFORMATICS) {
            cout << "    | "
                << setw(4) << arr[i].thirdGrade.numMethods << " | "
                << "   |";
        }
        else {
            cout << "    | "
                << "    | "
                << setw(3) << arr[i].thirdGrade.pedagogy << " |";
        }
        cout << endl;
    }
    cout << "=====================================================================================================" << endl;
}

// Завдання 1: Кількість студентів без трійок (4 або 5)
int countGoodStudents(const Student* arr, int n) {
    int count = 0;
    for (int i = 0; i < n; ++i) {
        int g3 = getThirdGrade(arr[i]);
        if (arr[i].physics >= 4 && arr[i].math >= 4 && g3 >= 4) {
            count++;
        }
    }
    return count;
}

// Завдання 2: Процент студентів, у яких середній бал < 4
double calculateLowAveragePercent(const Student* arr, int n) {
    if (n == 0) return 0.0;

    int count = 0;
    for (int i = 0; i < n; ++i) {
        int g3 = getThirdGrade(arr[i]);
        double avg = (arr[i].physics + arr[i].math + g3) / 3.0;

        if (avg < 4.0) {
            count++;
        }
    }
    return (static_cast<double>(count) / n) * 100.0;
}
