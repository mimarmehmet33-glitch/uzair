#include <iostream>
#include <conio.h>
#include <windows.h>
#include <iomanip> // Required for fixed and setprecision

using namespace std;

// Function to position the cursor on the console screen [cite: 20]
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Core mathematical logic with division by zero safety [cite: 25, 31, 32]
double calculate(double a, double b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0; // Prevent crash if denominator is zero [cite: 31, 32, 38]
        default: return a;
    }
}

// Drawing the Calculator UI and Developer Information [cite: 12, 19, 21]
void drawUI() {
    system("cls");

    // --- DEVELOPER TEAM SECTION ---
    gotoxy(2, 1); cout << "DEVELOPERS:";
    gotoxy(2, 2); cout << "- Calculation Designer: Mehmet Yagci";
    gotoxy(2, 3); cout << "- Technical Assistant: Yagiz Tarlig";
    gotoxy(2, 4); cout << "- Control Assistant: Yagmur Ciftci";
    gotoxy(2, 5); cout << "- Coordinator Assistant: Eylul Bilgin";

    // --- CALCULATOR EXTERNAL FRAME ---
    gotoxy(10, 7); cout << "========================"; // Total width: 26 chars
    for(int i = 8; i <= 20; i++) {
        gotoxy(10, i); cout << "|                      |"; // 24 spaces for alignment
    }
    gotoxy(10, 21); cout << "========================";

    // --- DISPLAY BOX (Synchronized with code logic) ---
    gotoxy(13, 8);  cout << "------------------"; // Width: 18 chars
    gotoxy(13, 9);  cout << "|                |"; // left and right walls
    gotoxy(13, 10); cout << "|                |"; // Value area
    gotoxy(13, 11); cout << "------------------";

    // --- KEYPAD LAYOUT ---
    gotoxy(16, 13); cout << "1   2   3   +";
    gotoxy(16, 15); cout << "4   5   6   -";
    gotoxy(16, 17); cout << "7   8   9   *";
    gotoxy(16, 19); cout << "C   0   =   /";

    // EXIT INFO
    gotoxy(13, 23); cout << "[ Q ] - EXIT PROGRAM";
}

int main() {
    // Variable initialization with double precision [cite: 34, 46]
    double first = 0, second = 0;
    char op = 0;
    bool enteringFirst = true;
    bool secondStarted = false;
    bool showOnlyResult = false; // Flag for intermediate results [cite: 28]

    drawUI();

    while(true) {
        // --- CLEAN DISPLAY AREA ONLY ---
        gotoxy(14, 10); cout << "                "; // 16 spaces to clear display inside pipes
        gotoxy(14, 10);

        // Apply formatting as mentioned in the presentation
        if(showOnlyResult) {
            cout << fixed << setprecision(0) << first;
        }
        else if(!enteringFirst) {
            cout << fixed << setprecision(0) << first << op;
            if(secondStarted) cout << second;
        }
        else {
            cout << fixed << setprecision(0) << first;
        }

        // Real-time input handling [cite: 23, 41, 45]
        char key = _getch();
        if(key == 'q' || key == 'Q') break;

        // Reset functionality (C Key) [cite: 39]
        if(key == 'c' || key == 'C') {
            first = 0; second = 0; op = 0;
            enteringFirst = true; secondStarted = false; showOnlyResult = false;
            continue;
        }

        // Processing Numeric Input [cite: 37]
        if(key >= '0' && key <= '9') {
            showOnlyResult = false;
            if(enteringFirst) {
                first = first * 10 + (key - '0');
            } else {
                secondStarted = true; // Prevents showing unwanted 0 [cite: 29]
                second = second * 10 + (key - '0');
            }
        }
        // Processing Operator Input & Chain Operations [cite: 27, 40]
        else if(key == '+' || key == '-' || key == '*' || key == '/') {
            if(!enteringFirst && secondStarted) {
                first = calculate(first, second, op);
                second = 0;
                secondStarted = false;
                showOnlyResult = true;
            } else {
                showOnlyResult = false;
            }
            op = key;
            enteringFirst = false;
        }
        // Calculate Result (= or Enter Key)
        else if(key == '=' || key == '\r') {
            if(!enteringFirst && secondStarted) {
                first = calculate(first, second, op);
                second = 0;
                secondStarted = false;
                op = 0;
                enteringFirst = true;
                showOnlyResult = true;
            }
        }
    }

    return 0;
}
