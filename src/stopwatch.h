#pragma once

#include <chrono>
#include <string>

#include "assert.h"
#include "numbers.h"

namespace cpputils {
    inline std::string format_time(const u64 time_ms) {
        u64 seconds     = time_ms / 1000;
        const u64 hours = seconds / 3600;
        seconds %= 3600;
        const u64 minutes = seconds / 60;
        seconds %= 60;

        std::string result;

        if (hours > 0)
            result += std::to_string(hours) + "h ";
        if (minutes > 0 || hours > 0)
            result += std::to_string(minutes) + "m ";
        if (seconds > 0 || minutes > 0 || hours > 0)
            result += std::to_string(seconds) + "s";
        if (result == "")
            return std::to_string(time_ms) + "ms";
        return result;
    }

    template<typename P>
    class Stopwatch {
        std::chrono::high_resolution_clock::time_point start_tp;
        std::chrono::high_resolution_clock::time_point pause_tp;

        bool paused;

        u64 paused_dur;

       public:
        Stopwatch() {
            start();
        }

        void start() {
            this->start_tp   = std::chrono::high_resolution_clock::now();
            this->paused_dur = 0;
            this->paused     = false;
        }

        void reset() {
            start();
        }

        u64 elapsed() {
            u64 paused_dur = this->paused_dur;
            if (this->paused)
                paused_dur += std::chrono::duration_cast<P>(std::chrono::high_resolution_clock::now() - this->pause_tp).count();
            return std::chrono::duration_cast<P>(std::chrono::high_resolution_clock::now() - this->start_tp).count() - paused_dur;
        }

        void pause() {
            this->paused   = true;
            this->pause_tp = std::chrono::high_resolution_clock::now();
        }
        void resume() {
            traced_assert_msg(this->paused, "Attempted to call Stopwatch::resume() but the stopwatch isn't paused!");
            this->paused = false;
            this->paused_dur += std::chrono::duration_cast<P>(std::chrono::high_resolution_clock::now() - pause_tp).count();
        }
    };
}