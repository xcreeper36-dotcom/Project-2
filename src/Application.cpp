#include "Application.hpp"
#include "Config.hpp"
#include "Order.hpp"
#include "Visualize.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
int application(int argc, char** argv) {
    try {
        constexpr int arguments = 3;
        if (argc != arguments) throw std::runtime_error("Usage: graph config.csv stage");
        auto config = Config::read(argv[1]);
        Text stage = argv[2];
        if (stage == "1") config.print();
        else if (stage == "2") {
            for (const auto& [name, version] : dependencies(config, config.get("package"), config.get("version")))
                std::cout << name << "@" << version << '\n';
        } else if (stage == "3") Graph(config).print();
        else if (stage == "4") printOrder(Graph(config));
        else if (stage == "5") visualize(Graph(config), config.get("output"));
        else throw std::runtime_error("Unsupported stage");
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
