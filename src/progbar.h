#pragma once

#include "stopwatch.h"

#ifndef FMT_FORMAT_H_
#include "../external/fmt/fmt/format.h"
#endif

#include <sstream>

namespace cpputils {
    struct ProgressBar {
        Stopwatch<std::chrono::milliseconds> start;
        u64 total;
        u64 bar_width;

        ProgressBar(const u64 total, const u64 bar_width) {
            start.start();
            this->total = total;
            this->bar_width = bar_width;
        }

        std::string report(const u64 progress) {
            std::ostringstream out;

            out << fmt::format("{:>4.0f}% ", static_cast<float>(progress * 100) / this->total);

            const u64 pos = bar_width * progress / this->total;
            out << "\u2595";
            for (u64 i = 0; i < bar_width - 1; ++i) {
                if (i < pos)
                    out << "\u2588";
                else
                    out << " ";
            }
            out << "\u258F";

            const u64 elapsed      = std::max<u64>(start.elapsed(), 1);
            const u64 ms_remaining = (this->total - progress) * elapsed / std::max<u64>(progress, 1);

            out << fmt::format(" {}/{} at {:.2f} per sec with {} remaining", progress, this->total, static_cast<float>(progress) / elapsed * 1000, format_time(ms_remaining));

            return out.str();
        }
    };
}