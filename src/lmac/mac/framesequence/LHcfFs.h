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

#ifndef LMAC_MAC_FRAMESEQUENCE_LHCFFS_H_
#define LMAC_MAC_FRAMESEQUENCE_LHCFFS_H_

#include "inet/linklayer/ieee80211/mac/framesequence/GenericFrameSequences.h"
#include "inet/linklayer/ieee80211/mac/framesequence/TxOpFs.h"

namespace inet {
namespace ieee80211 {

class LHcf;

/**
 * INET's TxOpFs, which also selects the BlockAckReq/BlockAck exchange when no data or
 * management frame is left (INET reads the frame to transmit first and fails without one).
 */
class LTxOpFs : public TxOpFs
{
  public:
    virtual int selectTxOpSequence(AlternativesFs *frameSequence, FrameSequenceContext *context) override;
};

/**
 * The frame sequences of LHcf: INET's HcfFs (G.3 EDCA sequences), with the BlockAckReq
 * inside the TXOP.
 *
 * INET ends a TXOP as soon as no data frame is left, and considers a BlockAckReq only when
 * a TXOP starts with a data frame ("TODO outstanding frame" in Hcf). The BAR for the last
 * frames of a TXOP therefore waits for the next channel access with new data, possibly for
 * good. Here, a TXOP continues while a BlockAckReq is needed (TXOP limit permitting), and a
 * TXOP may consist of a pending BlockAckReq alone, e.g. one to repeat after a lost
 * BlockAck. LHcf::canContinueTxop() can end a TXOP early (e.g. a closing TAS gate).
 * INET's self-CTS option is left out (INET never uses it).
 */
class LHcfFs : public AlternativesFs
{
  protected:
    LHcf *hcf;

  public:
    explicit LHcfFs(LHcf *hcf);

  protected:
    virtual int selectHcfSequence(AlternativesFs *frameSequence, FrameSequenceContext *context);
    virtual int selectDataOrManagementSequence(AlternativesFs *frameSequence, FrameSequenceContext *context);
    virtual bool hasMoreTxOps(RepeatingFs *frameSequence, FrameSequenceContext *context);
    virtual bool hasMoreTxOpsAndMulticast(RepeatingFs *frameSequence, FrameSequenceContext *context);
    virtual bool isBlockAckReqNeeded(FrameSequenceContext *context);
};

} // namespace ieee80211
} // namespace inet

#endif
