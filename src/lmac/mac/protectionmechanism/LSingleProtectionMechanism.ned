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

package mlo.lmac.mac.protectionmechanism;

import inet.linklayer.ieee80211.mac.protectionmechanism.SingleProtectionMechanism;

//
// INET's SingleProtectionMechanism, declared as an ISingleProtectionMechanism, whose
// Duration/ID field announces the following exchange of the TXOP only if it fits (see
// LSingleProtectionMechanism.h).
//
simple LSingleProtectionMechanism extends SingleProtectionMechanism like ISingleProtectionMechanism
{
    parameters:
        @class(inet::ieee80211::LSingleProtectionMechanism);
        // true: a frame is the final frame of its TXOP, and its Duration/ID field covers only its
        // own response, if the TXOP limit is 0, no frame is pending, or the pending exchange does
        // not fit into the rest of the TXOP (802.11-2024 9.2.5.2). false: as INET, whose
        // TxopProcedure::isFinalFragment() is not implemented, so that every frame with a frame
        // pending behind it announces that exchange. Default false only to keep the results of
        // existing projects (the NAV changes); true is the correct behaviour.
        bool checkFinalFrame = default(false);
}
