#include <iostream>
#include <stdexcept>
#include <fstream> //Working with files

double calculate(double a, double b, char op);
void saveCalculations(double a, double b, char op, double result);
void processExpression();
void printMenuOptions();
int getInput();
void printHistory();
bool processChoice(int input);

int main() {
    while (true) {
        try{
            int input = getInput();
            if (!processChoice(input)) {
                break;
            }
        }

        catch (std::exception& ex) {
            std::cout << ex.what() << std::endl;
            if (std::cin.fail()) {
                std::cin.clear(); // removes fail flag
                std::cin.ignore(1000, '\n'); // clears the input stream
            }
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

void processExpression(){
    double num1, num2;
    char op;
    int input;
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
        
        
    
        double result = calculate(num1, num2, op);
        std::cout << "Result: " << result << std::endl;

        saveCalculations(num1, num2, op, result);
    }
        // TODO 2
        // Catch all using catch(const std::exception& e)
        // Print error using e.what()

    }

void printMenuOptions() {
    std::cout << "\n===========Calculator==============\n";
    std::cout << "1. Scan new expression\n";
    std::cout << "2. Print calculation history\n";
    std::cout << "0. Exit\n";
}

int getInput() {
    int input;

    while (true) {
        printMenuOptions();

        std::cout << "Enter your choice: ";
        std::cin >> input;

        if (input >= 0 && input <= 2) {
            return input;
        }
    }
}

void printHistory() {
    std::ifstream in;
    in.open("history3.txt");
    //check if the file was opened
    if (in.fail()) {
        throw std::runtime_error("Unable to open file");
    }

    std::string line;
    while (std::getline(in, line)){
        std::cout << line << std::endl;
    }
}

bool processChoice(int input){
    if (input == 1) {
            processExpression();
        }
        else if (input == 2) {
            printHistory();
        }

        else if (input == 0) {
            return false;
        }

        return true;
    }