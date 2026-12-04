#include <iostream>
#include <stdlib.h>
#include <ctime>
#include <assert.h>
#include <iomanip>

using namespace std;

const int AARON_PROB = 33;
const int BOB_PROB = 50;
const int CHARLIE_PROB = 100;
const int NUM_RUNS = 10000;

bool first_turn;

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    return ((A_alive && B_alive) || (B_alive && C_alive) || (C_alive && A_alive));
}

bool shoot_target(double prob) {
    int shoot_result = rand() % 100;

    if (shoot_result <= prob) {
        return true;
    }
    else {
        return false;
    }
}

void Aaron_shoots1(bool & B_alive, bool & C_alive) {
    if (C_alive && B_alive) {
        //shoot c call method
        bool result = shoot_target(AARON_PROB);
        C_alive = !result;
    }
    else if (B_alive){
        //shoot b
        bool result = shoot_target(AARON_PROB);
        B_alive = !result;
    }
    else if (C_alive) {
        //shoot c call method
        bool result = shoot_target(AARON_PROB);
        C_alive = !result;
    }
    else {
        return;
    }
}

void Bob_shoots(bool & A_alive, bool & C_alive) {
    if (C_alive && A_alive) {
        //shoot c
        bool result = shoot_target(BOB_PROB);
        C_alive = !result;

    }
    else if (C_alive) {
        //shoot c
        bool result = shoot_target(BOB_PROB);
        C_alive = !result;

    }
    else if (A_alive) {
        //shoot a
        bool result = shoot_target(BOB_PROB);
        A_alive = !result;
    }
    else {
        return;
    }
}

void Charlie_shoots(bool & B_alive, bool & A_alive) {
    if (B_alive && A_alive) {
        //shoot b
        bool result = shoot_target(CHARLIE_PROB);
        B_alive = !result;

    }
    else if (B_alive) {
        // shoot b
        bool result = shoot_target(CHARLIE_PROB);
        B_alive = !result;

    }
    else if (A_alive){
        //shoot a
        bool result = shoot_target(CHARLIE_PROB);
        A_alive = !result;
    }
    else {
        return;
    }
}

void Aaron_shoots2(bool & B_alive, bool & C_alive) {
    if (!first_turn) {
        // if first turn return null;
        if (C_alive && B_alive) {
            //shoot c
            bool result = shoot_target(AARON_PROB);
            C_alive = !result;

        }
        else if (C_alive) {
            //shoot c
            bool result = shoot_target(AARON_PROB);
            C_alive = !result;

        }
        else if (B_alive) {
            //shoot b
            bool result = shoot_target(AARON_PROB);
            B_alive = !result;
        }
        else {
            return;
        }
    }
    else {
        first_turn = false;
        return;
    }

}

int run_sim1(bool & A_alive, bool & B_alive, bool & C_alive) {
    while (at_least_two_alive(A_alive, B_alive, C_alive)) {
        if (A_alive) {
            Aaron_shoots1(B_alive, C_alive);
        }
        if (B_alive) {
            Bob_shoots(A_alive,C_alive);
        }
        if (C_alive) {
            Charlie_shoots(B_alive,A_alive);
        }
    }
    if (A_alive && !(C_alive && B_alive)) {
        assert(A_alive == true);
        return 1;
    }
    else if (C_alive && !(B_alive && A_alive)) {
        assert(C_alive == true);
        return 3;
    }
    else {
        assert(B_alive == true);
        return 2;
    }


}

int run_sim2(bool & A_alive, bool & B_alive, bool & C_alive) {
    while (at_least_two_alive(A_alive, B_alive, C_alive)) {
        if (A_alive) {
            Aaron_shoots2(B_alive, C_alive);
        }
        if (B_alive) {
            Bob_shoots(A_alive,C_alive);
        }
        if (C_alive) {
            Charlie_shoots(B_alive,A_alive);
        }
    }
    if (A_alive && !(C_alive && B_alive)) {
        assert(A_alive == true);
        return 1;
    }
    else if (C_alive && !(B_alive && A_alive)) {
        assert(C_alive == true);
        return 3;
    }
    else {
        assert(B_alive == true);
        return 2;
    }
}

void print_results(int a, int b, int c) {
    cout << "Aaron won " << a << "/10000 duels or " << static_cast<double>(a) / 100 <<"%" << endl;
    cout << "Bob won " << b << "/10000 duels or " << static_cast<double>(b) / 100 <<"%" << endl;
    cout << "Charlie won " << c << "/10000 duels or " << static_cast<double>(c) / 100 <<"%" << endl;
}

void compare_strategies(int a1, int a2) {
    if (a2 > a1) {
        cout << "\nStrategy 2 is better than Strategy 1" << endl;
    }
    else if (a1 > a2) {
        cout << "\nStrategy 1 is better than Strategy 2" << endl;
    }
    else {
        cout << "\nStrategies produced equal outcomes" << endl;
    }
}






void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "\tCase passed ...\n\n";
}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function - Aaron_shoots1(Bob_alive, Charlie_alive)\n";
    int kills;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    cout << "\t\tAaron is shooting at Charlie\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = true;
        bool C_alive = true;
        Aaron_shoots1(B_alive, C_alive);
        assert(B_alive == true);
        if (!C_alive) {
            kills++;
        }
    }
    cout << "\t\tAaron's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    cout << "\t\tAaron is shooting at Charlie\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = false;
        bool C_alive = true;
        Aaron_shoots1(B_alive, C_alive);
        assert(B_alive == false);
        if (!C_alive) {
            kills++;
        }
    }
    cout << "\t\tAaron's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    cout << "\t\tAaron is shooting at Bob\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = true;
        bool C_alive = false;
        Aaron_shoots1(B_alive, C_alive);
        assert(C_alive == false);
        if (!B_alive) {
            kills++;
        }
    }
    cout << "\t\tAaron's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function - Bob_shoots(Aaron_alive, Charlie_alive)\n";
    int kills;

    cout << "\tCase 1: Aaron alive, Charlie alive\n";
    cout << "\t\tBob is shooting at Charlie\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = true;
        bool C_alive = true;
        Bob_shoots(A_alive, C_alive);
        assert(A_alive == true);
        if (!C_alive) {
            kills++;
        }
    }
    cout << "\t\tBob's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Charlie alive\n";
    cout << "\t\tBob is shooting at Charlie\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = false;
        bool C_alive = true;
        Bob_shoots(A_alive, C_alive);
        assert(A_alive == false);
        if (!C_alive) {
            kills++;
        }
    }
    cout << "\t\tBob's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Charlie dead\n";
    cout << "\t\tBob is shooting at Aaron\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = true;
        bool C_alive = false;
        Bob_shoots(A_alive, C_alive);
        assert(C_alive == false);
        if (!A_alive) {
            kills++;
        }
    }
    cout << "\t\tBob's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function - Charlie_shoots(Bob_alive, Aaron_alive)\n";

    cout << "\tCase 1: Aaron alive, Bob alive\n";
    cout << "\t\tCharlie is shooting at Bob\n";
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = true;
        bool B_alive = true;
        Charlie_shoots(B_alive, A_alive);
        assert(B_alive == false);
        assert(A_alive == true);
    }
    cout << "\t\tBob is dead.\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive\n";
    cout << "\t\tCharlie is shooting at Bob\n";
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = false;
        bool B_alive = true;
        Charlie_shoots(B_alive, A_alive);
        assert(B_alive == false);
        assert(A_alive == false);
    }
    cout << "\t\tBob is dead.\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead\n";
    cout << "\t\tCharlie is shooting at Aaron\n";
    for (int i = 0; i < NUM_RUNS; i++) {
        bool A_alive = true;
        bool B_alive = false;
        Charlie_shoots(B_alive, A_alive);
        assert(A_alive == false);
        assert(B_alive == false);
    }
    cout << "\t\tAaron is dead.\n";
    cout << "\tCase passed ...\n\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function - Aaron_shoots2(Bob_alive, Charlie_alive)\n";
    int kills;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    cout << "\t\tAaron intentionally misses his first shot\n";
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = true;
        bool C_alive = true;
        first_turn = true;
        Aaron_shoots2(B_alive, C_alive);
        assert(B_alive == true);
        assert(C_alive == true);
    }
    cout << "\t\tBoth Bob and Charlie are alive.\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    cout << "\t\tAaron is shooting at Charlie\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = false;
        bool C_alive = true;
        first_turn = false;
        Aaron_shoots2(B_alive, C_alive);
        assert(B_alive == false);
        if (!C_alive) {
            kills++;
        }
    }
    cout << "\t\tAaron's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    cout << "\t\tAaron is shooting at Bob\n";
    kills = 0;
    for (int i = 0; i < NUM_RUNS; i++) {
        bool B_alive = true;
        bool C_alive = false;
        first_turn = false;
        Aaron_shoots2(B_alive, C_alive);
        assert(C_alive == false);
        if (!B_alive) {
            kills++;
        }
    }
    cout << "\t\tAaron's hit rate is: " << 100.0 * kills / NUM_RUNS << "%\n";
    cout << "\tCase passed ...\n\n";
}

int main() {
    srand(time(0));
    cout << fixed << setprecision(2);
    bool A_alive, B_alive, C_alive;


    int aaron_counter = 0;
    int bob_counter = 0;
    int charlie_counter = 0;
    int aaron_counter2 = 0;
    int bob_counter2 = 0;
    int charlie_counter2 = 0;

    cout << "Welcome to the Duel Simulator\n" << endl;

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    cout << "Testing strategy one (Running 10000 Times)" << endl;
    for (int i = 0; i < NUM_RUNS; i++) {
        A_alive = true;
        B_alive = true;
        C_alive = true;

        int result = run_sim1(A_alive, B_alive, C_alive);
        if (result == 1) {
            aaron_counter++;
        }
        else if (result == 2) {
            bob_counter++;
        }
        else if (result == 3) {
            charlie_counter++;
        }
    }

    print_results(aaron_counter, bob_counter, charlie_counter);

    cout << "\nTesting Strategy 2 (Running 10000 Times)" << endl;
    for (int i = 0; i < NUM_RUNS; i++) {
        first_turn = true;
        A_alive = true;
        B_alive = true;
        C_alive = true;

        int result = run_sim2(A_alive, B_alive, C_alive);
        if (result == 1) {
            aaron_counter2++;
        }
        else if (result == 2) {
            bob_counter2++;
        }
        else if (result == 3) {
            charlie_counter2++;
        }
    }

    print_results(aaron_counter2, bob_counter2, charlie_counter2);
    compare_strategies(aaron_counter, aaron_counter2);



    return 0;
}
