/**
 * @file Factories.cpp
 * @brief Implementation of the factory functions makeSource(), makeSolver() and makeWriter().
 */
#include "Factories.hpp"
#include "Exceptions.hpp"
#include "MatrixReaders.hpp"
#include "PowerMethods.hpp"
#include "QRMethods.hpp"
#include "Sources.hpp"

#include <algorithm>
#include <sstream>
#include <vector>

using namespace std;

namespace{

/**
 * @brief Parse a list of numbers separated by commas (or whitespace), e.g. @c "1,5,3".
 * @param text Text to parse.
 * @return The numbers.
 * @throws InputError If the list is empty or contains something that is not a number.
 */
vector<double> parseValues(const string& text){
    string spaced=text;
    replace(spaced.begin(), spaced.end(), ',', ' ');
    istringstream tokens(spaced);
    vector<double> values;
    double value;
    while(tokens>>value){
        values.push_back(value);
    }
    if(!tokens.eof()||values.empty()){
        throw InputError("option --values must be numbers separated by commas");
    }
    return values;
}

/**
 * @brief Create one of the random matrix generators, reading @c --n and @c --seed.
 * @param kind @c gaussian, @c symmetric-gaussian, @c rademacher or @c symmetric-rademacher
 * (already checked by the caller; any other value gives @c symmetric-rademacher).
 * @param options Parsed command-line options.
 * @return The random matrix generator.
 * @throws InputError If @c --n is missing or not positive.
 */
unique_ptr<MatrixSource> makeRandomSource(const string& kind, const Options& options){
    const Eigen::Index n=options.getInt("n");
    if(n<=0){
        throw InputError("option --n must be positive");
    }
    const unsigned seed=options.getInt("seed", 0);
    if(kind=="gaussian"){
        return make_unique<GaussianGenerator>(n, seed);
    }
    if(kind=="symmetric-gaussian"){
        return make_unique<SymmetricGaussianGenerator>(n, seed);
    }
    if(kind=="rademacher"){
        return make_unique<RademacherGenerator>(n, seed);
    }
    return make_unique<SymmetricRademacherGenerator>(n, seed);
}

}

unique_ptr<MatrixSource> makeSource(const Options& options){
    const string kind=options.get("matrix");
    if(kind=="csv"){
        return make_unique<CsvMatrixReader>(options.get("input", "-"));
    }
    if(kind=="txt"){
        return make_unique<TxtMatrixReader>(options.get("input", "-"));
    }
    if(kind=="xml"){
        return make_unique<XmlMatrixReader>(options.get("input", "-"));
    }
    if(kind=="diagonal"){
        return make_unique<DiagonalGenerator>(parseValues(options.get("values")));
    }
    if(kind=="gaussian"||kind=="symmetric-gaussian"||kind=="rademacher"||kind=="symmetric-rademacher"){
        return makeRandomSource(kind, options);
    }
    throw InputError("unknown matrix '"+kind+"' (csv, txt, xml, diagonal, gaussian, symmetric-gaussian, rademacher, symmetric-rademacher)");
}

unique_ptr<EigenSolver> makeSolver(const Options& options){
    const string name=options.get("solver");
    const double tolerance=options.getDouble("tol", 1e-10);
    const int maxIterations=options.getInt("max-iter", 1000);
    if(name=="power"){
        return make_unique<PowerMethod>(tolerance, maxIterations);
    }
    if(name=="inverse-power"){
        return make_unique<InversePowerMethod>(tolerance, maxIterations, options.getDouble("shift"));
    }
    if(name=="qr"){
        return make_unique<QRMethod>(tolerance, maxIterations);
    }
    if(name=="shifted-qr"){
        return make_unique<ShiftedQRMethod>(tolerance, maxIterations);
    }
    throw InputError("unknown solver '"+name+"' (power, inverse-power, qr, shifted-qr)");
}

unique_ptr<ResultWriter> makeWriter(const Options& options){
    const string format=options.get("output", "txt");
    const string path=options.get("out", "-");
    if(format=="txt"){
        return make_unique<TxtResultWriter>(path);
    }
    if(format=="csv"){
        return make_unique<CsvResultWriter>(path);
    }
    if(format=="xml"){
        return make_unique<XmlResultWriter>(path);
    }
    throw InputError("unknown output '"+format+"' (txt, csv, xml)");
}