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

#include "LHcfFs.h"

#include "inet/linklayer/ieee80211/mac/channelaccess/Edcaf.h"
#include "inet/linklayer/ieee80211/mac/framesequence/PrimitiveFrameSequences.h"
#include "src/lmac/mac/coordinationfunction/LHcf.h"

namespace inet {
namespace ieee80211 {

// Selects the BlockAckReq sequence when a BAR is due, otherwise as INET's TXOP sequence.
int LTxOpFs::selectTxOpSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    if (context->getQoSContext()->ackPolicy->isBlockAckReqNeeded(context->getInProgressFrames(), context->getQoSContext()->txopProcedure))
        return 2; // BlockAckReq BlockAck
    return TxOpFs::selectTxOpSequence(frameSequence, context);
}

// Builds the HCF frame sequence of INET with LTxOpFs, so that a pending BAR alone forms a TXOP.
LHcfFs::LHcfFs(LHcf *hcf) :
    AlternativesFs({new SequentialFs({new RepeatingFs(new AlternativesFs({new DataFs(), new ManagementFs()}, ALTERNATIVESFS_SELECTOR(selectDataOrManagementSequence)),
                                                      REPEATINGFS_PREDICATE(hasMoreTxOpsAndMulticast))}),
                    new SequentialFs({new RepeatingFs(new LTxOpFs(), REPEATINGFS_PREDICATE(hasMoreTxOps))})},
                   ALTERNATIVESFS_SELECTOR(selectHcfSequence)),
    hcf(hcf)
{
}

int LHcfFs::selectHcfSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    if (!context->getInProgressFrames()->hasInProgressFrames())
        return 1; // a TXOP for a pending BlockAckReq only
    auto frameToTransmit = context->getInProgressFrames()->getFrameToTransmit();
    return frameToTransmit->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast() ? 0 : 1;
}

int LHcfFs::selectDataOrManagementSequence(AlternativesFs *frameSequence, FrameSequenceContext *context)
{
    auto frameToTransmit = context->getInProgressFrames()->getFrameToTransmit();
    const auto& header = frameToTransmit->peekAtFront<Ieee80211MacHeader>();
    if (dynamicPtrCast<const Ieee80211DataHeader>(header))
        return 0;
    else if (dynamicPtrCast<const Ieee80211MgmtHeader>(header))
        return 1;
    else
        throw cRuntimeError("frameToTransmit must be either a Data or a Management frame");
}

// Tells whether a BlockAckReq is due for the frames in progress.
bool LHcfFs::isBlockAckReqNeeded(FrameSequenceContext *context)
{
    auto qosContext = context->getQoSContext();
    return qosContext->ackPolicy->isBlockAckReqNeeded(context->getInProgressFrames(), qosContext->txopProcedure);
}

bool LHcfFs::hasMoreTxOps(RepeatingFs *frameSequence, FrameSequenceContext *context)
{
    auto txopProcedure = context->getQoSContext()->txopProcedure;
    auto ac = check_and_cast<Edcaf *>(txopProcedure->getParentModule())->getAccessCategory();
    if (frameSequence->getCount() > 0 && !hcf->canContinueTxop(ac))
        return false;
    if (context->getInProgressFrames()->hasInProgressFrames()) {
        auto nextFrameToTransmit = context->getInProgressFrames()->getFrameToTransmit();
        const auto& nextHeader = nextFrameToTransmit->peekAtFront<Ieee80211MacHeader>();
        return frameSequence->getCount() == 0 || (!nextHeader->getReceiverAddress().isMulticast() && txopProcedure->getRemaining() > 0);
    }
    // no frame left: the BlockAckReq for the frames just sent, or a TXOP for a pending BlockAckReq only
    return (frameSequence->getCount() == 0 || txopProcedure->getRemaining() > 0) && isBlockAckReqNeeded(context);
}

bool LHcfFs::hasMoreTxOpsAndMulticast(RepeatingFs *frameSequence, FrameSequenceContext *context)
{
    return context->getInProgressFrames()->hasInProgressFrames() && hasMoreTxOps(frameSequence, context) &&
           context->getInProgressFrames()->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast();
}

} // namespace ieee80211
} // namespace inet
