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

#ifndef LMAC_MAC_ORIGINATOR_LORIGINATORQOSACKPOLICY_H_
#define LMAC_MAC_ORIGINATOR_LORIGINATORQOSACKPOLICY_H_

#include <set>

#include "inet/linklayer/ieee80211/mac/originator/OriginatorQosAckPolicy.h"

namespace inet {
namespace ieee80211 {

/**
 * Originator QoS ack policy that requests the block ack of a receiver after its last frame.
 *
 * INET requests a block ack once blockAckReqThreshold frames of a receiver are outstanding.
 * With frames of several receivers in one TXOP this places BARs between the frames, and
 * fewer outstanding frames than the threshold are never acknowledged until more frames to
 * that receiver follow. Here, a BAR is due as soon as a receiver has outstanding frames and
 * no further frame to it waits in the EDCA function (in progress and not yet transmitted, or
 * in the pending queue): one BAR/BA exchange per receiver, right after its frames.
 */
class LOriginatorQosAckPolicy : public OriginatorQosAckPolicy
{
  protected:
    virtual std::set<MacAddress> getWaitingReceivers(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const;
    virtual const std::vector<Packet *> *findCompletedReceiver(const std::map<MacAddress, std::vector<Packet *>>& outstanding, const std::set<MacAddress>& waiting, MacAddress& receiver) const;

  public:
    virtual bool isBlockAckReqNeeded(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const override;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParameters(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const override;
};

} // namespace ieee80211
} // namespace inet

#endif
