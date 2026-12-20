#include "Queue.h"

Queue::Queue()
{
    frontNode = nullptr;
    backNode = nullptr;
}

Queue::~Queue()
{
    int value;
    while (pop(value))
    {
    }
}

void Queue::push(int value)
{
    Node* newNode = new Node{ value, nullptr };

    if (backNode == nullptr)
    {
        frontNode = newNode;
        backNode = newNode;
    }
    else
    {
        backNode->next = newNode;
        backNode = newNode;
    }
}

bool Queue::pop(int& value)
{
    if (isEmpty())
        return false;

    Node* oldFront = frontNode;
    value = oldFront->value;
    frontNode = frontNode->next;

    if (frontNode == nullptr)
        backNode = nullptr;

    delete oldFront;
    return true;
}

bool Queue::isEmpty() const
{
    return frontNode == nullptr;
}