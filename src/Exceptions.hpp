/**
 * @file Exceptions.hpp
 * @brief Exception types used to report user-facing errors.
 */
#pragma once
#include <stdexcept>
using namespace std;

/**
 * @brief Error caused by invalid input: bad command-line options, unreadable
 * or malformed matrix files, or a matrix not suitable for the chosen solver.
 */
class InputError : public runtime_error{
    public:
        using runtime_error::runtime_error;
};

/**
 * @brief Error raised when the result cannot be written (e.g. the output file cannot be opened).
 */
class OutputError : public std::runtime_error{
    public:
        using std::runtime_error::runtime_error;
};