#pragma once

#include <vector>

#include "status.h"

namespace sem9 {

// Стек в массиве S[1..length]. Ячейка с номером 0 не используется:
// нумерация совпадает с псевдокодом из учебника.
struct Stack {
    std::vector<int> s;
    int length = 0;
    int top = 0;  // номер ячейки вершины; 0 - стек пуст
};

// Создаёт пустой стек в массиве из length ячеек (1..kMaxLength).
Status stack_init(Stack& stack, int length);

bool stack_empty(const Stack& stack);
bool stack_full(const Stack& stack);

// Принадлежит ли ячейка с номером index стеку.
bool stack_contains(const Stack& stack, int index);

// PUSH(S, x): kOverflow, если стек заполнен.
Status push(Stack& stack, int x);

// POP(S): kUnderflow, если стек пуст.
Result pop(Stack& stack);

}  // namespace sem9
