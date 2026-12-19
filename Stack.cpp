#include "Stack.h"

DonationStack::DonationStack()
{
    topNode = nullptr;
}

DonationStack::~DonationStack()
{
    Donation temp;

    while (pop(temp))
    {
    }
}

void DonationStack::push(Donation donation)
{
    StackNode* newNode = new StackNode(donation);

    newNode->next = topNode;
    topNode = newNode;
}

bool DonationStack::pop(Donation& result)
{
    if (isEmpty())
    {
        return false;
    }

    StackNode* temp = topNode;
    result = temp->data;

    topNode = topNode->next;

    delete temp;

    return true;
}

bool DonationStack::isEmpty()
{
    return topNode == nullptr;
}