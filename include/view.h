#pragma once

#include <functional>
#include <iosfwd>
#include <string>
#include <vector>

namespace sem9 {

// Указатель на ячейку массива: имя («top», «head», «tail») и номер.
struct Pointer {
    std::string name;
    int index = 0;
};

// Рисует массив в текстовом виде, как на рисунках 10.1 и 10.2 учебника:
//   [x] - элемент структуры, (x) - значение осталось в массиве, но уже
//   не принадлежит структуре, . - в ячейку ничего не записывали.
// cells - массив с нумерацией с 1 (ячейка 0 не показывается).
// Под массивом выводится по строке со стрелкой ^ на каждый указатель.
void print_array(std::ostream& out, const std::string& label,
                 const std::vector<int>& cells, int length,
                 const std::function<bool(int)>& in_structure,
                 const std::vector<Pointer>& pointers);

// Одна строка с расшифровкой обозначений.
void print_legend(std::ostream& out);

}  // namespace sem9
