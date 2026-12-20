#pragma once

class Queue
{
private:
    struct Node
    {
        int value;
        Node* next;
    };

    Node* frontNode;
    Node* backNode;

public:
    Queue();
    ~Queue();

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(int value);
    bool pop(int& value);
    bool isEmpty() const;
};
