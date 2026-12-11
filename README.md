# Eigenvalue problems

Numerical methods for `Ax = λx` in C++17 with Eigen (real matrices only). One executable, `eigen`; the matrix
source, the method and the output format are chosen by command-line options, without recompiling.

| Method | Finds | Matrix |
|---|---|---|
| Power method | eigenpair of largest magnitude | any square |
| Inverse power method with shift σ | eigenpair closest to σ | any square |
| QR method | all eigenpairs | symmetric |
| Shifted QR method with deflation | all eigenpairs | symmetric |

## 1. Compile

Requirements: a C++17 compiler, CMake ≥ 3.16, Eigen 3 installed (`brew install eigen` or
`sudo apt install libeigen3-dev`), and internet access for the first `cmake` run (tinyxml2 and GoogleTest are
downloaded automatically).

```
git clone https://github.com/taruspande/math458_project.git && cd math458_project
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure      # run the tests
doxygen Doxyfile                                # documentation in docs/html/index.html (needs Doxygen, Graphviz)
```

This builds `build/eigen` and the test program `build/eigen_tests`.

## 2. Usage and execution flow

```
./build/eigen --matrix <source> --solver <method> [options]
```

| Option | Meaning | Default |
|---|---|---|
| `--matrix` | `csv`, `txt`, `xml`, `diagonal`, `gaussian`, `symmetric-gaussian`, `rademacher`, `symmetric-rademacher` | required |
| `--input` | file for `csv`/`txt`/`xml`; `-` reads the terminal | `-` |
| `--values` | diagonal entries for `diagonal`, e.g. `1,5,3` | required for `diagonal` |
| `--n`, `--seed` | size and seed of the random matrices | `--n` required, seed `0` |
| `--solver` | `power`, `inverse-power`, `qr`, `shifted-qr` | required |
| `--shift` | shift σ for `inverse-power` | required for `inverse-power` |
| `--tol`, `--max-iter` | tolerance, maximum iterations | `1e-10`, `1000` |
| `--output`, `--out` | `txt`, `csv`, `xml`; file to write, `-` is the terminal | `txt`, `-` |

Input files: `txt` and `csv` have one matrix row per line (spaces or commas); `xml` is
`<matrix><row>1 2</row><row>3 4</row></matrix>`.

### Examples

```
./build/eigen --matrix diagonal --values 1,5,3 --solver power                       # eigenvalue 5
./build/eigen --matrix diagonal --values 1,5,3 --solver inverse-power --shift 2.9   # eigenvalue 3 (closest to 2.9)
printf '4 1 0\n1 3 1\n0 1 2\n' | ./build/eigen --matrix txt --solver shifted-qr      # 3-√3, 3, 3+√3 in 4 iterations

# matrix from a file (data/A.csv), eigenvalue closest to 0
./build/eigen --matrix csv --input data/A.csv --solver inverse-power --shift 0

# a case plain QR cannot solve (eigenvalues ±√2)
printf '1 1\n1 -1\n' | ./build/eigen --matrix txt --solver qr
printf '1 1\n1 -1\n' | ./build/eigen --matrix txt --solver shifted-qr

# generated matrix, result written to an CSV file
./build/eigen --matrix symmetric-gaussian --n 4 --seed 1 --solver shifted-qr --output csv --out result.csv
```

Every output format gives the convergence flag, the iteration count and one `value, [vector]` per eigenpair, e.g.
for the `shifted-qr` command above with `--out result.csv`:

```
converged,1
iterations,9
-2.58040034006428,[-0.516716414504826 -0.224902437976892 0.606187683777937 0.561212555462959]
-2.17744502805998,[0.715282483254389 0.31671225700728 0.609931471425593 0.126680367758378]
0.20815421992922,[0.164154584734416 -0.783003935966224 0.319539662941368 -0.507791800228586]
2.02911981276718,[0.440940345672044 -0.485815886848922 -0.398013185721107 0.641202027161447]

```

### Execution flow

1. `Options` reads the `--key value` pairs from the command line.
2. The factories turn them into objects: `makeSource` (a reader or a generator), `makeSolver` (the method) and
   `makeWriter` (the output format).
3. `main` runs the three objects in a row:

```cpp
Eigen::MatrixXd A = source->load();         // read or generate the matrix
EigenResult result = solver->solve(A);      // eigenvalues, eigenvectors, iterations, converged
writer->write(result);                      // to the terminal or a file
```

A wrong or missing option prints a message on the error stream and the program exits with code 1.

### Using the solvers from other C++ code

Link the library target `eigenproj` and call a solver directly. `solve` returns the `EigenResult`, so no output
class is needed. Eigenpair `i` is `result.eigenvalues(i)` with the eigenvector `result.eigenvectors.col(i)`:

```cpp
Eigen::MatrixXd A = DiagonalGenerator({1.0, 5.0, 3.0}).load();
EigenResult result = ShiftedQRMethod(1e-10, 1000).solve(A);
```

## 3. Features and tests

**Features:** matrix input from TXT/CSV/XML files or the terminal, or generated (diagonal, Gaussian, Rademacher,
and their symmetric versions); the four solvers; output as TXT/CSV/XML to a file or the terminal.

**Structure.** Three independent hierarchies, each used through its base class. A new generator, method or
format is one new class plus one line in a factory.

```
MatrixSource                    where the matrix comes from: load() → matrix
├── DiagonalGenerator           diagonal matrix from --values
├── RandomMatrixGenerator       holds the size n and the seed
│   ├── GaussianGenerator               N(0,1) entries
│   │   └── SymmetricGaussianGenerator      (G + Gᵀ)/2
│   └── RademacherGenerator             ±1 entries
│       └── SymmetricRademacherGenerator    upper triangle mirrored
└── MatrixReader                load() opens the file (or the terminal for "-"), then calls parse()
    ├── LineBasedMatrixReader   parse() reads one row per line and calls parseRow()
    │   ├── TxtMatrixReader     entries separated by spaces
    │   └── CsvMatrixReader     entries separated by commas
    └── XmlMatrixReader         <matrix><row>…</row></matrix> (tinyxml2)

EigenSolver                     solve(A) → EigenResult; holds the tolerance and the iteration limit
├── PowerMethod                 one iteration loop; transform(A) and toEigenvalue(μ) can be overridden
│   └── InversePowerMethod      transform = (A − σI)⁻¹ by LU, toEigenvalue = σ + 1/μ
└── QRMethod                    A ← R·Q; symmetric matrices only
    └── ShiftedQRMethod         Wilkinson shift and deflation

ResultWriter                    write() opens the file (or the terminal for "-"), then calls format()
├── TxtResultWriter
├── CsvResultWriter
└── XmlResultWriter
```

Supporting code: `EigenResult` (returned by every solver: eigenvalues, eigenvectors, iterations, converged);
`Options` (parses the `--key value` arguments); the factories `makeSource`, `makeSolver`, `makeWriter` (the only
code that names concrete classes); `InputError` and `OutputError` (wrong input, unwritable output).

**Tests** (GoogleTest, `tests/`; reference eigenvalues from `Eigen::SelfAdjointEigenSolver`, in the tests only):

| File | Checks |
|---|---|
| `test_input.cpp` | CSV/TXT/XML give the same matrix; bad rows, non-numbers, missing file throw; reading a real file; generators (diagonal, seed, symmetry, ±1 entries) |
| `test_solvers.cpp` | each method against known or reference eigenvalues; eigenvectors satisfy `Av = λv`; iteration limit; non-square and non-symmetric input throw; shifted QR needs fewer iterations than QR; all methods agree on one matrix |
| `test_output.cpp` | exact TXT/CSV/XML output; one line per eigenpair; unwritable path throws |
| `test_factories.cpp` | option parsing and defaults; sources, solvers, writers built from names; unknown names and missing options throw |

## 4. Limitations, TODOs and perspectives

**Limitations**
- Power and inverse power return one eigenpair and need a dominant real eigenvalue: they fail for `+λ`/`−λ` ties
  and complex pairs (a random non-symmetric matrix usually ends with `converged: 0`). Inverse power gives `nan` if
  the shift is exactly an eigenvalue.
- The QR methods need a symmetric matrix. Plain QR also needs distinct `|λ|`: for `[[1,1],[1,-1]]` (±√2) it stops at the
  iteration limit with `converged: 0` (shifted QR solves it in one step).

**TODOs and perspectives**
- All eigenvalues with the power methods: a new solver directly under `EigenSolver` that runs `InversePowerMethod`
  for a list of shifts spread over the Gershgorin interval and collects the distinct eigenvalues.
- Matrix-free solvers (only `A·x`): a `LinearOperator` was tried and removed because no matrix-free source exists.


## 5. Use of LLMs

This project was developed with the help of an LLM used mainly to solve errors that came up during the development process, and to learn about certain things (like factories) related to software design. There are however certain parts completely generated by LLMs like:

- the code in `tests/`,
- the Doxygen comments and the `Doxyfile`.
- some tables in `README.md`