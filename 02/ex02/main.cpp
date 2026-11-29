#include "Fixed.hpp"
#include <iostream>

static int g_failed = 0;

// 실패 개수를 세고 [OK] / [KO]를 붙인다
static const char *mark(bool ok)
{
    if (!ok)
        g_failed++;
    return ok ? "[OK] " : "[KO] ";
}

// 고정소수점 값 비교 (기댓값은 1/256 단위로 정확히 표현되는 수만 사용)
static void checkValue(const char *name, const Fixed &actual, float expected)
{
    const float got = actual.toFloat();

    std::cout << mark(got == expected) << name
              << " : expected " << expected << ", got " << got << std::endl;
}

static void checkBool(const char *name, bool actual, bool expected)
{
    std::cout << mark(actual == expected) << name
              << " : expected " << (expected ? "true" : "false")
              << ", got " << (actual ? "true" : "false") << std::endl;
}

static void subjectExample(void)
{
    std::cout << "===== subject example =====" << std::endl;

    Fixed a;
    Fixed const b( Fixed( 5.05f ) * Fixed( 2 ) );

    std::cout << a << std::endl;
    std::cout << ++a << std::endl;
    std::cout << a << std::endl;
    std::cout << a++ << std::endl;
    std::cout << a << std::endl;

    std::cout << b << std::endl;

    std::cout << Fixed::max( a, b ) << std::endl;
}

static void testComparison(void)
{
    std::cout << "===== comparison =====" << std::endl;

    const Fixed small(1.5f);
    const Fixed big(2.25f);
    const Fixed same(1.5f);
    const Fixed negative(-3.5f);

    checkBool("1.5 >  2.25", small > big, false);
    checkBool("2.25 > 1.5 ", big > small, true);
    checkBool("1.5 >  1.5 ", small > same, false);
    checkBool("1.5 <  2.25", small < big, true);
    checkBool("2.25 < 1.5 ", big < small, false);
    checkBool("1.5 <  1.5 ", small < same, false);
    checkBool("1.5 >= 1.5 ", small >= same, true);
    checkBool("1.5 >= 2.25", small >= big, false);
    checkBool("2.25 >= 1.5", big >= small, true);
    checkBool("1.5 <= 1.5 ", small <= same, true);
    checkBool("2.25 <= 1.5", big <= small, false);
    checkBool("1.5 <= 2.25", small <= big, true);
    checkBool("1.5 == 1.5 ", small == same, true);
    checkBool("1.5 == 2.25", small == big, false);
    checkBool("1.5 != 2.25", small != big, true);
    checkBool("1.5 != 1.5 ", small != same, false);
    checkBool("-3.5 < 1.5 ", negative < small, true);
    checkBool("-3.5 > 1.5 ", negative > small, false);

    // 가장 작은 차이(raw 1)도 구분해야 한다
    Fixed zero;
    Fixed epsilon;
    epsilon.setRawBits(1);
    checkBool("epsilon > 0", epsilon > zero, true);
    checkBool("epsilon == 0", epsilon == zero, false);
}

static void testArithmetic(void)
{
    std::cout << "===== arithmetic =====" << std::endl;

    const Fixed x(1.5f);
    const Fixed y(2.25f);

    checkValue("1.5 + 2.25", x + y, 3.75f);
    checkValue("1.5 - 2.25", x - y, -0.75f);
    checkValue("1.5 * 2.25", x * y, 3.375f);
    checkValue("2.25 / 1.5", y / x, 1.5f);
    checkValue("1.5 unchanged ", x, 1.5f);
    checkValue("2.25 unchanged", y, 2.25f);

    checkValue("-3.5 * 2", Fixed(-3.5f) * Fixed(2), -7.0f);
    checkValue("7 / -2", Fixed(7) / Fixed(-2), -3.5f);
    checkValue("0.5 * 0.5", Fixed(0.5f) * Fixed(0.5f), 0.25f);
    checkValue("1 / 3 (nearest step)", Fixed(1) / Fixed(3), 85.0f / 256.0f);
    checkValue("1.5 + 2.25 * 2", x + y * Fixed(2), 6.0f);
    checkValue("1.5 + 1.5 + 1.5", x + x + x, 4.5f);
    // raw끼리 int로 곱하면 넘치는 크기
    checkValue("1000 * 1000", Fixed(1000) * Fixed(1000), 1000000.0f);
    checkValue("100000 / 4", Fixed(100000) / Fixed(4), 25000.0f);
}

static void testIncrementDecrement(void)
{
    std::cout << "===== increment / decrement =====" << std::endl;

    const float step = 1.0f / 256.0f;
    Fixed v(1);

    checkValue("++v returns new value", ++v, 1.0f + step);
    checkValue("v after ++v          ", v, 1.0f + step);
    checkValue("v++ returns old value", v++, 1.0f + step);
    checkValue("v after v++          ", v, 1.0f + 2 * step);
    checkValue("--v returns new value", --v, 1.0f + step);
    checkValue("v after --v          ", v, 1.0f + step);
    checkValue("v-- returns old value", v--, 1.0f + step);
    checkValue("v after v--          ", v, 1.0f);

    // 전위 연산자는 자기 자신의 참조를 반환하므로 겹쳐 쓸 수 있다
    ++(++v);
    checkValue("v after ++(++v)      ", v, 1.0f + 2 * step);
    --(--v);
    checkValue("v after --(--v)      ", v, 1.0f);

    Fixed zero;
    checkValue("--0 goes negative    ", --zero, -step);
    checkBool("1 + epsilon > 1      ", ++Fixed(1) > Fixed(1), true);
}

static void testMinMax(void)
{
    std::cout << "===== min / max =====" << std::endl;

    Fixed low(1);
    Fixed high(2);

    checkValue("min(1, 2)", Fixed::min(low, high), 1.0f);
    checkValue("min(2, 1)", Fixed::min(high, low), 1.0f);
    checkValue("max(1, 2)", Fixed::max(low, high), 2.0f);
    checkValue("max(2, 1)", Fixed::max(high, low), 2.0f);

    // 복사본이 아니라 원본의 참조를 돌려줘야 한다
    checkBool("min returns the original", &Fixed::min(low, high) == &low, true);
    checkBool("max returns the original", &Fixed::max(low, high) == &high, true);

    const Fixed constLow(-5);
    const Fixed constHigh(5);

    checkValue("const min(-5, 5)", Fixed::min(constLow, constHigh), -5.0f);
    checkValue("const max(-5, 5)", Fixed::max(constLow, constHigh), 5.0f);
    checkBool("const min returns the original",
              &Fixed::min(constLow, constHigh) == &constLow, true);
    checkBool("const max returns the original",
              &Fixed::max(constLow, constHigh) == &constHigh, true);

    // const 객체를 섞어도 컴파일되고 올바른 값이 나온다
    checkValue("mixed min(1, const 5)", Fixed::min(low, constHigh), 1.0f);
    checkValue("mixed max(const -5, 2)", Fixed::max(constLow, high), 2.0f);

    // 임시 객체도 받을 수 있어야 한다
    checkValue("max of temporaries", Fixed::max(Fixed(3), Fixed(4)), 4.0f);

    // 비-const 버전은 돌려받은 참조로 원본을 수정할 수 있다
    Fixed::max(low, high) = Fixed(10);
    checkValue("assign through max (high)", high, 10.0f);
    checkValue("low is untouched         ", low, 1.0f);
}

int main( void )
{
    subjectExample();
    testComparison();
    testArithmetic();
    testIncrementDecrement();
    testMinMax();

    std::cout << "===== result =====" << std::endl;
    if (g_failed == 0)
        std::cout << "ALL OK" << std::endl;
    else
        std::cout << g_failed << " test(s) KO" << std::endl;

    return g_failed == 0 ? 0 : 1;
}
