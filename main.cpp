

#include <iostream>
#include <vector>
#include <cassert>
#include "CSRMatrix.hpp"

using namespace sjtu;

void test_basic() {
    CSRMatrix<int> mat(3, 3);
    assert(mat.getRowSize() == 3);
    assert(mat.getColSize() == 3);
    assert(mat.getNonZeroCount() == 0);

    mat.set(0, 0, 1);
    mat.set(1, 1, 2);
    mat.set(2, 2, 3);
    assert(mat.getNonZeroCount() == 3);
    assert(mat.get(0, 0) == 1);
    assert(mat.get(1, 1) == 2);
    assert(mat.get(2, 2) == 3);
    assert(mat.get(0, 1) == 0);

    std::vector<size_t> expected_indptr = {0, 1, 2, 3};
    std::vector<size_t> expected_indices = {0, 1, 2};
    std::vector<int> expected_data = {1, 2, 3};

    assert(mat.getIndptr() == expected_indptr);
    assert(mat.getIndices() == expected_indices);
    assert(mat.getData() == expected_data);
    std::cout << "test_basic passed!" << std::endl;
}

void test_dense_constructor() {
    std::vector<std::vector<int>> dense = {
        {1, 0, 2},
        {0, 0, 0},
        {3, 4, 0}
    };
    CSRMatrix<int> mat(3, 3, dense);
    assert(mat.getNonZeroCount() == 4);
    assert(mat.get(0, 0) == 1);
    assert(mat.get(0, 2) == 2);
    assert(mat.get(2, 0) == 3);
    assert(mat.get(2, 1) == 4);
    assert(mat.get(1, 1) == 0);

    std::vector<size_t> expected_indptr = {0, 2, 2, 4};
    std::vector<size_t> expected_indices = {0, 2, 0, 1};
    std::vector<int> expected_data = {1, 2, 3, 4};

    assert(mat.getIndptr() == expected_indptr);
    assert(mat.getIndices() == expected_indices);
    assert(mat.getData() == expected_data);
    std::cout << "test_dense_constructor passed!" << std::endl;
}

void test_matrix_vector_mult() {
    std::vector<std::vector<int>> dense = {
        {1, 0, 2},
        {0, 3, 0},
        {4, 0, 5}
    };
    CSRMatrix<int> mat(3, 3, dense);
    std::vector<int> vec = {1, 2, 3};
    std::vector<int> result = mat * vec;
    // 1*1 + 0*2 + 2*3 = 7
    // 0*1 + 3*2 + 0*3 = 6
    // 4*1 + 0*2 + 5*3 = 19
    std::vector<int> expected = {7, 6, 19};
    assert(result == expected);
    std::cout << "test_matrix_vector_mult passed!" << std::endl;
}

void test_row_slice() {
    std::vector<std::vector<int>> dense = {
        {1, 0, 0},
        {0, 2, 0},
        {0, 0, 3},
        {4, 0, 0}
    };
    CSRMatrix<int> mat(4, 3, dense);
    CSRMatrix<int> slice = mat.getRowSlice(1, 3);
    assert(slice.getRowSize() == 2);
    assert(slice.getColSize() == 3);
    assert(slice.getNonZeroCount() == 2);
    assert(slice.get(0, 1) == 2);
    assert(slice.get(1, 2) == 3);

    std::vector<size_t> expected_indptr = {0, 1, 2};
    std::vector<size_t> expected_indices = {1, 2};
    std::vector<int> expected_data = {2, 3};
    assert(slice.getIndptr() == expected_indptr);
    assert(slice.getIndices() == expected_indices);
    assert(slice.getData() == expected_data);
    std::cout << "test_row_slice passed!" << std::endl;
}

void test_exceptions() {
    CSRMatrix<int> mat(2, 2);
    try {
        mat.get(2, 0);
        assert(false);
    } catch (const invalid_index& e) {}

    try {
        mat.set(0, 2, 1);
        assert(false);
    } catch (const invalid_index& e) {}

    std::vector<int> vec = {1, 2, 3};
    try {
        mat * vec;
        assert(false);
    } catch (const size_mismatch& e) {}

    try {
        mat.getRowSlice(1, 3);
        assert(false);
    } catch (const invalid_index& e) {}
    std::cout << "test_exceptions passed!" << std::endl;
}

int main() {
    test_basic();
    test_dense_constructor();
    test_matrix_vector_mult();
    test_row_slice();
    test_exceptions();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}

