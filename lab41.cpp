
#include <iostream>
#include <chrono>  // for measuring execution time
#include <vector>  // safer than variable-length array
using namespace std;
using namespace std::chrono;

// Merge function
void merge(vector<int>& A, int lb, int mid, int ub) {
    int n = ub - lb + 1;
    vector<int> B(n);
    int i = lb, j = mid + 1, k = 0;

    while (i <= mid && j <= ub) {
        if (A[i] <= A[j])
            B[k++] = A[i++];
        else
            B[k++] = A[j++];
    }

    while (i <= mid) B[k++] = A[i++];
    while (j <= ub) B[k++] = A[j++];

    // Copy back to original array
    for (int t = 0; t < n; t++)
        A[lb + t] = B[t];
}

// Recursive Merge Sort
void mergeSort(vector<int>& A, int lb, int ub) {
    if (lb < ub) {
        int mid = lb + (ub - lb) / 2;
        mergeSort(A, lb, mid);
        mergeSort(A, mid + 1, ub);
        merge(A, lb, mid, ub);
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\nOriginal array: ";
    for (int x : arr)
        cout << x << " ";

    // Start timer
    auto start = high_resolution_clock::now();

    // Perform Merge Sort
    mergeSort(arr, 0, n - 1);

    // Stop timer
    auto stop = high_resolution_clock::now();

    // Calculate durations
    auto duration_ns = duration_cast<nanoseconds>(stop - start).count();
    double duration_ms = duration_ns / 1e6; // convert to milliseconds

    cout << "\n\nSorted array: ";
    for (int x : arr)
        cout << x << " ";

    cout << "\n\nTime taken by Merge Sort:\n";
    cout << duration_ns << " nanoseconds (" << duration_ms << " milliseconds)\n";

    return 0;
}
