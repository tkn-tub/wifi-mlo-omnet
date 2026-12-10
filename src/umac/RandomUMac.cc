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

#include "RandomUMac.h"

#include <omnetpp.h>
#include <string>

#include "inet/linklayer/common/InterfaceTag_m.h"
#include "../lmac/mac/Ieee80211LMac.h"

namespace inet {

Register_Class(RandomUMac);

// Sends the packet on a random L-MAC that is up.
void RandomUMac::sendPacket(Packet *packet) {
    // send to a random L-MAC that is up, drawn with the RNG of the module (reproducible, common random numbers);
    // other interfaces of the node (e.g., the Ethernet port of an access point) are not links of the MLD
    std::vector<NetworkInterface *> links;
    for (int i = 0; i < ift->getNumInterfaces(); i++) {
        NetworkInterface *iface = ift->getInterface(i);
        if (dynamic_cast<Ieee80211LMac *>(iface->getSubmodule("mac")) != nullptr && iface->getState() == NetworkInterface::State::UP)
            links.push_back(iface);
    }

    if (!links.empty()) {
        NetworkInterface *targetIft = links[intrand(links.size())];
        // overrides an interface requested before (e.g., by the relay of an access point)
        packet->addTagIfAbsent<InterfaceReq>()->setInterfaceId(targetIft->getInterfaceId());
        std::string packetName = packet->getName();
        recordScalar((std::string("#sent " + packetName + " on ift[") + std::to_string(targetIft->getInterfaceId()) + std::string("] at: ")).c_str(), simTime());
        send(packet, lowerLayerOutGateId);
    } else {
        delete packet;
    }
}

// Sends a packet from the upper layer on a random link.
void RandomUMac::handleUpperPacket(Packet *packet) {
    //std::cout << this->getParentModule()->getName() << "." << this->getName() << "." <<  __func__ << "() logs - " << "Sent  " << packet->getName() << endl;

    // Remove dispatch requirement otherwise the MessageDispatchers
    // bounces the packets back.
    packet->removeTagIfPresent<DispatchProtocolReq>();

    if(isStation) {
        updateChannelAccessParameters();
    }
    sendPacket(packet);
}

}
