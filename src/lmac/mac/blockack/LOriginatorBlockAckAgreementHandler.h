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

#ifndef LMAC_MAC_BLOCKACK_LORIGINATORBLOCKACKAGREEMENTHANDLER_H_
#define LMAC_MAC_BLOCKACK_LORIGINATORBLOCKACKAGREEMENTHANDLER_H_

#include <map>

#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreementHandler.h"

namespace inet {
namespace ieee80211 {

/**
 * Originator block ack agreement handler that tries again when an ADDBA exchange fails.
 *
 * INET creates the agreement when it queues the ADDBA request and never sends another one
 * for the same receiver and TID (ADDBAFailureTimeout of 802.11 is not implemented). If the
 * request or the response is lost, the agreement stays without response for good, and all
 * frames of the TID are acknowledged one by one with normal ACKs. Here, an agreement without
 * response after addbaFailureTimeout is removed when the next data frame of the TID is
 * transmitted, so that this frame triggers a new ADDBA request. A timeout of 0 keeps INET's
 * behaviour.
 */
class LOriginatorBlockAckAgreementHandler : public OriginatorBlockAckAgreementHandler
{
  protected:
    simtime_t addbaFailureTimeout;
    std::map<std::pair<MacAddress, Tid>, simtime_t> created; // agreements without response: time of their request

  public:
    explicit LOriginatorBlockAckAgreementHandler(simtime_t addbaFailureTimeout) : addbaFailureTimeout(addbaFailureTimeout) {}
    virtual void processTransmittedDataFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& dataHeader, IOriginatorBlockAckAgreementPolicy *blockAckAgreementPolicy, IProcedureCallback *callback) override;
};

} // namespace ieee80211
} // namespace inet

#endif
