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

    BigNumber(uint32_t small)
    {
        number[0] = small;
    }

    explicit BigNumber(const string &hex)
    {
        from_hex(hex);
    }

    BigNumber operator+(const BigNumber &other) const
    {
        BigNumber result;
        uint32_t carry = 0;
        for (size_t i = 0; i < N; i++)
        {
            uint64_t temp = static_cast<uint64_t>(number[i]) + other.number[i] + carry;
            result.number[i] = static_cast<uint32_t>(temp & 0xFFFFFFFF);
            carry = static_cast<uint32_t>(temp >> w);
        }
        return result;
    }
    // Арифметичні операції
    BigNumber operator-(const BigNumber &other) const
    {
        BigNumber result;
        uint32_t borrow = 0;

        for (size_t i = 0; i < N; i++)
        {
            int64_t temp = static_cast<int64_t>(number[i]) - static_cast<int64_t>(other.number[i]) - borrow;

            if (temp >= 0)
            {
                result.number[i] = static_cast<uint32_t>(temp);
                borrow = 0;
            }
            else
            {
                result.number[i] = static_cast<uint32_t>(temp + (static_cast<int64_t>(1) << w));
                borrow = 1;
            }
        }

        if (borrow == 1)
        {
            throw underflow_error("A < B");
        }
        return result;
    }

    BigNumber LongMulOneDigit(uint32_t b) const
    {
        BigNumber result;
        uint32_t carry = 0;
        for (size_t i = 0; i < N; i++)
        {
            uint64_t temp = static_cast<uint64_t>(number[i]) * b + carry;
            result.number[i] = static_cast<uint32_t>(temp & 0xFFFFFFFF);
            carry = static_cast<uint32_t>(temp >> w);
        }
        return result;
    }

    BigNumber LongShiftDigitsToHigh(size_t k) const
    {
        BigNumber result;
        for (size_t i = 0; i + k < N; i++)
        {
            result.number[i + k] = number[i];
        }
        return result;
    }

    BigNumber operator*(const BigNumber &other) const
    {
        BigNumber result;
        for (size_t i = 0; i < N; i++)
        {
            BigNumber temp = LongMulOneDigit(other.number[i]);
            temp = temp.LongShiftDigitsToHigh(i);
            result = result + temp;
        }
        return result;
    }

    BigNumber LongSquare()
    {
        return (*this) * (*this);
    }

    size_t BitLength() const
    {
        for (int i = static_cast<int>(N) - 1; i >= 0; --i)
        {
            if (this->number[i] != 0)
            {
                size_t bits = 0;
                uint32_t x = this->number[i];
                while (x != 0)
                {
                    bits++;
                    x >>= 1;
                }
                return static_cast<size_t>(i) * w + bits;
            }
        }
        return 0;
    }

    BigNumber operator>>(size_t k) const
    {
        BigNumber result;
        if (k >= m)
        {
            return result;
        }
        size_t word_shift = k / w;
        size_t bit_shift = k % w;

        for (size_t i = 0; i + word_shift < N; i++)
        {
            size_t src = i + word_shift;
            uint32_t v = number[src] >> bit_shift;
            if (bit_shift != 0 && src + 1 < N)
            {
                v |= number[src + 1] << (w - bit_shift);
            }
            result.number[i] = v;
        }
        return result;
    }

    BigNumber operator<<(size_t k) const
    {
        BigNumber result;
        if (k >= m)
        {
            return result;
        }
        size_t word_shift = k / w;
        size_t bit_shift = k % w;

        for (size_t i = word_shift; i < N; i++)
        {
            size_t src = i - word_shift;
            uint32_t value = number[src] << bit_shift;
            if (bit_shift != 0 && src > 0)
            {
                value |= number[src - 1] >> (w - bit_shift);
            }
            result.number[i] = value;
        }
        return result;
    }

    void SetBit(size_t pos)
    {
        if (pos < m)
        {
            this->number[pos / w] |= (static_cast<uint32_t>(1) << (pos % w));
        }
    }

    // A = B*Q + R, 0 <= R < B
    void LongDivMod(const BigNumber &B, BigNumber &Q, BigNumber &R) const
    {
        if (B.BitLength() == 0)
        {
            throw domain_error("Ділення на нуль");
        }
        size_t k = B.BitLength();
        R = *this;
        Q = BigNumber();

        while (R >= B)
        {
            size_t t = R.BitLength();
            BigNumber C = B << (t - k);
            if (R < C)
            {
                t = t - 1;
                C = B << (t - k);
            }
            R = R - C;
            Q.SetBit(t - k);
        }
    }

    BigNumber operator/(const BigNumber &other) const
    {
        BigNumber Q, R;
        LongDivMod(other, Q, R);
        return Q;
    }

    BigNumber operator%(const BigNumber &other) const
    {
        BigNumber Q, R;
        LongDivMod(other, Q, R);
        return R;
    }

    bool GetBit(size_t pos) const
    {
        if (pos >= m)
            return false;
        return (this->number[pos / w] >> (pos % w)) & 1;
    }

    BigNumber LongPower(const BigNumber &B) const
    {
        BigNumber C(1);
        size_t bits = B.BitLength();

        for (int i = static_cast<int>(bits) - 1; i >= 0; i--)
        {
            if (B.GetBit(i))
            {
                C = C * (*this);
            }
            if (i != 0)
            {
                C = C.LongSquare();
            }
        }
        return C;
    }

    // Порівняння

    int LongCmp(const BigNumber &other) const
    {
        int i = static_cast<int>(N) - 1;
        while (i >= 0 && this->number[i] == other.number[i])
        {
            i = i - 1;
        }
        if (i == -1)
        {
            return 0;
        }
        else
        {
            if (this->number[i] > other.number[i])
            {
                return 1;
            }
            else
            {
                return -1;
            }
        }
    }

    bool operator==(const BigNumber &other) const { return LongCmp(other) == 0; }
    bool operator!=(const BigNumber &other) const { return LongCmp(other) != 0; }
    bool operator<(const BigNumber &other) const { return LongCmp(other) < 0; }
    bool operator>(const BigNumber &other) const { return LongCmp(other) > 0; }
    bool operator<=(const BigNumber &other) const { return LongCmp(other) <= 0; }
    bool operator>=(const BigNumber &other) const { return LongCmp(other) >= 0; }

    // Інші методи
    void from_hex(const string &hex)
    {
        number.fill(0);
        size_t word_index = 0;
        size_t bit_shift = 0;

        for (int i = static_cast<int>(hex.size()) - 1; i >= 0; --i)
        {
            if (word_index >= N)
                break;

            char c = hex[i];
            uint32_t val = 0;

            if (c >= '0' && c <= '9')
                val = c - '0';
            else if (c >= 'a' && c <= 'f')
                val = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                val = c - 'A' + 10;
            else
                continue;

            number[word_index] |= (val << bit_shift);
            bit_shift += 4;

            if (bit_shift == 32)
            {
                bit_shift = 0;
                word_index++;
            }
        }
    }

    string to_hex() const
    {
        const char digits[] = "0123456789ABCDEF";
        string result;
        bool started = false;

        for (int i = static_cast<int>(N) - 1; i >= 0; --i)
        {
            for (int shift = 28; shift >= 0; shift -= 4)
            {
                uint32_t nibble = (number[i] >> shift) & 0xF;

                if (nibble != 0 || started)
                {
                    result += digits[nibble];
                    started = true;
                }
            }
        }

        if (!started)
        {
            return "0";
        }
        return result;
    }
};

int main()
{
    return 0;
}