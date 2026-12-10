//
// Modified by Doganalp Ergenc, 2026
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

#include "LOriginatorQosMacDataService.h"

namespace inet {
namespace ieee80211 {

Define_Module(LOriginatorQosMacDataService);

void LOriginatorQosMacDataService::assignSequenceNumber(const Ptr<Ieee80211DataOrMgmtHeader>& header)
{
    // the frames of INET's SHARED cache type (QoSSequenceNumberAssignment::getCacheType)
    if (header->getType() != ST_DATA_WITH_QOS || header->getReceiverAddress().isMulticast()) {
        header->setSequenceNumber(nextSharedSequenceNumber);
        nextSharedSequenceNumber = nextSharedSequenceNumber + 1;
    }
    else
        OriginatorQosMacDataService::assignSequenceNumber(header);
}

} // namespace ieee80211
} // namespace inet
