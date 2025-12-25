#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>

class RPNCalculator {
private:
    std::stack<double> stack;  // 存储操作数的栈

public:
    // 入栈操作
    void push(double value) {
        stack.push(value);
    }

    // 出栈操作（带错误处理）
    double pop() {
        if (stack.empty()) {
            throw std::runtime_error("错误：栈为空，无法弹出元素");
        }
        double top = stack.top();
        stack.pop();
        return top;
    }

    // 清空栈
    void clear() {
        while (!stack.empty()) {
            stack.pop();
        }
    }

    // 显示当前栈内容
    void displayStack() {
        if (stack.empty()) {
            std::cout << "栈为空" << std::endl;
            return;
        }

        std::stack<double> temp = stack;  // 临时栈用于遍历
        std::cout << "当前栈内容（从上到下）：";
        while (!temp.empty()) {
            std::cout << temp.top() << " ";
            temp.pop();
        }
        std::cout << std::endl;
    }

    // 执行四则运算
    void calculate(const std::string& operation) {
        if (operation.size() != 1) {
            throw std::invalid_argument("错误：无效的操作符");
        }

        char op = operation[0];
        if (op != '+' && op != '-' && op != '*' && op != '/') {
            throw std::invalid_argument("错误：不支持的操作符");
        }

        // 确保栈中有足够的操作数
        if (stack.size() < 2) {
            throw std::runtime_error("错误：操作数不足");
        }

        double b = pop();  // 注意弹出顺序：后入栈的数先弹出
        double a = pop();
        double result;

        switch (op) {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                if (b == 0) {
                    push(a);  // 恢复栈状态
                    push(b);
                    throw std::runtime_error("错误：除零操作");
                }
                result = a / b;
                break;
        }

        push(result);  // 将计算结果入栈
    }

    // 获取栈顶元素（用于显示最终结果）
    double getTop() const {
        if (stack.empty()) {
            throw std::runtime_error("错误：栈为空");
        }
        return stack.top();
    }

    // 检查栈是否为空
    bool isEmpty() const {
        return stack.empty();
    }
};

// 辅助函数：判断字符串是否为数字（整数或浮点数）
bool isNumber(const std::string& s) {
    std::istringstream iss(s);
    double num;
    // 尝试解析为数字，且解析后没有剩余字符
    return (iss >> num) && iss.eof();
}

int main() {
    RPNCalculator calc;
    std::string input;

    std::cout << "C++ RPN 计算器" << std::endl;
    std::cout << "支持的操作：+ - * /" << std::endl;
    std::cout << "特殊命令：clear(清空栈)、show(显示栈)、q(退出)" << std::endl;
    std::cout << "输入表达式（例：'5 5 +'）: " << std::endl;

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);

        // 退出程序
        if (input == "q" || input == "Q") {
            break;
        }

        // 清空栈
        if (input == "clear") {
            calc.clear();
            std::cout << "栈已清空" << std::endl;
            continue;
        }

        // 显示栈内容
        if (input == "show") {
            calc.displayStack();
            continue;
        }

        // 解析输入的表达式
        std::istringstream iss(input);
        std::string token;
        bool hasError = false;

        while (iss >> token) {
            try {
                if (isNumber(token)) {
                    // 数字入栈
                    calc.push(std::stod(token));
                } else {
                    // 操作符计算
                    calc.calculate(token);
                }
            } catch (const std::exception& e) {
                std::cout << e.what() << std::endl;
                hasError = true;
                break;
            }
        }

        // 如果没有错误且栈不为空，显示结果
        if (!hasError && !calc.isEmpty()) {
            std::cout << "结果: " << calc.getTop() << std::endl;
        }
    }

    std::cout << "程序已退出" << std::endl;
    return 0;
}
