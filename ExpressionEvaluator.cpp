#include <iostream>
#include <stack>
#include <sstream>
#include <cctype>
#include <stdexcept>
#include <map>
using namespace std;

// One-word logic summary: Parsing

// Utility: Check if character is an operator
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Utility: Define operator precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Utility: Perform arithmetic operation
double applyOp(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) throw runtime_error("Division by zero");
            return a / b;
        default: throw runtime_error("Invalid operator");
    }
}

// Core: Evaluate infix expression using stacks
double evaluateExpression(const string& expr) {
    stack<double> values;
    stack<char> ops;
    istringstream input(expr);
    char token;

    while (input >> ws && input.peek() != EOF) {
        token = input.peek();

        if (isdigit(token) || token == '.') {
            double num;
            input >> num;
            values.push(num);
        } else if (token == '(') {
            ops.push(input.get());
        } else if (token == ')') {
            input.get();
            while (!ops.empty() && ops.top() != '(') {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(a, b, op));
            }
            if (!ops.empty()) ops.pop(); // Remove '('
        } else if (isOperator(token)) {
            char currOp = input.get();
            while (!ops.empty() && precedence(ops.top()) >= precedence(currOp)) {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(applyOp(a, b, op));
            }
            ops.push(currOp);
        } else {
            throw runtime_error(string("Invalid character: ") + token);
        }
    }

    // Final reduction
    while (!ops.empty()) {
        double b = values.top(); values.pop();
        double a = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(applyOp(a, b, op));
    }

    return values.top();
}

// Entry point
int main() {
    cout << "=== Expression Evaluator ===" << endl;
    string input;

    while (true) {
        cout << "\nEnter expression (or 'exit' to quit): ";
        getline(cin, input);

        if (input == "exit") break;

        try {
            double result = evaluateExpression(input);
            cout << "Result: " << result << endl;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    cout << "\nGoodbye!" << endl;
    return 0;
}
