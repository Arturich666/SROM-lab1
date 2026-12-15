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

TEST_CASE("Порівняння", "[cmp]")
{
    SECTION("LongCmp")
    {
        REQUIRE(ZERO.LongCmp(ZERO) == 0);
        REQUIRE(ZERO.LongCmp(ONE) == -1);
        REQUIRE(ONE.LongCmp(ZERO) == 1);
        REQUIRE(N1.LongCmp(N1) == 0);
        REQUIRE(N1.LongCmp(N2) == -1);
        REQUIRE(N2.LongCmp(N1) == 1);
        REQUIRE(N3.LongCmp(N4) == -1);
        REQUIRE(N4.LongCmp(N5) == -1);
        REQUIRE(N5.LongCmp(N5) == 0);
        REQUIRE(N5.LongCmp(N6) == -1);
        REQUIRE(N6.LongCmp(N5) == 1);
        REQUIRE(N7.LongCmp(N6) == 1);
        REQUIRE(N6.LongCmp(N7) == -1);
    }

    SECTION("Оператори: менше")
    {
        REQUIRE(N1 < N2);
        REQUIRE(N1 <= N2);
        REQUIRE(N1 != N2);
        REQUIRE_FALSE(N1 > N2);
        REQUIRE_FALSE(N1 >= N2);
        REQUIRE_FALSE(N1 == N2);
    }

    SECTION("Оператори: рівні")
    {
        BigNumber a("0000FFFFFFFF");
        REQUIRE(a == N1);
        REQUIRE(a <= N1);
        REQUIRE(a >= N1);
        REQUIRE_FALSE(a != N1);
        REQUIRE_FALSE(a < N1);
        REQUIRE_FALSE(a > N1);
    }

    SECTION("Оператори: більше")
    {
        REQUIRE(N7 > N6);
        REQUIRE(N7 >= N6);
        REQUIRE(N7 != N6);
        REQUIRE_FALSE(N7 < N6);
        REQUIRE_FALSE(N7 <= N6);
        REQUIRE_FALSE(N7 == N6);
    }
}

TEST_CASE("Hex", "[hex]")
{
    SECTION("Переведення рядка в число і назад")
    {
        REQUIRE(ZERO.to_hex() == "0");
        REQUIRE(ONE.to_hex() == "1");
        REQUIRE(N1.to_hex() == "FFFFFFFF");
        REQUIRE(N2.to_hex() == "100000000");
        REQUIRE(N3.to_hex() == "DEADBEEF");
        REQUIRE(N4.to_hex() == "FFFFFFFFFFFFFFFF");
        REQUIRE(N5.to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE(N6.to_hex() == "FEDCBA9876543210FEDCBA9876543210");
        REQUIRE(N7.to_hex() == "ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789");
    }

    SECTION("Ведучі нулі, регістр, порожній рядок")
    {
        REQUIRE(BigNumber("0000ABC").to_hex() == "ABC");
        REQUIRE(BigNumber("000000").to_hex() == "0");
        REQUIRE(BigNumber("").to_hex() == "0");
        REQUIRE(BigNumber("abcdef").to_hex() == "ABCDEF");
        REQUIRE(BigNumber("aBcDeF0123").to_hex() == "ABCDEF0123");
    }
}

TEST_CASE("Додавання", "[add]")
{
    SECTION("Малі числа і нуль")
    {
        REQUIRE((ZERO + ZERO).to_hex() == "0");
        REQUIRE((ZERO + N5).to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((N5 + ZERO).to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((ONE + ONE).to_hex() == "2");
        REQUIRE((N3 + ONE).to_hex() == "DEADBEF0");
        REQUIRE((N3 + N3).to_hex() == "1BD5B7DDE");
    }

    SECTION("Великі числа")
    {
        REQUIRE((N5 + N6).to_hex() == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
        REQUIRE((N6 + N7).to_hex() == "ABCDEF0123456789ABCDEF012345678AAAAAA9999999999AAAAAA99999999999");
        REQUIRE((N7 + N7).to_hex() == "1579BDE02468ACF13579BDE02468ACF13579BDE02468ACF13579BDE02468ACF12");
        REQUIRE((N5 + N7).to_hex() == "ABCDEF0123456789ABCDEF0123456789ACF13468ACF13578ACF13468ACF13578");
        REQUIRE((N4 + N7).to_hex() == "ABCDEF0123456789ABCDEF0123456789ABCDEF012345678AABCDEF0123456788");
    }
}

TEST_CASE("Віднімання", "[sub]")
{
    SECTION("Малі числа і нуль")
    {
        REQUIRE((N5 - ZERO).to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((N5 - N5).to_hex() == "0");
        REQUIRE((N3 - ONE).to_hex() == "DEADBEEE");
        REQUIRE((N1 - N1).to_hex() == "0");
    }

    SECTION("Великі числа")
    {
        REQUIRE((N7 - N6).to_hex() == "ABCDEF0123456789ABCDEF0123456788ACF13468ACF13578ACF13468ACF13579");
        REQUIRE((N7 - N5).to_hex() == "ABCDEF0123456789ABCDEF0123456789AAAAA9999999999AAAAAA9999999999A");
        REQUIRE((N7 - N1).to_hex() == "ABCDEF0123456789ABCDEF0123456789ABCDEF0123456789ABCDEF002345678A");
        REQUIRE((N7 - N7).to_hex() == "0");
    }

    SECTION("Від меншого віднімається більше: виняток")
    {
        REQUIRE_THROWS_AS(ZERO - ONE, underflow_error);
        REQUIRE_THROWS_AS(N1 - N2, underflow_error);
        REQUIRE_THROWS_AS(N5 - N6, underflow_error);
    }
}

TEST_CASE("Множення", "[mul]")
{
    SECTION("Нуль і одиниця")
    {
        REQUIRE((ZERO * N5).to_hex() == "0");
        REQUIRE((N5 * ZERO).to_hex() == "0");
        REQUIRE((ONE * N5).to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((ZERO * ZERO).to_hex() == "0");
    }

    SECTION("Межі слів")
    {
        REQUIRE((N1 * N1).to_hex() == "FFFFFFFE00000001");
        REQUIRE((N2 * N2).to_hex() == "10000000000000000");
        REQUIRE((N4 * N4).to_hex() == "FFFFFFFFFFFFFFFE0000000000000001");
        REQUIRE((N3 * N4).to_hex() == "DEADBEEEFFFFFFFF21524111");
    }

    SECTION("Великі числа")
    {
        REQUIRE((N3 * N5).to_hex() == "FD5BDEEDCBA98677BCFFFFEDCBA98676BFA421");
        REQUIRE((N5 * N6).to_hex() == "121FA00AD77D742247ACC9140513B74458FAB20783AF1222236D88FE5618CF0");
        REQUIRE((N6 * N5).to_hex() == "121FA00AD77D742247ACC9140513B74458FAB20783AF1222236D88FE5618CF0");
        REQUIRE((N5 * N7).to_hex() == "C379AAABF61186275F4787532380F34D379BB94E5ADEDA4D379BB94E5ADEDA4C74220EA264CD5425D85431FB375DE7");
    }
}

TEST_CASE("Піднесення до квадрату", "[square]")
{
    SECTION("Малі числа")
    {
        REQUIRE(ZERO.LongSquare().to_hex() == "0");
        REQUIRE(ONE.LongSquare().to_hex() == "1");
        REQUIRE(N1.LongSquare().to_hex() == "FFFFFFFE00000001");
        REQUIRE(N4.LongSquare().to_hex() == "FFFFFFFFFFFFFFFE0000000000000001");
    }

    SECTION("Великі числа")
    {
        REQUIRE(N5.LongSquare().to_hex() == "14B66DC33F6ACDCA878D6495A927AB94D0F77FE1940EEDCA5E20890F2A521");
        REQUIRE(N7.LongSquare().to_hex() == "734CC2F42C145556A0BC301AC7E231FDCE2B9D4163B00EA4FB9B0A67FF7DEB4B4270F1A643231D461501847FA755409EE79217590B8763F7BA22AA326FB98751");
    }
}

TEST_CASE("Ділення і остача", "[div]")
{

    SECTION("N6 / N2")
    {
        BigNumber Q, R;
        N6.LongDivMod(N2, Q, R);
        REQUIRE(Q.to_hex() == "FEDCBA9876543210FEDCBA98");
        REQUIRE(R.to_hex() == "76543210");
        REQUIRE((N6 / N2).to_hex() == "FEDCBA9876543210FEDCBA98");
        REQUIRE((N6 % N2).to_hex() == "76543210");
    }

    SECTION("N7 / N3")
    {
        BigNumber Q, R;
        N7.LongDivMod(N3, Q, R);
        REQUIRE(Q.to_hex() == "C58352F703A63AAD3F689D68D8B41BCBFDE455206B422CE904DE4BAC");
        REQUIRE(R.to_hex() == "505719F5");
        REQUIRE((N7 / N3).to_hex() == "C58352F703A63AAD3F689D68D8B41BCBFDE455206B422CE904DE4BAC");
        REQUIRE((N7 % N3).to_hex() == "505719F5");
    }

    SECTION("N5 / ONE")
    {
        BigNumber Q, R;
        N5.LongDivMod(ONE, Q, R);
        REQUIRE(Q.to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE(R.to_hex() == "0");
        REQUIRE((N5 / ONE).to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((N5 % ONE).to_hex() == "0");
    }

    SECTION("N5 / N5")
    {
        BigNumber Q, R;
        N5.LongDivMod(N5, Q, R);
        REQUIRE(Q.to_hex() == "1");
        REQUIRE(R.to_hex() == "0");
        REQUIRE((N5 / N5).to_hex() == "1");
        REQUIRE((N5 % N5).to_hex() == "0");
    }

    SECTION("N5 / N6")
    {
        BigNumber Q, R;
        N5.LongDivMod(N6, Q, R);
        REQUIRE(Q.to_hex() == "0");
        REQUIRE(R.to_hex() == "123456789ABCDEF0123456789ABCDEF");
        REQUIRE((N5 / N6).to_hex() == "0");
        REQUIRE((N5 % N6).to_hex() == "123456789ABCDEF0123456789ABCDEF");
    }

    SECTION("N3 / N7")
    {
        BigNumber Q, R;
        N3.LongDivMod(N7, Q, R);
        REQUIRE(Q.to_hex() == "0");
        REQUIRE(R.to_hex() == "DEADBEEF");
        REQUIRE((N3 / N7).to_hex() == "0");
        REQUIRE((N3 % N7).to_hex() == "DEADBEEF");
    }

    SECTION("ZERO / N3")
    {
        BigNumber Q, R;
        ZERO.LongDivMod(N3, Q, R);
        REQUIRE(Q.to_hex() == "0");
        REQUIRE(R.to_hex() == "0");
        REQUIRE((ZERO / N3).to_hex() == "0");
        REQUIRE((ZERO % N3).to_hex() == "0");
    }


    SECTION("Ділення на нуль: виняток")
    {
        BigNumber Q, R;
        REQUIRE_THROWS_AS(N5.LongDivMod(ZERO, Q, R), domain_error);
        REQUIRE_THROWS_AS(ZERO.LongDivMod(ZERO, Q, R), domain_error);
        REQUIRE_THROWS_AS(N5 / ZERO, domain_error);
        REQUIRE_THROWS_AS(N5 % ZERO, domain_error);
    }
}

TEST_CASE("Піднесення до степеня", "[pow]")
{
    SECTION("Малі степені")
    {
        REQUIRE(N3.LongPower(BigNumber("2")).to_hex() == "C1B1CD12216DA321");
        REQUIRE(N3.LongPower(BigNumber("3")).to_hex() == "A87BA574196F934A6FBAC9CF");
        REQUIRE(N6.LongPower(BigNumber("4")).to_hex() == "FB7AA8E8707772F9E9FD59F010C46A2FC50DE02C7F411CF772E7964BC32E4963FF19866C033197ACE9A1653AAD5465F163E4ACC732DDF1E7DD0066D1A4810000");
        REQUIRE(N1.LongPower(BigNumber("7")).to_hex() == "FFFFFFF900000014FFFFFFDD00000022FFFFFFEB00000006FFFFFFFF");
        REQUIRE(BigNumber("2").LongPower(BigNumber("64")).to_hex() == "1" + string(25, '0'));
        REQUIRE(BigNumber("3").LongPower(BigNumber("14")).to_hex() == "CFD41B91");
        REQUIRE(BigNumber("A").LongPower(BigNumber("14")).to_hex() == "56BC75E2D63100000");
    }

    SECTION("Граничні випадки")
    {
        REQUIRE(N5.LongPower(ZERO).to_hex() == "1");
        REQUIRE(N5.LongPower(ONE).to_hex() == N5.to_hex());
        REQUIRE(ZERO.LongPower(BigNumber("5")).to_hex() == "0");
        REQUIRE(ONE.LongPower(N7).to_hex() == "1");
        REQUIRE(ZERO.LongPower(N7).to_hex() == "0");
    }
}