#include <iostream>
using namespace std;
 
// Merge two sorted halves arr[left..mid] and arr[mid+1..right]
void merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;       // scans left half
    int j = mid + 1;    // scans right half
    int k = left;       // writes into temp
 
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];   // <= keeps it stable
        else                  temp[k++] = arr[j++];
    }
    while (i <= mid)   temp[k++] = arr[i++];   // leftovers of left half
    while (j <= right) temp[k++] = arr[j++];   // leftovers of right half
 
    for (int x = left; x <= right; x++)        // copy back
        arr[x] = temp[x];
}
 
void mergeSort(int arr[], int temp[], int left, int right) {
    if (left >= right) return;                 // base condition
    int mid = left + (right - left) / 2;
    mergeSort(arr, temp, left, mid);           // sort left half
    mergeSort(arr, temp, mid + 1, right);      // sort right half
    merge(arr, temp, left, mid, right);        // combine
}
 
int main() {
    int arr[100], temp[100];
    int n;
 
    cout << "Enter number of marks (1-100): ";
    cin >> n;
    if (n < 1 || n > 100) {
        cout << "Invalid size. Please enter a value from 1 to 100." << endl;
        return 1;
    }
 
    cout << "Enter " << n << " marks: ";
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << "Original marks: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
 
    mergeSort(arr, temp, 0, n - 1);
 
    cout << "Sorted marks:   ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
 
    return 0;
}
