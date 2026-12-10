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

#include "LRecipientBlockAck.h"

namespace inet {
namespace ieee80211 {

// Tells whether a frame counts as received, comparing sequence numbers cyclically across the wrap.
bool LBlockAckRecord::getAckStateCyclic(SequenceNumberCyclic sequenceNumber, FragmentNumber fragmentNumber) const
{
    // as BlockAckRecord::getAckState(): recorded, or "old" (before the earliest recorded one) = received
    if (acknowledgmentState.count(SequenceControlField(sequenceNumber.get(), fragmentNumber)))
        return true;
    if (acknowledgmentState.empty())
        return true;
    SequenceNumberCyclic earliest(acknowledgmentState.begin()->first.getSequenceNumber());
    for (const auto& entry : acknowledgmentState) {
        SequenceNumberCyclic recorded(entry.first.getSequenceNumber());
        if (recorded < earliest)
            earliest = recorded;
    }
    return earliest > sequenceNumber;
}

// Creates a recipient agreement with an LBlockAckRecord.
LRecipientBlockAckAgreement::LRecipientBlockAckAgreement(MacAddress originatorAddress, Tid tid, SequenceNumberCyclic startingSequenceNumber, int bufferSize, simtime_t lastUsedTime) :
    RecipientBlockAckAgreement(originatorAddress, tid, startingSequenceNumber, bufferSize, lastUsedTime)
{
    delete blockAckRecord;
    blockAckRecord = new LBlockAckRecord(originatorAddress, tid);
}

// Adds a recipient agreement for an ADDBA request, as INET does, with an LRecipientBlockAckAgreement.
RecipientBlockAckAgreement *LRecipientBlockAckAgreementHandler::addAgreement(const Ptr<const Ieee80211AddbaRequest>& addbaReq)
{
    // as RecipientBlockAckAgreementHandler::addAgreement(), with an LRecipientBlockAckAgreement
    MacAddress originatorAddr = addbaReq->getTransmitterAddress();
    auto id = std::make_pair(originatorAddr, addbaReq->getTid());
    auto it = blockAckAgreements.find(id);
    if (it != blockAckAgreements.end())
        return it->second;
    auto agreement = new LRecipientBlockAckAgreement(originatorAddr, addbaReq->getTid(), addbaReq->getStartingSequenceNumber(), addbaReq->getBufferSize(), addbaReq->getBlockAckTimeoutValue());
    blockAckAgreements[id] = agreement;
    EV_DETAIL << "Block Ack Agreement is added with the following parameters: " << *agreement << endl;
    return agreement;
}

// Builds a basic BlockAck from the record, with cyclic sequence numbers.
const Ptr<Ieee80211BlockAck> LRecipientBlockAckProcedure::buildBlockAck(const Ptr<const Ieee80211BlockAckReq>& blockAckReq, RecipientBlockAckAgreement *agreement)
{
    auto record = dynamic_cast<LBlockAckRecord *>(agreement == nullptr ? nullptr : agreement->getBlockAckRecord());
    auto basicBlockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
    if (record == nullptr || basicBlockAckReq == nullptr)
        return RecipientBlockAckProcedure::buildBlockAck(blockAckReq, agreement);
    // as RecipientBlockAckProcedure::buildBlockAck()
    auto blockAck = makeShared<Ieee80211BasicBlockAck>();
    auto startingSequenceNumber = basicBlockAckReq->getStartingSequenceNumber();
    for (int i = 0; i < 64; i++) {
        BitVector& bitmap = blockAck->getBlockAckBitmapForUpdate(i);
        for (FragmentNumber fragNum = 0; fragNum < 16; fragNum++)
            bitmap.setBit(fragNum, record->getAckStateCyclic(startingSequenceNumber + i, fragNum));
    }
    blockAck->setReceiverAddress(blockAckReq->getTransmitterAddress());
    blockAck->setCompressedBitmap(false);
    blockAck->setStartingSequenceNumber(basicBlockAckReq->getStartingSequenceNumber());
    blockAck->setTidInfo(basicBlockAckReq->getTidInfo());
    return blockAck;
}

} // namespace ieee80211
} // namespace inet
