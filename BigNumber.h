#ifndef BigNumber_h
#define BigNumber_h
#include <iostream>
#include <array>
#include <cstdint>
#include <string>
#include <stdexcept>

using namespace std;

class BigNumber
{
public:
    static constexpr size_t m = 2048;
    static constexpr size_t w = 32; // B = 2^32
    static constexpr size_t N = m / w;
    array<uint32_t, N> number{};

    // Конструктори
    BigNumber() = default;

    BigNumber(uint32_t small);

    explicit BigNumber(const string &hex);

    // Арифметичні операції
    BigNumber operator+(const BigNumber &other) const;
    BigNumber operator-(const BigNumber &other) const;

    BigNumber operator*(const BigNumber &other) const;
    BigNumber LongSquare() const;

    BigNumber operator>>(size_t k) const;
    BigNumber operator<<(size_t k) const;

    void LongDivMod(const BigNumber &B, BigNumber &Q, BigNumber &R) const;

    BigNumber operator/(const BigNumber &other) const;
    BigNumber operator%(const BigNumber &other) const;

    BigNumber LongPower(const BigNumber &B) const;

    // Порівняння
    int LongCmp(const BigNumber &other) const;

    bool operator==(const BigNumber &other) const;
    bool operator!=(const BigNumber &other) const;
    bool operator<(const BigNumber &other) const;
    bool operator>(const BigNumber &other) const;
    bool operator<=(const BigNumber &other) const;
    bool operator>=(const BigNumber &other) const;

    // Інші методи
    bool GetBit(size_t pos) const;
    void SetBit(size_t pos);
    size_t BitLength() const;
    BigNumber LongMulOneDigit(uint32_t b) const;
    BigNumber LongShiftDigitsToHigh(size_t k) const;

    void from_hex(const string &hex);
    string to_hex() const;

    //Лабораторна робота 2
};
#endif