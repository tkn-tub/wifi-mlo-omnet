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

#include "LSingleProtectionMechanism.h"

#include "inet/linklayer/ieee80211/mac/rateselection/RateSelection.h"

namespace inet {
namespace ieee80211 {

Define_Module(LSingleProtectionMechanism);

void LSingleProtectionMechanism::initialize(int stage)
{
    SingleProtectionMechanism::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        checkFinalFrame = par("checkFinalFrame");
}

// Returns the time left in the TXOP, from its start and limit.
simtime_t LSingleProtectionMechanism::getAvailableTime(TxopProcedure *txop)
{
    // TxopProcedure::getRemaining() returns the elapsed time, hence from start and limit
    simtime_t end = txop->getStart() + txop->getLimit();
    return end > simTime() ? end - simTime() : SIMTIME_ZERO;
}

// Returns the duration of the pending frame with its response and SIFSs.
simtime_t LSingleProtectionMechanism::computePendingExchangeDuration(Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy)
{
    // as SingleProtectionMechanism
    auto pendingFrameMode = rateSelection->computeMode(pendingPacket, pendingHeader, txop);
    simtime_t duration = pendingFrameMode->getDuration(pendingPacket->getDataLength()) + modeSet->getSifsTime();
    if (ackPolicy->isAckNeeded(pendingHeader)) {
        RateSelection::setFrameMode(pendingPacket, pendingHeader, pendingFrameMode); // KLUDGE (as INET)
        duration += rateSelection->computeResponseAckFrameMode(pendingPacket, pendingHeader)->getDuration(LENGTH_ACK) + modeSet->getSifsTime();
    }
    return duration;
}

simtime_t LSingleProtectionMechanism::computeDataOrMgmtFrameDurationField(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader, Packet *pendingPacket, const Ptr<const Ieee80211DataOrMgmtHeader>& pendingHeader, TxopProcedure *txop, IRecipientQosAckPolicy *ackPolicy)
{
    if (!checkFinalFrame)
        return SingleProtectionMechanism::computeDataOrMgmtFrameDurationField(packet, dataOrMgmtHeader, pendingPacket, pendingHeader, txop, ackPolicy);
    // the cases of SingleProtectionMechanism (802.11-2024 9.2.5.2, items 8 and 9)
    bool groupAddressed = dataOrMgmtHeader->getReceiverAddress().isMulticast();
    bool mgmtFrame = dynamicPtrCast<const Ieee80211MgmtHeader>(dataOrMgmtHeader) != nullptr;
    bool nonQoSData = dataOrMgmtHeader->getType() == ST_DATA;
    bool withNormalAck = false;
    bool withNoAckOrBlockAck = false;
    if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader)) {
        withNormalAck = !groupAddressed && dataHeader->getAckPolicy() == AckPolicy::NORMAL_ACK;
        withNoAckOrBlockAck = !groupAddressed && (dataHeader->getAckPolicy() == AckPolicy::NO_ACK || dataHeader->getAckPolicy() == AckPolicy::BLOCK_ACK);
    }
    simtime_t response; // own Ack + SIFS
    if (mgmtFrame || nonQoSData || withNormalAck)
        response = rateSelection->computeResponseAckFrameMode(packet, dataOrMgmtHeader)->getDuration(LENGTH_ACK) + modeSet->getSifsTime();
    else if (!(withNoAckOrBlockAck || groupAddressed))
        throw cRuntimeError("Unknown frame");
    if (pendingHeader == nullptr || txop->getLimit() == 0)
        return response; // final frame of the TXOP
    simtime_t pending = computePendingExchangeDuration(pendingPacket, pendingHeader, txop, ackPolicy);
    simtime_t current = rateSelection->computeMode(packet, dataOrMgmtHeader, txop)->getDuration(packet->getDataLength());
    if (current + response + pending > getAvailableTime(txop)) {
        EV_DETAIL << "Final frame of the TXOP: the following exchange does not fit" << endl;
        return response;
    }
    return response + pending;
}

} // namespace ieee80211
} // namespace inet
