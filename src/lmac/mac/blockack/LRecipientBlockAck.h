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

#ifndef LMAC_MAC_BLOCKACK_LRECIPIENTBLOCKACK_H_
#define LMAC_MAC_BLOCKACK_LRECIPIENTBLOCKACK_H_

#include "inet/linklayer/ieee80211/mac/blockack/BlockAckRecord.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreement.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckProcedure.h"

namespace inet {
namespace ieee80211 {

/**
 * Block ack record of the recipient whose ack state is correct across the wrap of the
 * 12-bit sequence numbers.
 *
 * INET's BlockAckRecord::getAckState() reports a sequence number it has no record of as
 * received ("old", 802.11 10.24.7.3) if it precedes the earliest recorded one, which it
 * takes from the map ordered by the raw sequence number. When the recorded frames straddle
 * the wrap (e.g. 4094, 4095, 0, 1), the earliest one is taken as 0, and a lost frame 4094
 * is reported as received in the BlockAck: the originator never retransmits it, and the
 * recipient holds the later frames until the next BAR. Here, the earliest recorded
 * sequence number is the cyclically smallest one.
 */
class LBlockAckRecord : public BlockAckRecord
{
  public:
    LBlockAckRecord(MacAddress originatorAddress, Tid tid) : BlockAckRecord(originatorAddress, tid) {}
    // as BlockAckRecord::getAckState() (not virtual), in the cyclic order of the sequence numbers
    bool getAckStateCyclic(SequenceNumberCyclic sequenceNumber, FragmentNumber fragmentNumber) const;
};

/**
 * Recipient block ack agreement with an LBlockAckRecord.
 */
class LRecipientBlockAckAgreement : public RecipientBlockAckAgreement
{
  public:
    LRecipientBlockAckAgreement(MacAddress originatorAddress, Tid tid, SequenceNumberCyclic startingSequenceNumber, int bufferSize, simtime_t lastUsedTime);
};

/**
 * Recipient block ack agreement handler that creates LRecipientBlockAckAgreements.
 */
class LRecipientBlockAckAgreementHandler : public RecipientBlockAckAgreementHandler
{
  protected:
    virtual RecipientBlockAckAgreement *addAgreement(const Ptr<const Ieee80211AddbaRequest>& addbaReq) override;
};

/**
 * Recipient block ack procedure that builds the BlockAck with LBlockAckRecord::getAckStateCyclic().
 */
class LRecipientBlockAckProcedure : public RecipientBlockAckProcedure
{
  protected:
    virtual const Ptr<Ieee80211BlockAck> buildBlockAck(const Ptr<const Ieee80211BlockAckReq>& blockAckReq, RecipientBlockAckAgreement *agreement) override;
};

} // namespace ieee80211
} // namespace inet

#endif
