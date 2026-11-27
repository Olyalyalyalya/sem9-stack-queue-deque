#pragma once

#include "ring_buffer.h"
#include "status.h"

namespace sem9 {

// Очередь - кольцевой буфер: добавляем в хвост, извлекаем из головы.
using Queue = Ring;

// ENQUEUE(Q, x) с проверкой: kOverflow, если очередь заполнена.
Status enqueue(Queue& queue, int x);

// DEQUEUE(Q) с проверкой: kUnderflow, если очередь пуста.
Result dequeue(Queue& queue);

// Исходные процедуры из учебника - без проверок. Нужны только для
// демонстрации к заданию 10.1.4: показывают, что происходит без них.
void enqueue_unchecked(Queue& queue, int x);
int dequeue_unchecked(Queue& queue);

}  // namespace sem9
