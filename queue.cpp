// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Rylan Booth
// CruzID: rdbooth
//
// Implement every function declared in queue.h: a queue stored in a circular
// buffer (Section 3). You may add your own helper functions, but mark them static.
#include "queue.h"
#include <iostream>

// ---------------------------------------------------------------------------
// The queue (Section 3)
// ---------------------------------------------------------------------------

void enqueue(Queue& q, int value) {

    if(q.count == (int) q.data.size())
    {
        int newcap = -1;
        if(q.count == 0)
        {
           
            newcap = 8;
        } 
        else 
        {
           newcap = q.data.size() * 2;
        }
        std::vector<int> newdata(newcap);
        for (int i = 0; i < q.count; ++i) {
            newdata[i] = q.data[(q.front + i) % static_cast<int>(q.data.size())];
        }
        q.data = std::move(newdata);
        q.front = 0;

    }
    int tail = (q.front + q.count) % q.data.size();
    q.data[tail] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int temp = q.data[q.front];
    q.front = (q.front + 1) % q.data.size();
    q.count--;

    return temp;
}

bool isEmpty(const Queue& q) {
    if(q.count == 0) return true;
    return false;
}

void clearQueue(Queue& q) {
    q.data.clear();
    q.front = 0;
    q.count = 0;
}

