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
    if (C_alive) {
        //shoot c call method
        bool result = shoot_target(AARON_PROB);
        C_alive = result;
    }
    else {
        //shoot b
        bool result = shoot_target(AARON_PROB);
        B_alive = result;
    }
}

void Bob_shoots(bool & A_alive, bool & C_alive) {
    if (C_alive) {
        //shoot c
        bool result = shoot_target(BOB_PROB);
        C_alive = result;
    }
    else {
        //shoot a
        bool result = shoot_target(BOB_PROB);
        A_alive = result;
    }
}

void Charlie_shoots(bool & B_alive, bool & A_alive) {
    if (B_alive) {
        //shoot b
        bool result = shoot_target(CHARLIE_PROB);
        B_alive = result;
    }
    else {
        // shoot a
        bool result = shoot_target(CHARLIE_PROB);
        A_alive = result;
    }
}

void Aaron_shoots2(bool & B_alive, bool & C_alive) {
    if (C_alive) {
        //shoot c
        bool result = shoot_target(AARON_PROB);
        C_alive = result;
    }
    else {
        //shoot b
        bool result = shoot_target(AARON_PROB);
        B_alive = result;
    }
}

void run_sim1(bool & A_alive, bool & B_alive, bool & C_alive) {
    while (at_least_two_alive(A_alive, B_alive, C_alive)) {
        Aaron_shoots1(B_alive, C_alive);
        Bob_shoots(A_alive,C_alive);
        Charlie_shoots(B_alive,C_alive);
    }


}



int main() {
    srand(time(0));
    bool A_alive = true;
    bool B_alive = true;
    bool C_alive = true;


    return 0;
}
