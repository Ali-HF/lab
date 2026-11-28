/*
 * Lab 11 - Task 5
 * You are given an integer array nums and an integer k. There is a sliding
 * window of size k moving from the very left of the array to the very right by
 * one position each time. Return the median array for each window (within 10^-5).
 *
 * Example 1: Input: nums = [1,3,-1,-3,5,3,6,7], k = 3
 * Output: [1.00000,-1.00000,-1.00000,3.00000,5.00000,6.00000]
 */

#include <iostream>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <vector>
using namespace std;

int main() {

    int n, k;
    cin >> n;

    vector<int> nums(n);

    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }

    cin >> k;

    vector<double> ans;

    for (int i = 0; i <= n-k; i++) {

        // Max-heap for the lower half and min-heap for the upper half of the window
        priority_queue<int> small;
        priority_queue<int, vector<int>, greater<int>> large;

        for (int j = i; j < i+k; j++) {

            int x = nums[j];

            if (small.empty() || x <= small.top()) {
                small.push(x);
            }
            else {
                large.push(x);
            }

            // Rebalance heaps so small has at most one more element than large
            if (small.size() > large.size()+1) {
                large.push(small.top());
                small.pop();
            }
            else if (large.size() > small.size()) {
                small.push(large.top());
                large.pop();
            }
        }

        double median;

        // Odd window size: median is top of small; even: average of both tops
        if (k % 2 == 1) {
            median = small.top();
        }
        else {
            median = ((double)small.top() + large.top()) / 2;
        }

        ans.push_back(median);
    }

    cout << fixed << setprecision(5);

    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }

    return 0;
}