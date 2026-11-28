#include "puzzlevania.h"
#include <cassert>
#include <cstdlib>
#include <iostream>

void test_at_least_two_alive() {
    std::cout << "Unit test 1: at_least_two_alive\n";
    for (int a = 0; a <= 1; ++a) {
        for (int b = 0; b <= 1; ++b) {
            for (int c = 0; c <= 1; ++c) {
                assert(at_least_two_alive(a, b, c) == (a + b + c >= 2));
                std::cout << "  Aaron=" << a << ", Bob=" << b
                          << ", Charlie=" << c << " passed (1 = alive).\n";
            }
        }
    }
}

// Replay each random draw to check the intended target on hits and misses.
static void check_shot(void (*shoot)(bool&, bool&), bool first, bool second,
                       int accuracy, bool skip, const char* description) {
    for (unsigned seed = 0; seed < 100; ++seed) {
        std::srand(seed);
        bool hit = std::rand() % 100 < accuracy && !skip;
        bool first_after = first, second_after = second;
        std::srand(seed);
        shoot(first_after, second_after);
        assert(second_after == (second && !hit));
        assert(first_after == (first && (second || !hit)));
    }
    std::cout << "  " << description << " passed.\n";
}

void test_Aaron_shoots1() {
    std::cout << "Unit test 2: Aaron_shoots1\n";
    check_shot(Aaron_shoots1, true, true, AARON_ACCURACY, false, "Both alive: target Charlie");
    check_shot(Aaron_shoots1, false, true, AARON_ACCURACY, false, "Only Charlie alive");
    check_shot(Aaron_shoots1, true, false, AARON_ACCURACY, false, "Only Bob alive");
}

void test_Bob_shoots() {
    std::cout << "Unit test 3: Bob_shoots\n";
    check_shot(Bob_shoots, true, true, BOB_ACCURACY, false, "Both alive: target Charlie");
    check_shot(Bob_shoots, false, true, BOB_ACCURACY, false, "Only Charlie alive");
    check_shot(Bob_shoots, true, false, BOB_ACCURACY, false, "Only Aaron alive");
}

void test_Charlie_shoots() {
    std::cout << "Unit test 4: Charlie_shoots\n";
    bool aaron = true, bob = true;
    Charlie_shoots(aaron, bob);
    assert(aaron && !bob);
    std::cout << "  Both alive: target Bob passed.\n";
    Charlie_shoots(aaron, bob);
    assert(!aaron && !bob);
    std::cout << "  Only Aaron alive passed.\n";
    bob = true;
    Charlie_shoots(aaron, bob);
    assert(!aaron && !bob);
    std::cout << "  Only Bob alive passed.\n";
}

void test_Aaron_shoots2() {
    std::cout << "Unit test 5: Aaron_shoots2\n";
    check_shot(Aaron_shoots2, true, true, AARON_ACCURACY, true, "Both alive: intentional miss");
    check_shot(Aaron_shoots2, false, true, AARON_ACCURACY, false, "Only Charlie alive");
    check_shot(Aaron_shoots2, true, false, AARON_ACCURACY, false, "Only Bob alive");
}
