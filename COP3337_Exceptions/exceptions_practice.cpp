#include <iostream>
#include <stdexcept>
#include <fstream> //Working with files

double calculate(double a, double b, char op);
void saveCalculations(double a, double b, char op, double result);

int main() {
    double num1, num2;
    char op;
    int input;
    while(true){
        try {
            std::cout << "Enter an expression (ex. 12 * 3): ";
            std::cin >> num1;

            if (std::cin.fail()) {  // fail() returns true if the input stream is in a failed state.
            throw std::invalid_argument("First input is not a number");
            }
            
            std::cin >> op;

            if (std::cin.fail()) {
            throw std::invalid_argument("Operator input failed");
            }

            std::cin >> num2;

            if (std::cin.fail()) {
            throw std::invalid_argument("Second input is not a number");
            }
            
        
            double result = calculate(num1, num2, op);
            std::cout << "Result: " << result << std::endl;

            saveCalculations(num1, num2, op, result);
        }
        // TODO 2
        // Catch all using catch(const std::exception& e)
        // Print error using e.what()

        catch(std::exception& ex) {
            std::cout << ex.what() << std::endl;
        }

        std::cout << "Press 1 to continue; 0 - to exit\n";

        std::cin >> input;
        if (input == 0){
            break;
        }
    }
    

    return 0;
}

// TODO 1: Complete this function
// Throw appropriate built-in exceptions
// Division by zero → std::overflow_error
// Invalid operator (not +, -, *, /) -> std::invalid_argument
double calculate(double a, double b, char op) {
    if (op == '+'){
        return a + b;
    }
    else if (op == '-'){
        return a - b;
    }
    else if (op == '*'){
        return a * b;
    }
    else if (op == '/' && b == 0){
        throw std::overflow_error("Division by zero");
    }
    else if (op == '/'){
        return a / b;
    }
    else {
        throw std::invalid_argument("Incorrect operation");
    }

    return 0.0; // placeholder
}

void saveCalculations(double a, double b, char op, double result){
    std::ofstream out;

    out.open("history.txt", std::ios::app); //open file in append mode

    //writing into a file
    out << a << " " << op << " " << b << " = " << result << std::endl;

    out.close();
}