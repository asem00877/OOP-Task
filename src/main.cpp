#include <windows.h>
#include "logic.cpp"
#include <string>

using namespace std;

// تعريف أرقام الأزرار
#define BTN_COFFEE 1
#define BTN_TEA    2
#define BTN_BURGER 3
#define BTN_PIZZA  4
#define BTN_CLEAR  5

Order currentOrder;
HWND hReceiptText, hTotalText, hStatusText;

// ألوان الوضع الليلي (Dark Mode Palette)
HBRUSH hBrushBg      = CreateSolidBrush(RGB(28, 28, 34));   // خلفية النافذة
HBRUSH hBrushBox     = CreateSolidBrush(RGB(40, 42, 50));   // خلفية صندوق الفاتورة
COLORREF colBg       = RGB(28, 28, 34);
COLORREF colBox      = RGB(40, 42, 50);
COLORREF colText     = RGB(240, 240, 245);
COLORREF colAccent   = RGB(100, 180, 255); // أزرق فاتح للعناوين
COLORREF colTotal    = RGB(80, 220, 130);  // أخضر للإجمالي
COLORREF colStatus   = RGB(255, 200, 90);  // ذهبي للحالة

// دالة لتحديث الفاتورة على الشاشة
void UpdateDisplay(string status) {
    string receiptStr = "";
    for (int i = 0; i < currentOrder.getItemCount(); i++) {
        MenuItem* item = currentOrder.getItemAt(i);
        receiptStr += "  " + to_string(i + 1) + ". " + item->getDetails() +
                      " --> " + to_string((int)item->calculatePrice()) + " EGP\r\n";
    }
    SetWindowTextA(hReceiptText, receiptStr.c_str());

    string totalStr = "TOTAL: " + to_string((int)currentOrder.getTotalPrice()) + " EGP";
    SetWindowTextA(hTotalText, totalStr.c_str());
    SetWindowTextA(hStatusText, ("Status: " + status).c_str());
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static HFONT hTitleFont, hBtnFont, hReceiptFont, hTotalFont;

    switch (uMsg) {
        case WM_CREATE: {
            // إنشاء خطوط حديثة (Segoe UI)
            hTitleFont   = CreateFontA(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
            hBtnFont     = CreateFontA(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
            hReceiptFont = CreateFontA(19, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Consolas");
            hTotalFont   = CreateFontA(26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");

            // العناوين
            HWND hMenuTitle = CreateWindowA("STATIC", "CAFE MENU", WS_VISIBLE | WS_CHILD, 25, 20, 220, 30, hwnd, NULL, NULL, NULL);
            HWND hRecTitle  = CreateWindowA("STATIC", "CURRENT RECEIPT", WS_VISIBLE | WS_CHILD, 280, 20, 250, 30, hwnd, NULL, NULL, NULL);
            SendMessage(hMenuTitle, WM_SETFONT, (WPARAM)hTitleFont, TRUE);
            SendMessage(hRecTitle, WM_SETFONT, (WPARAM)hTitleFont, TRUE);

            // الأزرار
            HWND b1 = CreateWindowA("BUTTON", "Large Latte (40 EGP)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 25, 65, 220, 45, hwnd, (HMENU)BTN_COFFEE, NULL, NULL);
            HWND b2 = CreateWindowA("BUTTON", "Small Tea (15 EGP)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 25, 120, 220, 45, hwnd, (HMENU)BTN_TEA, NULL, NULL);
            HWND b3 = CreateWindowA("BUTTON", "Cheese Burger (95 EGP)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 25, 175, 220, 45, hwnd, (HMENU)BTN_BURGER, NULL, NULL);
            HWND b4 = CreateWindowA("BUTTON", "Pizza Regular (95 EGP)", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 25, 230, 220, 45, hwnd, (HMENU)BTN_PIZZA, NULL, NULL);
            HWND b5 = CreateWindowA("BUTTON", "Clear Order", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 25, 315, 220, 45, hwnd, (HMENU)BTN_CLEAR, NULL, NULL);

            SendMessage(b1, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
            SendMessage(b2, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
            SendMessage(b3, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
            SendMessage(b4, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
            SendMessage(b5, WM_SETFONT, (WPARAM)hBtnFont, TRUE);

            // صندوق الفاتورة والإجمالي والحالة
            hReceiptText = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_READONLY | WS_VSCROLL, 280, 65, 420, 235, hwnd, NULL, NULL, NULL);
            hTotalText   = CreateWindowA("STATIC", "TOTAL: 0 EGP", WS_VISIBLE | WS_CHILD, 280, 320, 300, 35, hwnd, NULL, NULL, NULL);
            hStatusText  = CreateWindowA("STATIC", "Status: Ready. Select items from the menu.", WS_VISIBLE | WS_CHILD, 25, 395, 670, 25, hwnd, NULL, NULL, NULL);

            SendMessage(hReceiptText, WM_SETFONT, (WPARAM)hReceiptFont, TRUE);
            SendMessage(hTotalText, WM_SETFONT, (WPARAM)hTotalFont, TRUE);
            SendMessage(hStatusText, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
            break;
        }

        // تلوين النصوص الثابتة (STATIC) بالوضع الليلي
        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = (HDC)wParam;
            HWND hwndCtrl = (HWND)lParam;
            SetBkColor(hdcStatic, colBg);

            if (hwndCtrl == hTotalText) {
                SetTextColor(hdcStatic, colTotal);
            } else if (hwndCtrl == hStatusText) {
                SetTextColor(hdcStatic, colStatus);
            } else {
                SetTextColor(hdcStatic, colAccent);
            }
            return (INT_PTR)hBrushBg;
        }

        // تلوين صندوق الفاتورة (READONLY EDIT) بالوضع الليلي
        case WM_CTLCOLOREDIT: {
            HDC hdcEdit = (HDC)wParam;
            SetTextColor(hdcEdit, colText);
            SetBkColor(hdcEdit, colBox);
            return (INT_PTR)hBrushBox;
        }

        case WM_COMMAND: {
            try {
                int id = LOWORD(wParam);
                if (id == BTN_COFFEE) {
                    currentOrder.addItem(new Drink("Latte Coffee", 30.0, 'L'));
                    UpdateDisplay("Added Large Latte Coffee");
                } else if (id == BTN_TEA) {
                    currentOrder.addItem(new Drink("Mint Tea", 15.0, 'S'));
                    UpdateDisplay("Added Small Mint Tea");
                } else if (id == BTN_BURGER) {
                    currentOrder.addItem(new Food("Beef Burger", 80.0, true));
                    UpdateDisplay("Added Beef Burger + Extra Cheese");
                } else if (id == BTN_PIZZA) {
                    currentOrder.addItem(new Food("Margherita Pizza", 95.0, false));
                    UpdateDisplay("Added Regular Margherita Pizza");
                } else if (id == BTN_CLEAR) {
                    currentOrder.clearOrder();
                    UpdateDisplay("Order Cleared!");
                }
            } catch (const exception& e) {
                SetWindowTextA(hStatusText, (string("Error: ") + e.what()).c_str());
            }
            break;
        }

        case WM_DESTROY:
            DeleteObject(hTitleFont);
            DeleteObject(hBtnFont);
            DeleteObject(hReceiptFont);
            DeleteObject(hTotalFont);
            DeleteObject(hBrushBg);
            DeleteObject(hBrushBox);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CafeDarkWindow";
    wc.hbrBackground = hBrushBg; // تطبيق الخلفية الداكنة للنافذة
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("CafeDarkWindow", "Cafe Ordering System - OOP Project (Dark Mode)",
                              WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
                              150, 150, 740, 475, NULL, NULL, hInstance, NULL);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
