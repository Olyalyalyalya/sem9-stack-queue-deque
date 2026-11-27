#include "tasks.h"

#include <istream>
#include <optional>
#include <ostream>
#include <vector>

#include "array_deque.h"
#include "array_stack.h"
#include "input.h"
#include "ring_queue.h"
#include "two_stacks.h"
#include "view.h"

namespace sem9 {

namespace {

constexpr int kStackLength = 6;      // S[1..6] из задания 10.1.1
constexpr int kTwoStacksLength = 5;  // A[1..5]
constexpr int kQueueLength = 6;      // Q[1..6] из задания 10.1.3
constexpr int kCheckLength = 4;      // Q[1..4]: ошибки видны быстро
constexpr int kDequeLength = 4;      // D[1..4]

using Session = bool (*)(std::istream&, std::ostream&);

// ---------- общие помощники ----------

std::string arg(const std::string& prefix, int value) {
    return prefix + std::to_string(value) + ")";
}

// Печатает «вызов: результат» без перевода строки.
void report(std::ostream& out, const std::string& call, Status status) {
    out << call << ": " << status_text(status);
    if (status != Status::kOk) {
        out << ", без изменений";
    }
}

void report(std::ostream& out, const std::string& call, const Result& result) {
    if (result.status == Status::kOk) {
        out << call << ": вернул " << result.value;
    } else {
        report(out, call, result.status);
    }
}

// Сколько ошибок обнаружили демонстрации.
struct ErrorCount {
    int overflows = 0;
    int underflows = 0;
};

void count_status(ErrorCount& count, Status status) {
    if (status == Status::kOverflow) {
        ++count.overflows;
    } else if (status == Status::kUnderflow) {
        ++count.underflows;
    }
}

std::string join_values(const std::vector<int>& values) {
    if (values.empty()) {
        return "(пусто)";
    }
    std::string text;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            text += " ";
        }
        text += std::to_string(values[i]);
    }
    return text;
}

// Элементы кольцевого буфера от головы к хвосту.
std::vector<int> ring_values(const Ring& ring) {
    std::vector<int> values;
    int index = ring.head;
    for (int k = 0; k < ring_size(ring); ++k) {
        values.push_back(ring.cells[index]);
        index = ring_next(ring, index);
    }
    return values;
}

// Выполняет команды цикла ввода до команды end. false - конец ввода.
template <typename Apply>
bool command_loop(std::istream& in, std::ostream& out,
                  std::vector<CommandSpec> specs, Apply apply) {
    specs.push_back({"end", false});
    out << "Вводите по одной операции (end - закончить).\n";
    while (true) {
        const std::optional<Command> command = read_command(in, out, specs);
        if (!command) {
            return false;
        }
        if (command->name == "end") {
            return true;
        }
        apply(*command);
    }
}

// После демонстрации предлагает ввести свои операции.
bool offer_session(std::istream& in, std::ostream& out, Session session) {
    const std::optional<int> answer = read_int(
        in, out, "Выполнить свои операции? (1 - да, 0 - нет): ", 0, 1);
    if (!answer) {
        return false;
    }
    return *answer == 0 ? true : session(in, out);
}

// ---------- задание 10.1.1: стек ----------

Stack make_stack(int length) {
    Stack stack;
    stack_init(stack, length);
    return stack;
}

void print_stack(std::ostream& out, const Stack& stack) {
    print_array(out, "S", stack.s, stack.length,
                [&stack](int i) { return stack_contains(stack, i); },
                {{"top", stack.top}});
}

std::vector<int> stack_values(const Stack& stack) {
    return std::vector<int>(stack.s.begin() + 1,
                            stack.s.begin() + 1 + stack.top);
}

void apply_stack(std::ostream& out, Stack& stack, const Command& command) {
    if (command.name == "push") {
        report(out, arg("PUSH(S, ", command.value), push(stack, command.value));
    } else {
        report(out, "POP(S)", pop(stack));
    }
    out << "; элементов в стеке: " << stack.top << "\n";
    print_stack(out, stack);
    out << "\n";
}

std::vector<CommandSpec> stack_commands() {
    return {{"push", true}, {"pop", false}};
}

bool session_stack(std::istream& in, std::ostream& out) {
    const std::optional<int> length = read_int(
        in, out, "Введите размер массива S (целое число от 1 до 12): ", 1,
        kMaxLength);
    if (!length) {
        return false;
    }
    Stack stack = make_stack(*length);
    out << "Начальное состояние: стек пуст\n";
    print_stack(out, stack);
    out << "\n";
    return command_loop(in, out, stack_commands(), [&](const Command& c) {
        apply_stack(out, stack, c);
    });
}

// ---------- задание 10.1.2: два стека в одном массиве ----------

TwoStacks make_two_stacks(int length) {
    TwoStacks stacks;
    two_stacks_init(stacks, length);
    return stacks;
}

void print_two_stacks(std::ostream& out, const TwoStacks& stacks) {
    print_array(out, "A", stacks.a, stacks.length,
                [&stacks](int i) {
                    return stack1_contains(stacks, i) ||
                           stack2_contains(stacks, i);
                },
                {{"top1", stacks.top1}, {"top2", stacks.top2}});
}

void apply_two_stacks(std::ostream& out, TwoStacks& stacks,
                      const Command& command) {
    if (command.name == "push1") {
        report(out, arg("PUSH1(A, ", command.value),
               push1(stacks, command.value));
    } else if (command.name == "push2") {
        report(out, arg("PUSH2(A, ", command.value),
               push2(stacks, command.value));
    } else if (command.name == "pop1") {
        report(out, "POP1(A)", pop1(stacks));
    } else {
        report(out, "POP2(A)", pop2(stacks));
    }
    out << "; в стеке 1: " << stack1_size(stacks)
        << ", в стеке 2: " << stack2_size(stacks) << "\n";
    print_two_stacks(out, stacks);
    out << "\n";
}

std::vector<CommandSpec> two_stacks_commands() {
    return {{"push1", true}, {"push2", true}, {"pop1", false}, {"pop2", false}};
}

bool session_two_stacks(std::istream& in, std::ostream& out) {
    const std::optional<int> length = read_int(
        in, out, "Введите размер массива A (целое число от 2 до 12): ", 2,
        kMaxLength);
    if (!length) {
        return false;
    }
    TwoStacks stacks = make_two_stacks(*length);
    out << "Начальное состояние: оба стека пусты\n";
    print_two_stacks(out, stacks);
    out << "\n";
    return command_loop(in, out, two_stacks_commands(),
                        [&](const Command& c) {
                            apply_two_stacks(out, stacks, c);
                        });
}

// ---------- задания 10.1.3 и 10.1.4: очередь ----------

Queue make_queue(int length) {
    Queue queue;
    ring_init(queue, length);
    return queue;
}

void print_ring(std::ostream& out, const std::string& label, const Ring& ring) {
    print_array(out, label, ring.cells, ring.length,
                [&ring](int i) { return ring_contains(ring, i); },
                {{"head", ring.head}, {"tail", ring.tail}});
}

Status apply_queue(std::ostream& out, Queue& queue, const Command& command) {
    Status status = Status::kOk;
    if (command.name == "enqueue") {
        status = enqueue(queue, command.value);
        report(out, arg("ENQUEUE(Q, ", command.value), status);
    } else {
        const Result result = dequeue(queue);
        status = result.status;
        report(out, "DEQUEUE(Q)", result);
    }
    out << "; элементов в очереди: " << ring_size(queue) << "\n";
    print_ring(out, "Q", queue);
    out << "\n";
    return status;
}

std::vector<CommandSpec> queue_commands() {
    return {{"enqueue", true}, {"dequeue", false}};
}

bool session_queue(std::istream& in, std::ostream& out) {
    const std::optional<int> length = read_int(
        in, out, "Введите размер массива Q (целое число от 2 до 12): ", 2,
        kMaxLength);
    if (!length) {
        return false;
    }
    Queue queue = make_queue(*length);
    out << "Начальное состояние: очередь пуста (в массиве из " << *length
        << " ячеек помещается не больше " << *length - 1 << " элементов)\n";
    print_ring(out, "Q", queue);
    out << "\n";
    return command_loop(in, out, queue_commands(), [&](const Command& c) {
        apply_queue(out, queue, c);
    });
}

// Что происходит с исходными ENQUEUE и DEQUEUE, если не проверять
// переполнение и опустошение.
void show_unchecked(std::ostream& out) {
    out << "1) Исходные процедуры из учебника без проверок:\n";
    Queue queue = make_queue(kCheckLength);
    for (int x = 1; x <= kCheckLength; ++x) {
        enqueue_unchecked(queue, x);
    }
    out << "   ENQUEUE(Q, 1), ..., ENQUEUE(Q, " << kCheckLength
        << ") дают head = " << queue.head << ", tail = " << queue.tail
        << ": очередь\n   считается пустой, все " << kCheckLength
        << " значения потеряны, переполнение не замечено.\n";

    queue = make_queue(kCheckLength);
    enqueue_unchecked(queue, 7);
    const int first = dequeue_unchecked(queue);
    dequeue_unchecked(queue);
    out << "   Новая очередь: ENQUEUE(Q, 7), DEQUEUE(Q) вернул " << first
        << ", затем DEQUEUE(Q) на\n   пустой очереди прочитал ячейку, в "
           "которую ничего не записывали.\n   Теперь head = "
        << queue.head << ", tail = " << queue.tail
        << ", число элементов по формуле: " << ring_size(queue)
        << ", хотя очередь пуста.\n\n";
}

// ---------- задание 10.1.5: дек ----------

Deque make_deque(int length) {
    Deque deque;
    ring_init(deque, length);
    return deque;
}

Status apply_deque(std::ostream& out, Deque& deque, const Command& command) {
    Status status = Status::kOk;
    if (command.name == "push_front") {
        status = push_front(deque, command.value);
        report(out, arg("PUSH-FRONT(D, ", command.value), status);
    } else if (command.name == "push_back") {
        status = push_back(deque, command.value);
        report(out, arg("PUSH-BACK(D, ", command.value), status);
    } else if (command.name == "pop_front") {
        const Result result = pop_front(deque);
        status = result.status;
        report(out, "POP-FRONT(D)", result);
    } else {
        const Result result = pop_back(deque);
        status = result.status;
        report(out, "POP-BACK(D)", result);
    }
    out << "; элементов в деке: " << ring_size(deque) << "\n";
    print_ring(out, "D", deque);
    out << "\n";
    return status;
}

std::vector<CommandSpec> deque_commands() {
    return {{"push_front", true},
            {"push_back", true},
            {"pop_front", false},
            {"pop_back", false}};
}

bool session_deque(std::istream& in, std::ostream& out) {
    const std::optional<int> length = read_int(
        in, out, "Введите размер массива D (целое число от 2 до 12): ", 2,
        kMaxLength);
    if (!length) {
        return false;
    }
    Deque deque = make_deque(*length);
    out << "Начальное состояние: дек пуст (в массиве из " << *length
        << " ячеек помещается не больше " << *length - 1 << " элементов)\n";
    print_ring(out, "D", deque);
    out << "\n";
    return command_loop(in, out, deque_commands(), [&](const Command& c) {
        apply_deque(out, deque, c);
    });
}

}  // namespace

std::string menu_text() {
    return "1 - Стек: PUSH и POP (10.1.1)\n"
           "2 - Два стека в одном массиве (10.1.2)\n"
           "3 - Очередь: ENQUEUE и DEQUEUE (10.1.3)\n"
           "4 - Очередь с проверкой переполнения и опустошения (10.1.4)\n"
           "5 - Дек: вставка и удаление с обоих концов (10.1.5)\n"
           "0 - Выход\n";
}

void demo_stack(std::ostream& out) {
    out << "--- Задание 10.1.1. Стек S[1..6] ---\n"
           "Последовательность операций:\n"
           "  PUSH(S, 4), PUSH(S, 1), PUSH(S, 3), POP(S), PUSH(S, 8), "
           "POP(S)\n";
    print_legend(out);
    out << "\n";
    Stack stack = make_stack(kStackLength);
    out << "Начальное состояние: стек пуст\n";
    print_stack(out, stack);
    out << "\n";
    const std::vector<Command> script = {{"push", 4}, {"push", 1}, {"push", 3},
                                         {"pop", 0},  {"push", 8}, {"pop", 0}};
    for (const Command& command : script) {
        apply_stack(out, stack, command);
    }
    out << "Итог: в стеке (от дна к вершине): "
        << join_values(stack_values(stack)) << "\n";
}

void demo_two_stacks(std::ostream& out) {
    out << "--- Задание 10.1.2. Два стека в одном массиве A[1..5] ---\n"
           "Стек 1 растёт слева направо, стек 2 - справа налево.\n";
    print_legend(out);
    out << "\n";
    TwoStacks stacks = make_two_stacks(kTwoStacksLength);
    out << "Начальное состояние: оба стека пусты\n";
    print_two_stacks(out, stacks);
    out << "\n";
    const std::vector<Command> script = {
        {"push1", 1}, {"push1", 2}, {"push2", 9}, {"push2", 8},
        {"push1", 3}, {"push2", 7}, {"pop1", 0},  {"push2", 7}};
    for (const Command& command : script) {
        apply_two_stacks(out, stacks, command);
    }
    std::vector<int> second;
    for (int i = stacks.length; i >= stacks.top2; --i) {
        second.push_back(stacks.a[i]);
    }
    out << "Итог: стек 1 (от дна к вершине): "
        << join_values(std::vector<int>(stacks.a.begin() + 1,
                                        stacks.a.begin() + 1 + stacks.top1))
        << "; стек 2: " << join_values(second) << "; занято "
        << stack1_size(stacks) + stack2_size(stacks) << " из "
        << stacks.length << " ячеек\n";
}

void demo_queue(std::ostream& out) {
    out << "--- Задание 10.1.3. Очередь Q[1..6] ---\n"
           "Последовательность операций:\n"
           "  ENQUEUE(Q, 4), ENQUEUE(Q, 1), ENQUEUE(Q, 3), DEQUEUE(Q), "
           "ENQUEUE(Q, 8), DEQUEUE(Q)\n";
    print_legend(out);
    out << "\n";
    Queue queue = make_queue(kQueueLength);
    out << "Начальное состояние: очередь пуста\n";
    print_ring(out, "Q", queue);
    out << "\n";
    const std::vector<Command> script = {
        {"enqueue", 4}, {"enqueue", 1}, {"enqueue", 3},
        {"dequeue", 0}, {"enqueue", 8}, {"dequeue", 0}};
    for (const Command& command : script) {
        apply_queue(out, queue, command);
    }
    out << "Итог: в очереди (от головы к хвосту): "
        << join_values(ring_values(queue)) << "\n";
}

void demo_queue_checks(std::ostream& out) {
    out << "--- Задание 10.1.4. Очередь Q[1..4]: переполнение и опустошение "
           "---\n";
    show_unchecked(out);
    out << "2) Процедуры с проверками (в массиве из 4 ячеек помещается не "
           "больше 3 элементов):\n";
    print_legend(out);
    out << "\n";
    Queue queue = make_queue(kCheckLength);
    print_ring(out, "Q", queue);
    out << "\n";
    const std::vector<Command> script = {
        {"enqueue", 1}, {"enqueue", 2}, {"enqueue", 3}, {"enqueue", 4},
        {"dequeue", 0}, {"enqueue", 5}, {"dequeue", 0}, {"dequeue", 0},
        {"dequeue", 0}, {"dequeue", 0}};
    ErrorCount errors;
    for (const Command& command : script) {
        count_status(errors, apply_queue(out, queue, command));
    }
    out << "Итог: переполнений - " << errors.overflows << ", опустошений - "
        << errors.underflows
        << "; в очереди: " << join_values(ring_values(queue)) << "\n";
}

void demo_deque(std::ostream& out) {
    out << "--- Задание 10.1.5. Дек D[1..4] ---\n"
           "Четыре операции: PUSH-FRONT, PUSH-BACK, POP-FRONT, POP-BACK.\n";
    print_legend(out);
    out << "\n";
    Deque deque = make_deque(kDequeLength);
    out << "Начальное состояние: дек пуст\n";
    print_ring(out, "D", deque);
    out << "\n";
    const std::vector<Command> script = {
        {"push_back", 1},  {"push_back", 2},  {"push_front", 3},
        {"push_front", 4}, {"push_back", 5},  {"pop_back", 0},
        {"pop_front", 0},  {"pop_front", 0},  {"pop_front", 0},
        {"pop_back", 0}};
    ErrorCount errors;
    for (const Command& command : script) {
        count_status(errors, apply_deque(out, deque, command));
    }
    out << "Итог: переполнений - " << errors.overflows << ", опустошений - "
        << errors.underflows
        << "; в деке: " << join_values(ring_values(deque)) << "\n";
}

void demo_task(int task, std::ostream& out) {
    switch (task) {
        case 1:
            demo_stack(out);
            break;
        case 2:
            demo_two_stacks(out);
            break;
        case 3:
            demo_queue(out);
            break;
        case 4:
            demo_queue_checks(out);
            break;
        case 5:
            demo_deque(out);
            break;
        default:
            break;
    }
}

void demo_all(std::ostream& out) {
    for (int task = 1; task <= 5; ++task) {
        demo_task(task, out);
        if (task < 5) {
            out << "\n";
        }
    }
}

bool run_task(int task, std::istream& in, std::ostream& out) {
    demo_task(task, out);
    out << "\n";
    switch (task) {
        case 1:
            return offer_session(in, out, session_stack);
        case 2:
            return offer_session(in, out, session_two_stacks);
        case 3:
        case 4:
            return offer_session(in, out, session_queue);
        case 5:
            return offer_session(in, out, session_deque);
        default:
            return true;
    }
}

void run_menu(std::istream& in, std::ostream& out) {
    out << "=== Семинар 9. Стеки, очереди и деки на массивах ===\n";
    while (true) {
        out << "\n" << menu_text();
        const std::optional<int> choice = read_int(
            in, out, "Выберите пункт меню (целое число от 0 до 5): ", 0, 5);
        if (!choice) {
            out << "\n";
            break;
        }
        if (*choice == 0) {
            break;
        }
        if (!run_task(*choice, in, out)) {
            out << "\n";
            break;
        }
    }
    out << "Программа завершена.\n";
}

}  // namespace sem9
