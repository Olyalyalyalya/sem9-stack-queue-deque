#pragma once

#include <limits>

namespace sem9 {

// Единый способ сообщать об ошибках структур данных: код результата.
// Исключения не используются, программа не падает ни на каких данных.
enum class Status {
    kOk,         // операция выполнена
    kOverflow,   // переполнение: свободного места нет
    kUnderflow,  // опустошение: нет элементов для извлечения
    kBadSize     // недопустимый размер массива
};

// Результат извлечения: статус и (при kOk) извлечённое значение.
struct Result {
    Status status = Status::kOk;
    int value = 0;
};

constexpr int kMaxLength = 12;     // наибольший размер массива структуры
constexpr int kMaxValue = 999999;  // допустимые значения: от -kMaxValue
                                   // до kMaxValue

// Значение ячейки, в которую ещё ничего не записывали.
constexpr int kEmptyCell = std::numeric_limits<int>::min();

// Текст результата операции для вывода пользователю.
const char* status_text(Status status);

}  // namespace sem9
