// Проверочные сценарии семинара 9: типичные, граничные и некорректные
// данные, разбор ввода, параметры командной строки и диалог меню.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "array_deque.h"
#include "array_stack.h"
#include "cli.h"
#include "input.h"
#include "ring_queue.h"
#include "tasks.h"
#include "two_stacks.h"

namespace {

using namespace sem9;

int failed = 0;

void check(const std::string& name, bool ok) {
    std::cout << (ok ? "[OK] " : "[ОШИБКА] ") << name << "\n";
    if (!ok) {
        ++failed;
    }
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

Stack make_stack(int length) {
    Stack stack;
    stack_init(stack, length);
    return stack;
}

TwoStacks make_two_stacks(int length) {
    TwoStacks stacks;
    two_stacks_init(stacks, length);
    return stacks;
}

Ring make_ring(int length) {
    Ring ring;
    ring_init(ring, length);
    return ring;
}

std::string run_menu_with(const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    run_menu(in, out);
    return out.str();
}

// ---------- 1. Типичные сценарии ----------

void test_typical() {
    Stack s = make_stack(6);
    push(s, 4);
    push(s, 1);
    push(s, 3);
    const Result first = pop(s);
    push(s, 8);
    const Result second = pop(s);
    check("10.1.1: PUSH 4,1,3, POP, PUSH 8, POP -> в стеке 4 1, top = 2",
          first.value == 3 && second.value == 8 && s.top == 2 &&
              s.s[1] == 4 && s.s[2] == 1);

    TwoStacks t = make_two_stacks(5);
    push1(t, 1);
    push1(t, 2);
    push2(t, 9);
    push2(t, 8);
    push1(t, 3);
    pop1(t);
    push2(t, 7);
    check("10.1.2: два стека в A[1..5]: A = {1,2,7,8,9}, занято 5 из 5",
          t.a[1] == 1 && t.a[2] == 2 && t.a[3] == 7 && t.a[4] == 8 &&
              t.a[5] == 9 && two_stacks_full(t));

    Queue q = make_ring(6);
    enqueue(q, 4);
    enqueue(q, 1);
    enqueue(q, 3);
    const Result d1 = dequeue(q);
    enqueue(q, 8);
    const Result d2 = dequeue(q);
    check("10.1.3: ENQUEUE 4,1,3, DEQUEUE, ENQUEUE 8, DEQUEUE -> 3 8",
          d1.value == 4 && d2.value == 1 && q.head == 3 && q.tail == 5 &&
              ring_size(q) == 2 && q.cells[3] == 3 && q.cells[4] == 8);

    Deque d = make_ring(6);
    push_back(d, 1);
    push_back(d, 2);
    push_front(d, 3);
    check("10.1.5: PUSH-BACK 1, 2 и PUSH-FRONT 3 -> порядок 3 1 2",
          d.cells[d.head] == 3 && ring_size(d) == 3 && d.head == 6);
    const Result back = pop_back(d);
    const Result front = pop_front(d);
    check("10.1.5: POP-BACK вернул 2, POP-FRONT вернул 3",
          back.value == 2 && front.value == 3 && ring_size(d) == 1);
}

// ---------- 2. Граничные случаи ----------

void test_boundary() {
    Stack s = make_stack(6);
    for (int x = 1; x <= 6; ++x) {
        push(s, x);
    }
    const Status over = push(s, 7);
    check("стек S[1..6]: 7-й PUSH -> переполнение, top остался 6",
          over == Status::kOverflow && s.top == 6 && stack_full(s));

    Stack one = make_stack(1);
    const bool ok = push(one, 5) == Status::kOk && pop(one).value == 5;
    check("стек из одной ячейки: PUSH и POP работают", ok && stack_empty(one));

    TwoStacks t = make_two_stacks(4);
    push1(t, 1);
    push1(t, 2);
    push2(t, 3);
    push2(t, 4);
    check("два стека: при суммарно n элементах оба PUSH -> переполнение",
          push1(t, 5) == Status::kOverflow &&
              push2(t, 5) == Status::kOverflow);

    TwoStacks all = make_two_stacks(5);
    bool filled = true;
    for (int x = 1; x <= 5; ++x) {
        filled = filled && push2(all, x) == Status::kOk;
    }
    check("два стека: один стек может занять все n ячеек",
          filled && stack2_size(all) == 5 &&
              push2(all, 6) == Status::kOverflow);

    Queue q = make_ring(6);
    int stored = 0;
    while (enqueue(q, stored + 1) == Status::kOk) {
        ++stored;
    }
    check("очередь Q[1..6]: вмещает 5 элементов, 6-й -> переполнение",
          stored == 5 && ring_full(q));

    Queue tiny = make_ring(2);
    check("очередь из 2 ячеек: вмещает 1 элемент",
          enqueue(tiny, 1) == Status::kOk &&
              enqueue(tiny, 2) == Status::kOverflow);

    Queue wrap = make_ring(4);
    enqueue(wrap, 1);
    enqueue(wrap, 2);
    enqueue(wrap, 3);
    dequeue(wrap);
    enqueue(wrap, 5);
    check("очередь: tail переходит с последней ячейки на первую",
          wrap.tail == 1 && wrap.cells[4] == 5 && ring_full(wrap));
}

// ---------- 3. Некорректные данные ----------

void test_invalid() {
    Stack s = make_stack(6);
    check("POP пустого стека -> опустошение",
          pop(s).status == Status::kUnderflow && s.top == 0);

    Queue q = make_ring(6);
    Deque d = make_ring(6);
    TwoStacks t = make_two_stacks(6);
    check("DEQUEUE, POP-FRONT, POP-BACK, POP1, POP2 пустых -> опустошение",
          dequeue(q).status == Status::kUnderflow &&
              pop_front(d).status == Status::kUnderflow &&
              pop_back(d).status == Status::kUnderflow &&
              pop1(t).status == Status::kUnderflow &&
              pop2(t).status == Status::kUnderflow);

    Stack bad_stack;
    Ring bad_ring;
    TwoStacks bad_two;
    check("недопустимые размеры массива -> kBadSize",
          stack_init(bad_stack, 0) == Status::kBadSize &&
              stack_init(bad_stack, 13) == Status::kBadSize &&
              ring_init(bad_ring, 1) == Status::kBadSize &&
              two_stacks_init(bad_two, 1) == Status::kBadSize);

    Queue raw = make_ring(4);
    for (int x = 1; x <= 4; ++x) {
        enqueue_unchecked(raw, x);
    }
    check("без проверок: 4 ENQUEUE в Q[1..4] дают head == tail (потеря данных)",
          raw.head == raw.tail && ring_empty(raw));
}

// ---------- 4. Разбор ввода ----------

void test_input() {
    check("parse_integer: \"abc\", \"\", \"-\", \"12x\", \"1.5\" отклонены",
          !parse_integer("abc") && !parse_integer("") &&
              !parse_integer("-") && !parse_integer("12x") &&
              !parse_integer("1.5"));
    check("parse_integer: \"+7\" -> 7, \"-5\" -> -5, \"  42 \" -> 42",
          parse_integer("+7") == 7 && parse_integer("-5") == -5 &&
              parse_integer("  42 ") == 42);
    const auto huge = parse_integer("99999999999999999999999999");
    check("parse_integer: очень длинное число не переполняется",
          huge && *huge > kMaxValue);

    const std::vector<CommandSpec> specs = {{"push", true}, {"pop", false}};
    std::string error;
    const auto ok1 = parse_command("push 5", specs, error);
    const auto ok2 = parse_command("  POP ", specs, error);
    check("parse_command: \"push 5\" и \"  POP \" приняты",
          ok1 && ok1->name == "push" && ok1->value == 5 && ok2 &&
              ok2->name == "pop");
    check("parse_command: \"push\", \"push x\", \"pop 3\", \"jump\", \"\" "
          "отклонены",
          !parse_command("push", specs, error) &&
              !parse_command("push x", specs, error) &&
              !parse_command("pop 3", specs, error) &&
              !parse_command("jump", specs, error) &&
              !parse_command("", specs, error));
    check("parse_command: \"push 1000000\" и \"push 1 2\" отклонены",
          !parse_command("push 1000000", specs, error) &&
              !parse_command("push 1 2", specs, error));

    std::istringstream in1("abc\n9\n3\n");
    std::ostringstream out1;
    const auto value = read_int(in1, out1, "n: ", 1, 5);
    check("read_int: \"abc\" и 9 отклонены, принято 3",
          value == 3 && contains(out1.str(), "нужно целое число") &&
              contains(out1.str(), "число должно быть от 1 до 5"));

    std::istringstream in2("");
    std::ostringstream out2;
    check("read_int и read_command: конец ввода -> nullopt, без зависания",
          !read_int(in2, out2, "n: ", 1, 5) &&
              !read_command(in2, out2, specs));
}

// ---------- 5. Параметры командной строки и диалог ----------

void test_cli_and_dialog() {
    std::string error;
    const auto none = parse_args({}, error);
    const auto task = parse_args({"--task", "3"}, error);
    const auto demo = parse_args({"--demo"}, error);
    check("параметры: без параметров, --task 3, --demo приняты",
          none && none->task == 0 && !none->demo_all && task &&
              task->task == 3 && demo && demo->demo_all);
    check("параметры: --task abc, 0, 6, без номера, --speed, "
          "--demo --task 1 отклонены",
          !parse_args({"--task", "abc"}, error) &&
              !parse_args({"--task", "0"}, error) &&
              !parse_args({"--task", "6"}, error) &&
              !parse_args({"--task"}, error) &&
              !parse_args({"--speed"}, error) &&
              !parse_args({"--demo", "--task", "1"}, error));

    const std::string dialog =
        run_menu_with("1\n1\n6\npush 5\npush 7\npop\nend\n0\n");
    check("диалог задания 1: push 5, push 7, pop -> POP(S) вернул 7",
          contains(dialog, "POP(S): вернул 7") &&
              contains(dialog, "Программа завершена."));

    const std::string bad =
        run_menu_with("abc\n4\n1\n2\nenqueue\nfoo\nenqueue 99999999\n"
                      "push 5\nenqueue 1\nend\n0\n");
    check("диалог задания 4: неверные команды не ломают сеанс",
          contains(bad, "после enqueue нужно указать целое число") &&
              contains(bad, "число должно быть от -999999 до 999999") &&
              contains(bad, "неизвестная команда \"push\"") &&
              contains(bad, "неизвестная команда \"foo\"") &&
              contains(bad, "ENQUEUE(Q, 1): успешно") &&
              contains(bad, "Программа завершена."));

    const std::string cut = run_menu_with("5\n1\n4\npush_front 3\n");
    check("диалог: конец ввода посреди сеанса -> программа завершается",
          contains(cut, "PUSH-FRONT(D, 3): успешно") &&
              contains(cut, "Программа завершена."));

    std::ostringstream demo1;
    std::ostringstream demo3;
    demo_stack(demo1);
    demo_queue(demo3);
    check("демонстрации 10.1.1 и 10.1.3: итоговые состояния 4 1 и 3 8",
          contains(demo1.str(), "Итог: в стеке (от дна к вершине): 4 1") &&
              contains(demo3.str(),
                       "Итог: в очереди (от головы к хвосту): 3 8"));
}

}  // namespace

int main() {
    std::cout << "=== Проверочные сценарии семинара 9 ===\n";
    test_typical();
    test_boundary();
    test_invalid();
    test_input();
    test_cli_and_dialog();
    if (failed == 0) {
        std::cout << "Все проверки пройдены\n";
        return 0;
    }
    std::cout << "Не пройдено проверок: " << failed << "\n";
    return 1;
}
