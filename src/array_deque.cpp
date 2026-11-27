#include "array_deque.h"

namespace sem9 {

Status push_front(Deque& deque, int x) {
    if (ring_full(deque)) {
        return Status::kOverflow;
    }
    deque.head = ring_prev(deque, deque.head);
    deque.cells[deque.head] = x;
    return Status::kOk;
}

Status push_back(Deque& deque, int x) {
    if (ring_full(deque)) {
        return Status::kOverflow;
    }
    deque.cells[deque.tail] = x;
    deque.tail = ring_next(deque, deque.tail);
    return Status::kOk;
}

Result pop_front(Deque& deque) {
    if (ring_empty(deque)) {
        return {Status::kUnderflow, 0};
    }
    const int x = deque.cells[deque.head];
    deque.head = ring_next(deque, deque.head);
    return {Status::kOk, x};
}

Result pop_back(Deque& deque) {
    if (ring_empty(deque)) {
        return {Status::kUnderflow, 0};
    }
    deque.tail = ring_prev(deque, deque.tail);
    return {Status::kOk, deque.cells[deque.tail]};
}

}  // namespace sem9
