/*
 * Lab 11 - Task 1
 * Implement Heap Sort by using the steps listed in the Lab manual:
 * 1. Build a Max-Heap from a given unsorted input array (bottom-up approach).
 * 2. Extract the maximum element (root) and move it to the end of the array.
 * 3. Heapify the root to maintain the heap property for the reduced heap.
 * 4. Repeat until all elements are placed in their correct sorted position.
 */

#include <iostream>
#include <vector>
#include <utility>

using namespace std;

void heapifyDown(vector<int>& arr, int n, int i) // restore max-heap property for subtree rooted at i
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) // check if left child is larger
    {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest]) // check if right child is larger
    {
        largest = right;
    }

    if (largest != i) // swap with larger child and continue heapifying down
    {
        swap(arr[i], arr[largest]);
        heapifyDown(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) // sort array in ascending order using max-heap
{
    int n = static_cast<int>(arr.size());

    // Step 1: Build a Max-Heap using bottom-up approach
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapifyDown(arr, n, i);
    }

    // Step 2-4: Repeatedly extract root (max) to end and heapify reduced heap
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]); // move current maximum to sorted end
        heapifyDown(arr, i, 0); // restore max-heap on reduced heap of size i
    }
}

void printArray(const vector<int>& arr) // print array elements
{
    for (int i = 0; i < static_cast<int>(arr.size()); i++)
    {
        cout << arr[i];
        if (i + 1 < static_cast<int>(arr.size()))
        {
            cout << " ";
        }
    }
    cout << endl;
}

int main()
{
    vector<int> arr1 = {20, 15, 30, 40, 10, 50, 5};
    cout << "Original array 1: ";
    printArray(arr1);

    heapSort(arr1);
    cout << "Sorted array 1:   ";
    printArray(arr1);

    vector<int> arr2 = {12, 11, 13, 5, 6, 7};
    cout << "\nOriginal array 2: ";
    printArray(arr2);

    heapSort(arr2);
    cout << "Sorted array 2:   ";
    printArray(arr2);

    return 0;
}
