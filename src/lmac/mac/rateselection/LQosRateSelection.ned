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

package mlo.lmac.mac.rateselection;

import inet.linklayer.ieee80211.mac.contract.IRateSelection;
import inet.linklayer.ieee80211.mac.rateselection.QosRateSelection;

//
// INET's QosRateSelection, declared as an IRateSelection, so that the rate selection of
// LHcf can be replaced with a typename assignment (INET's QosRateSelection does not
// implement the interface). Same C++ class and behaviour.
//
simple LQosRateSelection extends QosRateSelection like IRateSelection
{
}
