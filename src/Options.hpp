#pragma once
#include <map>
#include <string>

using namespace std;

class Options{
public:
    Options(int argc, char** argv);
    string get(const string& key) const;
    string get(const string& key, const string& fallback) const;
    double getDouble(const string& key) const;
    double getDouble(const string& key, double fallback) const;
    int getInt(const string& key) const;
    int getInt(const string& key, int fallback) const;

private:
    map<string, string> values_;
};