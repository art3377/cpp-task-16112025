#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Partition using first element as pivot
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[low];
    int left = low + 1;
    int right = high;
    while (true) {
        while (left <= right && arr[left] <= pivot) left++;
        while (left <= right && arr[right] > pivot) right--;
        if (left > right) break;
        swap(arr[left], arr[right]);
    }
    swap(arr[low], arr[right]);
    return right;
}

// Quicksort using first element as pivot
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// Generate random array
vector<int> generateRandom(int n) {
    vector<int> arr(n);
    for(int &x : arr) x = rand();
    return arr;
}

// Generate sorted array
vector<int> generateSorted(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; i++) arr[i] = i + 1;
    return arr;
}

// Generate worst case array for pivot = first element
// For this pivot choice, sorted array is the worst case
vector<int> generateWorstCase(int n) {
    return generateSorted(n);
}

// Time quicksort
double timeQuickSort(vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> diff = end - start;
    return diff.count();
}

int main() {
    srand(time(nullptr));
    vector<int> sizes = {1000, 5000, 10000};
    ofstream fout("quick_sort_times.csv");
    fout << "size,random,sorted,worst_case\n";

    for (int n : sizes) {
        auto arr1 = generateRandom(n);
        auto arr2 = generateSorted(n);
        auto arr3 = generateWorstCase(n);

        double t1 = timeQuickSort(arr1);
        double t2 = timeQuickSort(arr2);
        double t3 = timeQuickSort(arr3);

        fout << n << "," << t1 << "," << t2 << "," << t3 << "\n";
        cout << "Size " << n << ": " << t1 << " ms (random), "
             << t2 << " ms (sorted), " << t3 << " ms (worst case)\n";
    }
    fout.close();
    return 0;
}