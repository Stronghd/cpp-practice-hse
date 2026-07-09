#pragma once

#include <string>
#include <stdexcept>

std::string Rle(const std::string& input) {
    std::string out;
    size_t i = 0;
    while(i < input.size())
    {
        char letter = input[i];
        int cnt = 0;
        
        while(i < input.size() && input[i] == letter)
        {
            cnt++;
            i++;
        }
        out += letter;
        if (cnt > 1)
        {
            out += std::to_string(cnt);
        }
    }
    return out;
    
}
