// ============================================================
// ПРОГРАМА №3 — Алгоритми STL
// Варіант 8: Перший контейнер — list<Student>
//            Другий контейнер — map<int,Student>
// Умова пошуку: GPA > 4.0
// ============================================================

#include <iostream>
#include <list>
#include <map>
#include <algorithm>
#include <string>
#include <iomanip>
#include <clocale>

using namespace std;

struct Student {
    string name;
    int    group;
    float  gpa;

    Student() : name(""), group(0), gpa(0.0f) {}
    Student(const string& n, int g, float r) : name(n), group(g), gpa(r) {}

    bool operator<(const Student& o)  const { return gpa < o.gpa; }
    bool operator>(const Student& o)  const { return gpa > o.gpa; }
    bool operator==(const Student& o) const { return name == o.name && group == o.group; }
    bool operator<=(const Student& o) const { return gpa <= o.gpa; }
    bool operator>=(const Student& o) const { return gpa >= o.gpa; }

    friend ostream& operator<<(ostream& os, const Student& s) {
        os << left << setw(13) << s.name
            << " гр=" << setw(4) << s.group
            << " GPA=" << fixed << setprecision(2) << s.gpa;
        return os;
    }
};

bool isExcellent(const Student& s) { return s.gpa > 4.0f; }

void printList(const list<Student>& lst, const string& title) {
    cout << "\n[" << title << "] list<Student> (" << lst.size() << " елем.):\n";
    int i = 1;
    for (list<Student>::const_iterator it = lst.begin(); it != lst.end(); ++it, ++i)
        cout << "  " << i << ". " << *it << "\n";
}

void printMap(const map<int, Student>& m, const string& title) {
    cout << "\n[" << title << "] map<int,Student> (" << m.size() << " пар):\n";
    for (map<int, Student>::const_iterator it = m.begin(); it != m.end(); ++it)
        cout << "  ключ=" << setw(3) << it->first << " -> " << it->second << "\n";
}

list<Student> mapToList(const map<int, Student>& m) {
    list<Student> result;
    for (map<int, Student>::const_iterator it = m.begin(); it != m.end(); ++it)
        result.push_back(it->second);
    return result;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    cout << "========================================\n";
    cout << " ПРОГРАМА 3: Алгоритми STL\n";
    cout << " Варіант 8: list + map, тип Student\n";
    cout << " Умова: GPA > 4.0 (відмінники)\n";
    cout << "========================================\n";

    list<Student> lst;
    lst.push_back(Student("Ivanenko", 101, 4.5f));
    lst.push_back(Student("Petrenko", 102, 3.8f));
    lst.push_back(Student("Sydorenko", 101, 4.9f));
    lst.push_back(Student("Koval", 103, 3.2f));
    lst.push_back(Student("Melnyk", 102, 4.1f));
    lst.push_back(Student("Boyko", 101, 2.9f));
    lst.push_back(Student("Shevchenko", 103, 4.7f));
    lst.push_back(Student("Kravchenko", 102, 3.6f));
    lst.push_back(Student("Lysenko", 101, 4.3f));
    lst.push_back(Student("Moroz", 103, 3.9f));

    cout << "\n--- Крок 1: Створено list<Student> ---";
    printList(lst, "lst початковий");

    cout << "\n--- Крок 2: Сортування по спаданню GPA ---";
    lst.sort([](const Student& a, const Student& b) { return a.gpa > b.gpa; });
    printList(lst, "lst після sort (спадання)");

    cout << "\n--- Крок 3: Перегляд (відсортований список) ---";
    printList(lst, "lst (спадання)");

    cout << "\n--- Крок 4: find_if — перший студент з GPA > 4.0 ---\n";
    list<Student>::iterator found = find_if(lst.begin(), lst.end(), isExcellent);
    if (found != lst.end())
        cout << "  Знайдено: " << *found << "\n";
    else
        cout << "  Не знайдено!\n";

    cout << "\n--- Крок 5: Переміщення GPA > 4.0 у map<int,Student> ---";
    map<int, Student> map2;
    int key = 1;
    list<Student>::iterator it = lst.begin();
    while (it != lst.end()) {
        if (isExcellent(*it)) {
            map2[key++] = *it;
            it = lst.erase(it);
        }
        else {
            ++it;
        }
    }
    printList(lst, "lst після переміщення");
    printMap(map2, "map2 (відмінники)");

    cout << "\n--- Крок 6: Перегляд map2 ---";
    printMap(map2, "map2");

    cout << "\n--- Крок 7: Сортування по зростанню ---";

    lst.sort([](const Student& a, const Student& b) { return a.gpa < b.gpa; });

    list<Student> mapList = mapToList(map2);
    mapList.sort([](const Student& a, const Student& b) { return a.gpa < b.gpa; });
    map2.clear();
    int newKey = 1;
    for (list<Student>::iterator mit = mapList.begin(); mit != mapList.end(); ++mit)
        map2[newKey++] = *mit;

    cout << "\n--- Крок 8: Перегляд після сортування по зростанню ---";
    printList(lst, "lst (зростання)");
    printMap(map2, "map2 (зростання)");

    cout << "\n--- Крок 9: Злиття lst і map2 у третій list ---";
    list<Student> lst3 = lst;
    list<Student> map2AsList = mapToList(map2);
    lst3.merge(map2AsList, [](const Student& a, const Student& b) {
        return a.gpa < b.gpa;
        });

    cout << "\n--- Крок 10: Перегляд третього контейнера ---";
    printList(lst3, "lst3 (злитий)");

    cout << "\n--- Крок 11: count_if — кількість GPA > 4.0 у lst3 ---\n";
    int cnt = (int)count_if(lst3.begin(), lst3.end(), isExcellent);
    cout << "  Кількість відмінників (GPA > 4.0): " << cnt << "\n";

    cout << "\n--- Крок 12: Чи є в lst3 хоч один студент з GPA > 4.0? ---\n";
    list<Student>::iterator check = find_if(lst3.begin(), lst3.end(), isExcellent);
    if (check != lst3.end())
        cout << "  ТАК! Перший знайдений: " << *check << "\n";
    else
        cout << "  НІ, таких студентів немає.\n";

    cout << "\n========================================\n";
    cout << " Програму завершено.\n";
    cout << "========================================\n";

    return 0;
}