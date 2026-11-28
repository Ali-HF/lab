/*
 * Lab 11 - Task 3
 * Given a string s, sort it in decreasing order based on the frequency of the
 * characters. The frequency of a character is the number of times it appears in
 * the string. Return the sorted string.
 *
 * Example 1: Input: s = "tree", Output: "eert"
 * Example 2: Input: s = "cccaaa", Output: "aaaccc"
 */

#include <iostream>
#include <queue>
#include <string>
#include <utility>

using namespace std;

int main()
{
    string text;
    cout << "Enter string: ";
    cin >> text;

    int n = static_cast<int>(text.length());

    // Max-heap storing (frequency, character) ordered by frequency descending
    priority_queue<pair<int, char>> pq;

    for (int i = 0; i < n; i++)
    {
        int count = 0;
        for (int j = 0; j < n; j++) // count total occurrences of text[i]
        {
            if (text[i] == text[j])
            {
                count++;
            }
        }

        bool found = false;
        for (int j = 0; j < i; j++) // skip if text[i] was already pushed earlier
        {
            if (text[i] == text[j])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            pq.push({count, text[i]});
        }
    }

    string result = "";
    while (!pq.empty()) // append highest-frequency characters first
    {
        int count = pq.top().first;
        char ch = pq.top().second;

        for (int i = 0; i < count; i++)
        {
            result += ch;
        }
        pq.pop();
    }

    cout << "Sorted String: " << result << endl;

    return 0;
}
