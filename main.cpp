#include <cctype>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using Record = std::map<std::string, std::string>;
using Table = std::vector<Record>;

std::vector<std::string> split(const std::string& line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;

    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void showHelp() {
    std::cout << "\nAvailable commands:\n"
              << "  INSERT key=value [key=value ...]  Add a new record\n"
              << "  SELECT ALL                        Display all records\n"
              << "  HELP                              Show this help message\n"
              << "  QUIT                              Exit the program\n\n"
              << "Example:\n"
              << "  INSERT name=Asha age=21\n\n";
}

void insertRecord(Table& table, const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) {
        std::cout << "Error: INSERT needs at least one key=value pair.\n";
        return;
    }

    Record record;

    for (std::size_t i = 1; i < tokens.size(); ++i) {
        const std::size_t equalPosition = tokens[i].find('=');

        if (equalPosition == std::string::npos || equalPosition == 0 ||
            equalPosition == tokens[i].size() - 1) {
            std::cout << "Error: Invalid field '" << tokens[i]
                      << "'. Use key=value.\n";
            return;
        }

        const std::string key = tokens[i].substr(0, equalPosition);
        const std::string value = tokens[i].substr(equalPosition + 1);
        record[key] = value;
    }

    table.push_back(record);
    std::cout << "Record inserted successfully.\n";
}

void selectAll(const Table& table) {
    if (table.empty()) {
        std::cout << "The table is empty. Use INSERT to add a record.\n";
        return;
    }

    std::vector<std::string> columns;
    for (const auto& record : table) {
        for (const auto& field : record) {
            if (std::find(columns.begin(), columns.end(), field.first) == columns.end()) {
                columns.push_back(field.first);
            }
        }
    }
    std::sort(columns.begin(), columns.end());

    std::vector<std::size_t> widths(columns.size());
    for (std::size_t i = 0; i < columns.size(); ++i) {
        widths[i] = columns[i].size();
    }

    for (const auto& record : table) {
        for (std::size_t i = 0; i < columns.size(); ++i) {
            const auto found = record.find(columns[i]);
            if (found != record.end()) {
                widths[i] = std::max(widths[i], found->second.size());
            }
        }
    }

    auto printBorder = [&]() {
        std::cout << '+';
        for (const auto width : widths) {
            std::cout << std::string(width + 2, '-') << '+';
        }
        std::cout << '\n';
    };

    printBorder();
    std::cout << '|';
    for (std::size_t i = 0; i < columns.size(); ++i) {
        std::cout << ' ' << std::left << std::setw(static_cast<int>(widths[i]))
                  << columns[i] << " |";
    }
    std::cout << '\n';
    printBorder();

    for (const auto& record : table) {
        std::cout << '|';
        for (std::size_t i = 0; i < columns.size(); ++i) {
            const auto found = record.find(columns[i]);
            const std::string value = (found != record.end()) ? found->second : "";
            std::cout << ' ' << std::left << std::setw(static_cast<int>(widths[i]))
                      << value << " |";
        }
        std::cout << '\n';
    }
    printBorder();
    std::cout << table.size() << " record(s) found.\n";
}

int main() {
    Table table;
    std::string line;

    std::cout << "====================================\n"
              << "       DataVault - Mini Database     \n"
              << "====================================\n"
              << "Type HELP to see available commands.\n";

    while (true) {
        std::cout << "\ndatavault> ";
        if (!std::getline(std::cin, line)) {
            std::cout << "\nInput closed. Exiting DataVault.\n";
            break;
        }

        const auto tokens = split(line);
        if (tokens.empty()) {
            continue;
        }

        std::string command = tokens[0];
        std::transform(command.begin(), command.end(), command.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

        if (command == "INSERT") {
            insertRecord(table, tokens);
        } else if (command == "SELECT") {
            if (tokens.size() == 2) {
                std::string target = tokens[1];
                std::transform(target.begin(), target.end(), target.begin(),
                               [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
                if (target == "ALL") {
                    selectAll(table);
                } else {
                    std::cout << "Error: Unknown SELECT option. Try SELECT ALL.\n";
                }
            } else {
                std::cout << "Error: Usage is SELECT ALL.\n";
            }
        } else if (command == "HELP") {
            if (tokens.size() != 1) {
                std::cout << "Error: HELP does not take extra arguments.\n";
            } else {
                showHelp();
            }
        } else if (command == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << "Error: QUIT does not take extra arguments.\n";
            } else {
                std::cout << "Goodbye! DataVault closed.\n";
                break;
            }
        } else {
            std::cout << "Error: Unknown command '" << tokens[0]
                      << "'. Type HELP for available commands.\n";
        }
    }

    return 0;
}
