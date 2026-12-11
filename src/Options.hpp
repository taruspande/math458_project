/**
 * @file Options.hpp
 * @brief Parsing of the command-line options.
 */
#pragma once
#include <map>
#include <string>

using namespace std;

/**
 * @brief Key/value options read from the command line.
 *
 * The arguments must be pairs of the form @c --key @c value, e.g.
 * @code
 * ./eigen --matrix csv --input data/A.csv --solver qr
 * @endcode
 * If a key is given more than once, the last value is kept.
 */
class Options{
public:
    /**
     * @brief Parse the command-line arguments.
     * @param argc Number of arguments (as passed to main()).
     * @param argv Arguments (as passed to main()); @c argv[0] is skipped.
     * @throws InputError If an argument does not start with @c -- or has no value.
     */
    Options(int argc, char** argv);
    /**
     * @brief Get the value of a required option.
     * @param key Option name without the leading @c --.
     * @return The value as a string.
     * @throws InputError If the option is missing.
     */
    string get(const string& key) const;
    /**
     * @brief Get the value of an optional option.
     * @param key Option name without the leading @c --.
     * @param fallback Value returned if the option is missing.
     * @return The value as a string, or @p fallback.
     */
    string get(const string& key, const string& fallback) const;
    /**
     * @brief Get the value of a required option as a floating-point number.
     * @param key Option name without the leading @c --.
     * @return The value as a double.
     * @throws InputError If the option is missing or is not a number.
     */
    double getDouble(const string& key) const;
    /**
     * @brief Get the value of an optional option as a floating-point number.
     * @param key Option name without the leading @c --.
     * @param fallback Value returned if the option is missing.
     * @return The value as a double, or @p fallback.
     * @throws InputError If the option is present but is not a number.
     */
    double getDouble(const string& key, double fallback) const;
    /**
     * @brief Get the value of a required option as an integer.
     * @param key Option name without the leading @c --.
     * @return The value as an int.
     * @throws InputError If the option is missing or is not an integer.
     */
    int getInt(const string& key) const;
    /**
     * @brief Get the value of an optional option as an integer.
     * @param key Option name without the leading @c --.
     * @param fallback Value returned if the option is missing.
     * @return The value as an int, or @p fallback.
     * @throws InputError If the option is present but is not an integer.
     */
    int getInt(const string& key, int fallback) const;

private:
    /** @brief Option values indexed by option name (without @c --). */
    map<string, string> values_;
};