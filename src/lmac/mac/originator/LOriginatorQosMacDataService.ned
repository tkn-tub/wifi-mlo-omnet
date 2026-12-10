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

package mlo.lmac.mac.originator;

import inet.linklayer.ieee80211.mac.originator.OriginatorQosMacDataService;

//
// INET's OriginatorQosMacDataService, declared as an IOriginatorQosMacDataService, that numbers
// management, non-QoS data and group addressed frames from one counter that advances with every
// frame, as 802.11 does (see LOriginatorQosMacDataService.h).
//
module LOriginatorQosMacDataService extends OriginatorQosMacDataService like IOriginatorQosMacDataService
{
    parameters:
        @class(inet::ieee80211::LOriginatorQosMacDataService);
}
