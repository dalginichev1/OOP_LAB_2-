#include <cstddef>
#include <algorithm>
#include <string>
#include <stdexcept>
#include "array.hpp"

unsigned char* const BASE_ARRAY = new unsigned char[0];

void Array::clear()
{
    delete[] array;
    array = nullptr;
}

void Array::copyFrom(const Array& other)
{
    _size = other._size;
    array = new unsigned char[_size];
    std::copy(other.array, other.array + _size, array);
}

Array::Array(): _size(0), array(BASE_ARRAY) {};

Array::Array(size_t size, unsigned char value): _size(size), array(nullptr)
{
    array = new unsigned char[_size];
    std::fill(array, array + _size, value);
}

Array::Array(const std::initializer_list<unsigned char>& t)
{
    array = new unsigned char[_size];
    size_t i = 0;
    for (unsigned char value: t)
    {
        array[++i] = value;
    }

}

Array::Array(const Array& other): _size(0), array(nullptr)
{
    copyFrom(other);
}

Array::Array(Array&& other) noexcept: _size(other._size), array(other.array)
{
    other._size = 0;
    other.array = nullptr;
}

unsigned char Array::get(const size_t& index) const
{
    return array[index];
}

void Array::set(const size_t& index, const unsigned char& value) const
{
    array[index] = value;
}

size_t Array::size() const
{
    return _size;
}

bool Array::empty() const
{
    return _size == 0;
}

void Array::resize(size_t newSize, unsigned char value)
{
    unsigned char* newData = new unsigned char[newSize];

    std::copy(array, array + newSize, newData);

    clear();

    array = newData;
    _size = newSize;
}

Array::~Array() noexcept
{
    delete[] array;
    array = nullptr;
}