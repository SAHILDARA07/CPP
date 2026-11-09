
#include <iostream>
#include <cstring>
using namespace std;

class Train
{
private:
    int trainNumber;
    char trainName[50];
    char source[50];
    char destination[50];
    char trainTime[10];

    static int trainCount;
    bool active;

public:

    // Default Constructor
    Train()
    {
        trainNumber = 0;
        strcpy(trainName, "");
        strcpy(source, "");
        strcpy(destination, "");
        strcpy(trainTime, "");
        active = false;
    }

    // Parameterized Constructor
    Train(int no, const char name[], const char src[],
          const char dest[], const char time[])
    {
        trainNumber = no;
        strcpy(trainName, name);
        strcpy(source, src);
        strcpy(destination, dest);
        strcpy(trainTime, time);

        active = true;
        trainCount++;
    }

    // Destructor
    ~Train()
    {
        if (active)
        {
            trainCount--;
        }
    }

    // Setters
    void setTrainNumber(int no)
    {
        trainNumber = no;

        if (!active)
        {
            active = true;
            trainCount++;
        }
    }

    void setTrainName(const char name[])
    {
        strcpy(trainName, name);
    }

    void setSource(const char src[])
    {
        strcpy(source, src);
    }

    void setDestination(const char dest[])
    {
        strcpy(destination, dest);
    }

    void setTrainTime(const char time[])
    {
        strcpy(trainTime, time);
    }

    // Getters
    int getTrainNumber()
    {
        return trainNumber;
    }

    const char* getTrainName()
    {
        return trainName;
    }

    const char* getSource()
    {
        return source;
    }

    const char* getDestination()
    {
        return destination;
    }

    const char* getTrainTime()
    {
        return trainTime;
    }

    // Input Train Details
    void inputTrainDetails()
    {
        int no;
        char name[50], src[50], dest[50], time[10];

        cout << "Enter Train Number: ";
        cin >> no;
        cin.ignore();

        cout << "Enter Train Name: ";
        cin.getline(name, 50);

        cout << "Enter Source: ";
        cin.getline(src, 50);

        cout << "Enter Destination: ";
        cin.getline(dest, 50);

        cout << "Enter Train Time: ";
        cin.getline(time, 10);

        setTrainNumber(no);
        setTrainName(name);
        setSource(src);
        setDestination(dest);
        setTrainTime(time);
    }

    // Display Train Details
    void displayTrainDetails()
    {
        cout << "Train Number: " << getTrainNumber() << endl;
        cout << "Train Name: " << getTrainName() << endl;
        cout << "Source: " << getSource() << endl;
        cout << "Destination: " << getDestination() << endl;
        cout << "Train Time: " << getTrainTime() << endl;
    }

    // Static Function
    static int getTrainCount()
    {
        return trainCount;
    }
};

// Initialize Static Variable
int Train::trainCount = 0;


// Railway System Class
class RailwaySystem
{
private:
    Train trains[100];
    int totalTrains;

public:

    // Constructor
    RailwaySystem()
    {
        totalTrains = 0;
    }

    // Add New Train
    void addTrain()
    {
        if (totalTrains >= 100)
        {
            cout << "Train limit reached!" << endl;
            return;
        }

        trains[totalTrains].inputTrainDetails();
        totalTrains++;

        cout << "Train added successfully!" << endl;
    }

    // Display All Trains
    void displayAllTrains()
    {
        if (totalTrains == 0)
        {
            cout << "No train records available!" << endl;
            return;
        }

        for (int i = 0; i < totalTrains; i++)
        {
            cout << "\nTrain " << i + 1 << " details:" << endl;
            trains[i].displayTrainDetails();
        }
    }

    // Search Train
    void searchTrainByNumber(int number)
    {
        bool found = false;

        for (int i = 0; i < totalTrains; i++)
        {
            if (trains[i].getTrainNumber() == number)
            {
                cout << "\nTrain Found!" << endl;
                trains[i].displayTrainDetails();
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "Train with number " << number
                 << " not found!" << endl;
        }
    }
};


// Main Function
int main()
{
    RailwaySystem railway;
    int choice, number;

    cout << "Enter 3 Initial Train Records:\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "\nEnter Train " << i + 1 << " Details:\n";
        railway.addTrain();
    }

    do
    {
        cout << "\n--- Railway Reservation System Menu ---\n";
        cout << "1. Add New Train Record\n";
        cout << "2. Display All Train Records\n";
        cout << "3. Search Train by Number\n";
        cout << "4. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                railway.addTrain();
                break;

            case 2:
                railway.displayAllTrains();
                break;

            case 3:
                cout << "Enter Train Number to search: ";
                cin >> number;

                railway.searchTrainByNumber(number);
                break;

            case 4:
                cout << "Exiting the system. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }

    } while (choice != 4);

    return 0;
}
