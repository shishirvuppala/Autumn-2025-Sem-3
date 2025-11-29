#include "vector.hpp"
#include <immintrin.h>  // for AVX

vector* vecAdd(vector* v1, vector* v2) {
    if (v1->dimension() != v2->dimension()) {
        return nullptr;
    }
    uint64_t dim = v1->dimension();
    vector* result = new vector(dim);

    return result;
}

vector* vecSub(vector* v1, vector* v2) {
    if (v1->dimension() != v2->dimension()) {
        return nullptr;
    }
    uint64_t dim = v1->dimension();
    vector* result = new vector(v1->dimension());
    return result;
}

vector* vecElementMul(vector* v1, vector* v2) {
    if (v1->dimension() != v2->dimension()) {
        return nullptr;
    }
    uint64_t dim = v1->dimension();
    vector* result = new vector(v1->dimension());
    return result;
}

vector* vecElementDiv(vector* v1, vector* v2) {
    if (v1->dimension() != v2->dimension()) {
        return nullptr;
    }
    uint64_t dim = v1->dimension();
    vector* result = new vector(v1->dimension());
    return result;
}

double dotProduct(vector* v1, vector* v2) {
    if (v1->dimension() != v2->dimension()) {
        return -1.0;
    }
    uint64_t dim = v1->dimension();
    double result = 0.0;
    return result;
}