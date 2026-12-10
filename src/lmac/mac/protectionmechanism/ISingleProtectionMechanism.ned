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

package mlo.lmac.mac.protectionmechanism;

//
// Interface of the single protection mechanism of LHcf, which sets the Duration/ID field of the
// frames of a TXOP (INET's SingleProtectionMechanism has no NED interface), so that it can be
// replaced with a typename assignment. A module of this interface must have the C++ class
// SingleProtectionMechanism or a subclass of it.
//
moduleinterface ISingleProtectionMechanism
{
    parameters:
        string rateSelectionModule;
        @display("i=block/encrypt");
}
