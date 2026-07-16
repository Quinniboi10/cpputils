#pragma once

#include <algorithm>

namespace cpputils {
    class ExpMovingAvg {
        int smoothing;
        int avg;
        int num;

       public:
        ExpMovingAvg(int smoothing = 30) {
            this->smoothing = smoothing;
            this->avg       = 0;
            this->num       = 0;
        }

        void step(int value) {
            this->num += 1;
            this->avg = this->avg + (value - this->avg) / std::min(this->num, this->smoothing);
        }

        double get() {
            return this->num;
        }
    };
}