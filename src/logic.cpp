#include <string>
#include <stdexcept>

using namespace std;

// 1. Abstraction: كلاس أب مجرد يمثل أي عنصر في المنيو
class MenuItem {
protected:
    string name;
    double basePrice;

public:
    MenuItem(string itemName, double price) {
        if (price <= 0) {
            throw invalid_argument("Price must be greater than zero!");
        }
        name = itemName;
        basePrice = price;
    }

    virtual ~MenuItem() {}

    virtual double calculatePrice() const = 0;
    virtual string getDetails() const = 0;
};

// 2. Inheritance: كلاس المشروبات يرث من MenuItem
class Drink : public MenuItem {
private:
    char size; // 4. Encapsulation: 'S', 'M', 'L'

public:
    Drink(string itemName, double price, char drinkSize)
        : MenuItem(itemName, price) {
        if (drinkSize != 'S' && drinkSize != 'M' && drinkSize != 'L') {
            throw invalid_argument("Invalid size! Use S, M, or L.");
        }
        size = drinkSize;
    }

    double calculatePrice() const override {
        if (size == 'M') return basePrice + 5.0;
        if (size == 'L') return basePrice + 10.0;
        return basePrice;
    }

    string getDetails() const override {
        return name + " (Size: " + string(1, size) + ")";
    }
};

// 2. Inheritance: كلاس الطعام يرث من MenuItem
class Food : public MenuItem {
private:
    bool extraCheese; // 4. Encapsulation

public:
    Food(string itemName, double price, bool cheese)
        : MenuItem(itemName, price) {
        extraCheese = cheese;
    }

    double calculatePrice() const override {
        return extraCheese ? (basePrice + 15.0) : basePrice;
    }

    string getDetails() const override {
        return name + (extraCheese ? " + Extra Cheese" : " (Regular)");
    }
};

// 3. Polymorphism: كلاس الفاتورة يدير مصفوفة مؤشرات من نوع الكلاس الأب
class Order {
private:
    static const int MAX_ITEMS = 15;
    MenuItem* items[MAX_ITEMS];
    int itemCount;

public:
    Order() {
        itemCount = 0;
    }

    ~Order() {
        clearOrder();
    }

    void addItem(MenuItem* item) {
        if (itemCount >= MAX_ITEMS) {
            throw overflow_error("Order is full! Maximum 15 items.");
        }
        items[itemCount] = item;
        itemCount++;
    }

    double getTotalPrice() const {
        double total = 0.0;
        for (int i = 0; i < itemCount; i++) {
            total += items[i]->calculatePrice(); // Polymorphic call
        }
        return total;
    }

    int getItemCount() const { return itemCount; }

    MenuItem* getItemAt(int index) const {
        if (index < 0 || index >= itemCount) {
            throw out_of_range("Invalid item index!");
        }
        return items[index];
    }

    void clearOrder() {
        for (int i = 0; i < itemCount; i++) {
            delete items[i];
        }
        itemCount = 0;
    }
};
