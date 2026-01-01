#include <iostream>
#include <cmath>
using namespace std;

int main() {
    // changeable values
    double bottom = 1; // starting bottom value.
    constexpr double topUpPerRound = 1; // how much to change top value per loop.
    constexpr double bottomUpPerRound = 1; // how much to change bottom value per loop.
    constexpr double bottomMax = 114; // max value to check.
    constexpr int ranks = 11; // How many values are stored and shown to user.
    constexpr double startingTopValue = 3; // should be between 0 and PI, 3 is useful for integer values.

    double ranking[ranks+1][2] = {}; // the +1 is to make sure that the program does not access memory out of bounds.
    while (bottom <= bottomMax) {
        // gets the closest top value.
        double top = bottom * startingTopValue; // starting value for top value.
        double trueTop; // closest value to PI.
        while (top/bottom <= M_PI) {
            top += topUpPerRound; // get to value above PI.
        }
        if (abs(top/bottom - M_PI) < abs((top-1)/bottom - M_PI)) {
            trueTop = top; // value above pi that is closer.
        }
        else {
            trueTop = top-1; // value below pi that is closer.
        }

        // gets put into correct spot in rankings.
        bool done = false;
        int i = 0;
        while (!done && i < ranks) {
            if (ranking[i][1] == 0) { // only used on first value from the testing I did.
                ranking[i][0] = trueTop;
                ranking[i][1] = bottom;
                done = true;
            }
            else if (abs(trueTop/bottom - M_PI) <= abs(ranking[i][0]/ranking[i][1] - M_PI)) {
                if (abs(trueTop/bottom - ranking[i][0]/ranking[i][1]) < 1e-9*bottomMax) {}
                else {
                    for (int j = ranks; j >= i; j--) {
                        ranking[j+1][0] = ranking[j][0];
                        ranking[j+1][1] = ranking[j][1];
                    }
                    ranking[i][0] = trueTop;
                    ranking[i][1] = bottom;
                }
                done = true;
            }
            i++;
        }
        bottom += bottomUpPerRound;
    }
    for (int i = 0; i < ranks; i++) { // prints rankings
        cout << ranking[i][0] << " / " << ranking[i][1] << " : " << ranking[i][0]/ranking[i][1]
        << " : "<< ranking[i][0]/ranking[i][1] - M_PI << endl;
    }
    return 0; // ends program
}
