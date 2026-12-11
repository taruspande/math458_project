/**
 * @file main.cpp
 * @brief Entry point of the @c eigen executable.
 */

/**
 * @mainpage Eigenvalue solvers
 *
 * Numerical methods for the eigenvalue problem @f$Ax = \lambda x@f$:
 * the power method, the inverse power method with shift, the QR method for
 * symmetric matrices and the shifted QR method with deflation.
 *
 * The program is made of three independent parts, each with its own class hierarchy:
 * - MatrixSource: where the matrix comes from (MatrixReader for TXT/CSV/XML
 *   files or the terminal, DiagonalGenerator and RandomMatrixGenerator for
 *   generated matrices);
 * - EigenSolver: the numerical method (PowerMethod, InversePowerMethod,
 *   QRMethod, ShiftedQRMethod);
 * - ResultWriter: how the result is written (TXT, CSV or XML, to a file or the terminal).
 *
 * The command-line Options select the concrete classes through the factory
 * functions makeSource(), makeSolver() and makeWriter(), so the behaviour is
 * changed without recompiling.
 *
 * @section options Command-line options
 * | Option | Meaning | Default |
 * |---|---|---|
 * | `--matrix` | `csv`, `txt`, `xml`, `diagonal`, `gaussian`, `symmetric-gaussian`, `rademacher`, `symmetric-rademacher` | required |
 * | `--input` | file to read for `csv`, `txt`, `xml` (`-` is the terminal) | `-` |
 * | `--values` | comma-separated diagonal entries for `diagonal` | required for `diagonal` |
 * | `--n` | matrix size for the random generators | required for random |
 * | `--seed` | seed for the random generators | 0 |
 * | `--solver` | `power`, `inverse-power`, `qr`, `shifted-qr` | required |
 * | `--shift` | shift for `inverse-power` | required for `inverse-power` |
 * | `--tol` | convergence tolerance | 1e-10 |
 * | `--max-iter` | maximum number of iterations | 1000 |
 * | `--output` | `txt`, `csv`, `xml` | `txt` |
 * | `--out` | file to write (`-` is the terminal) | `-` |
 *
 * The QR methods need a symmetric matrix. The power methods find one eigenpair.
 *
 * @section examples Examples
 * Largest eigenvalue of a diagonal matrix:
 * @code{.sh}
 * ./eigen --matrix diagonal --values 1,5,3 --solver power
 * @endcode
 * Eigenvalue closest to a shift, matrix read from a CSV file:
 * @code{.sh}
 * ./eigen --matrix csv --input data/A.csv --solver inverse-power --shift 0
 * @endcode
 * All eigenvalues of a random symmetric matrix, written to an XML file:
 * @code{.sh}
 * ./eigen --matrix symmetric-gaussian --n 3 --seed 2 --solver shifted-qr --output xml --out result.xml
 * @endcode
 * Tighter tolerance and more iterations with the plain QR method:
 * @code{.sh}
 * ./eigen --matrix symmetric-rademacher --n 5 --seed 3 --solver qr --tol 1e-12 --max-iter 5000
 * @endcode
 * Matrix typed or piped into the terminal, result as CSV:
 * @code{.sh}
 * printf '2 1\n1 2\n' | ./eigen --matrix txt --solver shifted-qr --output csv
 * @endcode
 */
#include "Factories.hpp"

#include <exception>
#include <iostream>

using namespace std;

/**
 * @brief Read the options, load the matrix, solve the eigenvalue problem and write the result.
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments, given as @c --key @c value pairs.
 * @return 0 on success, 1 if an error occurred (the message is printed on standard error).
 */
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