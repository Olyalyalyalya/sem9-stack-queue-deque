#include "input.h"

#include <istream>
#include <ostream>

#include "status.h"

namespace sem9 {

namespace {

// Число, после которого цифры больше не накапливаются (защита от
// переполнения long long при вводе очень длинных чисел).
constexpr long long kBigNumber = 100000000000000000LL;

bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

std::vector<std::string> split_words(const std::string& text) {
    std::vector<std::string> words;
    std::string word;
    for (char c : text) {
        if (is_space(c)) {
            if (!word.empty()) {
                words.push_back(word);
                word.clear();
            }
        } else {
            word += c;
        }
    }
    if (!word.empty()) {
        words.push_back(word);
    }
    return words;
}

std::string to_lower(std::string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return text;
}

}  // namespace

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && is_space(text[begin])) {
        ++begin;
    }
    while (end > begin && is_space(text[end - 1])) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::optional<long long> parse_integer(const std::string& text) {
    const std::string s = trim(text);
    if (s.empty()) {
        return std::nullopt;
    }
    std::size_t pos = 0;
    bool negative = false;
    if (s[0] == '-' || s[0] == '+') {
        negative = (s[0] == '-');
        pos = 1;
    }
    if (pos == s.size()) {
        return std::nullopt;
    }
    long long value = 0;
    for (; pos < s.size(); ++pos) {
        if (s[pos] < '0' || s[pos] > '9') {
            return std::nullopt;
        }
        if (value < kBigNumber) {
            value = value * 10 + (s[pos] - '0');
        }
    }
    return negative ? -value : value;
}

std::optional<int> read_int(std::istream& in, std::ostream& out,
                            const std::string& prompt, int min_value,
                            int max_value) {
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) {
            return std::nullopt;
        }
        const std::optional<long long> value = parse_integer(line);
        if (!value) {
            out << "Ошибка: нужно целое число, а введено: \"" << trim(line)
                << "\". Попробуйте ещё раз.\n";
        } else if (*value < min_value || *value > max_value) {
            out << "Ошибка: число должно быть от " << min_value << " до "
                << max_value << ". Попробуйте ещё раз.\n";
        } else {
            return static_cast<int>(*value);
        }
    }
}

std::optional<Command> parse_command(const std::string& line,
                                     const std::vector<CommandSpec>& specs,
                                     std::string& error) {
    const std::vector<std::string> words = split_words(line);
    if (words.empty()) {
        error = "введите команду";
        return std::nullopt;
    }
    const std::string name = to_lower(words[0]);
    const CommandSpec* spec = nullptr;
    for (const CommandSpec& candidate : specs) {
        if (candidate.name == name) {
            spec = &candidate;
        }
    }
    if (spec == nullptr) {
        error = "неизвестная команда \"" + words[0] + "\"";
        return std::nullopt;
    }
    Command command;
    command.name = name;
    if (!spec->needs_value) {
        if (words.size() > 1) {
            error = "команда " + name + " не принимает аргументов";
            return std::nullopt;
        }
        return command;
    }
    if (words.size() < 2) {
        error = "после " + name + " нужно указать целое число";
        return std::nullopt;
    }
    if (words.size() > 2) {
        error = "слишком много аргументов, нужно одно целое число";
        return std::nullopt;
    }
    const std::optional<long long> value = parse_integer(words[1]);
    if (!value) {
        error = "нужно целое число, а введено: \"" + words[1] + "\"";
        return std::nullopt;
    }
    if (*value < -kMaxValue || *value > kMaxValue) {
        error = "число должно быть от " + std::to_string(-kMaxValue) +
                " до " + std::to_string(kMaxValue);
        return std::nullopt;
    }
    command.value = static_cast<int>(*value);
    return command;
}

std::string commands_prompt(const std::vector<CommandSpec>& specs) {
    std::string text = "Операция (";
    for (std::size_t i = 0; i < specs.size(); ++i) {
        if (i > 0) {
            text += " / ";
        }
        text += specs[i].name;
        if (specs[i].needs_value) {
            text += " X";
        }
    }
    return text + "): ";
}

std::optional<Command> read_command(std::istream& in, std::ostream& out,
                                    const std::vector<CommandSpec>& specs) {
    std::string line;
    while (true) {
        out << commands_prompt(specs);
        if (!std::getline(in, line)) {
            return std::nullopt;
        }
        std::string error;
        const std::optional<Command> command =
            parse_command(line, specs, error);
        if (command) {
            return command;
        }
        out << "Ошибка: " << error << ". Попробуйте ещё раз.\n";
    }
}

}  // namespace sem9
