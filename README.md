# Cafe Ordering System (C++ OOP & GUI)

A simple desktop GUI application for managing cafe orders, built in C++ using Object-Oriented Programming (OOP) principles and the native Windows API (`windows.h`).

## OOP Concepts Applied
* **Abstraction:** `MenuItem` is an abstract base class containing pure virtual functions (`calculatePrice()` and `getDetails()`).
* **Inheritance:** `Drink` and `Food` inherit common attributes (`name`, `basePrice`) from `MenuItem`.
* **Polymorphism:** The `Order` class stores an array of base class pointers (`MenuItem* items[15]`) and dynamically resolves `calculatePrice()` at runtime.
* **Encapsulation:** Data members are kept `private` or `protected` and validated inside constructors and methods using exception handling (`try-catch`).

## Project Files
* `logic.cpp`: Contains all OOP classes, pricing rules, and exception handling.
* `main.cpp`: Contains the Windows GUI implementation.

## How to Build and Run
No external libraries are required since the project uses the built-in Windows API.

1. **Using Code::Blocks:**
   * Create a new Empty Project or Console Application in **Code::Blocks**.
   * Add both `main.cpp` and `logic.cpp` to the project folder.
   * Ensure `main.cpp` is checked in the build targets (and uncheck `logic.cpp` since it is already included inside `main.cpp`).
   * Press **F9** (Build and Run).

2. **Using Command Line (g++):**
   ```bash
   g++ main.cpp -o CafeApp.exe -lgdi32 -mwindows
   ./CafeApp.exe
   ```
