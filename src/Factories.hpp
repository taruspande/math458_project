#pragma once
#include "EigenSolver.hpp"
#include "MatrixSource.hpp"
#include "Options.hpp"
#include "ResultWriters.hpp"

#include <memory>

using namespace std;

unique_ptr<MatrixSource> makeSource(const Options& options);
unique_ptr<EigenSolver> makeSolver(const Options& options);
unique_ptr<ResultWriter> makeWriter(const Options& options);