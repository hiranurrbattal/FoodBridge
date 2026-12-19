
#include "Search.h"

int binarySearch(Donation arr[], int size, int targetID)
{
    int left = 0;
    int right = size - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid].id == targetID)
            return mid;

        if (arr[mid].id < targetID)
            left = mid + 1;

        else
            right = mid - 1;
    }

    return -1;
}
