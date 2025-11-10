#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;
//1
class Cargo { //грузовая компания
private:
    string description;
    double weight;
    string destination;

public:
    Cargo(const string& desc, double w, const string& dest)
        : description(desc), weight(w), destination(dest) {
    }

    string getDescription() const { return description; }
    double getWeight() const { return weight; }
    string getDestination() const { return destination; }

    void displayInfo() const {
        cout << "Груз: " << description << ", Вес: " << weight
            << "т, Назначение: " << destination << endl;
    }
};

class Driver { //водитель ассоциация с truck
private:
    string name;
    string licenseNumber;
    int experienceYears;

public:
    Driver(const string& n, const string& license, int exp)
        : name(n), licenseNumber(license), experienceYears(exp) {
    }

    string getName() const { return name; }
    string getLicenseNumber() const { return licenseNumber; }
    int getExperienceYears() const { return experienceYears; }

    void displayInfo() const {
        cout << "Водитель: " << name << ", Лицензия: " << licenseNumber
            << ", Опыт: " << experienceYears << " лет" << endl;
    }
};

class Truck {
private:
    string brand;
    string model;
    double capacity;
    unique_ptr<Cargo> currentCargo; //композиция
    Driver* driver; //ассоциация

public:
    Truck(const string& b, const string& m, double cap)
        : brand(b), model(m), capacity(cap), currentCargo(nullptr), driver(nullptr) {
    }

    string getBrand() const { return brand; }
    string getModel() const { return model; }
    double getCapacity() const { return capacity; }
    Cargo* getCurrentCargo() const { return currentCargo.get(); }
    Driver* getDriver() const { return driver; }

    void loadCargo(const string& desc, double weight, const string& dest) { // управление грузом - композиция
        if (weight > capacity) {
            cout << "Ошибка: вес груза превышает грузоподъемность!" << endl;
            return;
        }
        currentCargo = make_unique<Cargo>(desc, weight, dest);
        cout << "Груз загружен в " << brand << " " << model << endl;
    }

    void unloadCargo() {
        if (currentCargo) {
            cout << "Груз выгружен из " << brand << " " << model << endl;
            currentCargo.reset();
        }
        else {
            cout << "Грузовик пуст" << endl;
        }
    }

    void assignDriver(Driver* drv) { //управление водителем - ассоциация
        driver = drv;
        cout << "Водитель " << drv->getName() << " назначен на "
            << brand << " " << model << endl;
    }

    void removeDriver() {
        if (driver) {
            cout << "Водитель " << driver->getName() << " снят с "
                << brand << " " << model << endl;
            driver = nullptr;
        }
    }

    void displayInfo() const {
        cout << "\n=== Информация о грузовике ===" << endl;
        cout << "Марка: " << brand << ", Модель: " << model
            << ", Грузоподъемность: " << capacity << "т" << endl;

        if (currentCargo) {
            cout << "Текущий груз: ";
            currentCargo->displayInfo();
        }
        else {
            cout << "Текущий груз: отсутствует" << endl;
        }

        if (driver) {
            cout << "Водитель: ";
            driver->displayInfo();
        }
        else {
            cout << "Водитель: не назначен" << endl;
        }
    }

    bool isAvailable() const {
        return currentCargo == nullptr;
    }
};

class LogisticsCompany { // агрегация Truck
private:
    string name;
    vector<unique_ptr<Truck>> trucks; 

public:
    LogisticsCompany(const string& n) : name(n) {}

    string getName() const { return name; }

    void addTruck(const string& brand, const string& model, double capacity) {
        trucks.push_back(make_unique<Truck>(brand, model, capacity));
        cout << "Грузовик " << brand << " " << model << " добавлен в компанию " << name << endl;
    }

    void addTruck(unique_ptr<Truck> truck) {
        trucks.push_back(move(truck));
    }

    void removeTruck(int index) {
        if (index >= 0 && index < trucks.size()) {
            cout << "Грузовик " << trucks[index]->getBrand() << " "
                << trucks[index]->getModel() << " удален из компании " << name << endl;
            trucks.erase(trucks.begin() + index);
        }
    }

    vector<Truck*> findAvailableTrucks() const {
        vector<Truck*> available;
        for (const auto& truck : trucks) {
            if (truck->isAvailable()) {
                available.push_back(truck.get());
            }
        }
        return available;
    }

    Truck* getTruck(int index) const {
        if (index >= 0 && index < trucks.size()) {
            return trucks[index].get();
        }
        return nullptr;
    }

    size_t getTruckCount() const {
        return trucks.size();
    }

    void displayInfo() const {
        cout << "\n=== Логистическая компания: " << name << " ===" << endl;
        cout << "Количество грузовиков: " << trucks.size() << endl;

        for (size_t i = 0; i < trucks.size(); ++i) {
            cout << "\nГрузовик #" << i + 1 << ":" << endl;
            trucks[i]->displayInfo();
        }
    }
};

//2
class FleetManager {
private:
    vector<unique_ptr<LogisticsCompany>> companies;
    vector<unique_ptr<Driver>> drivers;

public:
    void addCompany(const string& name) {
        companies.push_back(make_unique<LogisticsCompany>(name));
        cout << "Компания " << name << " добавлена" << endl;
    }

    LogisticsCompany* getCompany(int index) const {
        if (index >= 0 && index < companies.size()) {
            return companies[index].get();
        }
        return nullptr;
    }

    void addDriver(const string& name, const string& license, int exp) {
        drivers.push_back(make_unique<Driver>(name, license, exp));
        cout << "Водитель " << name << " добавлен" << endl;
    }

    Driver* getDriver(int index) const {
        if (index >= 0 && index < drivers.size()) {
            return drivers[index].get();
        }
        return nullptr;
    }

    void displayAllShipments() const {
        cout << "\n=== ВСЕ ТЕКУЩИЕ ПЕРЕВОЗКИ ===" << endl;
        for (const auto& company : companies) {
            cout << "\nКомпания: " << company->getName() << endl;
            for (size_t i = 0; i < company->getTruckCount(); ++i) {
                Truck* truck = company->getTruck(i);
                if (truck && truck->getCurrentCargo()) {
                    cout << "  Грузовик: " << truck->getBrand() << " " << truck->getModel();
                    cout << " -> ";
                    truck->getCurrentCargo()->displayInfo();
                }
            }
        }
    }

    void displayStatistics() const {
        cout << "\n=== СТАТИСТИКА ===" << endl;
        cout << "Количество компаний: " << companies.size() << endl;
        cout << "Количество водителей: " << drivers.size() << endl;

        int totalTrucks = 0;
        int activeShipments = 0;

        for (const auto& company : companies) {
            totalTrucks += company->getTruckCount();
            for (size_t i = 0; i < company->getTruckCount(); ++i) {
                Truck* truck = company->getTruck(i);
                if (truck && truck->getCurrentCargo()) {
                    activeShipments++;
                }
            }
        }

        cout << "Общее количество грузовиков: " << totalTrucks << endl;
        cout << "Активные перевозки: " << activeShipments << endl;
        cout << "Доступные грузовики: " << (totalTrucks - activeShipments) << endl;
    }

    void displayAllInfo() const {
        cout << "\n=== ПОЛНАЯ ИНФОРМАЦИЯ===" << endl;

        for (const auto& company : companies) {
            company->displayInfo();
        }

        cout << "\n=== ВСЕ ВОДИТЕЛИ ===" << endl;
        for (size_t i = 0; i < drivers.size(); ++i) {
            cout << "Водитель #" << i + 1 << ": ";
            drivers[i]->displayInfo();
        }
    }
};

int main() {
    cout << "=== ЛОГИСТИКА И УПРАВЛЕНИЕ ТРАНСПОРТОМ ===" << endl;

    FleetManager fleetManager;

    fleetManager.addDriver("Иван Петров", "ABC123", 5);
    fleetManager.addDriver("Алексей Сидоров", "DEF456", 8);
    fleetManager.addDriver("Мария Иванова", "GHI789", 3);
    fleetManager.addCompany("Быстрая Доставка");
    fleetManager.addCompany("Надежные Перевозки");

    LogisticsCompany* company1 = fleetManager.getCompany(0);
    LogisticsCompany* company2 = fleetManager.getCompany(1);

    company1->addTruck("Volvo", "FH16", 20.0);
    company1->addTruck("MAN", "TGX", 15.0);
    company2->addTruck("Scania", "R500", 25.0);
    company2->addTruck("Mercedes", "Actros", 18.0);

    Driver* driver1 = fleetManager.getDriver(0);
    Driver* driver2 = fleetManager.getDriver(1);
    Driver* driver3 = fleetManager.getDriver(2);

    Truck* truck1 = company1->getTruck(0);
    Truck* truck2 = company1->getTruck(1);

    //назначение водителей - ассоциация
    truck1->assignDriver(driver1);
    truck2->assignDriver(driver2);

    //загрузка грузов - композиция
    truck1->loadCargo("Электроника", 15.0, "Москва");
    truck2->loadCargo("Мебель", 12.0, "Санкт-Петербург");

    Truck* truck3 = company2->getTruck(0);
    Truck* truck4 = company2->getTruck(1);

    truck3->assignDriver(driver3);
    truck3->loadCargo("Продукты", 20.0, "Казань");
    fleetManager.displayAllInfo();
    fleetManager.displayAllShipments();

    cout << "\n=== ДЕМОНСТРАЦИЯ ИЗМЕНЕНИЙ ===" << endl;
    truck2->unloadCargo();
    truck2->assignDriver(driver1);
    truck2->loadCargo("Одежда", 10.0, "Новосибирск");
    fleetManager.displayAllShipments();
    fleetManager.displayStatistics();

    return 0;
}