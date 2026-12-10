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

package mlo.lmac.mac.originator;

import inet.linklayer.ieee80211.mac.originator.QosAckHandler;

//
// QoS ack handler of LEdcaf: INET's QosAckHandler, which tolerates frames sent with No Ack,
// a BlockAckReq that only concerns the frames of its receiver, and a repeated BlockAckReq
// when its BlockAck is lost (see QosNoAckHandler.h).
//
simple QosNoAckHandler extends QosAckHandler like IQosAckHandler
{
    parameters:
        @class(inet::ieee80211::QosNoAckHandler);
        @display("i=block/table2");
        // A BlockAckReq without BlockAck is repeated up to this many times (per receiver and TID)
        // before its frames are retransmitted. Default 7: the short retry limit of 802.11
        // (dot11ShortRetryLimit), as the BAR is a short frame. 0: the frames are retransmitted
        // at once, as INET does.
        int barRetryLimit = default(7);
}