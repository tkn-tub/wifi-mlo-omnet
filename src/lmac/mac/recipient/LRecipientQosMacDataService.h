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


#ifndef LMAC_MAC_RECIPIENT_LRECIPIENTQOSMACDATASERVICE_H_
#define LMAC_MAC_RECIPIENT_LRECIPIENTQOSMACDATASERVICE_H_

#include <map>

#include "inet/linklayer/ieee80211/mac/blockackreordering/BlockAckReordering.h"
#include "inet/linklayer/ieee80211/mac/recipient/RecipientQosMacDataService.h"

namespace inet {
namespace ieee80211 {

/**
 * Block ack reordering (802.11 receive buffer operation) with three corrections of INET's
 * BlockAckReordering:
 *  - INET passes up at most one MSDU per received frame. After a lost frame and its
 *    retransmission, one frame then stays in the buffer for good, and every later frame
 *    releases the one before it: the flow is delivered one frame late. passUpConsecutive()
 *    passes up all complete MSDUs from NextExpectedSequenceNumber on, up to the next missing
 *    one, as 802.11 does.
 *  - INET passes up the frames released by a BlockAckReq in the order of the raw 12-bit
 *    sequence number. When they straddle the wrap (e.g. 4095 and 0), 0 is passed up first,
 *    4095 is dropped from the buffer, and passing it up then fails ("Unknown sequence
 *    number"). processBlockAckReq() passes them up in cyclic order.
 *  - INET holds frames behind a missing one until a BlockAckReq moves the window, which can
 *    take seconds. releaseExpired() skips the missing frames before the oldest held frame
 *    that has waited reorderTimeout, as implementations do (Linux mac80211: 100 ms).
 */
class LBlockAckReordering : public BlockAckReordering
{
  protected:
    ReceiveBuffer *findReceiveBuffer(Tid tid, MacAddress originator);
    // the held frame with the earliest sequence number after NextExpectedSequenceNumber
    const Fragments *findEarliestHeld(ReceiveBuffer *receiveBuffer, SequenceNumberCyclic& sequenceNumber);

  public:
    std::vector<Packet *> passUpConsecutive(RecipientBlockAckAgreement *agreement, Tid tid, MacAddress originator);
    std::vector<Packet *> processBlockAckReq(RecipientBlockAckAgreement *agreement, const Ptr<const Ieee80211BasicBlockAckReq>& blockAckReq);
    // reception time of the held frame with the earliest sequence number, -1 if none is held
    simtime_t getEarliestHeldArrivalTime(Tid tid, MacAddress originator);
    // passes up the held frames from the earliest one on while it was received at or before
    // heldSince, skipping the missing frames before it
    std::vector<Packet *> releaseExpired(RecipientBlockAckAgreement *agreement, Tid tid, MacAddress originator, simtime_t heldSince);
};

/**
 * Recipient MAC data service with LBlockAckReordering: after every received data frame it
 * passes up all frames that have become consecutive in the receive buffer, the frames
 * released by a BlockAckReq in cyclic order, and the frames held longer than reorderTimeout
 * behind a missing one. Frames released on these paths are A-MSDU deaggregated as INET does
 * for the frames it passes up itself. Fragmentation is not supported.
 */
class LRecipientQosMacDataService : public RecipientQosMacDataService
{
  protected:
    typedef std::pair<Tid, MacAddress> AgreementId;

    simtime_t reorderTimeout;
    IRecipientBlockAckAgreementHandler *blockAckAgreementHandler = nullptr;
    std::map<AgreementId, cMessage *> reorderTimers;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *message) override;
    std::vector<Packet *> deaggregate(const std::vector<Packet *>& frames);
    void updateReorderTimer(Tid tid, MacAddress originator);

  public:
    virtual ~LRecipientQosMacDataService();

  public:
    virtual std::vector<Packet *> dataFrameReceived(Packet *dataPacket, const Ptr<const Ieee80211DataHeader>& dataHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler) override;
    virtual std::vector<Packet *> controlFrameReceived(Packet *controlPacket, const Ptr<const Ieee80211MacHeader>& controlHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler) override;
};

} // namespace ieee80211
} // namespace inet

#endif
