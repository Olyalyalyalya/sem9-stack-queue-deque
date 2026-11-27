#include "ring_queue.h"

namespace sem9 {

Status enqueue(Queue& queue, int x) {
    if (ring_full(queue)) {
        return Status::kOverflow;
    }
    queue.cells[queue.tail] = x;
    queue.tail = ring_next(queue, queue.tail);
    return Status::kOk;
}

Result dequeue(Queue& queue) {
    if (ring_empty(queue)) {
        return {Status::kUnderflow, 0};
    }
    const int x = queue.cells[queue.head];
    queue.head = ring_next(queue, queue.head);
    return {Status::kOk, x};
}

void enqueue_unchecked(Queue& queue, int x) {
    queue.cells[queue.tail] = x;
    if (queue.tail == queue.length) {
        queue.tail = 1;
    } else {
        queue.tail = queue.tail + 1;
    }
}

int dequeue_unchecked(Queue& queue) {
    const int x = queue.cells[queue.head];
    if (queue.head == queue.length) {
        queue.head = 1;
    } else {
        queue.head = queue.head + 1;
    }
    return x;
}

}  // namespace sem9
