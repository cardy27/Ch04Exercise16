// Kristoffer Carlino
// Assignment: Chapter 4, Programming Exercise 16
// Assignment: Calculates author royalties for three contract choices and shows which is best.


#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// --- Constants (store special values here so they're easy to change later) ---
const double FIXED_PAY1 = 5000.00;       // Option 1: payment when manuscript is delivered
const double FIXED_PAY2 = 20000.00;      // Option 1: payment when book is published

const double RATE_OPTION2 = 0.125;       // Option 2: 12.5% royalty
const double RATE_OPTION3_LOW = 0.10;    // Option 3: 10% for first 4,000 copies
const double RATE_OPTION3_HIGH = 0.14;   // Option 3: 14% for all copies above 4,000
const int    OPTION3_LIMIT = 4000;       // Option 3: copy limit before higher rate applies

// --- Functions for each option ---
double royaltiesOption1() {
    return FIXED_PAY1 + FIXED_PAY2;
}

double royaltiesOption2(double price, int copies) {
    return price * copies * RATE_OPTION2;
}

double royaltiesOption3(double price, int copies) {
    if (copies <= OPTION3_LIMIT) {
        return price * copies * RATE_OPTION3_LOW;
    }
    int extraCopies = copies - OPTION3_LIMIT;
    return (price * OPTION3_LIMIT * RATE_OPTION3_LOW) +
        (price * extraCopies * RATE_OPTION3_HIGH);
}

int main() {
    cout << fixed << setprecision(2);

    // --- Get input from user ---
    double price;
    int copies;

    cout << "Enter net price per copy: ";
    if (!(cin >> price) || price <= 0) {
        cerr << "Invalid input: price must be greater than 0.\n";
        return 1;
    }

    cout << "Enter estimated number of copies to be sold: ";
    if (!(cin >> copies) || copies < 0) {
        cerr << "Invalid input: copies must be 0 or more.\n";
        return 1;
    }

    // --- Calculate royalties for each option ---
    double pay1 = royaltiesOption1();
    double pay2 = royaltiesOption2(price, copies);
    double pay3 = royaltiesOption3(price, copies);

    // --- Show results ---
    cout << "\nRoyalties for each contract option:\n";
    cout << "Option 1 (fixed payments): $" << pay1 << '\n';
    cout << "Option 2 (12.5% rate):     $" << pay2 << '\n';
    cout << "Option 3 (tiered rates):   $" << pay3 << '\n';

    // --- Find best option ---
    double bestPay = pay1;
    string bestName = "Option 1";

    if (pay2 > bestPay) { bestPay = pay2; bestName = "Option 2"; }
    if (pay3 > bestPay) { bestPay = pay3; bestName = "Option 3"; }

    cout << "\nBest contract choice: " << bestName
        << " with royalties of $" << bestPay << ".\n";

    return 0;
}
