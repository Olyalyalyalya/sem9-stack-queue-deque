#include "cli.h"

#include "input.h"

namespace sem9 {

namespace {

constexpr int kTaskCount = 5;

}  // namespace

std::optional<Options> parse_args(const std::vector<std::string>& args,
                                  std::string& error) {
    Options options;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string& arg = args[i];
        if (arg == "--demo") {
            options.demo_all = true;
        } else if (arg == "--task") {
            if (i + 1 >= args.size()) {
                error = "после --task нужно указать номер задания";
                return std::nullopt;
            }
            ++i;
            const std::optional<long long> value = parse_integer(args[i]);
            if (!value || *value < 1 || *value > kTaskCount) {
                error = "номер задания должен быть от 1 до " +
                        std::to_string(kTaskCount) + ", а введено: " +
                        args[i];
                return std::nullopt;
            }
            options.task = static_cast<int>(*value);
        } else {
            error = "неизвестный параметр " + arg;
            return std::nullopt;
        }
    }
    if (options.demo_all && options.task != 0) {
        error = "параметры --demo и --task нельзя указывать вместе";
        return std::nullopt;
    }
    return options;
}

std::string usage_text() {
    return "Использование: ./sem9 [--demo | --task 1..5]\n"
           "  без параметров   меню с вводом данных\n"
           "  --demo           демонстрации всех пяти заданий\n"
           "  --task K         демонстрация задания K (1..5)\n";
}

}  // namespace sem9
