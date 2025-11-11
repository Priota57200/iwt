
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to store activity details
struct Activity {
    char id;
    int start;
    int finish;
};

// Comparison function to sort activities by finish time
bool compareFinish(Activity a1, Activity a2) {
    return a1.finish < a2.finish;
}

int main() {
    vector<Activity> activities = {
        {'A', 1, 4},
        {'B', 3, 5},
        {'C', 0, 6},
        {'D', 5, 7},
        {'E', 3, 8},
        {'F', 5, 9},
        {'G', 8, 11}
    };

    // Sort activities based on finish time
    sort(activities.begin(), activities.end(), compareFinish);

    cout << "Selected activities: ";
    
    int lastFinish = -1; // To track finish time of last selected activity

    for (auto act : activities) {
        if (act.start >= lastFinish) {
            cout << act.id << " ";
            lastFinish = act.finish; // Update lastFinish
        }
    }

    return 0;
}
