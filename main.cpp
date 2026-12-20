#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <cctype>

int main() {
    std::ifstream input("input.txt");
    if (!input) {
        std::cout << "Cannot open input.txt" << std::endl;
        return 1;
    }

    std::map<std::string, int> words;
    std::string word;
    char ch;

    while (input.get(ch)) {
        if (std::isalpha((unsigned char)ch)) {
            word += std::tolower((unsigned char)ch);
        } else if (!word.empty()) {
            words[word]++;
            word.clear();
        }
    }

    if (!word.empty()) {
        words[word]++;
    }

    std::ofstream output("output.txt");
    if (!output) {
        std::cout << "Cannot open output.txt" << std::endl;
        return 1;
    }

    if (words.empty()) {
        std::cout << "No words found" << std::endl;
        output << "No words found" << std::endl;
        return 0;
    }

    std::string mostUsed;
    int maxCount = 0;

    for (const auto& item : words) {
        std::cout << item.first << " - " << item.second << std::endl;
        output << item.first << " - " << item.second << std::endl;

        if (item.second > maxCount) {
            maxCount = item.second;
            mostUsed = item.first;
        }
    }

    std::cout << "Most frequent word: " << mostUsed << " - " << maxCount << std::endl;
    output << "Most frequent word: " << mostUsed << " - " << maxCount << std::endl;

    return 0;
}
