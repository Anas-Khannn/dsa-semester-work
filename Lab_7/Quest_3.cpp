#include <iostream>
#include <algorithm>
using namespace std;

int partition(int arr[], int low, int high)
{
    int pivot = arr[high]; // last element is the pivot
    int i = low - 1;       // boundary of values <= pivot

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]); // place pivot in its final position
    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);  // left of pivot
        quickSort(arr, pi + 1, high); // right of pivot
    }
}

void printArray(const char *label, int arr[], int n)
{
    cout << label;
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main()
{
    int arr[100], n;

    cout << "Enter number of product IDs: ";
    cin >> n;
    if (n < 1 || n > 100)
    {
        cout << "Invalid size (use 1 to 100)." << endl;
        return 1;
    }
    cout << "Enter " << n << " product IDs: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    printArray("Original array:        ", arr, n);

    // First partition over the whole array, shown on its own
    int pi = partition(arr, 0, n - 1);
    printArray("After first partition: ", arr, n);
    cout << "Pivot is now at index " << pi
         << " (value " << arr[pi] << ")" << endl;

    // Sort both sides; the pivot is already in its final place
    quickSort(arr, 0, pi - 1);
    quickSort(arr, pi + 1, n - 1);

    printArray("Sorted array:          ", arr, n);
    return 0;
}
