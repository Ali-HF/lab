/*
 * Lab 11 - Task 2
 * Given an integer array nums and an integer k, return the k most frequent
 * elements. You may return the answer in any order.
 *
 * Example 1: Input: nums = [1,1,1,2,2,3], k = 2, Output: [1,2]
 * Example 2: Input: nums = [1], k = 1, Output: [1]
 */

#include <iostream>
#include <queue>
#include <vector>
#include <utility>

using namespace std;

int main()
{
    int size, k;
    cout << "Enter array size: ";
    cin >> size;

    vector<int> arr(size);
    cout << "Enter array elements: ";
    for (int i = 0; i < size; i++) // read input array
    {
        cin >> arr[i];
    }

    cout << "Enter k: ";
    cin >> k;

    // Max-heap storing (frequency, value) so highest frequency stays on top
    priority_queue<pair<int, int>> pq;

    for (int i = 0; i < size; i++)
    {
        int count = 0;
        for (int j = 0; j < size; j++) // count total occurrences of arr[i]
        {
            if (arr[i] == arr[j])
            {
                count++;
            }
        }

        bool found = false;
        for (int j = 0; j < i; j++) // skip if arr[i] was already pushed earlier
        {
            if (arr[i] == arr[j])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            pq.push({count, arr[i]});
        }
    }

    cout << "Most Frequent Elements: ";
    for (int i = 0; i < k && !pq.empty(); i++) // pop top k frequent elements
    {
        cout << pq.top().second << " ";
        pq.pop();
    }
    cout << endl;

    return 0;
}
