
#include <iostream>
#include <chrono> // for time measurement
using namespace std;
using namespace std::chrono;

struct Order {
    int order_ID;
    int quantity;
};

// Function to print the orders
void printOrders(Order arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << "(" << arr[i].order_ID << ", " << arr[i].quantity << ") ";
    cout << endl;
}

// --- Selection Sort ---
void selectionSort(Order arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].order_ID < arr[minIndex].order_ID)
                minIndex = j;
        }
        swap(arr[i], arr[minIndex]);
    }
}

// --- Insertion Sort ---
void insertionSort(Order arr[], int n) {
    for (int i = 1; i < n; i++) {
        Order key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].order_ID > key.order_ID) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// --- Bubble Sort ---
void bubbleSort(Order arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].order_ID > arr[j + 1].order_ID)
                swap(arr[j], arr[j + 1]);
        }
    }
}

int main() {
    int n;
    cout << "Enter number of orders: ";
    cin >> n;

    Order arr[n];
    cout << "Enter Order_ID and Quantity for each order:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i].order_ID >> arr[i].quantity;
    }

    // Copy arrays for each sorting method
    Order arr1[n], arr2[n], arr3[n];
    for (int i = 0; i < n; i++) {
        arr1[i] = arr[i];
        arr2[i] = arr[i];
        arr3[i] = arr[i];
    }

    // ---- SELECTION SORT ----
    auto start1 = high_resolution_clock::now();
    selectionSort(arr1, n);
    auto stop1 = high_resolution_clock::now();
    auto duration1 = duration_cast<microseconds>(stop1 - start1);

    cout << "\nSorted orders using Selection Sort:\n";
    printOrders(arr1, n);
    cout << "Time taken: " << duration1.count() << " microseconds\n";

    // ---- INSERTION SORT ----
    auto start2 = high_resolution_clock::now();
    insertionSort(arr2, n);
    auto stop2 = high_resolution_clock::now();
    auto duration2 = duration_cast<microseconds>(stop2 - start2);

    cout << "\nSorted orders using Insertion Sort:\n";
    printOrders(arr2, n);
    cout << "Time taken: " << duration2.count() << " microseconds\n";

    // ---- BUBBLE SORT ----
    auto start3 = high_resolution_clock::now();
    bubbleSort(arr3, n);
    auto stop3 = high_resolution_clock::now();
    auto duration3 = duration_cast<microseconds>(stop3 - start3);

    cout << "\nSorted orders using Bubble Sort:\n";
    printOrders(arr3, n);
    cout << "Time taken: " << duration3.count() << " microseconds\n";

    // ---- Comparison Summary ----
    cout << "\n--- Time Comparison (in microseconds) ---\n";
    cout << "Selection Sort: " << duration1.count() << "\n";
    cout << "Insertion Sort: " << duration2.count() << "\n";
    cout << "Bubble Sort   : " << duration3.count() << "\n";

    return 0;
}
