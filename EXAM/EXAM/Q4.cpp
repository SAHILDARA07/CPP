#include <iostream>
using namespace std;

class Shape
{
public:
    virtual void displayDetails()
    {
        cout << "This is a Shape" << endl;
    }
};

class Circle : public Shape
{
public:
    void displayDetails()
    {
        cout << "This is a Circle" << endl;
    }
};

class Rectangle : public Shape
{
public:
    void displayDetails()
    {
        cout << "This is a Rectangle" << endl;
    }
};

int main()
{
    Circle c;
    Rectangle r;

    Shape *s[2];

    s[0] = &c;
    s[1] = &r;

    for (int i = 0; i < 2; i++)
    {
        s[i]->displayDetails();
    }

    return 0;
}
