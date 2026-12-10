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

#include "inet/linklayer/ieee80211/mac/originator/QosAckHandler.h"
#include "QosNoAckHandler.h"

namespace inet {
namespace ieee80211 {

Define_Module(QosNoAckHandler);

// Reads the retry limit of BlockAckReqs.
void QosNoAckHandler::initialize(int stage)
{
    QosAckHandler::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        barRetryLimit = par("barRetryLimit");
}

// Marks only the frames of the BAR's receiver as waiting for a BlockAck.
void QosNoAckHandler::processTransmittedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq)
{
    // as QosAckHandler::processTransmittedBlockAckReq(), for the frames to the receiver of the BAR only
    auto basicBlockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
    if (basicBlockAckReq == nullptr)
        throw cRuntimeError("Only basic BlockAckReq frames are supported");
    auto receiverAddress = basicBlockAckReq->getReceiverAddress();
    auto startingSeqNum = basicBlockAckReq->getStartingSequenceNumber();
    for (auto& ackStatus : ackStatuses) {
        auto frameReceiverAddress = ackStatus.first.first;
        auto tid = ackStatus.first.second.first;
        auto seqCtrlField = ackStatus.first.second.second;
        auto& status = ackStatus.second;
        if (frameReceiverAddress == receiverAddress && basicBlockAckReq->getTidInfo() == tid &&
            status == Status::BLOCK_ACK_NOT_YET_REQUESTED && SequenceNumberCyclic(seqCtrlField.getSequenceNumber()) >= startingSeqNum)
            status = Status::WAITING_FOR_BLOCK_ACK;
    }
}

// Repeats a failed BlockAckReq up to the retry limit, then retransmits its frames.
void QosNoAckHandler::processFailedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq)
{
    auto basicBlockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
    if (basicBlockAckReq == nullptr)
        throw cRuntimeError("Only basic BlockAckReq frames are supported");
    auto key = std::make_pair(basicBlockAckReq->getReceiverAddress(), (Tid)basicBlockAckReq->getTidInfo());
    if (++barFailures[key] > barRetryLimit) {
        // give up on the BAR: the frames are retransmitted, as INET does
        EV_WARN << "No BlockAck after " << barRetryLimit << " repeated BlockAckReqs to " << key.first << ", retransmitting the frames" << EV_ENDL;
        barFailures.erase(key);
        QosAckHandler::processFailedBlockAckReq(blockAckReq);
        return;
    }
    // only the BAR is repeated: its frames wait for a BAR again
    for (auto& ackStatus : ackStatuses) {
        if (ackStatus.first.first == key.first && ackStatus.first.second.first == key.second &&
            ackStatus.second == Status::WAITING_FOR_BLOCK_ACK)
            ackStatus.second = Status::BLOCK_ACK_NOT_YET_REQUESTED;
    }
}

// Resets the BAR failure count of the receiver and processes the BlockAck.
std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> QosNoAckHandler::processReceivedBlockAck(const Ptr<const Ieee80211BlockAck>& blockAck)
{
    if (auto basicBlockAck = dynamicPtrCast<const Ieee80211BasicBlockAck>(blockAck))
        barFailures.erase(std::make_pair(basicBlockAck->getTransmitterAddress(), (Tid)basicBlockAck->getTidInfo()));
    return QosAckHandler::processReceivedBlockAck(blockAck);
}

// Processes a failed QoS data frame as INET does, for frames waiting for a normal ACK or a BlockAck.
void QosNoAckHandler::processFailedFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader)
{
    if (dataOrMgmtHeader->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        auto status = getQoSDataAckStatus(id);
        if (status == Status::WAITING_FOR_NORMAL_ACK)
            ackStatuses[id] = Status::NORMAL_ACK_NOT_ARRIVED;
        else if (status == Status::WAITING_FOR_BLOCK_ACK)
            ackStatuses[id] = Status::BLOCK_ACK_NOT_ARRIVED;
        else if (status == Status::NO_ACK_REQUIRED) // IMPORTANT: Added for disabled ACK
            ackStatuses[id] = Status::NO_ACK_REQUIRED;
        else
            throw cRuntimeError("Invalid ACK status");
    }
    else {
        ASSERT(getMgmtOrNonQoSAckStatus(dataOrMgmtHeader) == Status::WAITING_FOR_NORMAL_ACK);
        auto id = std::make_pair(dataOrMgmtHeader->getReceiverAddress(), SequenceControlField(dataOrMgmtHeader->getSequenceNumber().get(), dataOrMgmtHeader->getFragmentNumber()));
        mgmtAckStatuses[id] = Status::NORMAL_ACK_NOT_ARRIVED;
    }
}

}}
