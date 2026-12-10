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
 * HighPrecisionLogger.h
 *
 *      Author: ergenc
 */

#ifndef COMMON_HIGHPRECISIONLOGGER_H_
#define COMMON_HIGHPRECISIONLOGGER_H_

// HighPrecisionLogger.h
#include <fstream>
#include <iomanip>
#include <mutex>
#include <string>

class HighPrecisionLogger {
  private:
    static std::ofstream file;
    static std::mutex file_mutex;
    static bool initialized;
    static void initialize();
  public:
    static void logEvent(const std::string& modulePath,
                         const std::string& description,
                         const std::string& packet = "");
};


#endif /* COMMON_HIGHPRECISIONLOGGER_H_ */
