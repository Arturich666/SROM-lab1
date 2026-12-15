#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "BigNumber.h"
#include <iostream>

static const BigNumber ZERO("0");
static const BigNumber ONE("1");
static const BigNumber N1("FFFFFFFF");
static const BigNumber N2("100000000");
static const BigNumber N3("DEADBEEF");
static const BigNumber N4("FFFFFFFFFFFFFFFF");
static const BigNumber N5("123456789ABCDEF0123456789ABCDEF");
static const BigNumber N6("FEDCBA9876543210FEDCBA9876543210");
static const BigNumber N7("ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789");

TEST_CASE("(a+b)*c == c*(a+b) == a*c + b*c", "[prop1]")
{
    SECTION("Конкретні числа")
    {
        REQUIRE((N1 + N3) * N2 == N2 * (N1 + N3));
        REQUIRE((N1 + N3) * N2 == N1 * N2 + N3 * N2);
        REQUIRE((N4 + N5) * N1 == N1 * (N4 + N5));
        REQUIRE((N4 + N5) * N1 == N4 * N1 + N5 * N1);
    }

}

TEST_CASE("n*a == a + a + ... + a  (n >= 100)", "[prop2]")
{
    SECTION("Конкретні n")
    {
        for (uint32_t n : {100u, 101u, 128u, 150u, 255u, 256u, 500u, 1000u})
        {
            BigNumber sum;                       // 0
            for (uint32_t i = 0; i < n; i++)
            {
                sum = sum + N5;
            }
            INFO("n = " << n);
            REQUIRE(BigNumber(n) * N5 == sum);
        }
    }

}

TEST_CASE("Інші властивості", "[props]")
{
    SECTION("Додавання: комутативність, асоціативність, віднімання як обернена дія")
    {
        // a + b == b + a
        REQUIRE(N2 + N3 == N3 + N2);
        REQUIRE(N4 + N5 == N5 + N4);
        REQUIRE(N1 + N4 == N4 + N1);

        // (a + b) - b == a
        REQUIRE((N6 + N7) - N7 == N6);
        REQUIRE((N3 + N4) - N4 == N3);

        // (a + b) + c == a + (b + c)
        REQUIRE((N1 + N4) + N5 == N1 + (N4 + N5));
        REQUIRE((N7 + N3) + N6 == N7 + (N3 + N6));
    }

    SECTION("Квадрат: a^2 == a*a, (a+b)^2 == a^2 + 2ab + b^2")
    {
        // a^2 == a * a
        REQUIRE(N2.LongSquare() == N2 * N2);
        REQUIRE(N3.LongSquare() == N3 * N3);

        // (a + b)^2 == a^2 + 2ab + b^2
        REQUIRE((N1 + N4).LongSquare() == N1.LongSquare() + N1 * N4 + N1 * N4 + N4.LongSquare());
        REQUIRE((N2 + N3).LongSquare() == N2.LongSquare() + N2 * N3 + N2 * N3 + N3.LongSquare());
    }
}