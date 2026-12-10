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


#include "LRecipientQosMacDataService.h"

#include <algorithm>

#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MsduDeaggregation.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreement.h"
#include "inet/linklayer/ieee80211/mac/blockackreordering/ReceiveBuffer.h"

namespace inet {
namespace ieee80211 {

Define_Module(LRecipientQosMacDataService);

// Returns the receive buffer of the TID and originator, or nullptr.
ReceiveBuffer *LBlockAckReordering::findReceiveBuffer(Tid tid, MacAddress originator)
{
    auto it = receiveBuffers.find(std::make_pair(tid, originator));
    return it == receiveBuffers.end() ? nullptr : it->second;
}

// Returns the earliest held frame after the next expected sequence number, cyclically.
const BlockAckReordering::Fragments *LBlockAckReordering::findEarliestHeld(ReceiveBuffer *receiveBuffer, SequenceNumberCyclic& sequenceNumber)
{
    const Fragments *earliest = nullptr;
    SequenceNumberCyclic next = receiveBuffer->getNextExpectedSequenceNumber();
    int earliestDistance = 4096;
    for (const auto& entry : receiveBuffer->getBuffer()) {
        int distance = (entry.first - next.get() + 4096) % 4096;   // the buffer lies after next
        if (distance < earliestDistance) {
            earliestDistance = distance;
            earliest = &entry.second;
            sequenceNumber = SequenceNumberCyclic(entry.first);
        }
    }
    return earliest;
}

// Returns the arrival time of the earliest held frame, or -1 if none is held.
simtime_t LBlockAckReordering::getEarliestHeldArrivalTime(Tid tid, MacAddress originator)
{
    ReceiveBuffer *receiveBuffer = findReceiveBuffer(tid, originator);
    SequenceNumberCyclic sequenceNumber;
    const Fragments *earliest = receiveBuffer ? findEarliestHeld(receiveBuffer, sequenceNumber) : nullptr;
    // the MPDU reached the MAC with this arrival time; the MAC handles it by method calls
    return earliest ? earliest->at(0)->getArrivalTime() : SIMTIME_ZERO - 1;
}

// Releases the complete frames held since before the given time, skipping the missing ones.
std::vector<Packet *> LBlockAckReordering::releaseExpired(RecipientBlockAckAgreement *agreement, Tid tid, MacAddress originator, simtime_t heldSince)
{
    std::vector<Packet *> frames;
    while (ReceiveBuffer *receiveBuffer = findReceiveBuffer(tid, originator)) {
        SequenceNumberCyclic sequenceNumber;
        const Fragments *earliest = findEarliestHeld(receiveBuffer, sequenceNumber);
        if (earliest == nullptr || earliest->at(0)->getArrivalTime() > heldSince || !isComplete(*earliest))
            break;
        receiveBuffer->setNextExpectedSequenceNumber(sequenceNumber);   // skips the missing frames
        auto released = passUpConsecutive(agreement, tid, originator);
        if (released.empty())
            throw cRuntimeError("Cannot release the fragmented frame %d (fragmentation is not supported)", sequenceNumber.get());
        frames.insert(frames.end(), released.begin(), released.end());
    }
    return frames;
}

// Passes up all consecutive complete frames from the next expected sequence number.
std::vector<Packet *> LBlockAckReordering::passUpConsecutive(RecipientBlockAckAgreement *agreement, Tid tid, MacAddress originator)
{
    std::vector<Packet *> frames;
    auto it = receiveBuffers.find(std::make_pair(tid, originator));
    if (it == receiveBuffers.end())
        return frames;
    ReceiveBuffer *receiveBuffer = it->second;
    while (true) {
        SequenceNumberCyclic next = receiveBuffer->getNextExpectedSequenceNumber();
        const auto& buffer = receiveBuffer->getBuffer();
        auto entry = buffer.find(next.get());
        if (entry == buffer.end() || !isComplete(entry->second) || entry->second.size() != 1)
            return frames;
        frames.push_back(entry->second.at(0));
        passedUp(agreement, receiveBuffer, next);   // advances NextExpectedSequenceNumber
    }
}

// Releases the frames before the starting sequence number of a BlockAckReq in cyclic order.
std::vector<Packet *> LBlockAckReordering::processBlockAckReq(RecipientBlockAckAgreement *agreement, const Ptr<const Ieee80211BasicBlockAckReq>& blockAckReq)
{
    std::vector<Packet *> frames;
    auto it = receiveBuffers.find(std::make_pair((Tid)blockAckReq->getTidInfo(), blockAckReq->getTransmitterAddress()));
    if (it == receiveBuffers.end())
        return frames;
    ReceiveBuffer *receiveBuffer = it->second;
    SequenceNumberCyclic start = blockAckReq->getStartingSequenceNumber();
    const auto& buffer = receiveBuffer->getBuffer();
    // complete MSDUs preceding the starting sequence number, then the consecutive complete
    // ones from it on (as INET), all in cyclic order
    std::vector<SequenceNumberCyclic> sequenceNumbers;
    for (const auto& entry : buffer)
        if (SequenceNumberCyclic(entry.first) < start && isComplete(entry.second))
            sequenceNumbers.push_back(SequenceNumberCyclic(entry.first));
    std::sort(sequenceNumbers.begin(), sequenceNumbers.end());
    for (int i = 0; i < receiveBuffer->getBufferSize(); i++) {
        auto entry = buffer.find((start + i).get());
        if (entry == buffer.end() || !isComplete(entry->second))
            break;
        sequenceNumbers.push_back(start + i);
    }
    if (sequenceNumbers.empty() && receiveBuffer->getNextExpectedSequenceNumber() < start)
        receiveBuffer->setNextExpectedSequenceNumber(start);
    for (auto sequenceNumber : sequenceNumbers) {
        const auto& fragments = buffer.at(sequenceNumber.get());
        ASSERT(fragments.size() == 1);
        frames.push_back(fragments.at(0));
        passedUp(agreement, receiveBuffer, sequenceNumber);
    }
    return frames;
}

// Cancels and deletes the reorder timers.
LRecipientQosMacDataService::~LRecipientQosMacDataService()
{
    for (auto& entry : reorderTimers)
        cancelAndDelete(entry.second);
}

void LRecipientQosMacDataService::initialize()
{
    RecipientQosMacDataService::initialize();
    delete blockAckReordering;
    blockAckReordering = new LBlockAckReordering();
    reorderTimeout = par("reorderTimeout");
}

// Releases the expired frames of the agreement whose reorder timer fired.
void LRecipientQosMacDataService::handleMessage(cMessage *message)
{
    for (auto& entry : reorderTimers) {
        if (entry.second != message)
            continue;
        Tid tid = entry.first.first;
        MacAddress originator = entry.first.second;
        auto agreement = blockAckAgreementHandler->getAgreement(tid, originator);
        if (agreement != nullptr) {
            auto frames = static_cast<LBlockAckReordering *>(blockAckReordering)->releaseExpired(agreement, tid, originator, simTime() - reorderTimeout);
            // the MAC of this data service (mac.hcf.recipientMacDataService)
            auto mac = check_and_cast<Ieee80211Mac *>(getParentModule()->getParentModule());
            for (auto frame : deaggregate(frames))
                mac->sendUpFrame(frame);
        }
        updateReorderTimer(tid, originator);
        return;
    }
    throw cRuntimeError("Unknown message: %s", message->getName());
}

// Splits A-MSDUs into their MSDUs, as INET does.
std::vector<Packet *> LRecipientQosMacDataService::deaggregate(const std::vector<Packet *>& frames)
{
    // as RecipientQosMacDataService::dataFrameReceived()
    std::vector<Packet *> deaggregatedFrames;
    for (auto frame : frames) {
        if (aMsduDeaggregation && frame->peekAtFront<Ieee80211DataHeader>()->getAMsduPresent()) {
            emit(packetDeaggregatedSignal, frame);
            auto subframes = aMsduDeaggregation->deaggregateFrame(frame);
            deaggregatedFrames.insert(deaggregatedFrames.end(), subframes->begin(), subframes->end());
            delete subframes;
        }
        else
            deaggregatedFrames.push_back(frame);
    }
    return deaggregatedFrames;
}

// Schedules the reorder timer for the earliest held frame of the agreement, or cancels it.
void LRecipientQosMacDataService::updateReorderTimer(Tid tid, MacAddress originator)
{
    if (reorderTimeout == 0)
        return;
    AgreementId id(tid, originator);
    simtime_t arrivalTime = static_cast<LBlockAckReordering *>(blockAckReordering)->getEarliestHeldArrivalTime(tid, originator);
    auto it = reorderTimers.find(id);
    if (arrivalTime < 0) {
        if (it != reorderTimers.end())
            cancelEvent(it->second);
        return;
    }
    if (it == reorderTimers.end())
        it = reorderTimers.insert({id, new cMessage("reorderTimeout")}).first;
    simtime_t expiry = std::max(simTime(), arrivalTime + reorderTimeout);
    if (!it->second->isScheduled() || it->second->getArrivalTime() != expiry) {
        cancelEvent(it->second);
        scheduleAt(expiry, it->second);
    }
}

std::vector<Packet *> LRecipientQosMacDataService::dataFrameReceived(Packet *dataPacket, const Ptr<const Ieee80211DataHeader>& dataHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler)
{
    Enter_Method("dataFrameReceived");
    Tid tid = dataHeader->getTid();
    MacAddress originator = dataHeader->getTransmitterAddress();
    auto frames = RecipientQosMacDataService::dataFrameReceived(dataPacket, dataHeader, blockAckAgreementHandler);
    if (blockAckAgreementHandler != nullptr) {
        this->blockAckAgreementHandler = blockAckAgreementHandler;
        if (auto agreement = blockAckAgreementHandler->getAgreement(tid, originator)) {
            auto more = deaggregate(static_cast<LBlockAckReordering *>(blockAckReordering)->passUpConsecutive(agreement, tid, originator));
            frames.insert(frames.end(), more.begin(), more.end());
            updateReorderTimer(tid, originator);
        }
    }
    return frames;
}

std::vector<Packet *> LRecipientQosMacDataService::controlFrameReceived(Packet *controlPacket, const Ptr<const Ieee80211MacHeader>& controlHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler)
{
    Enter_Method("controlFrameReceived");
    if (auto blockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(controlHeader)) {
        this->blockAckAgreementHandler = blockAckAgreementHandler;
        auto agreement = blockAckAgreementHandler->getAgreement(blockAckReq->getTidInfo(), blockAckReq->getTransmitterAddress());
        if (agreement == nullptr)
            return std::vector<Packet *>();
        auto frames = deaggregate(static_cast<LBlockAckReordering *>(blockAckReordering)->processBlockAckReq(agreement, blockAckReq));
        updateReorderTimer(blockAckReq->getTidInfo(), blockAckReq->getTransmitterAddress());
        return frames;
    }
    return std::vector<Packet *>();
}

} // namespace ieee80211
} // namespace inet
