#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

void show_menu();
void run_analysis();
void run_tests();
double calculate_efficiency(int time, int aut, int sat);
string evaluate_efficiency(double efficiency);

int main() {
    int choice = 0;
    
    cout << "=== МОДУЛЬ АНАЛИЗА ЭФФЕКТИВНОСТИ ЦИФРОВИЗАЦИИ ГОСУСЛУГ ===\n";
    cout << "Версия 1.0\n";
    cout << "Автор: Церенова И. А., гр. УИБО-15-24\n\n";
    
    while (true) {
        show_menu();
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число от 1 до 3!\n\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                run_analysis();
                break;
            case 2:
                run_tests();
                break;
            case 3:
                cout << "\nВыход из программы. До свидания!\n";
                return 0;
            default:
                cout << "Ошибка: выберите пункт от 1 до 3!\n\n";
        }
    }
}

void show_menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
    cout << "1. Провести анализ эффективности\n";
    cout << "2. Запустить автоматическое тестирование\n";
    cout << "3. Выход из программы\n";
    cout << "=====================\n";
    cout << "Выберите действие (1-3): ";
}

void run_analysis() {
    int time, aut, sat;
    
    cout << "\n=== ВВОД ДАННЫХ ДЛЯ АНАЛИЗА ===\n";
    
    while (true) {
        cout << "Введите время оказания услуги (0-200 минут): ";
        cin >> time;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (time < 0 || time > 200) {
            cout << "Ошибка: время должно быть от 0 до 200 минут!\n";
        } else {
            break;
        }
    }
    
    while (true) {
        cout << "Введите уровень автоматизации (0-100%): ";
        cin >> aut;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (aut < 0 || aut > 100) {
            cout << "Ошибка: уровень должен быть от 0 до 100%!\n";
        } else {
            break;
        }
    }
    
    while (true) {
        cout << "Введите уровень удовлетворенности пользователей (0-100%): ";
        cin >> sat;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (sat < 0 || sat > 100) {
            cout << "Ошибка: уровень должен быть от 0 до 100%!\n";
        } else {
            break;
        }
    }
    
    double eff = calculate_efficiency(time, aut, sat);
    string grade = evaluate_efficiency(eff);
    
    cout << "\n=== РЕЗУЛЬТАТЫ АНАЛИЗА ===\n";
    cout << "Время оказания услуги: " << time << " минут\n";
    cout << "Уровень автоматизации: " << aut << "%\n";
    cout << "Удовлетворенность пользователей: " << sat << "%\n";
    cout << "---------------------------------\n";
    cout << "Интегральный показатель эффективности: " 
         << fixed << setprecision(3) << eff << "\n";
    cout << "Оценка эффективности: " << grade << "\n";
    
    cout << "\n=== РЕКОМЕНДАЦИИ ===\n";
    if (grade == "низкая") {
        cout << "Требуется серьезная оптимизация процесса!\n";
        cout << "- Сократите время оказания услуги\n";
        cout << "- Повысьте уровень автоматизации\n";
        cout << "- Изучите причины низкой удовлетворенности\n";
    } else if (grade == "средняя") {
        cout << "Есть потенциал для улучшения.\n";
        cout << "- Оптимизируйте наиболее слабые показатели\n";
        cout << "- Внедрите дополнительные цифровые решения\n";
    } else {
        cout << "Отличные показатели! Поддерживайте текущий уровень.\n";
        cout << "- Продолжайте мониторинг эффективности\n";
        cout << "- Делитесь лучшими практиками с другими службами\n";
    }
    cout << "============================\n";
}

double calculate_efficiency(int time, int aut, int sat) {
    double time_norm = 100.0 - (time * 100.0 / 200.0);
    double efficiency = (time_norm * 0.3 + aut * 0.4 + sat * 0.3) / 100.0;
    
    if (efficiency < 0.0) efficiency = 0.0;
    if (efficiency > 1.0) efficiency = 1.0;
    
    return efficiency;
}

string evaluate_efficiency(double efficiency) {
    if (efficiency < 0.4) {
        return "низкая";
    } else if (efficiency < 0.7) {
        return "средняя";
    } else {
        return "высокая";
    }
}

void run_tests() {
    cout << "\n=== АВТОМАТИЧЕСКОЕ ТЕСТИРОВАНИЕ ===\n";
    cout << "Запуск тестовых сценариев...\n\n";
    
    struct TestCase {
        int time;
        int aut;
        int sat;
        string expected_grade;
    };
    
    TestCase tests[] = {
        {15, 90, 85, "высокая"},
        {45, 60, 55, "средняя"},
        {80, 30, 40, "средняя"},
        {200, 0, 0, "низкая"},
        {0, 100, 100, "высокая"},
        {100, 50, 50, "средняя"},
        {30, 80, 70, "высокая"}
    };
    
    int total_tests = sizeof(tests) / sizeof(tests[0]);
    int passed_tests = 0;
    
    for (int i = 0; i < total_tests; i++) {
        cout << "Тест " << (i + 1) << ": ";
        cout << "Время=" << tests[i].time << " мин, ";
        cout << "Автоматизация=" << tests[i].aut << "%, ";
        cout << "Удовлетворенность=" << tests[i].sat << "%\n";
        
        double eff = calculate_efficiency(tests[i].time, tests[i].aut, tests[i].sat);
        string grade = evaluate_efficiency(eff);
        
        cout << "  Результат: эффективность = " << fixed << setprecision(3) << eff;
        cout << ", оценка = '" << grade << "'";
        
        if (grade == tests[i].expected_grade) {
            cout << " ПРОЙДЕН\n";
            passed_tests++;
        } else {
            cout << "  ОШИБКА (ожидалось: '" << tests[i].expected_grade << "')\n";
        }
        cout << endl;
    }
    
    cout << "================================\n";
    cout << "ИТОГИ ТЕСТИРОВАНИЯ:\n";
    cout << "Всего тестов: " << total_tests << "\n";
    cout << "Пройдено успешно: " << passed_tests << "\n";
    cout << "Процент успешности: " << fixed << setprecision(1) 
         << (passed_tests * 100.0 / total_tests) << "%\n";
    
    if (passed_tests == total_tests) {
        cout << " ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n";
    } else {
        cout << " НЕКОТОРЫЕ ТЕСТЫ НЕ ПРОЙДЕНЫ!\n";
    }
    cout << "================================\n";
}
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

void show_menu();
void run_analysis();
void run_tests();
double calculate_efficiency(int time, int aut, int sat);
string evaluate_efficiency(double efficiency);

int main() {
    int choice = 0;
    
    cout << "=== МОДУЛЬ АНАЛИЗА ЭФФЕКТИВНОСТИ ЦИФРОВИЗАЦИИ ГОСУСЛУГ ===\n";
    cout << "Версия 1.0\n";
    cout << "Автор: Церенова И. А., гр. УИБО-15-24\n\n";
    
    while (true) {
        show_menu();
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число от 1 до 3!\n\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                run_analysis();
                break;
            case 2:
                run_tests();
                break;
            case 3:
                cout << "\nВыход из программы. До свидания!\n";
                return 0;
            default:
                cout << "Ошибка: выберите пункт от 1 до 3!\n\n";
        }
    }
}

void show_menu() {
    cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
    cout << "1. Провести анализ эффективности\n";
    cout << "2. Запустить автоматическое тестирование\n";
    cout << "3. Выход из программы\n";
    cout << "=====================\n";
    cout << "Выберите действие (1-3): ";
}

void run_analysis() {
    int time, aut, sat;
    
    cout << "\n=== ВВОД ДАННЫХ ДЛЯ АНАЛИЗА ===\n";
    
    while (true) {
        cout << "Введите время оказания услуги (0-200 минут): ";
        cin >> time;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (time < 0 || time > 200) {
            cout << "Ошибка: время должно быть от 0 до 200 минут!\n";
        } else {
            break;
        }
    }
    
    while (true) {
        cout << "Введите уровень автоматизации (0-100%): ";
        cin >> aut;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (aut < 0 || aut > 100) {
            cout << "Ошибка: уровень должен быть от 0 до 100%!\n";
        } else {
            break;
        }
    }
    
    while (true) {
        cout << "Введите уровень удовлетворенности пользователей (0-100%): ";
        cin >> sat;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите целое число!\n";
        } else if (sat < 0 || sat > 100) {
            cout << "Ошибка: уровень должен быть от 0 до 100%!\n";
        } else {
            break;
        }
    }
    
    double eff = calculate_efficiency(time, aut, sat);
    string grade = evaluate_efficiency(eff);
    
    cout << "\n=== РЕЗУЛЬТАТЫ АНАЛИЗА ===\n";
    cout << "Время оказания услуги: " << time << " минут\n";
    cout << "Уровень автоматизации: " << aut << "%\n";
    cout << "Удовлетворенность пользователей: " << sat << "%\n";
    cout << "---------------------------------\n";
    cout << "Интегральный показатель эффективности: " 
         << fixed << setprecision(3) << eff << "\n";
    cout << "Оценка эффективности: " << grade << "\n";
    
    cout << "\n=== РЕКОМЕНДАЦИИ ===\n";
    if (grade == "низкая") {
        cout << "Требуется серьезная оптимизация процесса!\n";
        cout << "- Сократите время оказания услуги\n";
        cout << "- Повысьте уровень автоматизации\n";
        cout << "- Изучите причины низкой удовлетворенности\n";
    } else if (grade == "средняя") {
        cout << "Есть потенциал для улучшения.\n";
        cout << "- Оптимизируйте наиболее слабые показатели\n";
        cout << "- Внедрите дополнительные цифровые решения\n";
    } else {
        cout << "Отличные показатели! Поддерживайте текущий уровень.\n";
        cout << "- Продолжайте мониторинг эффективности\n";
        cout << "- Делитесь лучшими практиками с другими службами\n";
    }
    cout << "============================\n";
}

double calculate_efficiency(int time, int aut, int sat) {
    double time_norm = 100.0 - (time * 100.0 / 200.0);
    double efficiency = (time_norm * 0.3 + aut * 0.4 + sat * 0.3) / 100.0;
    
    if (efficiency < 0.0) efficiency = 0.0;
    if (efficiency > 1.0) efficiency = 1.0;
    
    return efficiency;
}

string evaluate_efficiency(double efficiency) {
    if (efficiency < 0.4) {
        return "низкая";
    } else if (efficiency < 0.7) {
        return "средняя";
    } else {
        return "высокая";
    }
}

void run_tests() {
    cout << "\n=== АВТОМАТИЧЕСКОЕ ТЕСТИРОВАНИЕ ===\n";
    cout << "Запуск тестовых сценариев...\n\n";
    
    struct TestCase {
        int time;
        int aut;
        int sat;
        string expected_grade;
    };
    
    TestCase tests[] = {
        {15, 90, 85, "высокая"},
        {45, 60, 55, "средняя"},
        {80, 30, 40, "средняя"},
        {200, 0, 0, "низкая"},
        {0, 100, 100, "высокая"},
        {100, 50, 50, "средняя"},
        {30, 80, 70, "высокая"}
    };
    
    int total_tests = sizeof(tests) / sizeof(tests[0]);
    int passed_tests = 0;
    
    for (int i = 0; i < total_tests; i++) {
        cout << "Тест " << (i + 1) << ": ";
        cout << "Время=" << tests[i].time << " мин, ";
        cout << "Автоматизация=" << tests[i].aut << "%, ";
        cout << "Удовлетворенность=" << tests[i].sat << "%\n";
        
        double eff = calculate_efficiency(tests[i].time, tests[i].aut, tests[i].sat);
        string grade = evaluate_efficiency(eff);
        
        cout << "  Результат: эффективность = " << fixed << setprecision(3) << eff;
        cout << ", оценка = '" << grade << "'";
        
        if (grade == tests[i].expected_grade) {
            cout << " ПРОЙДЕН\n";
            passed_tests++;
        } else {
            cout << "  ОШИБКА (ожидалось: '" << tests[i].expected_grade << "')\n";
        }
        cout << endl;
    }
    
    cout << "================================\n";
    cout << "ИТОГИ ТЕСТИРОВАНИЯ:\n";
    cout << "Всего тестов: " << total_tests << "\n";
    cout << "Пройдено успешно: " << passed_tests << "\n";
    cout << "Процент успешности: " << fixed << setprecision(1) 
         << (passed_tests * 100.0 / total_tests) << "%\n";
    
    if (passed_tests == total_tests) {
        cout << " ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n";
    } else {
        cout << " НЕКОТОРЫЕ ТЕСТЫ НЕ ПРОЙДЕНЫ!\n";
    }
    cout << "================================\n";
}
