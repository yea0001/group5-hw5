#ifndef PUZZLEVANIA_H
#define PUZZLEVANIA_H

const int TOTAL_RUNS = 10000;
const int AARON_ACCURACY = 33;
const int BOB_ACCURACY = 50;
const int CHARLIE_ACCURACY = 100;

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);
bool hit_target(int accuracy);
void run_duels(int strategy, int& aaron_wins, int& bob_wins, int& charlie_wins);

void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

#endif
