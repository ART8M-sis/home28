// home28.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
using namespace std;

class Shape {
public:
    virtual ~Shape() {}
    virtual void Show() const = 0;
    virtual string Save() const = 0; 
    virtual void Load(const string& data) = 0; 
};

class Square : public Shape {
    double side;

public:
    Square() : side(0) {}
    Square(double s) : side(s) {}

    void Show() const override {
        cout << "Квадрат: сторона = " << side
            << ", площа = " << side * side << endl;
    }

    string Save() const override {
        return "Square " + to_string(side);
    }

    void Load(const string& data) override {
        size_t spacePos = data.find(' ');
        if (spacePos != string::npos) {
            side = stod(data.substr(spacePos + 1));
        }
    }
};

class Rectangle : public Shape {
    double width, height;

public:
    Rectangle() : width(0), height(0) {}
    Rectangle(double w, double h) : width(w), height(h) {}

    void Show() const override {
        cout << "Прямокутник: " << width << " x " << height
            << ", площа = " << width * height << endl;
    }

    string Save() const override {
        return "Rectangle " + to_string(width) + " " + to_string(height);
    }

    void Load(const string& data) override {
        size_t space1 = data.find(' ');
        size_t space2 = data.find(' ', space1 + 1);
        if (space1 != string::npos && space2 != string::npos) {
            width = stod(data.substr(space1 + 1, space2 - space1 - 1));
            height = stod(data.substr(space2 + 1));
        }
    }
};

class Circle : public Shape {
    double radius;

public:
    Circle() : radius(0) {}
    Circle(double r) : radius(r) {}

    void Show() const override {
        cout << "Коло: радіус = " << radius
            << ", площа = " << 3.14159 * radius * radius << endl;
    }

    string Save() const override {
        return "Circle " + to_string(radius);
    }

    void Load(const string& data) override {
        size_t spacePos = data.find(' ');
        if (spacePos != string::npos) {
            radius = stod(data.substr(spacePos + 1));
        }
    }
};

int main() {
    const int size = 3;
    Shape* shapes[size];

    shapes[0] = new Square(5.0);
    shapes[1] = new Rectangle(3.0, 4.0);
    shapes[2] = new Circle(2.5);

    cout << "СТВОРЕНІ ФІГУРИ" << endl;
    for (int i = 0; i < size; i++) {
        shapes[i]->Show();
    }

    string fileData[size];

    cout << "\nЗБЕРЕЖЕННЯ ФІГУР У ФАЙЛ" << endl;
    for (int i = 0; i < size; i++) {
        fileData[i] = shapes[i]->Save();
        cout << "Збережено: " << fileData[i] << endl;
    }

    Shape* loadedShapes[size];

    cout << "\nЗАВАНТАЖЕННЯ ФІГУР З ФАЙЛУ" << endl;
    for (int i = 0; i < size; i++) {
        string shapeType = fileData[i].substr(0, fileData[i].find(' '));

        if (shapeType == "Square") {
            loadedShapes[i] = new Square();
        }
        else if (shapeType == "Rectangle") {
            loadedShapes[i] = new Rectangle();
        }
        else if (shapeType == "Circle") {
            loadedShapes[i] = new Circle();
        }
        else {
            cout << "Невідомий тип фігури!" << endl;
            loadedShapes[i] = nullptr;
            continue;
        }

        loadedShapes[i]->Load(fileData[i]);
    }

    cout << "\nЗАВАНТАЖЕНІ ФІГУРИ" << endl;
    for (int i = 0; i < size; i++) {
        if (loadedShapes[i] != nullptr) {
            loadedShapes[i]->Show();
        }
    }

    cout << "\nДЕМОНСТРАЦІЯ LOAD()" << endl;
    Shape* userShape = new Square();
    userShape->Load("Square 8.5");
    cout << "Завантажена фігура: ";
    userShape->Show();
    delete userShape;

    for (int i = 0; i < size; i++) {
        delete shapes[i];
        delete loadedShapes[i];
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
