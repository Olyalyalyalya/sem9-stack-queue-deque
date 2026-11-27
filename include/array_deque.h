#pragma once

#include "ring_buffer.h"
#include "status.h"

namespace sem9 {

// Дек (очередь с двусторонним доступом) - тот же кольцевой буфер.
using Deque = Ring;

// Все четыре операции выполняются за время O(1).
Status push_front(Deque& deque, int x);  // вставка в голову
Status push_back(Deque& deque, int x);   // вставка в хвост
Result pop_front(Deque& deque);          // удаление из головы
Result pop_back(Deque& deque);           // удаление из хвоста

}  // namespace sem9
