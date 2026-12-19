
#pragma once

#include "Donation.h"

void quickSort(Donation arr[], int low, int high);

int partition(Donation arr[], int low, int high);

void merge(Donation arr[], int left, int mid, int right);

void mergeSort(Donation arr[], int left, int right);