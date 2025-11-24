#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
// add or remove necessary headers as you please

#endif

#include "schedwork.h"

using namespace std;


// Add prototypes for any helper functions here
bool schedHelper (const AvailabilityMatrix& avail, size_t currDay, size_t currSlot, size_t dailyNeed, size_t maxShifts, DailySchedule& sched, std::vector<size_t>& personalShift) {
    size_t n = avail.size();
    size_t k = avail[0].size();

    if (currDay == n) return true;

    if (currSlot == dailyNeed) {
        return schedHelper(avail, currDay + 1, 0, dailyNeed, maxShifts, sched, personalShift);
    }

    for (size_t i = 0; i < k; i++) {
        if (avail[currDay][i] == false) continue;
        if (personalShift[i] >= maxShifts) continue;

        bool atWork = false;
        for (size_t j = 0; j < currSlot; j++) {
            if (sched[currDay][j] == i) {
                atWork = true;
                break;
            }
        }
        if (atWork == true) continue;

        sched[currDay][currSlot] = i;
        personalShift[i] += 1;

        if (schedHelper(avail, currDay, currSlot + 1, dailyNeed, maxShifts, sched, personalShift)) return true;

        personalShift[i] -= 1;
    }

    return false;
}


// Add your implementation of schedule() and other helper functions here

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0){
        return false;
    }
    sched.clear();
    // Add your code below
    size_t n = avail.size();
    size_t k = avail[0].size();

    sched.resize(n);
    for (size_t d = 0; d < n; d++) {
        sched[d].resize(dailyNeed);
    }


    if (k == 0) return false;

    if (dailyNeed == 0) return true;

    if (dailyNeed > k || dailyNeed * n > k * maxShifts) return false;

    std::vector<size_t> personalShift(k, 0);

    return schedHelper(avail, 0, 0, dailyNeed, maxShifts, sched, personalShift);
}

