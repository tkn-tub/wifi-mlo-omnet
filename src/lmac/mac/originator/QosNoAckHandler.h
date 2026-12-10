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

#ifndef LMAC_MAC_ORIGINATOR_QOSNOACKHANDLER_H_
#define LMAC_MAC_ORIGINATOR_QOSNOACKHANDLER_H_

#include <map>

#include "inet/linklayer/ieee80211/mac/originator/QosAckHandler.h"

namespace inet {
namespace ieee80211 {

/**
 * QoS ack handler of LEdcaf: INET's QosAckHandler, which tolerates frames sent with No Ack
 * (LHcf.isAckRequired = false), with two corrections for block ack:
 *  - INET's processTransmittedBlockAckReq() marks every outstanding frame with the TID of the
 *    BlockAckReq as waiting for a BlockAck, whatever its receiver. If an originator interleaves
 *    the frames of two receivers with the same TID, the BAR to one receiver also marks the
 *    frames of the other; its BlockAck does not cover them, so they are never acknowledged
 *    nor removed, and after the sequence numbers wrap their stale status is taken for that of
 *    new frames. Here, a BlockAckReq only marks the frames addressed to its receiver.
 *  - If no BlockAck arrives for a BlockAckReq, INET marks all its frames as not acknowledged
 *    and retransmits them, although most likely only the BlockAckReq or the BlockAck was lost.
 *    Here, the frames wait for a BlockAckReq again, and only the BAR is repeated (802.11 allows
 *    either), up to barRetryLimit times per receiver and TID; then the frames are retransmitted
 *    as in INET.
 */
class QosNoAckHandler : public QosAckHandler
{
  protected:
    int barRetryLimit = 0;
    std::map<std::pair<MacAddress, Tid>, int> barFailures; // failed BlockAckReqs in a row

    virtual void initialize(int stage) override;

  public:
    virtual void processFailedFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader) override;
    virtual void processTransmittedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq) override;
    virtual void processFailedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq) override;
    virtual std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> processReceivedBlockAck(const Ptr<const Ieee80211BlockAck>& blockAck) override;
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif

