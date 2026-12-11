/**
 * @file Options.cpp
 * @brief Implementation of the Options class.
 */
#include "Options.hpp"
#include "Exceptions.hpp"

using namespace std;

Options::Options(int argc, char** argv){
    for(int i=1; i<argc; i+=2){
        const string key=argv[i];
        if(key.rfind("--", 0)!=0){
            throw InputError("expected an option starting with --, got '"+key+"'");
        }
        if(i+1>=argc){
            throw InputError("option "+key+" has no value");
        }
        values_[key.substr(2)]=argv[i+1];
    }
}

string Options::get(const string& key) const{
    const auto found=values_.find(key);
    if(found==values_.end()){
        throw InputError("missing option --"+key);
    }
    return found->second;
}

string Options::get(const string& key, const string& fallback) const{
    return values_.count(key)>0?get(key):fallback;
}

double Options::getDouble(const string& key) const{
    const string text=get(key);
    try{
        size_t used=0;
        const double value=stod(text, &used);
        if(used==text.size()){
            return value;
        }
    }
    catch(const exception&){}
    throw InputError("option --"+key+" must be a number, got '"+text+"'");
}

double Options::getDouble(const string& key, double fallback) const{
    return values_.count(key)>0?getDouble(key):fallback;
}

int Options::getInt(const string& key) const{
    const string text=get(key);
    try{
        size_t used=0;
        const int value=stoi(text, &used);
        if(used==text.size()){
            return value;
        }
    }
    catch(const exception&){}
    throw InputError("option --"+key+" must be an integer, got '"+text+"'");
}

int Options::getInt(const string& key, int fallback) const{
    return values_.count(key)>0?getInt(key):fallback;
}