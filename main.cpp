#include <iostream> // ввод - вывод
#include <vector> // библиотека для работы с динамическими массивами
#include <random> // библиотека для генерации случайных чисел
#include <algorithm> // библиотека для работы с алгоритмами, например, сортировки
#include <cmath> // библиотека для математических функций, например, sqrt
#include <string>
#include <sstream>
#include <cstdlib>
#include <limits>
#include <iomanip>

using namespace std; // позволяет не писать std:: перед стандартными функциями и объектами

int ReadInt(const string& message) {
    string input;
    int value;
    char extra;

    while (true) {
        cout << message;

        if (!getline(cin, input)) {
            exit(0);
        }
        stringstream ss(input);
        if ((ss >> value) && !(ss >> extra)){
            return value;
        }
        cout << "Ошибка! Введите целое число." << endl;
    }
}

double ReadDouble(const string& message) {
    string input;
    double value;
    char extra;

    while (true) {
        cout << message;

        if (!getline(cin, input)) {
            exit(0);
        }

        // Заменяем запятую на точку
        replace(input.begin(), input.end(), ',', '.');

        stringstream ss(input);

        if ((ss >> value) && !(ss >> extra)
            && isfinite(value)) {
            return value;
        }

        cout << "Ошибка! Введите число." << endl;
    }
}

// Функция для ввода количества оценок с возможностью отмены
int ReadCountOrCancel(const string& message) {
    int value;
    while (true) {
        value = ReadInt(message);
        // Отмена операции
        if (value == -1) {
            return -1;
        }
        // Проверка допустимости количества
        if (value >= 0) {
            return value;
        }
        cout << "Ошибка! Введите неотрицательное число "
             << "или -1 для отмены." << endl;
    }
}


void showMenu() { // функция для отображения меню, void означает, 
    // что функция не возвращает значение, а просто выполняет действия
    cout << "\n===== Меню =====" << endl;
    cout << "1. Прямая задача" << endl;
    cout << "2. Обратная задача" << endl;
    cout << "3. Ручной ввод оценок" << endl;
    cout << "4. Генерация оценок" << endl;
    cout << "5. Просмотр оценок" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите пункт меню: ";
}

void ShowGrades(const vector<int>& grades) {

    // Проверяем наличие оценок
    if (grades.empty()) {

        cout << "Список оценок пуст." << endl;
        return;
    }
    cout << "\n===== Список оценок =====" << endl;
    // Выводим количество оценок
    cout << "Количество оценок: "
         << grades.size() << endl;
    // Выводим все оценки из вектора
    for (int i = 0; i < grades.size(); i++) {
        cout << "Студент №" << i + 1
             << ": " << grades[i] << endl;
    }
}

// Функция для ручного ввода оценок
void InputGrades(vector<int>& grades) {
    int count; // количество оценок
    // Безопасно считываем количество оценок
    count = ReadInt("Введите количество оценок: ");
    // Проверяем допустимость количества оценок
    while (count <= 0) {

        cout << "Ошибка! Количество оценок "
             << "должно быть больше 0." << endl;

        count = ReadInt("Повторите ввод: ");
    }
    // Очищаем предыдущий список оценок
    grades.clear();
    // Вводим оценки
    for (int i = 0; i < count; i++) {

        int grade; // оценка студента

        grade = ReadInt("Введите оценку №"
                        + to_string(i + 1) + ": ");
        // Проверяем допустимый диапазон оценок
        while (grade < 2 || grade > 5) {

            cout << "Ошибка! Оценка должна быть "
                 << "от 2 до 5." << endl;

            grade = ReadInt("Повторите ввод: ");
        }
        // Добавляем оценку в вектор
        grades.push_back(grade);
    }

    cout << "\nОценки успешно введены." << endl;
}

// Функция для генерации случайных оценок
void GenerateGrades(vector<int>& grades) {

    int choice; // выбор типа генерации

    cout << "\n===== Генерация оценок =====" << endl;

    cout << "1. Равномерное распределение" << endl;
    cout << "2. Преимущественно высокие оценки" << endl;
    cout << "3. Преимущественно низкие оценки" << endl;
    cout << "4. Преимущественно средние оценки" << endl;
    cout << "0. Назад" << endl;

    // Безопасный ввод пункта меню
    choice = ReadInt("Выберите тип генерации: ");

    // Проверяем выбранный пункт
    while (choice < 0 || choice > 4) {

        cout << "Ошибка! Выберите пункт меню от 0 до 4."
             << endl;

        choice = ReadInt("Повторите ввод: ");
    }

    // Возвращаемся в главное меню
    if (choice == 0) {
        return;
    }

    int count; // количество генерируемых оценок

    count = ReadInt("Введите количество оценок: ");

    // Проверяем количество оценок
    while (count <= 0) {

        cout << "Ошибка! Количество оценок "
             << "должно быть больше 0." << endl;

        count = ReadInt("Повторите ввод: ");
    }
    // Веса для генерации оценок
    vector<double> weights;

    switch (choice) {

        case 1:
            // Равномерное распределение
            weights = {25, 25, 25, 25};
            break;
        case 2:
            // Преимущественно высокие оценки
            weights = {5, 15, 35, 45};
            break;
        case 3:
            // Преимущественно низкие оценки
            weights = {45, 35, 15, 5};
            break;
        case 4:
            // Преимущественно средние оценки
            weights = {10, 40, 40, 10};
            break;
        default:
            cout << "Ошибка! Неверный выбор." << endl;
            return;
    }
    // Создаём генератор случайных чисел
    random_device rd;

    mt19937 gen(rd());

    // Создаём распределение на основе выбранных весов
    discrete_distribution<int> dis(
        weights.begin(), weights.end()
    );
    // Очищаем старый список оценок
    grades.clear();

    // Генерируем оценки
    for (int i = 0; i < count; i++) {
        // Получаем случайную оценку от 2 до 5
        int grade = dis(gen) + 2;

        // Добавляем оценку в вектор
        grades.push_back(grade);
    }
    cout << "\nОценки успешно сгенерированы." << endl;
    ShowGrades(grades);
}


double CalculateAverage(const vector<int>& grades) {// const значит, что функция не будет изменять переданный вектор оценок
    if (grades.empty()) {
        return 0;
    }
    int sum = 0;

    for (int i = 0; i < grades.size(); i++) {
        sum += grades[i]; // += суммируем оценки
    }
    double average = static_cast<double>(sum) / grades.size(); // static_cast<double> используется для приведения типа sum к double, чтобы избежать целочисленного деления
    return average; // возвращаем среднее значение
}

// Функция для решения обратной задачи
void InverseAnalysis(vector<int>& grades) {

    // Проверяем наличие исходных оценок
    if (grades.empty()) {

        cout << "Сначала введите или сгенерируйте оценки."
             << endl;

        return;
    }

    int choice;

    cout << "\n===== Обратная задача =====" << endl;

    cout << "1. Добавление только троек" << endl;
    cout << "2. Добавление только четверок" << endl;
    cout << "3. Добавление только пятерок" << endl;
    cout << "4. Добавление оценок по заданному соотношению"
         << endl;
    cout << "0. Назад" << endl;

    // Безопасный ввод стратегии
    choice = ReadInt("Выберите тип добавления оценок: ");

    while (choice < 0 || choice > 4) {

        cout << "Ошибка! Выберите пункт меню от 0 до 4."
             << endl;

        choice = ReadInt("Повторите ввод: ");
    }

    // Возвращаемся в главное меню
    if (choice == 0) {
        return;
    }

    // Вычисляем сумму имеющихся оценок
    long long sum = 0;

    for (int i = 0; i < grades.size(); i++) {

        sum += grades[i];
    }

    // Количество имеющихся оценок
    long long count = grades.size();

    // Текущий средний балл
    double currentAverage = CalculateAverage(grades);

    cout << "\nТекущее среднее значение: "
         << currentAverage << endl;

    // Ввод целевого среднего балла
    double target;

    target = ReadDouble(
    "Введите целевое среднее значение (-1 — отмена): "
);

// Проверяем отмену операции
if (target == -1) {
    cout << "\nОперация отменена." << endl;
    return;
}
    // Проверяем диапазон целевого среднего балла
    while (target < 2 || target > 5) {

        cout << "Ошибка! Введите значение от 2 до 5."
             << endl;

        target = ReadDouble("Повторите ввод: ");
    }
    // Проверяем, достигнута ли цель
    if (target <= currentAverage) {

        cout << "\nЖелаемый средний балл уже достигнут."
             << endl;

        cout << "Дополнительные оценки не требуются."
             << endl;

        return;
    }
    long long additionalCount = 0;
    if (choice >= 1 && choice <= 3) {

        int grade = choice + 2;

        // Проверяем возможность достижения цели
        if (target >= grade) {

            cout << "\nНевозможно достичь желаемого "
                 << "среднего балла при добавлении "
                 << "только оценок " << grade << "."
                 << endl;

            return;
        }
        // Вычисляем необходимое количество оценок
        double result =
            (target * count - sum) / (grade - target);

        // Округляем результат вверх
        additionalCount =
            static_cast<long long>(ceil(result));

        // Добавляем оценки в исходный вектор
        for (long long i = 0; i < additionalCount; i++) {

            grades.push_back(grade);
        }
    }
    else if (choice == 4) {

        int count3; // количество троек в группе
        int count4; // количество четверок в группе
        int count5; // количество пятерок в группе

        // Безопасный ввод количества оценок
        // Ввод количества троек с возможностью отмены
count3 = ReadCountOrCancel(
    "Количество троек в группе (-1 — отмена): "
);

if (count3 == -1) {
    cout << "\nОперация отменена." << endl;
    return;
}

// Ввод количества четверок с возможностью отмены
count4 = ReadCountOrCancel(
    "Количество четверок в группе (-1 — отмена): "
);

if (count4 == -1) {
    cout << "\nОперация отменена." << endl;
    return;
}

// Ввод количества пятерок с возможностью отмены
count5 = ReadCountOrCancel(
    "Количество пятерок в группе (-1 — отмена): "
);

if (count5 == -1) {
    cout << "\nОперация отменена." << endl;
    return;
}

// Проверяем, что группа не пустая
while (count3 == 0 && count4 == 0 && count5 == 0) {
    cout << "\nОшибка! Группа не может быть пустой."
         << endl;
    count3 = ReadCountOrCancel(
        "Количество троек (-1 — отмена): "
    );
    if (count3 == -1) {
        cout << "\nОперация отменена." << endl;
        return;
    }
    count4 = ReadCountOrCancel(
        "Количество четверок (-1 — отмена): "
    );
    if (count4 == -1) {
        cout << "\nОперация отменена." << endl;
        return;
    }
    count5 = ReadCountOrCancel(
        "Количество пятерок (-1 — отмена): "
    );
    if (count5 == -1) {
        cout << "\nОперация отменена." << endl;
        return;
    }
}
        // Количество оценок в одной группе
        long long groupSize =
            static_cast<long long>(count3) + count4 + count5;

        // Сумма оценок в одной группе
        long long groupSum =
            3LL * count3 + 4LL * count4 + 5LL * count5;

        // Средний балл одной дополнительной группы
        double groupAverage =
            static_cast<double>(groupSum) / groupSize;

        cout << "\nСредний балл дополнительной группы: "
             << groupAverage << endl;

        // Проверяем возможность достижения цели
        if (target >= groupAverage) {

            cout << "\nНевозможно достичь желаемого "
                 << "среднего балла при выбранном "
                 << "соотношении оценок." << endl;

            return;
        }

        // Вычисляем количество необходимых групп
        double result =
            (target * count - sum) /
            (groupSum - target * groupSize);

        // Округляем количество групп вверх
        long long groups =
            static_cast<long long>(ceil(result));

        // Общее количество дополнительных оценок
        additionalCount = groups * groupSize;

        // Добавляем оценки в исходный вектор
        for (long long i = 0; i < groups; i++) {

            for (int j = 0; j < count3; j++) {

                grades.push_back(3);
            }

            for (int j = 0; j < count4; j++) {

                grades.push_back(4);
            }

            for (int j = 0; j < count5; j++) {

                grades.push_back(5);
            }
        }
    }

    // Вычисляем новый средний балл
    double newAverage = CalculateAverage(grades);

    cout << "\n===== Результат обратной задачи =====" << endl;

    cout << "Исходный средний балл: "
         << currentAverage << endl;

    cout << "Целевой средний балл: "
         << target << endl;

    cout << "Количество дополнительных оценок: "
         << additionalCount << endl;

    cout << "Новый средний балл: "
         << newAverage << endl;

    cout << "Оценки успешно добавлены в общий список."
         << endl;
}

double CalculateMedian(const vector<int>& grades) {
    if (grades.empty()) {
        return 0;
    }
    vector<int> sortedGrades = grades;
    sort(sortedGrades.begin(), sortedGrades.end()); // .begin() и .end() возвращают итераторы на начало и конец вектора, sort сортирует элементы вектора
    
    int n = sortedGrades.size();
    if (n % 2 != 0) {
        return sortedGrades[n / 2]; // если количество элементов нечетное, возвращаем средний элемент
    } else {
        return (sortedGrades[n / 2 - 1] + sortedGrades[n / 2]) / 2.0; // если количество элементов четное, возвращаем среднее двух средних элементов
    }
}

void CalculateMode(const vector<int>& grades) {
    if (grades.empty()) {
        cout << "Список оценок пуст." << endl;
        return;
    }
    int frequency[4] = {0}; // массив для подсчета частоты оценок от 2 до 5
    for (int i = 0; i < grades.size(); i++) { // проходим по всем оценкам в векторе
        frequency[grades[i] - 2]++; // увеличиваем счетчик для соответствующей оценки
    }
    int maxFrequency = frequency[0];

    for (int i = 1; i < 4; i++) { // находим максимальную частоту оценок
        if (frequency[i] > maxFrequency) {
            maxFrequency = frequency[i]; // находим максимальную частоту
        }
    }
    cout << "Мода: ";

    for (int i = 0; i < 4; i++) {
        if (frequency[i] == maxFrequency) { // если частота оценки равна максимальной частоте
            cout << i + 2 << " "; // выводим оценки, которые встречаются с максимальной частотой
        }
    }
    cout << endl;
}

double CalculateVariance(const vector<int>& grades) {
    if (grades.empty()) {
        cout << "Список оценок пуст." << endl;
        return 0;
    }
    double average = CalculateAverage(grades); // вызываем функцию для вычисления среднего значения
    double variance = 0;

    for (int i = 0; i < grades.size(); i++) {
        variance += (grades[i] - average) * (grades[i] - average); // вычисляем сумму квадратов отклонений от среднего
    }
    variance /= grades.size(); // делим на количество оценок, чтобы получить дисперсию

    cout << "Дисперсия: " << variance << endl; // выводим дисперсию
    return variance;
}

double CalculatePerformance(const vector<int>& grades) {
    if (grades.empty()) {
        cout << "Список оценок пуст." << endl;
        return 0;
    }
   int successfulStudents = 0;

   for (int i = 0; i < grades.size(); i++) {
    if (grades[i] >= 3) {
        successfulStudents++; // считаем количество студентов с оценкой 3 и выше
    }
   }
   double performance = (double)successfulStudents / grades.size() * 100; // вычисляем процент успешных студентов
   cout << "Процент успешных студентов: " << performance << "%" << endl; // выводим процент успешных студентов
   return performance;
}

double CalculateQuality(const vector<int>& grades) {
    
    if (grades.empty()) {
        cout << "Список оценок пуст." << endl;
        return 0;
    }

    int highGrades = 0;

    for (int i = 0; i < grades.size(); i++) {
        if (grades[i] >= 4) {
            highGrades++; // считаем количество студентов с оценкой 4 и выше
        }
    }
    double quality = static_cast<double>(highGrades) / grades.size() * 100; // вычисляем процент студентов с высокими оценками
    cout << "Процент студентов с высокими оценками: " << quality << "%" << endl; // выводим процент студентов с высокими оценками
    return quality;
}

void ShowGradeDistribution(const vector<int>& grades) {
    if (grades.empty()) {
        cout << "Список оценок пуст." << endl;
        return;
    }
    int frequency[4] = {0}; // массив для подсчета частоты оценок от 2 до 5
    for (int i = 0; i < grades.size(); i++) {
        frequency[grades[i] - 2]++; // увеличиваем счетчик для соответствующей оценки
    }
    cout << "\n===== Распределение оценок =====" << endl;
    for (int i = 0; i < 4; i++) {
        double percentage = static_cast<double>(frequency[i]) / grades.size() * 100; // вычисляем процент для каждой оценки
        cout << "Оценка " << i + 2 << ": " << frequency[i] << " студентов (" << percentage << "%)" << endl; // выводим количество студентов и процент
        }
    }

void DirectAnalysis(const vector<int>& grades) {
    if (grades.empty()) {
        cout << "Сначала введите или сгенерируйте оценки." << endl;
        return;
    }
    double average = CalculateAverage(grades); // вызываем функцию для вычисления среднего значения
    double median = CalculateMedian(grades); // вызываем функцию для вычисления медианы

    cout << "\n===== Результаты анализа =====" << endl;
    cout << "Средний балл: " << average << endl;
    cout << "Медиана: " << median << endl;
    
    CalculateMode(grades); // вызываем функцию для вычисления моды
    CalculateVariance(grades); // вызываем функцию для вычисления дисперсии
    CalculatePerformance(grades); // вызываем функцию для вычисления процента выполнения
    CalculateQuality(grades); // вызываем функцию для вычисления процента студентов с высокими оценками
    ShowGradeDistribution(grades); // вызываем функцию для отображения распределения оценок
}


// Главная функция программы
int main() {
    // Вектор для хранения оценок
    vector<int> grades;
    // Переменная для выбора пункта меню
    int choice;
    cout << "\n===== Система статистического анализа ====="
         << endl;
    do {
        showMenu();
        // Безопасный ввод пункта меню
        choice = ReadInt("Выберите пункт меню: ");
        switch (choice) {
            case 1:
                cout << "\nВы выбрали прямую задачу."
                     << endl;
                DirectAnalysis(grades);
                break;
            case 2:
                cout << "\nВы выбрали обратную задачу."
                     << endl;
                InverseAnalysis(grades);
                break;
            case 3:
                cout << "\nВы выбрали ручной ввод оценок."
                     << endl;
                InputGrades(grades);
                break;
            case 4:
                cout << "\nВы выбрали генерацию оценок."
                     << endl;
                GenerateGrades(grades);
                break;
            case 5:
                cout << "\nВы выбрали просмотр оценок."
                     << endl;
                ShowGrades(grades);
                break;
            case 0:
                cout << "\nВыход из программы." << endl;
                break;
            default:
                cout << "\nОшибка! Выберите пункт меню "
                     << "от 0 до 5." << endl;
                break;
        }
    } while (choice != 0);

    return 0;
}