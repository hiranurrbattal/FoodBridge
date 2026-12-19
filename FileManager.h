#pragma once

#include "Donation.h"

void saveDonations(Donation arr[], int size);
int loadDonations(Donation arr[], int maxSize);

void saveDonationsJSON(Donation arr[], int size);
int loadDonationsJSON(Donation arr[], int maxSize);