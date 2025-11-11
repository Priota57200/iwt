
#include <iostream>
#include <chrono>
#include <algorithm> // for sort
using namespace std;
using namespace std::chrono;

struct Order {
    int order_ID;
    int quantity;
};

// Function to display orders
void printOrders(Order arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << "(" << arr[i].order_ID << ", " << arr[i].quantity << ") ";
    cout << endl;
}

// ---------------- Sequential (Linear) Search ----------------
void sequentialSearch(Order arr[], int n) {
    cout << "\nCustomers eligible for 50% discount (Sequential Search):\n";
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (arr[i].quantity > 3) {
            cout << "Order ID: " << arr[i].order_ID << " (Quantity: " << arr[i].quantity << ")\n";
            found = true;
        }
    }
    if (!found)
        cout << "No customer eligible for discount.\n";
}

// ---------------- Binary Search (Recursive) ----------------
int binarySearch(Order arr[], int low, int high, int key) {
    if (low > high)
        return -1;
    int mid = (low + high) / 2;
    if (arr[mid].order_ID == key)
        return mid;
    else if (key < arr[mid].order_ID)
        return binarySearch(arr, low, mid - 1, key);
    else
        return binarySearch(arr, mid + 1, high, key);
}

void binaryDiscountSearch(Order arr[], int n) {
    cout << "\nCustomers eligible for 50% discount (Binary Search):\n";
    bool found = false;
    for (int i = 0; i < n; i++) {
        int index = binarySearch(arr, 0, n - 1, arr[i].order_ID);
        if (index != -1 && arr[index].quantity > 3) {
            cout << "Order ID: " << arr[index].order_ID << " (Quantity: " << arr[index].quantity << ")\n";
            found = true;
        }
    }
    if (!found)
        cout << "No customer eligible for discount.\n";
}

int main() {
    int n;
    cout << "Enter number of orders: ";
    cin >> n;

    Order arr[n];
    cout << "Enter Order_ID and Quantity for each order:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i].order_ID >> arr[i].quantity;

    // Copy arrays for each search type
    Order arr1[n], arr2[n];
    for (int i = 0; i < n; i++) {
        arr1[i] = arr[i];
        arr2[i] = arr[i];
    }

    // ---- SEQUENTIAL SEARCH ----
    auto start1 = high_resolution_clock::now();
    sequentialSearch(arr1, n);
    auto stop1 = high_resolution_clock::now();
    auto duration1 = duration_cast<microseconds>(stop1 - start1);

    // ---- BINARY SEARCH ----
    sort(arr2, arr2 + n, [](Order a, Order b) {
        return a.order_ID < b.order_ID;
    }); // sort before binary search

    auto start2 = high_resolution_clock::now();
    binaryDiscountSearch(arr2, n);
    auto stop2 = high_resolution_clock::now();
    auto duration2 = duration_cast<microseconds>(stop2 - start2);

    // ---- COMPARISON ----
    cout << "\n--- Execution Time Comparison (microseconds) ---\n";
    cout << "Sequential Search: " << duration1.count() << "\n";
    cout << "Binary Search    : " << duration2.count() << "\n";

    return 0;
}
