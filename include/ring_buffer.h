#pragma once

#include <vector>

#include "status.h"

namespace sem9 {

// Кольцевой буфер Q[1..length]: общая основа очереди и дека.
// Элементы лежат в ячейках head, head + 1, ..., tail - 1 (по кругу);
// tail указывает на первую свободную ячейку. Один элемент массива
// остаётся свободным, чтобы отличить пустой буфер от заполненного:
// пуст при head == tail, вмещает не более length - 1 элементов.
struct Ring {
    std::vector<int> cells;
    int length = 0;
    int head = 1;
    int tail = 1;
};

// Создаёт пустой буфер из length ячеек (2..kMaxLength).
Status ring_init(Ring& ring, int length);

bool ring_empty(const Ring& ring);
bool ring_full(const Ring& ring);
int ring_size(const Ring& ring);

// Принадлежит ли ячейка index буферу (между head и tail по кругу).
bool ring_contains(const Ring& ring, int index);

// Следующая и предыдущая ячейки по кругу (после length идёт 1).
int ring_next(const Ring& ring, int index);
int ring_prev(const Ring& ring, int index);

}  // namespace sem9
