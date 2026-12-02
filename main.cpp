#include <iostream>
#include <array>
#include <cstdint>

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
        };

};



int main(){
    return 0;
}