#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "cli.h"
#include "tasks.h"

int main(int argc, char* argv[]) {
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) {
        args.push_back(argv[i]);
    }
    std::string error;
    const std::optional<sem9::Options> options =
        sem9::parse_args(args, error);
    if (!options) {
        std::cerr << "Ошибка: " << error << "\n" << sem9::usage_text();
        return 1;
    }
    if (options->demo_all) {
        sem9::demo_all(std::cout);
    } else if (options->task != 0) {
        sem9::demo_task(options->task, std::cout);
    } else {
        sem9::run_menu(std::cin, std::cout);
    }
    return 0;
}
