/**
 * @file MatrixReaders.hpp
 * @brief Matrix sources that read a matrix from a file or standard input (TXT, CSV, XML).
 */
#pragma once
#include "MatrixSource.hpp"
#include <istream>
#include <Eigen/Dense>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Base class of matrix sources that read from a file.
 *
 * load() opens the file (or standard input) and delegates the format-specific
 * work to parse(). The matrix is not required to be square here; this is
 * checked by the solvers.
 */
class MatrixReader : public MatrixSource{
    public:
        /**
         * @brief Construct a reader for a given file.
         * @param path Path of the file to read, or @c "-" to read from standard input.
         */
        MatrixReader(string path);
        /**
         * @brief Open the input and parse the matrix from it.
         * @return The matrix read.
         * @throws InputError If the file cannot be opened or its content is invalid.
         */
        Eigen::MatrixXd load() override;
        /**
         * @brief Parse a matrix from a stream.
         * @param in Stream containing the matrix in the reader's format.
         * @return The matrix read.
         * @throws InputError If the content is invalid (no data, non-numeric entry, rows of different lengths, ...).
         */
        virtual Eigen::MatrixXd parse(istream& in) const=0;

    private:
        /** @brief Path of the input file (@c "-" means standard input). */
        string path_;
};

/**
 * @brief Reader for text formats with one matrix row per line.
 *
 * Blank lines are ignored. Each remaining line is converted to a row by
 * parseRow(), and all rows must have the same length.
 */
class LineBasedMatrixReader : public MatrixReader{
    public:
        using MatrixReader::MatrixReader;
        /**
         * @brief Parse the stream line by line, using parseRow() for each non-blank line.
         * @param in Input stream.
         * @return The matrix read.
         * @throws InputError If there is no data or the rows have different lengths.
         */
        Eigen::MatrixXd parse(istream& in) const override;

    protected:
        /**
         * @brief Convert one line of text into a matrix row.
         * @param line A non-blank line of the input.
         * @return The entries of the row.
         * @throws InputError If an entry is not a number.
         */
        virtual vector<double> parseRow(const string& line) const=0;
};

/**
 * @brief Reader for plain text files: entries separated by whitespace, one row per line.
 */
class TxtMatrixReader : public LineBasedMatrixReader{
    public:
        using LineBasedMatrixReader::LineBasedMatrixReader;

    protected:
        /**
         * @brief Split a line on whitespace.
         * @param line Line to parse.
         * @return The entries of the row.
         */
        vector<double> parseRow(const string& line) const override;
};

/**
 * @brief Reader for CSV files: entries separated by commas, one row per line.
 */
class CsvMatrixReader : public LineBasedMatrixReader{
    public:
        using LineBasedMatrixReader::LineBasedMatrixReader;

    protected:
        /**
         * @brief Split a line on commas.
         * @param line Line to parse.
         * @return The entries of the row.
         */
        vector<double> parseRow(const string& line) const override;
};

/**
 * @brief Reader for XML files of the form
 * @code{.xml}
 * <matrix>
 *   <row>1 2</row>
 *   <row>3 4</row>
 * </matrix>
 * @endcode
 * Entries inside a @c \<row\> element are separated by whitespace. Parsing uses tinyxml2.
 */
class XmlMatrixReader:public MatrixReader{
    public:
        using MatrixReader::MatrixReader;
        /**
         * @brief Parse an XML document containing a @c \<matrix\> element.
         * @param in Input stream.
         * @return The matrix read.
         * @throws InputError If the XML is invalid, the @c \<matrix\> element is missing,
         * or the rows are empty, non-numeric or of different lengths.
         */
        Eigen::MatrixXd parse(istream& in) const override;
};