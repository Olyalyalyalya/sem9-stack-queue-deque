#include "array_stack.h"

namespace sem9 {

Status stack_init(Stack& stack, int length) {
    if (length < 1 || length > kMaxLength) {
        return Status::kBadSize;
    }
    stack.s.assign(static_cast<std::size_t>(length) + 1, kEmptyCell);
    stack.length = length;
    stack.top = 0;
    return Status::kOk;
}

bool stack_empty(const Stack& stack) {
    return stack.top == 0;
}

bool stack_full(const Stack& stack) {
    return stack.top == stack.length;
}

bool stack_contains(const Stack& stack, int index) {
    return index >= 1 && index <= stack.top;
}

Status push(Stack& stack, int x) {
    if (stack_full(stack)) {
        return Status::kOverflow;
    }
    stack.top = stack.top + 1;
    stack.s[stack.top] = x;
    return Status::kOk;
}

Result pop(Stack& stack) {
    if (stack_empty(stack)) {
        return {Status::kUnderflow, 0};
    }
    stack.top = stack.top - 1;
    return {Status::kOk, stack.s[stack.top + 1]};
}

}  // namespace sem9
