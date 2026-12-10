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

#include "LOriginatorBlockAckAgreementHandler.h"

#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreement.h"

namespace inet {
namespace ieee80211 {

void LOriginatorBlockAckAgreementHandler::processTransmittedDataFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& dataHeader, IOriginatorBlockAckAgreementPolicy *blockAckAgreementPolicy, IProcedureCallback *callback)
{
    if (addbaFailureTimeout <= SIMTIME_ZERO) {
        OriginatorBlockAckAgreementHandler::processTransmittedDataFrame(packet, dataHeader, blockAckAgreementPolicy, callback);
        return;
    }
    auto id = std::make_pair(dataHeader->getReceiverAddress(), dataHeader->getTid());
    auto agreement = getAgreement(id.first, id.second);
    if (agreement != nullptr && !agreement->getIsAddbaResponseReceived()) {
        auto it = created.find(id);
        if (it != created.end() && simTime() - it->second > addbaFailureTimeout) {
            EV_WARN << "No ADDBA response from " << id.first << " for TID " << (int)id.second << ", sending a new ADDBA request" << EV_ENDL;
            terminateAgreement(id.first, id.second);
            created.erase(it);
            agreement = nullptr;
        }
    }
    OriginatorBlockAckAgreementHandler::processTransmittedDataFrame(packet, dataHeader, blockAckAgreementPolicy, callback);
    if (agreement == nullptr && getAgreement(id.first, id.second) != nullptr)
        created[id] = simTime(); // a new ADDBA request
    else if (agreement != nullptr && agreement->getIsAddbaResponseReceived())
        created.erase(id);
}

} // namespace ieee80211
} // namespace inet
