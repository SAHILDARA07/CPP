#include <iostream>
using namespace std;

class Shape
{
private:
    string color;
    float area;

public:
    void setColor(string c)
    {
        color = c;
    }

    string getColor()
    {
        return color;
    }

    void setArea(float a)
    {
        area = a;
    }

    float getArea()
    {
        return area;
    }
};

class Circle : public Shape
{
public:
    void calculateArea(float r)
    {
        float a = 3.14 * r * r;
        setArea(a);
    }
};

class Rectangle : public Shape
{
public:
    void calculateArea(float l, float w)
    {
        float a = l * w;
        setArea(a);
    }
};

int main()
{
    Circle c;
    c.setColor("Red");
    c.calculateArea(5);

    cout << "Circle Color: " << c.getColor() << endl;
    cout << "Circle Area: " << c.getArea() << endl;

    Rectangle r;
    r.setColor("Blue");
    r.calculateArea(10, 5);

    cout << "Rectangle Color: " << r.getColor() << endl;
    cout << "Rectangle Area: " << r.getArea() << endl;

    return 0;
}
