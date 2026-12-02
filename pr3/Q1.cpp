
#include <iostream>
#include <string>
using namespace std;

class Vehicle
{
protected:
    int id, year;
    string company, name;

public:
    static int count;

    Vehicle()
    {
        id = 0
        year = 0;
        company = "";
        name = "";
    }

    void input()
    {
        cout << "Enter Vehicle ID: ";
        cin >> id;

        cout << "Enter Company Name: ";
        cin >> ws;
        getline(cin, company);

        cout << "Enter Model Name: ";
        getline(cin, name);

        cout << "Enter Manufacturing Year: ";
        cin >> year;
    }

    void display()
    {
        cout << "\nVehicle ID: " << id;
        cout << "\nCompany: " << company;
        cout << "\nModel: " << name;
        cout << "\nYear: " << year;
    }

    int getID()
    {
        return id;
    }
};

int Vehicle::count = 0;

class Car : public Vehicle
{
protected:
    string fuel;

public:
    void input()
    {
        Vehicle::input();

        cout << "Enter Fuel Type: ";
        cin >> fuel;
    }

    void display()
    {
        Vehicle::display();
        cout << "\nFuel Type: " << fuel;
    }
};

class ElectricCar : public Car
{
protected:
    int battery;

public:
    void input()
    {
        Car::input();

        cout << "Enter Battery Capacity: ";
        cin >> battery;
    }

    void display()
    {
        Car::display();
        cout << "\nBattery Capacity: " << battery << " kWh";
    }
};

class Aircraft
{
protected:
    int range;
};

class FlyingCar : public Car, public Aircraft
{
public:
    void input()
    {
        Car::input();

        cout << "Enter Flight Range: ";
        cin >> range;
    }

    void display()
    {
        Car::display();
        cout << "\nFlight Range: " << range;
    }
};

class SportsCar : public ElectricCar
{
private:
    int speed;

public:
    void input()
    {
        ElectricCar::input();

        cout << "Enter Top Speed: ";
        cin >> speed;
    }

    void display()
    {
        ElectricCar::display();
        cout << "\nTop Speed: " << speed;
    }
};

class Sedan : public Car
{
};

class SUV : public Car
{
};

class VehicleSystem
{
private:
    Car car[100];
    ElectricCar electric[100];
    FlyingCar flying[100];
    SportsCar sports[100];
    Sedan sedan[100];
    SUV suv[100];

    int vehicleType[100];
    int vehicleIDs[100];

public:
    void addVehicle()
    {
        int pos = Vehicle::count;
        int newID;

        if (pos >= 100)
        {
            cout << "\nVehicle List is Full!";
            return;
        }

        cout << "\n1. Car";
        cout << "\n2. Electric Car";
        cout << "\n3. Flying Car";
        cout << "\n4. Sports Car";
        cout << "\n5. Sedan";
        cout << "\n6. SUV";

        cout << "\nChoose Vehicle Type: ";
        cin >> vehicleType[pos];

        if (vehicleType[pos] < 1 || vehicleType[pos] > 6)
        {
            cout << "\nInvalid Vehicle Type!";
            return;
        }

        cout << "\nEnter Vehicle ID: ";
        cin >> newID;

        for (int i = 0; i < Vehicle::count; i++)
        {
            if (vehicleIDs[i] == newID)
            {
                cout << "\nThis ID Already Exists!";
                return;
            }
        }

        switch (vehicleType[pos])
        {
            case 1:
                car[pos].input();
                break;

            case 2:
                electric[pos].input();
                break;

            case 3:
                flying[pos].input();
                break;

            case 4:
                sports[pos].input();
                break;

            case 5:
                sedan[pos].input();
                break;

            case 6:
                suv[pos].input();
                break;
        }

        // Check ID entered in vehicle details
        int enteredID;

        switch (vehicleType[pos])
        {
            case 1: enteredID = car[pos].getID(); break;
            case 2: enteredID = electric[pos].getID(); break;
            case 3: enteredID = flying[pos].getID(); break;
            case 4: enteredID = sports[pos].getID(); break;
            case 5: enteredID = sedan[pos].getID(); break;
            case 6: enteredID = suv[pos].getID(); break;
        }

        if (enteredID != newID)
        {
            cout << "\nEntered ID does not match!";
            return;
        }

        vehicleIDs[pos] = newID;
        Vehicle::count++;

        cout << "\nVehicle Added Successfully!";
    }

    void showVehicle(int pos)
    {
        switch (vehicleType[pos])
        {
            case 1:
                cout << "\nType: Car";
                car[pos].display();
                break;

            case 2:
                cout << "\nType: Electric Car";
                electric[pos].display();
                break;

            case 3:
                cout << "\nType: Flying Car";
                flying[pos].display();
                break;

            case 4:
                cout << "\nType: Sports Car";
                sports[pos].display();
                break;

            case 5:
                cout << "\nType: Sedan";
                sedan[pos].display();
                break;

            case 6:
                cout << "\nType: SUV";
                suv[pos].display();
                break;
        }

        cout << "\n-----------------------\n";
    }

    void showAll()
    {
        if (Vehicle::count == 0)
        {
            cout << "\nNo Vehicle Available!";
            return;
        }

        for (int i = 0; i < Vehicle::count; i++)
        {
            showVehicle(i);
        }

        cout << "\nTotal Vehicles: " << Vehicle::count;
    }

    void search(int searchID)
    {
        for (int i = 0; i < Vehicle::count; i++)
        {
            if (vehicleIDs[i] == searchID)
            {
                cout << "\nVehicle Found!";
                showVehicle(i);
                return;
            }
        }

        cout << "\nVehicle Not Found!";
    }
};

int main()
{
    VehicleSystem system;
    int choice, searchID;

    do
    {
        cout << "\n===== VEHICLE MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Vehicle";
        cout << "\n2. Display All Vehicles";
        cout << "\n3. Search Vehicle";
        cout << "\n4. Exit";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                system.addVehicle();
                break;

            case 2:
                system.showAll();
                break;

            case 3:
                cout << "\nEnter Vehicle ID: ";
                cin >> searchID;
                system.search(searchID);
                break;

            case 4:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 4);

    return 0;
}
