#pragma once

#include <optional>
#include <string>
#include <vector>

namespace sem9 {

// Параметры командной строки.
struct Options {
    bool demo_all = false;  // --demo: демонстрации всех заданий
    int task = 0;           // --task K: демонстрация задания K (0 - нет)
};

// Разбирает параметры (без имени программы). При ошибке возвращает
// std::nullopt и записывает причину в error (без точки в конце).
std::optional<Options> parse_args(const std::vector<std::string>& args,
                                  std::string& error);

// Справка по параметрам.
std::string usage_text();

}  // namespace sem9
