# Testing Plan & Test Cases

This document outlines the test cases executed to validate the business logic, GUI interactions, memory management, and exception handling of the **Cafe Ordering System**.

## Test Cases

| Test&nbsp;ID&nbsp;&nbsp;&nbsp;&nbsp; | Test&nbsp;Scenario&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Input&nbsp;/&nbsp;Action&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Expected&nbsp;Result&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Status |
| :--- | :--- | :--- | :--- | :--- |
| **TC&#8209;01** | Add Small Drink | Click `"Small Tea (15 EGP)"` | `"Mint Tea (Size: S) --> 15 EGP"` is added to the receipt; Total increases by 15 EGP. | Pass |
| **TC&#8209;02** | Add Large Drink | Click `"Large Latte (40 EGP)"` | Base price (30) + Large size fee (10) = 40 EGP is added to the receipt and Total. | Pass |
| **TC&#8209;03** | Add Food with Extra | Click `"Cheese Burger (95 EGP)"` | Base price (80) + Extra cheese fee (15) = 95 EGP is added to the receipt and Total. | Pass |
| **TC&#8209;04** | Add Regular Food | Click `"Pizza Regular (95 EGP)"` | `"Margherita Pizza (Regular) --> 95 EGP"` is added; Total increases by 95 EGP. | Pass |
| **TC&#8209;05** | Polymorphic Total Calculation | Add 1 Small Tea (15) + 1 Large Latte (40) + 1 Cheese Burger (95) | `Order::getTotalPrice()` dynamically calculates the exact sum: `TOTAL: 150 EGP`. | Pass |
| **TC&#8209;06** | Clear Order & Memory Cleanup | Click `"Clear Order"` when items exist | All dynamically allocated items are deleted, receipt clears, and Total resets to `0 EGP`. | Pass |
| **TC&#8209;07** | Order Overflow Exception | Click menu buttons more than 15 times (`MAX_ITEMS`) | `overflow_error` is thrown and caught gracefully; status displays `"Error: Order is full! Maximum 15 items."` without crashing. | Pass |
| **TC&#8209;08** | Invalid Price Exception (Unit Test) | Instantiate `Drink("Coffee", -10.0, 'S')` | Constructor throws `invalid_argument("Price must be greater than zero!")`. | Pass |
| **TC&#8209;09** | Invalid Drink Size Exception (Unit Test) | Instantiate `Drink("Coffee", 20.0, 'X')` | Constructor throws `invalid_argument("Invalid size! Use S, M, or L.")`. | Pass |
