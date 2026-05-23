#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

//==============================================================================
// Структуры для даты и времени
//==============================================================================

struct Time {
    int h, m, s;
    Time() : h(0), m(0), s(0) {}
    Time(int hh, int mm, int ss) : h(hh), m(mm), s(ss) {}
    
    int toSec() const { return h * 3600 + m * 60 + s; }
    
    void print() const {
        cout << setw(2) << setfill('0') << h << ":"
            << setw(2) << setfill('0') << m << ":"
            << setw(2) << setfill('0') << s;
    }
    
    void input() {
        cout << "  Часы: "; cin >> h;
        cout << "  Минуты: "; cin >> m;
        cout << "  Секунды: "; cin >> s;
    }
};

struct Date {
    int y, m, d;
    Date() : y(2000), m(1), d(1) {}
    Date(int yy, int mm, int dd) : y(yy), m(mm), d(dd) {}
    
    int toDays() const {
        int days = 0;
        for (int yy = 2000; yy < y; yy++)
            days += (yy % 4 == 0 && (yy % 100 != 0 || yy % 400 == 0)) ? 366 : 365;
        for (int mm = 1; mm < m; mm++) {
            if (mm == 2) days += (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)) ? 29 : 28;
            else if (mm == 4 || mm == 6 || mm == 9 || mm == 11) days += 30;
            else days += 31;
        }
        return days + d - 1;
    }
    
    static Date fromDays(int days) {
        int y = 2000;
        while (true) {
            int daysInYear = (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)) ? 366 : 365;
            if (days < daysInYear) break;
            days -= daysInYear; y++;
        }
        int m = 1;
        while (true) {
            int dim = (m == 2) ? ((y % 4 == 0 && (y % 100 != 0 || y % 400 == 0)) ? 29 : 28) :
                    ((m == 4 || m == 6 || m == 9 || m == 11) ? 30 : 31);
            if (days < dim) break;
            days -= dim; m++;
        }
        return Date(y, m, days + 1);
    }
    
    void print() const { cout << y << "-" << setw(2) << setfill('0') << m << "-" << setw(2) << setfill('0') << d; }
    void input() { cout << "  Год: "; cin >> y; cout << "  Месяц: "; cin >> m; cout << "  День: "; cin >> d; }
};

struct DateTime {
    Date date;
    Time time;
    
    DateTime() {}
    DateTime(const Date& d, const Time& t) : date(d), time(t) {}
    
    long long toSec() const { return date.toDays() * 86400LL + time.toSec(); }
    
    void addMinutes(int min) {
        long long total = toSec() + min * 60LL;
        date = Date::fromDays(total / 86400);
        time = Time((total % 86400) / 3600, ((total % 86400) % 3600) / 60, (total % 86400) % 60);
    }
    
    void print() const { date.print(); cout << " "; time.print(); }
    void input() { cout << "Дата вылета:\n"; date.input(); cout << "Время вылета:\n"; time.input(); }
};

//==============================================================================
// Класс Рейс
//==============================================================================

class Flight {
private:
    string number;
    string destination;
    DateTime depart;
    DateTime arrive;
    Time duration;
    float price;
    
    void calcDuration() {
        long long diff = arrive.toSec() - depart.toSec();
        if (diff < 0) diff = 0;
        if (diff > 86399) diff = 86399;
        duration = Time(diff / 3600, (diff % 3600) / 60, diff % 60);
    }
    
public:
    Flight() : price(0) {}
    Flight(const string& num, const string& dest, const DateTime& dep, const DateTime& arr, float pr)
        : number(num), destination(dest), depart(dep), arrive(arr), price(pr) { calcDuration(); }
    
    string getNumber() const { return number; }
    string getDest() const { return destination; }
    DateTime getDepart() const { return depart; }
    DateTime getArrive() const { return arrive; }
    Time getDuration() const { return duration; }
    float getPrice() const { return price; }
    
    void delay(int minutes) { depart.addMinutes(minutes); arrive.addMinutes(minutes); }
    
    void print(int idx) const {
        cout << left << setw(4) << idx << setw(12) << number << setw(18) << destination;
        depart.print(); cout << "   "; arrive.print(); cout << "   "; duration.print();
        cout << "   " << fixed << setprecision(2) << price << endl;
    }
    
    static void printHeader() {
        cout << left << setw(4) << "No" << setw(12) << "Рейс" << setw(18) << "Пункт"
            << setw(22) << "Вылет" << setw(22) << "Прилёт" << setw(12) << "В пути" << "Цена" << endl;
        cout << string(90, '-') << endl;
    }
    
    string serialize() const {
        ostringstream oss;
        oss << number << "|" << destination << "|"
            << depart.date.y << "-" << depart.date.m << "-" << depart.date.d << "|"
            << depart.time.h << ":" << depart.time.m << ":" << depart.time.s << "|"
            << arrive.date.y << "-" << arrive.date.m << "-" << arrive.date.d << "|"
            << arrive.time.h << ":" << arrive.time.m << ":" << arrive.time.s << "|" << price;
        return oss.str();
    }
    
    bool deserialize(const string& line) {
        istringstream iss(line);
        string token;
        vector<string> parts;
        while (getline(iss, token, '|')) parts.push_back(token);
        if (parts.size() != 7) return false;
        
        number = parts[0];
        destination = parts[1];
        
        int y, m, d, hh, mm, ss;
        char dash, colon;
        
        istringstream(parts[2]) >> y >> dash >> m >> dash >> d;
        istringstream(parts[3]) >> hh >> colon >> mm >> colon >> ss;
        depart = DateTime(Date(y, m, d), Time(hh, mm, ss));
        
        istringstream(parts[4]) >> y >> dash >> m >> dash >> d;
        istringstream(parts[5]) >> hh >> colon >> mm >> colon >> ss;
        arrive = DateTime(Date(y, m, d), Time(hh, mm, ss));
        
        price = stof(parts[6]);
        calcDuration();
        return true;
    }
    
    bool operator<(const Flight& other) const { return number < other.number; }
};

//==============================================================================
// Класс База данных
//==============================================================================

class AirportDB {
private:
    vector<Flight> flights;
    
public:
    bool load(const string& file) {
        ifstream fin(file.c_str());
        if (!fin) return false;
        flights.clear();
        string line;
        while (getline(fin, line)) {
            Flight f;
            if (f.deserialize(line)) flights.push_back(f);
        }
        fin.close();
        return true;
    }
    
    bool save(const string& file) const {
        ofstream fout(file.c_str());
        if (!fout) return false;
        for (size_t i = 0; i < flights.size(); i++)
            fout << flights[i].serialize() << endl;
        fout.close();
        return true;
    }
    
    void display() const {
        if (flights.empty()) { cout << "База пуста.\n"; return; }
        Flight::printHeader();
        for (size_t i = 0; i < flights.size(); i++) flights[i].print(i + 1);
    }
    
    void add(const Flight& f) { flights.push_back(f); cout << "Рейс добавлен.\n"; }
    
    bool remove(int idx) {
        if (idx < 1 || idx > (int)flights.size()) { cout << "Неверный номер.\n"; return false; }
        flights.erase(flights.begin() + idx - 1);
        cout << "Рейс удалён.\n";
        return true;
    }
    
    void sortByNumber() { sort(flights.begin(), flights.end()); cout << "Отсортировано.\n"; }
    
    void search(const string& num) const {
        bool found = false;
        for (size_t i = 0; i < flights.size(); i++) {
            if (flights[i].getNumber() == num) {
                if (!found) { Flight::printHeader(); found = true; }
                flights[i].print(i + 1);
            }
        }
        if (!found) cout << "Рейс " << num << " не найден.\n";
    }
    
    void filterByDuration(const Time& minT, const Time& maxT) const {
        long long minSec = minT.toSec(), maxSec = maxT.toSec();
        if (minSec > maxSec) { cout << "Ошибка: мин > макс.\n"; return; }
        bool any = false;
        for (size_t i = 0; i < flights.size(); i++) {
            long long dur = flights[i].getDuration().toSec();
            if (dur >= minSec && dur <= maxSec) {
                if (!any) { Flight::printHeader(); any = true; }
                flights[i].print(i + 1);
            }
        }
        if (!any) cout << "Рейсы не найдены.\n";
    }
    
    void delayToDest(const string& dest, int minutes) {
        if (minutes < 1 || minutes >= 1440) { cout << "Минуты от 1 до 1439.\n"; return; }
        int count = 0;
        for (size_t i = 0; i < flights.size(); i++)
            if (flights[i].getDest() == dest) { flights[i].delay(minutes); count++; }
        cout << "Задержано рейсов: " << count << endl;
    }
    
    void bookTicket() {
        if (flights.empty()) { cout << "Нет рейсов.\n"; return; }
        
        string dest;
        cout << "Пункт прибытия: "; cin.ignore(); getline(cin, dest);
        
        vector<Flight*> candidates;
        for (size_t i = 0; i < flights.size(); i++)
            if (flights[i].getDest() == dest) candidates.push_back(&flights[i]);
        
        if (candidates.empty()) { cout << "Нет рейсов в " << dest << endl; return; }
        
        vector<Date> dates;
        for (size_t i = 0; i < candidates.size(); i++) {
            Date d = candidates[i]->getDepart().date;
            bool exists = false;
            for (size_t j = 0; j < dates.size(); j++)
                if (dates[j].y == d.y && dates[j].m == d.m && dates[j].d == d.d) { exists = true; break; }
            if (!exists) dates.push_back(d);
        }
        
        cout << "Доступные даты:\n";
        for (size_t i = 0; i < dates.size(); i++) { cout << i+1 << ". "; dates[i].print(); cout << endl; }
        cout << "Выберите дату (0 - выход): ";
        int ch; cin >> ch;
        if (ch == 0) return;
        if (ch < 1 || ch > (int)dates.size()) { cout << "Неверно.\n"; return; }
        
        Date selDate = dates[ch-1];
        
        vector<Flight*> onDate;
        for (size_t i = 0; i < candidates.size(); i++) {
            Date d = candidates[i]->getDepart().date;
            if (d.y == selDate.y && d.m == selDate.m && d.d == selDate.d)
                onDate.push_back(candidates[i]);
        }
        
        if (onDate.empty()) { cout << "Нет рейсов на выбранную дату.\n"; return; }
        
        Flight* fastest = onDate[0];
        Flight* cheapest = onDate[0];
        for (size_t i = 1; i < onDate.size(); i++) {
            if (onDate[i]->getDuration().toSec() < fastest->getDuration().toSec()) fastest = onDate[i];
            if (onDate[i]->getPrice() < cheapest->getPrice()) cheapest = onDate[i];
        }
        
        char ans;
        
        cout << "\n=== Самый быстрый рейс ===\n";
        cout << "Рейс: " << fastest->getNumber() << endl;
        cout << "Время в пути: "; fastest->getDuration().print(); cout << endl;
        cout << "Цена: " << fastest->getPrice() << endl;
        cout << "Забронировать? (y/n): "; cin >> ans;
        if (ans == 'y' || ans == 'Y') { cout << "Билет забронирован!\n"; return; }
        
        if (cheapest != fastest) {
            cout << "\n=== Самый дешёвый рейс ===\n";
            cout << "Рейс: " << cheapest->getNumber() << endl;
            cout << "Время в пути: "; cheapest->getDuration().print(); cout << endl;
            cout << "Цена: " << cheapest->getPrice() << endl;
            cout << "Забронировать? (y/n): "; cin >> ans;
            if (ans == 'y' || ans == 'Y') { cout << "Билет забронирован!\n"; return; }
        }
        
        cout << "\n=== Остальные рейсы ===\n";
        for (size_t i = 0; i < onDate.size(); i++) {
            if (onDate[i] == fastest || onDate[i] == cheapest) continue;
            cout << "\nРейс: " << onDate[i]->getNumber() << endl;
            cout << "Время в пути: "; onDate[i]->getDuration().print(); cout << endl;
            cout << "Цена: " << onDate[i]->getPrice() << endl;
            cout << "Забронировать? (y/n): "; cin >> ans;
            if (ans == 'y' || ans == 'Y') { cout << "Билет забронирован!\n"; return; }
        }
        cout << "Подбор завершён. Вы не выбрали ни один рейс.\n";
    }
    
    size_t size() const { return flights.size(); }
};

//==============================================================================
// Вспомогательные функции
//==============================================================================

void pause() { cout << "\nНажмите Enter..."; cin.ignore(); cin.get(); }

//==============================================================================
// Главная функция
//==============================================================================

int main() {
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");
    
    AirportDB db;
    const string file = "flights.txt";
    
    if (db.load(file)) cout << "Загружено " << db.size() << " записей.\n";
    else cout << "Файл не найден. Создана пустая база.\n";
    
    int choice;
    do {
        cout << "\n========== МЕНЮ АЭРОПОРТ ==========\n";
        cout << "1. Загрузить БД из файла\n";
        cout << "2. Просмотреть БД\n";
        cout << "3. Добавить новый рейс\n";
        cout << "4. Удалить рейс (по номеру)\n";
        cout << "5. Сохранить БД в файл\n";
        cout << "6. Сортировка по номеру рейса\n";
        cout << "7. Поиск рейса по номеру\n";
        cout << "8. Выборка по времени в пути\n";
        cout << "9. Задержка рейсов в пункт (задача 1)\n";
        cout << "10. Подбор билетов (задача 2)\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: "; cin >> choice;
        
        switch (choice) {
            case 1: {
                string fn;
                cout << "Имя файла: "; cin >> fn;
                if (db.load(fn)) cout << "Загружено " << db.size() << " записей.\n";
                else cout << "Ошибка загрузки.\n";
                break;
            }
            case 2:
                db.display();
                break;
            case 3: {
                string num, dest;
                DateTime dep, arr;
                float pr;
                cout << "Номер рейса: "; cin >> num;
                cout << "Пункт прибытия: "; cin.ignore(); getline(cin, dest);
                dep.input();
                arr.input();
                if (arr.toSec() <= dep.toSec()) {
                    cout << "Ошибка: время прилёта должно быть позже вылета.\n";
                    break;
                }
                cout << "Средняя стоимость билета: "; cin >> pr;
                db.add(Flight(num, dest, dep, arr, pr));
                break;
            }
            case 4: {
                db.display();
                cout << "Введите номер для удаления: ";
                int idx; cin >> idx;
                db.remove(idx);
                break;
            }
            case 5: {
                string fn;
                cout << "Имя файла для сохранения: "; cin >> fn;
                if (db.save(fn)) cout << "Сохранено.\n";
                else cout << "Ошибка сохранения.\n";
                break;
            }
            case 6:
                db.sortByNumber();
                break;
            case 7: {
                string num;
                cout << "Номер рейса: "; cin >> num;
                db.search(num);
                break;
            }
            case 8: {
                int h1,m1,s1,h2,m2,s2;
                cout << "Мин время (часы минуты секунды): "; cin >> h1 >> m1 >> s1;
                cout << "Макс время (часы минуты секунды): "; cin >> h2 >> m2 >> s2;
                db.filterByDuration(Time(h1,m1,s1), Time(h2,m2,s2));
                break;
            }
            case 9: {
                string dest;
                int minutes;
                cout << "Пункт прибытия: "; cin.ignore(); getline(cin, dest);
                cout << "Минуты задержки (1-1439): "; cin >> minutes;
                db.delayToDest(dest, minutes);
                break;
            }
            case 10:
                db.bookTicket();
                break;
            case 0:
                cout << "До свидания!\n";
                break;
            default:
                cout << "Неверный выбор.\n";
        }
        if (choice != 0) pause();
    } while (choice != 0);
    
    return 0;
}