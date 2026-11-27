#pragma once

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace sem9 {

// Команда пользователя: имя и (если нужно) целое число.
struct Command {
    std::string name;
    int value = 0;
};

// Допустимая команда: имя и признак «после имени нужно число».
struct CommandSpec {
    std::string name;
    bool needs_value = false;
};

// Убирает пробелы, табуляции и переводы строк по краям.
std::string trim(const std::string& text);

// Разбирает целое число (знак и цифры, без других символов).
// Очень длинные числа не переполняются: возвращается большое значение,
// которое не пройдёт проверку диапазона. Не число - std::nullopt.
std::optional<long long> parse_integer(const std::string& text);

// Запрашивает целое число из [min_value, max_value] до тех пор, пока
// ввод не станет верным. Конец ввода - std::nullopt.
std::optional<int> read_int(std::istream& in, std::ostream& out,
                            const std::string& prompt, int min_value,
                            int max_value);

// Разбирает строку вида «push 5» или «pop». При ошибке возвращает
// std::nullopt и записывает причину в error (без точки в конце).
std::optional<Command> parse_command(const std::string& line,
                                     const std::vector<CommandSpec>& specs,
                                     std::string& error);

// Приглашение со списком команд: «Операция (push X / pop / end): ».
std::string commands_prompt(const std::vector<CommandSpec>& specs);

// Запрашивает команду до тех пор, пока ввод не станет верным.
// Конец ввода - std::nullopt.
std::optional<Command> read_command(std::istream& in, std::ostream& out,
                                    const std::vector<CommandSpec>& specs);

}  // namespace sem9
