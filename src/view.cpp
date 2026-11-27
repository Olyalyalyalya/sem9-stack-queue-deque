#include "view.h"

#include <algorithm>
#include <ostream>

#include "status.h"

namespace sem9 {

namespace {

constexpr std::size_t kLabelWidth = 6;  // ширина подписи слева от массива

std::string cell_text(int value, bool in_structure) {
    if (value == kEmptyCell) {
        return ".";
    }
    const std::string digits = std::to_string(value);
    return in_structure ? "[" + digits + "]" : "(" + digits + ")";
}

std::string center(const std::string& text, std::size_t width) {
    if (text.size() >= width) {
        return text;
    }
    const std::size_t left = (width - text.size()) / 2;
    return std::string(left, ' ') + text +
           std::string(width - text.size() - left, ' ');
}

std::string pad_right(const std::string& text, std::size_t width) {
    return text.size() >= width ? text
                                : text + std::string(width - text.size(), ' ');
}

std::string rtrim(std::string text) {
    while (!text.empty() && text.back() == ' ') {
        text.pop_back();
    }
    return text;
}

}  // namespace

void print_array(std::ostream& out, const std::string& label,
                 const std::vector<int>& cells, int length,
                 const std::function<bool(int)>& in_structure,
                 const std::vector<Pointer>& pointers) {
    std::vector<std::string> texts;
    std::size_t width = 3;
    for (int i = 1; i <= length; ++i) {
        texts.push_back(cell_text(cells[i], in_structure(i)));
        width = std::max(width, texts.back().size());
    }

    std::string line(kLabelWidth, ' ');
    for (int i = 1; i <= length; ++i) {
        line += center(std::to_string(i), width) + " ";
    }
    out << rtrim(line) << "\n";

    line = pad_right(label, kLabelWidth);
    for (int i = 1; i <= length; ++i) {
        line += center(texts[i - 1], width) + " ";
    }
    out << rtrim(line) << "\n";

    for (const Pointer& pointer : pointers) {
        line = pad_right(pointer.name, kLabelWidth);
        for (int i = 1; i <= length; ++i) {
            line += center(i == pointer.index ? "^" : " ", width) + " ";
        }
        line = rtrim(line);
        if (pointer.index < 1 || pointer.index > length) {
            line += "  = " + std::to_string(pointer.index);
        }
        out << line << "\n";
    }
}

void print_legend(std::ostream& out) {
    out << "Обозначения: [x] - элемент структуры, (x) - значение осталось в "
           "массиве,\nно не принадлежит структуре, . - ячейка не "
           "использовалась.\n";
}

}  // namespace sem9
