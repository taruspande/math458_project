/**
 * @file Factories.hpp
 * @brief Factory functions that build the program components from the command-line options.
 *
 * These are the only place where option strings are mapped to concrete
 * classes, so adding a new matrix source, solver or output format only needs
 * a new class and one extra branch here.
 */
#pragma once
#include "EigenSolver.hpp"
#include "MatrixSource.hpp"
#include "Options.hpp"
#include "ResultWriters.hpp"

#include <memory>

using namespace std;

/**
 * @brief Create the matrix source selected by the options.
 *
 * Options used:
 * - @c --matrix (required): @c csv, @c txt, @c xml, @c diagonal, @c gaussian,
 *   @c symmetric-gaussian, @c rademacher or @c symmetric-rademacher.
 * - @c --input: file to read for @c csv / @c txt / @c xml (default @c "-", standard input).
 * - @c --values: comma-separated diagonal entries for @c diagonal.
 * - @c --n: matrix size for the random generators (must be positive).
 * - @c --seed: random seed for the random generators (default 0).
 *
 * @param options Parsed command-line options.
 * @return The matrix source.
 * @throws InputError If an option is missing, invalid, or the matrix kind is unknown.
 */
unique_ptr<MatrixSource> makeSource(const Options& options);
/**
 * @brief Create the eigenvalue solver selected by the options.
 *
 * Options used:
 * - @c --solver (required): @c power, @c inverse-power, @c qr or @c shifted-qr.
 * - @c --tol: relative tolerance (default 1e-10).
 * - @c --max-iter: maximum number of iterations (default 1000).
 * - @c --shift: shift, required for @c inverse-power.
 *
 * @param options Parsed command-line options.
 * @return The solver.
 * @throws InputError If an option is missing, invalid, or the solver name is unknown.
 */
unique_ptr<EigenSolver> makeSolver(const Options& options);
/**
 * @brief Create the result writer selected by the options.
 *
 * Options used:
 * - @c --output: format, @c txt, @c csv or @c xml (default @c txt).
 * - @c --out: output file (default @c "-", standard output).
 *
 * @param options Parsed command-line options.
 * @return The result writer.
 * @throws InputError If the output format is unknown.
 */
unique_ptr<ResultWriter> makeWriter(const Options& options);