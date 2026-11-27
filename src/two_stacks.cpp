#include "two_stacks.h"

namespace sem9 {

Status two_stacks_init(TwoStacks& stacks, int length) {
    if (length < 2 || length > kMaxLength) {
        return Status::kBadSize;
    }
    stacks.a.assign(static_cast<std::size_t>(length) + 1, kEmptyCell);
    stacks.length = length;
    stacks.top1 = 0;
    stacks.top2 = length + 1;
    return Status::kOk;
}

bool two_stacks_full(const TwoStacks& stacks) {
    return stacks.top1 + 1 == stacks.top2;
}

int stack1_size(const TwoStacks& stacks) {
    return stacks.top1;
}

int stack2_size(const TwoStacks& stacks) {
    return stacks.length + 1 - stacks.top2;
}

bool stack1_contains(const TwoStacks& stacks, int index) {
    return index >= 1 && index <= stacks.top1;
}

bool stack2_contains(const TwoStacks& stacks, int index) {
    return index >= stacks.top2 && index <= stacks.length;
}

Status push1(TwoStacks& stacks, int x) {
    if (two_stacks_full(stacks)) {
        return Status::kOverflow;
    }
    stacks.top1 = stacks.top1 + 1;
    stacks.a[stacks.top1] = x;
    return Status::kOk;
}

Status push2(TwoStacks& stacks, int x) {
    if (two_stacks_full(stacks)) {
        return Status::kOverflow;
    }
    stacks.top2 = stacks.top2 - 1;
    stacks.a[stacks.top2] = x;
    return Status::kOk;
}

Result pop1(TwoStacks& stacks) {
    if (stacks.top1 == 0) {
        return {Status::kUnderflow, 0};
    }
    stacks.top1 = stacks.top1 - 1;
    return {Status::kOk, stacks.a[stacks.top1 + 1]};
}

Result pop2(TwoStacks& stacks) {
    if (stacks.top2 == stacks.length + 1) {
        return {Status::kUnderflow, 0};
    }
    stacks.top2 = stacks.top2 + 1;
    return {Status::kOk, stacks.a[stacks.top2 - 1]};
}

}  // namespace sem9
