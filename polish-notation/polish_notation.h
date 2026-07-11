#pragma once

#include <string>
#include <stdexcept>
#include <stack>
#include <sstream>

int EvaluateExpression(const std::string& expression) {
    std::stringstream ss(expression);
    std::string cur;
    std::stack<int> a;
    while (ss >> cur) {
        if (cur == "+" || cur == "*" || cur == "-") {
            int num2 = a.top();
            a.pop();
            int num1 = a.top();
            a.pop();
            if (cur == "+") {
                a.push(num1 + num2);
            } else if (cur == "-") {
                a.push(num1 - num2);
            } else if (cur == "*") {
                a.push(num1 * num2);
            }
        } else {
            a.push(stoi(cur));
        }
    }
    return a.top();
}
