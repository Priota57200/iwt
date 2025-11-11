
#include <bits/stdc++.h>   // includes all standard C++ libraries
using namespace std;


struct Item {
    string id;     // item name or ID
    double cost;   // how much money it costs
    double impact; // how useful or valuable it is
};

// Function to calculate maximum total impact
double fractionalKnapsack() {
    double budget = 500000; // total money we can spend
    double used = 0;        // how much money used so far
    double totalImpact = 0; // total benefit or impact gained

    // List of available projects/items
    vector<Item> items = {
        {"P1", 300000, 40},
        {"P2", 100000, 25},
        {"P3", 350000, 50},
        {"P4", 100000, 18},
        {"P5", 50000, 12}
    };

    // Sort items by (impact per cost) in descending order
    // i.e., pick the most cost-effective items first
    sort(items.begin(), items.end(), [](Item a, Item b) {
        return (a.impact / a.cost) > (b.impact / b.cost);
    });

    cout << "--- Phase 1: Selection (Fractional Knapsack) ---\n";

    // Go through the sorted list
    for (auto i : items) {
        if (used + i.cost <= budget) {
            // Take the whole item if we have enough budget
            used += i.cost;
            totalImpact += i.impact;
            cout << i.id << " fully taken\n";
        } else {
            // If not enough budget, take only a fraction
            double remain = budget - used;
            double frac = remain / i.cost;
            totalImpact += i.impact * frac;
            cout << i.id << " partially taken (" << frac * 100 << "%)\n";
            break; // budget finished
        }
    }

    cout << "Total Impact: " << totalImpact << endl;
    return totalImpact;
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    double result = fractionalKnapsack(); // call the function
    cout << "Maximum total impact obtained = " << result << endl;
    return 0;
}
