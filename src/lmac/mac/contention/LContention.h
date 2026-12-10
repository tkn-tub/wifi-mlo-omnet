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

#ifndef LMAC_MAC_CONTENTION_LCONTENTION_H_
#define LMAC_MAC_CONTENTION_LCONTENTION_H_


#include "inet/linklayer/ieee80211/mac/contract/IContention.h"
#include "inet/linklayer/ieee80211/mac/contention/Contention.h"

namespace inet {
namespace ieee80211 {

/**
 * The default implementation of IContention.
 */
class LContention : public Contention
{
  public:
    int getBackoffCounter();
  protected:
    virtual void handleMessage(cMessage *msg) override;
};

} // namespace ieee80211
} // namespace inet

#endif
