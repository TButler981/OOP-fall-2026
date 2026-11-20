#include <iostream>
#include <string>
#include <stdexcept>

class MyException {
public:
    MyException(int ec, const std::string& em) : err_code(ec), err_message(em) {}
    int getErrCode() const {
        return err_code;
    }
    void printErrorMessage() const{
        std::cout << getErrCode() << ": " << err_message;
    }
private:
    int err_code;
    std::string err_message;

};

class Fraction {
public:
    Fraction(int n = 0, int dn = 1) : num(n), denom(dn) {

    }

    int quotient() const {
        if (denom == 0){
            throw 777; //Throwing an exception
        }
        else if ((denom < 0 && num > 0) || (denom > 0 && num < 0)){
            throw std::string("Cannot compute negative values");
        }
        else if (num / denom > 100){
            throw MyException(21, "quotient over 100\n");
        }
        else if (num % 2 == 0) {
            throw std::logic_error("Numerator is even");
        }
        return num / denom;
    }

private:
    int num, denom;

};


int main(void) {
    int n1, n2;

    std::cout << "Enter numerator and denominator: ";
    std::cin >> n1 >> n2;

    Fraction f(n1, n2);

    try{ //tries to run the code
        int q = f.quotient();
        std::cout << "Quotient: " << q << std::endl;
    }
    catch (int ex){
        std::cout << "Error code: " << ex << std::endl;
    }
    catch (const std::string& ex){
        std::cout << "Error: " << ex << std::endl;
    }
    catch (const MyException& ex){
        ex.printErrorMessage();
    }
    catch(...) {
        std::cout << "Other type of exception" << std::endl;
    }

    std::cout << "Program continues\n";

    return 0;
}