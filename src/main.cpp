#include "Exceptions.hpp"
#include "MatrixReaders.hpp"
#include "Sources.hpp"

#include <iostream>

using namespace std;

int main(){
    try{
        unique_ptr<MatrixSource> source=make_unique<FileSource>("data/A.csv", make_unique<CsvMatrixReader>());
        cout<<source->load()<<'\n';
    } 
    catch (const InputError& e){
        std::cerr << e.what()<<'\n';
        return 1;
    }
}