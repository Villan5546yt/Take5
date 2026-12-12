#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Chart {
    std::string stepstype;
    std::string description;
    std::string meter;
    std::string notes;
};

static std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const auto first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const auto last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: take5 <file.ssc>\n";
        return 1;
    }

    std::ifstream file(argv[1], std::ios::binary);
    if (!file) {
        std::cerr << "Could not open: " << argv[1] << '\n';
        return 1;
    }

    const std::string input(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    std::string title;
    std::vector<Chart> charts;
    Chart* current = nullptr;

    std::size_t pos = 0;
    while ((pos = input.find('#', pos)) != std::string::npos) {
        const auto colon = input.find(':', pos + 1);
        if (colon == std::string::npos) break;

        const auto semicolon = input.find(';', colon + 1);
        if (semicolon == std::string::npos) break;

        const std::string key = trim(input.substr(pos + 1, colon - pos - 1));
        const std::string value = trim(input.substr(colon + 1, semicolon - colon - 1));

        if (key == "TITLE") {
            title = value;
        } else if (key == "NOTEDATA") {
            charts.emplace_back();
            current = &charts.back();
        } else if (current != nullptr) {
            if (key == "STEPSTYPE") current->stepstype = value;
            if (key == "DESCRIPTION") current->description = value;
            if (key == "METER") current->meter = value;
            if (key == "NOTES") current->notes = value;
        }

        pos = semicolon + 1;
    }

    std::cout << "Title: " << (title.empty() ? "(untitled)" : title) << "\n";
    std::cout << "Charts: " << charts.size() << "\n";

    for (std::size_t i = 0; i < charts.size(); ++i) {
        const Chart& chart = charts[i];
        std::cout << "\nChart " << (i + 1) << '\n'
                  << "  Type: " << chart.stepstype << '\n'
                  << "  Description: " << chart.description << '\n'
                  << "  Meter: " << chart.meter << '\n'
                  << "  Note data characters: " << chart.notes.size() << '\n';
    }

    return 0;
}
