#include <iostream>
#include <cmath>
using namespace std;

int main() {
    float bottom = 1; // starting bottom value.
    const float upPerRound = 1; // how much to change top value per loop.
    const float bottomMax = 100; // max value to check.
    const int ranks = 10; // How many values are stored and shown to user.
    float ranking[ranks+1][2]; // the +1 is to make sure that the program does not access memory out of bounds.
    for (int i = 0; i < ranks; i++) { // setting all values to zero.
        ranking[i][0] = 0;
        ranking[i][1] = 0;
    }

    while (bottom <= bottomMax) {
        float top = bottom * 3; // starting value for top value.
        float testTop; // closest value to PI
        while (top/bottom <= M_PI) {
            top += upPerRound;
        }
        if (abs(top/bottom - M_PI) < abs((top-1)/bottom - M_PI)) {
            testTop = top; // value above pi that is closer.
        }
        else {
            testTop = top-1; // value below pi that is closer.
        }

        bool done = false;
        int i = 0;
        while (!done && i < ranks) {
            if (ranking[i][1] == 0) { // only used on first value
                ranking[i][0] = testTop;
                ranking[i][1] = bottom;
                done = true;
            }
            else if (abs(testTop/bottom - M_PI) <= abs(ranking[i][0]/ranking[i][1] - M_PI)) {
                if (testTop/bottom == ranking[i][0]/ranking[i][1]) {}
                else {
                    for (int j = ranks; j >= i; j--) {
                        ranking[j+1][0] = ranking[j][0];
                        ranking[j+1][1] = ranking[j][1];
                    }
                    ranking[i][0] = testTop;
                    ranking[i][1] = bottom;
                }
                done = true;
            }
            i++;
        }
        bottom += 1;
    }
    for (int i = 0; i < ranks; i++) { // prints rankings
        cout << ranking[i][0] << " / " << ranking[i][1] << " : " << ranking[i][0]/ranking[i][1]
        << " : "<< ranking[i][0]/ranking[i][1] - M_PI << endl;
    }
    return 0; // ends program
}