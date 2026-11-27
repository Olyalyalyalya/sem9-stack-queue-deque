#pragma once

#include <iosfwd>
#include <string>

namespace sem9 {

// Текст меню программы.
std::string menu_text();

// Демонстрации к заданиям 10.1.1 - 10.1.5 (без ввода данных).
void demo_stack(std::ostream& out);         // 10.1.1: стек S[1..6]
void demo_two_stacks(std::ostream& out);    // 10.1.2: два стека в массиве
void demo_queue(std::ostream& out);         // 10.1.3: очередь Q[1..6]
void demo_queue_checks(std::ostream& out);  // 10.1.4: проверки очереди
void demo_deque(std::ostream& out);         // 10.1.5: дек

// Демонстрация задания с номером task (1..5); другие номера игнорируются.
void demo_task(int task, std::ostream& out);

// Демонстрации всех пяти заданий подряд.
void demo_all(std::ostream& out);

// Задание task в меню: демонстрация, затем (по желанию) свои операции.
// Возвращает false, если ввод закончился.
bool run_task(int task, std::istream& in, std::ostream& out);

// Главный цикл меню; завершается по пункту 0 или концу ввода.
void run_menu(std::istream& in, std::ostream& out);

}  // namespace sem9
