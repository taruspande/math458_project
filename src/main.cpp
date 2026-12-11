#include "Factories.hpp"

#include <exception>
#include <iostream>

using namespace std;

int main(int argc, char** argv){
    try{
        const Options options(argc, argv);
        const auto source=makeSource(options);
        const auto solver=makeSolver(options);
        const auto writer=makeWriter(options);
        writer->write(solver->solve(source->load()));
    }
    catch(const exception& e){
        cerr<<e.what()<<'\n';
        return 1;
    }
}