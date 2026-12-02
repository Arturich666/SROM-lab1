#include <iostream>
#include <array>
#include <cstdint>
#include <string>

using namespace std;

class BigNumber{
    public:
        static constexpr size_t m = 2048;
        static constexpr size_t w = 32; //B = 2^32
        static constexpr size_t N = m / w;
        array<uint32_t, N> number{};

        BigNumber() = default;
        
        BigNumber(uint32_t small){
            number[0] = small;
        }

        explicit BigNumber(const string& hex) {
        from_hex(hex);
    }

        BigNumber operator+(const BigNumber& other) const{
            BigNumber result;
            uint32_t carry = 0;
            for(size_t i = 0; i < N; i++){
                uint64_t temp = static_cast<uint64_t>(number[i]) + other.number[i] + carry;
                result.number[i] = static_cast<uint32_t>(temp & 0xFFFFFFFF);
                carry = static_cast<uint32_t>(temp >> w);
            }
            return result;
        }

        void from_hex(const string& hex) {
        number.fill(0);
        size_t word_idx = 0;
        size_t bit_shift = 0;

        for (int i = static_cast<int>(hex.size()) - 1; i >= 0; --i) {
            if (word_idx >= N) break;

            char c = hex[i];
            uint32_t val = 0;

            if (c >= '0' && c <= '9') val = c - '0';
            else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
            else continue;

            number[word_idx] |= (val << bit_shift);
            bit_shift += 4;

            if (bit_shift == 32) {
                bit_shift = 0;
                word_idx++;
            }
        }
    }

    string to_hex() const {
        const char digits[] = "0123456789ABCDEF";
        string res;
        bool started = false;

        for (int i = static_cast<int>(N) - 1; i >= 0; --i) {
            for (int shift = 28; shift >= 0; shift -= 4) {
                uint32_t nibble = (number[i] >> shift) & 0xF;

                if (nibble != 0 || started) {
                    res += digits[nibble];
                    started = true;
                }
            }
        }

        return started ? res : "0";
    }
};



int main(){
    cout << (BigNumber("FFFFFFFF") + BigNumber("1")).to_hex() << endl;   // 100000000
cout << (BigNumber("FFFFFFFFFFFFFFFF") + BigNumber("1")).to_hex() << endl; // 10000000000000000
cout << (BigNumber("0") + BigNumber("0")).to_hex() << endl;          // 0
}