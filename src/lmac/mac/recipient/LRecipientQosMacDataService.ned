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

package mlo.lmac.mac.recipient;

import inet.linklayer.ieee80211.mac.recipient.RecipientQosMacDataService;

//
// INET's RecipientQosMacDataService, declared as an IRecipientQosMacDataService, with a block
// ack receive buffer that passes up all consecutive frames, releases the frames of a
// BlockAckReq in cyclic order, and releases frames held behind a missing one after a timeout
// (see LRecipientQosMacDataService.h).
//
module LRecipientQosMacDataService extends RecipientQosMacDataService like IRecipientQosMacDataService
{
    parameters:
        @class(inet::ieee80211::LRecipientQosMacDataService);
        // Frames held in the block ack receive buffer behind a missing frame are passed up,
        // skipping the missing ones, once the oldest of them has waited this long. Default
        // 100 ms as Linux mac80211 (HT_RX_REORDER_BUF_TIMEOUT). 0s: never, as INET, where only a
        // BlockAckReq releases them.
        double reorderTimeout @unit(s) = default(100ms);
}
