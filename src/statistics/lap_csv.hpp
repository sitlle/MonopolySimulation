#pragma once

#include "statistics/lap_statistics.hpp"

#include <iosfwd>
#include <string_view>

namespace monopoly {
    struct LapCsvMetadata {
        std::string_view version;
        std::uint32_t board_size;
        std::uint64_t seed;
        std::uint64_t trial_id;
    };

    void write_lap_csv_header(std::ostream &output);

    void write_lap_csv_rows(std::ostream &output, const LapCsvMetadata &metadata,
                            const LapStatistics &statistics);
} // namespace monopoly
