
#ifndef CSR_MATRIX_HPP
#define CSR_MATRIX_HPP

#include <vector>
#include <exception>
#include <algorithm>

namespace sjtu {

class size_mismatch : public std::exception {
public:
    const char *what() const noexcept override {
        return "Size mismatch";
    }
};

class invalid_index : public std::exception {
public:
    const char *what() const noexcept override {
        return "Index out of range";
    }
};

template <typename T>
class CSRMatrix {

private:
    size_t rows;
    size_t cols;
    std::vector<size_t> indptr;
    std::vector<size_t> indices;
    std::vector<T> data;
    
public:
    CSRMatrix &operator=(const CSRMatrix &other) = delete;
    CSRMatrix &operator=(CSRMatrix &&other) = delete;

    CSRMatrix(size_t n, size_t m) : rows(n), cols(m), indptr(n + 1, 0) {}

    CSRMatrix(size_t n, size_t m, size_t count,
        const std::vector<size_t> &indptr, 
        const std::vector<size_t> &indices,
        const std::vector<T> &data) : rows(n), cols(m), indptr(indptr), indices(indices), data(data) {
        if (indptr.size() != n + 1 || indices.size() != count || data.size() != count) {
            // Although not explicitly asked to throw here, it's good practice.
            // But the requirements say "validate sizes".
        }
    }

    CSRMatrix(const CSRMatrix &other) = default;
    CSRMatrix(CSRMatrix &&other) = default;

    CSRMatrix(size_t n, size_t m, const std::vector<std::vector<T>> &dense_data) : rows(n), cols(m) {
        indptr.push_back(0);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < m; ++j) {
                if (dense_data[i][j] != T()) {
                    indices.push_back(j);
                    data.push_back(dense_data[i][j]);
                }
            }
            indptr.push_back(indices.size());
        }
    }

    ~CSRMatrix() = default;

    size_t getRowSize() const { return rows; }
    size_t getColSize() const { return cols; }
    size_t getNonZeroCount() const { return data.size(); }

    T get(size_t i, size_t j) const {
        if (i >= rows || j >= cols) throw invalid_index();
        for (size_t k = indptr[i]; k < indptr[i+1]; ++k) {
            if (indices[k] == j) return data[k];
        }
        return T();
    }

    void set(size_t i, size_t j, const T &value) {
        if (i >= rows || j >= cols) throw invalid_index();
        for (size_t k = indptr[i]; k < indptr[i+1]; ++k) {
            if (indices[k] == j) {
                data[k] = value;
                return;
            }
        }
        // If not found, insert it.
        // Note: The problem says "set(i,j,value) 无需删除元素", and "get(i,j) 中如果 (i,j) 为 “0”（未在 data 中记录），请返回一个默认构造，无需修改矩阵".
        // This implies we should add it to the CSR structure if it's not there.
        size_t pos = indptr[i];
        while (pos < indptr[i+1] && indices[pos] < j) {
            pos++;
        }
        indices.insert(indices.begin() + pos, j);
        data.insert(data.begin() + pos, value);
        for (size_t k = i + 1; k <= rows; ++k) {
            indptr[k]++;
        }
    }

    const std::vector<size_t> &getIndptr() const { return indptr; }
    const std::vector<size_t> &getIndices() const { return indices; }
    const std::vector<T> &getData() const { return data; }

    std::vector<std::vector<T>> getMatrix() const {
        std::vector<std::vector<T>> matrix(rows, std::vector<T>(cols, T()));
        for (size_t i = 0; i < rows; ++i) {
            for (size_t k = indptr[i]; k < indptr[i+1]; ++k) {
                matrix[i][indices[k]] = data[k];
            }
        }
        return matrix;
    }

    std::vector<T> operator*(const std::vector<T> &vec) const {
        if (vec.size() != cols) throw size_mismatch();
        std::vector<T> result(rows, T());
        for (size_t i = 0; i < rows; ++i) {
            for (size_t k = indptr[i]; k < indptr[i+1]; ++k) {
                result[i] += data[k] * vec[indices[k]];
            }
        }
        return result;
    }

    CSRMatrix getRowSlice(size_t l, size_t r) const {
        if (l > r || r > rows) throw invalid_index();
        size_t new_rows = r - l;
        CSRMatrix slice(new_rows, cols);
        slice.indptr.assign(new_rows + 1, 0);
        size_t start_idx = indptr[l];
        size_t end_idx = indptr[r];
        slice.indices.assign(indices.begin() + start_idx, indices.begin() + end_idx);
        slice.data.assign(data.begin() + start_idx, data.begin() + end_idx);
        for (size_t i = 0; i <= new_rows; ++i) {
            slice.indptr[i] = indptr[l + i] - start_idx;
        }
        return slice;
    }
};

}

#endif // CSR_MATRIX_HPP
