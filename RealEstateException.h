#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

class RealEstateException {
protected:
    string message;
public:
    RealEstateException(const string& msg) : message(msg) {}
    virtual ~RealEstateException() {}
    virtual string what() const { return message; }
};

class InvalidDataException : public RealEstateException {
public:
    InvalidDataException(const string& msg) : RealEstateException("Помилка даних: " + msg) {}
};

class NotFoundException : public RealEstateException {
public:
    NotFoundException(const string& msg) : RealEstateException("Помилка пошуку: " + msg) {}
};