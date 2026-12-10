//
// Author: Doganalp Ergenc, 2026
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
//

/*
 * HighPrecisionLogger.cpp
 *
 *      Author: ergenc
 */

#include "HighPrecisionLogger.h"

#include <chrono>

std::ofstream HighPrecisionLogger::file;
std::mutex HighPrecisionLogger::file_mutex;
bool HighPrecisionLogger::initialized = false;

// Opens the log file once, in append mode.
void HighPrecisionLogger::initialize() {
    if(!initialized) {
        file.open("results/time_log.txt", std::ios::app);
        initialized = true;
    }
}

// Writes an event with a monotonic wall-clock timestamp to the log file.
void HighPrecisionLogger::logEvent(const std::string& modulePath,
                                   const std::string& description,
                                   const std::string& packet) {
    std::lock_guard<std::mutex> lock(file_mutex);
    initialize();

    // steady_clock is monotonic and portable (QueryPerformanceCounter on Windows, clock_gettime(CLOCK_MONOTONIC) on Linux)
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    double t_ns = double(std::chrono::duration_cast<std::chrono::nanoseconds>(now).count());

    file << std::fixed << std::setprecision(0) << modulePath  << "#" << description;
    if(!packet.empty())
        file << " " << packet;
    file << " at: " << t_ns << std::endl;
}

