#include <iostream>
using namespace std;


// insertion ->heapify up
// max heap build---> heapify down
//deletion --> heapify down
void heapify(int arr[], int N, int i)
{
    int largest = i; // Assume root is largest
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // Check if left child is greater than root
    if (left < N && arr[left] > arr[largest])
    {
        largest = left;
    }

    // Check if right child is greater than root
    if (right < N && arr[right] > arr[largest])
    {
        largest = right;
    }

    // If the largest element is not the root
    if (largest != i)
    {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        // Heapify the affected subtree
        heapify(arr, N, largest);
    }
}

void buildHeap(int arr[], int &N)
{
    // Find the last non-leaf node
    int startIndex = (N / 2) - 1;

    for (int i = startIndex; i >= 0; i--)
    {
        heapify(arr, N, i);
    }
}

// Print the array representation of the Heap
void printHeap(int arr[], int N)
{
    cout << "Array representation of Max Heap:\n";

    for (int i = 0; i < N; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void deleteRoot(int arr[], int n)
{

    // Check whether the Heap is empty
    if (n == 0)
    {
        cout << "Heap is empty. Nothing to delete." << endl;
        return;
    }

    // Replace root with the last element
    arr[0] = arr[n - 1];

    // Decrease the Heap size
    n--;

    // Restore Max Heap property from the root
    if (n > 0)
    {
        heapify(arr, n, 0);
    }
}

int main()
{
    // Initial array (not a Max Heap)
    int arr[] = {1, 3, 5, 4, 6, 13, 10, 9, 8, 15, 17};

    // Calculate the number of elements
    int N = sizeof(arr) / sizeof(arr[0]);

    // Build the Max Heap
    buildHeap(arr, N);

    // Display the resulting Heap
    printHeap(arr, N);

    return 0;
}