#pragma once

#include <string>
#include <stdexcept>
#include <cctype>
#include <unordered_set>

int DifferentWordsCount(const std::string& string) {
    std::unordered_set<std::string> words;
    size_t i = 0;
    std::string cur_word = "";
    while (i < string.size()) {
        if (isalpha(string[i])) {
            cur_word += tolower(string[i]);
        } else {
            if (cur_word.size() >= 1) {
                words.insert(cur_word);
            }
            cur_word = "";
        }
        i++;
    }
    if (cur_word.size() >= 1) {
        words.insert(cur_word);
    }
    return words.size();
}
