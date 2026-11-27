#include "ring_buffer.h"

namespace sem9 {

Status ring_init(Ring& ring, int length) {
    if (length < 2 || length > kMaxLength) {
        return Status::kBadSize;
    }
    ring.cells.assign(static_cast<std::size_t>(length) + 1, kEmptyCell);
    ring.length = length;
    ring.head = 1;
    ring.tail = 1;
    return Status::kOk;
}

bool ring_empty(const Ring& ring) {
    return ring.head == ring.tail;
}

bool ring_full(const Ring& ring) {
    return ring.head == ring.tail + 1 ||
           (ring.head == 1 && ring.tail == ring.length);
}

int ring_size(const Ring& ring) {
    return (ring.tail - ring.head + ring.length) % ring.length;
}

bool ring_contains(const Ring& ring, int index) {
    if (index < 1 || index > ring.length) {
        return false;
    }
    return (index - ring.head + ring.length) % ring.length < ring_size(ring);
}

int ring_next(const Ring& ring, int index) {
    return index == ring.length ? 1 : index + 1;
}

int ring_prev(const Ring& ring, int index) {
    return index == 1 ? ring.length : index - 1;
}

}  // namespace sem9
