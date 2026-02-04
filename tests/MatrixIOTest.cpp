#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <Eigen/Dense>

#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>

#include "matrixIO.hpp"

using namespace Eigen;

BOOST_AUTO_TEST_SUITE(MatrixIOTests)

BOOST_AUTO_TEST_CASE(OpenDataReads3x3)
{
  const MatrixXd m = matrixIO::openData("data/m3.csv", 3);

  BOOST_TEST(m.rows() == 3);
  BOOST_TEST(m.cols() == 3);

  const MatrixXd expected = (MatrixXd(3, 3) << 0.680375, 0.59688, -0.329554,
                             -0.211234, 0.823295, 0.536459,
                             0.566198, -0.604897, -0.444451)
                                .finished();

  // Be tolerant to whitespace/float parsing differences.
  BOOST_TEST(m.isApprox(expected, 1e-12));
}

BOOST_AUTO_TEST_CASE(OpenDataThrowsOnMissingFile)
{
  BOOST_CHECK_THROW(matrixIO::openData("data/this_file_does_not_exist.csv", 3), std::runtime_error);
}

BOOST_AUTO_TEST_CASE(OpenDataThrowsOnWrongColumnCount)
{
  const std::string fileName = "tests_tmp_bad_columns.csv";
  {
    std::ofstream out(fileName);
    out << "1,2\n";
    out << "3,4\n";
    out << "5,6\n";
  }

  BOOST_CHECK_THROW(matrixIO::openData(fileName, 3), std::runtime_error);
  std::remove(fileName.c_str());
}

BOOST_AUTO_TEST_SUITE_END()
