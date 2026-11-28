#include "puzzlevania.h"
#include <cassert>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>

bool at_least_two_alive(bool a, bool b, bool c) {
    return (a && b) || (a && c) || (b && c);
}

bool hit_target(int accuracy) {
    assert(accuracy >= 0 && accuracy <= 100);
    return std::rand() % 100 < accuracy;
}

void Aaron_shoots1(bool& bob, bool& charlie) {
    if (hit_target(AARON_ACCURACY)) {
        if (charlie) charlie = false;
        else bob = false;
    }
}

void Bob_shoots(bool& aaron, bool& charlie) {
    if (hit_target(BOB_ACCURACY)) {
        if (charlie) charlie = false;
        else aaron = false;
    }
}

void Charlie_shoots(bool& aaron, bool& bob) {
    if (hit_target(CHARLIE_ACCURACY)) {
        if (bob) bob = false;
        else aaron = false;
    }
}

void Aaron_shoots2(bool& bob, bool& charlie) {
    // Both opponents survive together only until the end of the first round.
    if (!(bob && charlie)) Aaron_shoots1(bob, charlie);
}

void run_duels(int strategy, int& aaron_wins, int& bob_wins, int& charlie_wins) {
    assert(strategy == 1 || strategy == 2);
    aaron_wins = bob_wins = charlie_wins = 0;
    for (int duel = 0; duel < TOTAL_RUNS; ++duel) {
        bool aaron = true, bob = true, charlie = true;
        while (at_least_two_alive(aaron, bob, charlie)) {
            if (aaron) {
                if (strategy == 1) Aaron_shoots1(bob, charlie);
                else Aaron_shoots2(bob, charlie);
            }
            if (bob && (aaron || charlie)) Bob_shoots(aaron, charlie);
            if (charlie && (aaron || bob)) Charlie_shoots(aaron, bob);
        }
        aaron_wins += aaron;
        bob_wins += bob;
        charlie_wins += charlie;
    }
    assert(aaron_wins + bob_wins + charlie_wins == TOTAL_RUNS);
}

static void print_result(const char* name, int wins) {
    std::cout << name << " won " << wins << "/" << TOTAL_RUNS
              << " duels or " << 100.0 * wins / TOTAL_RUNS << "%\n";
}

int main() {
    std::cout << "Welcome to the Puzzlevania Duel Simulator!\n";
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    const int batches = 10;
    int aaron_total[2] = {};
    std::cout << std::fixed << std::setprecision(2);
    for (int strategy = 1; strategy <= 2; ++strategy) {
        for (int batch = 1; batch <= batches; ++batch) {
            std::cout << "\nStrategy " << strategy << ", run " << batch
                      << " of " << batches << "\n";
            int aaron, bob, charlie;
            run_duels(strategy, aaron, bob, charlie);
            print_result("Aaron", aaron);
            print_result("Bob", bob);
            print_result("Charlie", charlie);
            aaron_total[strategy - 1] += aaron;
        }
    }
    for (int i = 0; i < 2; ++i) {
        std::cout << "Strategy " << i + 1 << ": Aaron won " << aaron_total[i]
                  << "/" << batches * TOTAL_RUNS << " duels.\n";
    }
    if (aaron_total[0] == aaron_total[1]) {
        std::cout << "Both strategies tied for Aaron.\n";
    } else {
        int better = aaron_total[1] > aaron_total[0] ? 2 : 1;
        std::cout << "Strategy " << better << " is better for Aaron in this simulation.\n";
    }
}
