#pragma once
#include <stdexcept>
using namespace std;

class InputError : public runtime_error{
    public:
        using runtime_error::runtime_error;
};

class OutputError : public std::runtime_error{
    public:
        using std::runtime_error::runtime_error;
};