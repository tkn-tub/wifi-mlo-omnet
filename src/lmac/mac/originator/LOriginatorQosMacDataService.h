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

#ifndef LMAC_MAC_ORIGINATOR_LORIGINATORQOSMACDATASERVICE_H_
#define LMAC_MAC_ORIGINATOR_LORIGINATORQOSMACDATASERVICE_H_

#include "inet/linklayer/ieee80211/mac/common/SequenceControlField.h"
#include "inet/linklayer/ieee80211/mac/originator/OriginatorQosMacDataService.h"

namespace inet {
namespace ieee80211 {

/**
 * Originator MAC data service with the shared sequence number counter of 802.11.
 *
 * 802.11 numbers management frames, non-QoS data frames and group addressed frames from one
 * modulo-4096 counter of the transmitter that advances with every frame (10.3.2.14), and a
 * recipient discards a retried frame whose sequence number equals the last one it received
 * from that transmitter. INET's QoSSequenceNumberAssignment keeps the last number per
 * receiver and does not advance the counter for a receiver it has not sent to before, so
 * that e.g. a broadcast Probe Request and the first Authentication frame to the AP carry the
 * same number. If the first transmission of the Authentication frame is lost, its retry is
 * acknowledged but discarded as a duplicate, and the station never associates. Here, these
 * frames take the next value of one counter; QoS data frames to a single receiver keep INET's
 * counter per receiver and TID.
 */
class LOriginatorQosMacDataService : public OriginatorQosMacDataService
{
  protected:
    SequenceNumberCyclic nextSharedSequenceNumber = SequenceNumberCyclic(0);

  protected:
    virtual void assignSequenceNumber(const Ptr<Ieee80211DataOrMgmtHeader>& header) override;
};

} // namespace ieee80211
} // namespace inet

#endif
