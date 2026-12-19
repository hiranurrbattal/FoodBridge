
#include "Sorting.h"

// Pivot elemanina gore bolme
int partition(Donation arr[], int low, int high)
{
    int pivot = arr[high].quantity;

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j].quantity <= pivot)
        {
            i++;

            Donation temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    Donation temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

// QuickSort algoritmasi
void quickSort(Donation arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


void merge(Donation arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Donation* L = new Donation[n1];
    Donation* R = new Donation[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].expirationDate <= R[j].expirationDate)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(Donation arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}
