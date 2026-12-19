#pragma once

#include "Donation.h"

class DonationStack
{
private:
    struct StackNode
    {
        Donation data;
        StackNode* next;

        StackNode(Donation donation)
        {
            data = donation;
            next = nullptr;
        }
    };

    StackNode* topNode;

public:
    DonationStack();
    ~DonationStack();

    void push(Donation donation);
    bool pop(Donation& result);
    bool isEmpty();
};