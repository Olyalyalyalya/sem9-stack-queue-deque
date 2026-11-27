#pragma once

#include <vector>

#include "status.h"

namespace sem9 {

// Два стека в одном массиве A[1..length]. Первый стек растёт от левого
// края вправо, второй - от правого края влево. Переполнение наступает,
// только когда суммарное число элементов достигло length.
struct TwoStacks {
    std::vector<int> a;
    int length = 0;
    int top1 = 0;  // вершина первого стека; 0 - стек пуст
    int top2 = 1;  // вершина второго стека; length + 1 - стек пуст
};

// Создаёт два пустых стека в массиве из length ячеек (2..kMaxLength).
Status two_stacks_init(TwoStacks& stacks, int length);

bool two_stacks_full(const TwoStacks& stacks);  // top1 + 1 == top2
int stack1_size(const TwoStacks& stacks);
int stack2_size(const TwoStacks& stacks);

// Принадлежит ли ячейка index первому / второму стеку.
bool stack1_contains(const TwoStacks& stacks, int index);
bool stack2_contains(const TwoStacks& stacks, int index);

Status push1(TwoStacks& stacks, int x);
Status push2(TwoStacks& stacks, int x);
Result pop1(TwoStacks& stacks);
Result pop2(TwoStacks& stacks);

}  // namespace sem9
