#include <string>
#include <cstring>
#include <stdexcept>
#include "twelve.hpp"

Twelve::Twelve() : array(1, 0) {};

Twelve::Twelve(const size_t& n, unsigned char t): array(n, t) {};

Twelve::Twelve(const std::initializer_list<unsigned char>& t): array(t.size())
{
    size_t i = t.size() - 1;
    for (auto it: t)
    {
        array.set(i, it);
        --i;
    }
}

Twelve::Twelve(const std::string& s): array(1, 0)
{
    size_t start = 0;
    while (start < s.length() && s[start] == '0')
    {
        ++start;
    }

    size_t strSize = s.length() - start;
    array.resize(strSize);

    for (size_t i = 0; i < strSize; ++i)
    {
        char c = s[i + start];
        unsigned char value;
        if (c >= '0' && c <= '9')
        {
            value = c - '0';
        }
        else if (c == 'A' || c == 'a')
        {
            value = 10;
        }
        else if (c == 'B' || c == 'b')
        {
            value = 11;
        }
        else
        {
            throw std::invalid_argument("Invalid character");
        }

        array.set(strSize - i - 1, value);
    }
}

Twelve::Twelve(const Twelve& other): array(other.array) {}

Twelve::Twelve(Twelve&& other) noexcept: array(std::move(other.array)) {}

Twelve::~Twelve() noexcept {}

size_t Twelve::getSize(const Twelve& n) 
{
    return n.array.size();
}

int Twelve::compareAbsolute(const Twelve& a, const Twelve& b)
{
    if (a.array.size() > b.array.size()) return 1;
    if (a.array.size() < b.array.size()) return -1;

    for (int i = a.array.size() - 1; i >= 0; --i)
    {
        if (a.array.get(i) > b.array.get(i)) return 1;
        if (a.array.get(i) < b.array.get(i)) return -1;
    }

    return 0;
} 

Twelve Twelve::copy(const Twelve& n) 
{
    return Twelve(n);
}

Twelve Twelve::add(const Twelve& a, const Twelve& b)
{
    size_t maxSize = std::max(a.array.size(), b.array.size());
    Twelve result(maxSize + 1, 0);

    int carry = 0;
    for (size_t i = 0; i < maxSize; ++i)
    {
        int digit_a = (i < a.array.size()) ? a.array.get(i) : 0;
        int digit_b = (i < b.array.size()) ? b.array.get(i) : 0;

        int sum  = digit_a + digit_b + carry;
        result.array.set(i, sum % 12);
        carry = sum / 12;
    }

    if (carry > 0)
    {
        result.array.set(maxSize, carry);
    }
    else
    {
        size_t newSize = maxSize;

        while (newSize > 1 && result.array.get(newSize - 1) == 0)
        {
            --newSize;
        }
        result.array.resize(newSize);
    }

    return result;
}

Twelve Twelve::substract(const Twelve& a, const Twelve& b)
{
    int comp = compareAbsolute(a, b);

    if (comp < 0)
    {
        throw std::invalid_argument("Negative nber in substraction result");
    }
    if (comp == 0)
    {
        return Twelve(1, 0);
    }

    size_t maxSize = a.array.size();
    Twelve result(maxSize, 0);

    int borrow = 0;

    for (size_t i = 0; i < maxSize; ++i)
    {
        int digit_a = a.array.get(i);
        int digit_b = (i < b.array.size()) ? b.array.get(i) : 0;

        int difference = digit_a - digit_b - borrow;

        if (difference < 0)
        {
            difference += 12;
            borrow = 1;
        }

        else
        {
            borrow = 0;
        }

        result.array.set(i, difference);
    }

    size_t newSize = maxSize;
    while(newSize > 1 && result.array.get(newSize - 1) == 0)
    {
        --newSize;
    }

    result.array.resize(newSize);

    return result;
}

bool Twelve::lessThan(const Twelve& a, const Twelve& b) 
{
    if (a.array.size() > b.array.size())
    {
        return false;
    }

    if (a.array.size() < b.array.size())
    {
        return true;
    }

    for (int i = a.array.size() - 1; i >= 0; --i)
    {
        if (a.array.get(i) > b.array.get(i))
        {
            return false;
        }
        else if (a.array.get(i) < b.array.get(i))
        {
            return true;
        }
    }

    return false;
}

bool Twelve::greaterThan(const Twelve& a, const Twelve& b) 
{
    return lessThan(b, a);
}

bool Twelve::equals(const Twelve& a, const Twelve& b) 
{
    return !greaterThan(a, b) && !greaterThan(b, a);
}

std::string Twelve::toString(const Twelve& n)
{
    if (n.array.empty() || (n.array.size() == 1 && n.array.get(0) == 0))
    {
        return "0";
    }

    std::string result;

    for (int i = n.array.size() - 1; i >= 0; --i)
    {
        unsigned char digit = n.array.get(i);
        if (digit < 10)
        {
            result += ('0' + digit);
        }
        else
        {
            result += ('A' + (digit - 10));
        }
    }

    return result;
}

