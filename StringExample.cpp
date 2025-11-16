#include <iostream>
#include <cstring>

class String {
    char* str_;
    unsigned len;
public:
    // Constructor to allocate memory and copy string data
    String(const char* s) {
        std::cout << "Constructor called" << std::endl;
        len = strlen(s);
        str_ = new char[len + 1];
        strcpy(str_, s);
    }

    // Destructor to free memory
    ~String() {
        std::cout << "Destructor called" << std::endl;
        delete[] str_;
    }

    // Copy constructor
    String(const String& other) {
        std::cout << "Copy constructor called" << std::endl;
        len = other.len;
        str_ = new char[len + 1];
        strcpy(str_, other.str_);
    }

    // Copy assignment operator
    String& operator=(const String& other) {
        std::cout << "Copy assignment operator called" << std::endl;
        if (this != &other) {
            delete[] str_;
            len = other.len;
            str_ = new char[len + 1];
            strcpy(str_, other.str_);
        }
        return *this;
    }

    // Method to get C-style string
    const char* c_str() const {
        std::cout << "c_str() method called" << std::endl;
        return str_;
    }

    // Method to get length
    unsigned length() const {
        std::cout << "length() method called" << std::endl;
        return len;
    }
};

// Demonstration of usage
int main() {
    String s1("Hello, world!");
    std::cout << "String s1: " << s1.c_str() << std::endl;
    std::cout << "Length: " << s1.length() << std::endl;

    String s2 = s1; // Copy constructor
    std::cout << "String s2: " << s2.c_str() << std::endl;

    String s3("Temporary");
    s3 = s1; // Copy assignment
    std::cout << "String s3: " << s3.c_str() << std::endl;

    return 0;
}