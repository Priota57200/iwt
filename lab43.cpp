
#include <iostream>
#include <algorithm> // for sort
using namespace std;

// Recursive Binary Search
int binarySearch(int arr[], int low, int high, int key) {
    if (low > high)
        return -1;

    int mid = (low + high) / 2;

    if (arr[mid] == key)
        return mid; // found
    else if (key < arr[mid])
        return binarySearch(arr, low, mid - 1, key);
    else
        return binarySearch(arr, mid + 1, high, key);
}

// Count total occurrences of a given element
int countOccurrences(int arr[], int n, int key) {
    int index = binarySearch(arr, 0, n - 1, key);
    if (index == -1)
        return 0;

    int count = 1;
    int left = index - 1;
    int right = index + 1;

    // Count duplicates on the left side
    while (left >= 0 && arr[left] == key) {
        count++;
        left--;
    }

    // Count duplicates on the right side
    while (right < n && arr[right] == key) {
        count++;
        right++;
    }

    return count;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    // Sort the array first (Binary Search needs sorted input)
    sort(arr, arr + n);

    cout << "\nSorted array: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    cout << "\n\nOccurrences of each unique element:\n";
    for (int i = 0; i < n; i++) {
        // Only count unique elements
        if (i == 0 || arr[i] != arr[i - 1]) {
            int freq = countOccurrences(arr, n, arr[i]);
            cout << arr[i] << " occurs " << freq << " times\n";
        }
    }

    return 0;
}
