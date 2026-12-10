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

#ifndef LMAC_MAC_PROTECTIONMECHANISM_LSINGLEPROTECTIONMECHANISM_H_
#define LMAC_MAC_PROTECTIONMECHANISM_LSINGLEPROTECTIONMECHANISM_H_

#include "inet/linklayer/ieee80211/mac/protectionmechanism/SingleProtectionMechanism.h"

namespace inet {
namespace ieee80211 {

/**
 * Duration/ID field of data and management frames as in IEEE Std 802.11-2024, 9.2.5.2: a
 * frame covers the following frame of its TXOP (and that frame's response) only if it is
 * not the final frame of the TXOP; the final frame covers only its own Ack (or nothing with
 * No Ack / Block Ack).
 *
 * INET's TxopProcedure::isFinalFragment() is not implemented (always false), so every frame
 * with a frame pending behind it announces that frame, even if the TXOP limit (also 0, one
 * frame per TXOP) does not allow it. The exchange never comes, but the NAV of the other
 * stations, and of the recipient through the Duration of its Ack, stays set for it. Here,
 * the frame is the final one if the TXOP limit is 0, if no frame is pending, or if the
 * current frame, its response and the pending exchange do not fit into getAvailableTime().
 */
class LSingleProtectionMechanism : public SingleProtectionMechanism
{
  protected:
    bool checkFinalFrame = false;

  protected:
    virtual void initialize(int stage) override;
    virtual simtime_t computeDataOrMgmtFrameDurationField(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader, Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy) override;
    // following frame + SIFS (+ its Ack + SIFS if one is needed)
    virtual simtime_t computePendingExchangeDuration(Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy);
    // time left for the current frame and the following exchange: the rest of the TXOP
    virtual simtime_t getAvailableTime(TxopProcedure *txop);
};

} // namespace ieee80211
} // namespace inet

#endif
