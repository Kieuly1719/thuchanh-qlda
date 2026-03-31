#include "vector.hh"

#include <cassert>

FloatVector::FloatVector()
    : _data(nullptr), _size(0), _capacity(0)
{
    _realloc(4);
}

FloatVector::FloatVector(const FloatVector &other)
    : _data(nullptr), _size(other._size), _capacity(other._capacity)
{
    if (_capacity == 0) {
        return;
    }

    _data = new float[_capacity];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }
}

void FloatVector::_realloc(size_t new_capacity)
{
    if (new_capacity == 0) {
        new_capacity = 1;
    }

    float *new_data = new float[new_capacity];
    size_t new_size = (_size < new_capacity) ? _size : new_capacity;

    for (size_t i = 0; i < new_size; ++i) {
        new_data[i] = _data[i];
    }

    delete[] _data;
    _data = new_data;
    _capacity = new_capacity;
    _size = new_size;
}

void FloatVector::push(float n)
{
    if (_size == _capacity) {
        _realloc((_capacity == 0) ? 1 : (_capacity * 2));
    }

    _data[_size++] = n;
}

float FloatVector::pop()
{
    assert(_size > 0);
    --_size;
    return _data[_size];
}

float &FloatVector::operator[](size_t idx)
{
    assert(idx < _size);
    return _data[idx];
}

float FloatVector::operator[](size_t idx) const
{
    assert(idx < _size);
    return _data[idx];
}

FloatVector &FloatVector::operator=(const FloatVector other)
{
    if (_capacity != other._capacity) {
        delete[] _data;
        _data = (other._capacity == 0) ? nullptr : new float[other._capacity];
        _capacity = other._capacity;
    }

    _size = other._size;
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }

    return *this;
}

bool FloatVector::operator==(const FloatVector &other) const
{
    if (_size != other._size) {
        return false;
    }

    for (size_t i = 0; i < _size; ++i) {
        if (_data[i] != other._data[i]) {
            return false;
        }
    }

    return true;
}

FloatVector FloatVector::operator*(float n) const
{
    FloatVector result;
    if (result._capacity < _size) {
        result._realloc(_size);
    }

    result._size = _size;
    for (size_t i = 0; i < _size; ++i) {
        result._data[i] = _data[i] * n;
    }

    return result;
}

FloatVector FloatVector::operator+(float n) const
{
    FloatVector result;
    if (result._capacity < _size) {
        result._realloc(_size);
    }

    result._size = _size;
    for (size_t i = 0; i < _size; ++i) {
        result._data[i] = _data[i] + n;
    }

    return result;
}

FloatVector::~FloatVector()
{
    delete[] _data;
}

size_t FloatVector::get_size() const
{
    return _size;
}

size_t FloatVector::get_capacity() const
{
    return _capacity;
}

ds = new array()