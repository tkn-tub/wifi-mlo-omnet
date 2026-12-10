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

#include "LOriginatorQosAckPolicy.h"

#include "inet/linklayer/ieee80211/mac/channelaccess/Edcaf.h"

namespace inet {
namespace ieee80211 {

Define_Module(LOriginatorQosAckPolicy);

// Returns the receivers that still have frames to (re)transmit, queued or in progress.
std::set<MacAddress> LOriginatorQosAckPolicy::getWaitingReceivers(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const
{
    // the TXOP procedure is a submodule of the EDCA function that owns the frames
    auto edcaf = check_and_cast<Edcaf *>(txopProcedure->getParentModule());
    auto ackHandler = edcaf->getAckHandler();
    std::set<MacAddress> waiting;
    for (int i = 0; i < inProgressFrames->getLength(); i++) {
        const auto& header = inProgressFrames->getFrames(i)->peekAtFront<Ieee80211DataOrMgmtHeader>();
        if (ackHandler->isEligibleToTransmit(header))
            waiting.insert(header->getReceiverAddress());
    }
    auto pendingQueue = edcaf->getPendingQueue();
    for (int i = 0; i < pendingQueue->getNumPackets(); i++)
        waiting.insert(pendingQueue->getPacket(i)->peekAtFront<Ieee80211DataOrMgmtHeader>()->getReceiverAddress());
    return waiting;
}

// Returns the outstanding frames of a receiver that has no frame left waiting, or nullptr.
const std::vector<Packet *> *LOriginatorQosAckPolicy::findCompletedReceiver(const std::map<MacAddress, std::vector<Packet *>>& outstanding, const std::set<MacAddress>& waiting, MacAddress& receiver) const
{
    for (auto& entry : outstanding) {
        if (!entry.second.empty() && waiting.find(entry.first) == waiting.end()) {
            receiver = entry.first;
            return &entry.second;
        }
    }
    return nullptr;
}

bool LOriginatorQosAckPolicy::isBlockAckReqNeeded(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const
{
    MacAddress receiver;
    auto outstanding = getOutstandingFramesPerReceiver(inProgressFrames);
    return findCompletedReceiver(outstanding, getWaitingReceivers(inProgressFrames, txopProcedure), receiver) != nullptr;
}

std::tuple<MacAddress, SequenceNumberCyclic, Tid> LOriginatorQosAckPolicy::computeBlockAckReqParameters(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure) const
{
    MacAddress receiver;
    auto outstanding = getOutstandingFramesPerReceiver(inProgressFrames);
    auto frames = findCompletedReceiver(outstanding, getWaitingReceivers(inProgressFrames, txopProcedure), receiver);
    if (frames == nullptr)
        return std::make_tuple(MacAddress::UNSPECIFIED_ADDRESS, SequenceNumberCyclic(), -1);
    Tid tid = frames->at(0)->peekAtFront<Ieee80211DataHeader>()->getTid();
    return std::make_tuple(receiver, computeStartingSequenceNumber(*frames), tid);
}

} // namespace ieee80211
} // namespace inet
