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

#ifndef LMAC_MAC_COORDINATIONFUNCTION_LHCF_H_
#define LMAC_MAC_COORDINATIONFUNCTION_LHCF_H_

#include "inet/linklayer/ieee80211/mac/channelaccess/Edca.h"
#include "inet/linklayer/ieee80211/mac/channelaccess/Hcca.h"
#include "inet/linklayer/ieee80211/mac/common/ModeSetListener.h"
#include "inet/linklayer/ieee80211/mac/contract/IAckHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/IBlockAckAgreementHandlerCallback.h"
#include "inet/linklayer/ieee80211/mac/contract/ICoordinationFunction.h"
#include "inet/linklayer/ieee80211/mac/contract/ICtsPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckAgreementPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IProcedureCallback.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckAgreementPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientQosAckPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientQosMacDataService.h"
#include "inet/linklayer/ieee80211/mac/contract/IRtsProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/ITx.h"
#include "inet/linklayer/ieee80211/mac/framesequence/FrameSequenceContext.h"
#include "inet/linklayer/ieee80211/mac/framesequence/FrameSequenceHandler.h"
#include "inet/linklayer/ieee80211/mac/originator/OriginatorQosMacDataService.h"
#include "inet/linklayer/ieee80211/mac/originator/QosAckHandler.h"
#include "inet/linklayer/ieee80211/mac/originator/QosRecoveryProcedure.h"
#include "inet/linklayer/ieee80211/mac/originator/TxopProcedure.h"
#include "inet/linklayer/ieee80211/mac/protectionmechanism/SingleProtectionMechanism.h"
#include "inet/linklayer/ieee80211/mac/queue/InProgressFrames.h"
#include "inet/linklayer/ieee80211/mac/recipient/CtsProcedure.h"

#include "src/lmac/mac/channelaccess/LEdca.h"

namespace inet {
namespace ieee80211 {

//class Ieee80211LMac;

/**
 * Implements IEEE 802.11 Hybrid Coordination Function.
 *
 * Corrections of INET's Hcf (and of the earlier copy of it here):
 *  - The ack policy of originatorAckPolicy (Block Ack once a block ack agreement is set up)
 *    is written into the data frames only with applyOriginatorAckPolicy (see LHcf.ned), and
 *    the rate selection and the Duration/ID field see the header with this policy (INET's
 *    Hcf passes them the header from before the update).
 *  - A BlockAckReq is sent within the TXOP of the frames it acknowledges, also after the last
 *    data frame, and a pending BlockAckReq alone (e.g. to repeat it after a lost BlockAck) is
 *    a frame to transmit that starts a TXOP (LHcfFs, isBlockAckReqPending()).
 *  - An access category without a frame to transmit (only a BlockAckReq pending) does not
 *    fail in an internal collision.
 *  - An ADDBA exchange without response is started again after addbaFailureTimeout
 *    (LOriginatorBlockAckAgreementHandler); the BlockAck of the recipient is correct across
 *    the wrap of the sequence numbers (LRecipientBlockAckProcedure).
 *
 * Subclasses can restrict the channel access (e.g. to the gates of a time-aware shaper, see
 * mlo-tas) with acceptChannelGrant(), canContinueTxop() and hasFrameToTransmit(ac).
 */
class LHcf : public Hcf {

  protected:
    LEdca *edca = nullptr;

    bool isAckRequired;
    bool applyOriginatorAckPolicy = false;

    int sentPackets = 0;

    void initialize(int stage) override;
    virtual void handleInternalCollision(std::vector<LEdcaf *> internallyCollidedEdcafs);
    FrameSequenceContext *buildContext(AccessCategory ac);
    virtual void startFrameSequence(AccessCategory ac);
    void transmitFrame(Packet *packet, simtime_t ifs) override;
    void transmissionComplete(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) override;
    bool hasFrameToTransmit() override;
    bool hasFrameToTransmit(AccessCategory ac) override;
    void frameSequenceFinished() override;

    void originatorProcessTransmittedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& mgmtHeader, AccessCategory ac) override;
    void originatorProcessTransmittedControlFrame(const Ptr<const Ieee80211MacHeader>& controlHeader, AccessCategory ac) override;
    void originatorProcessTransmittedDataFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& dataHeader, AccessCategory ac) override;
    void originatorProcessReceivedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& header, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac) override;
    void originatorProcessReceivedControlFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, Packet *lastTransmittedPacket, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac) override;

    void originatorProcessRtsProtectionFailed(Packet *packet) override;
    void originatorProcessTransmittedFrame(Packet *packet) override;
    void originatorProcessReceivedFrame(Packet *packet, Packet *lastTransmittedPacket) override;
    void originatorProcessFailedFrame(Packet *packet) override;

    void sendUp(const std::vector<Packet *>& completeFrames);

    // access category of an upper frame: management frames AC_VO, data frames by their TID
    virtual AccessCategory classifyUpperFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& header);
    // whether the access category that has won the channel uses it now; if not, the channel is
    // released and the frames wait (true here)
    virtual bool acceptChannelGrant(AccessCategory ac) { return true; }
    // called when the TXOP of ac has ended and the channel has been released, before ac contends again
    virtual void handleTxopEnd(AccessCategory ac) {}

  public:
    std::vector<ChannelAccessParameters> getChannelAccessParams();
    void processUpperFrame(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header) override;
    void processLowerFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) override;
    virtual void channelGranted(IChannelAccess *channelAccess) override;
    // whether the TXOP of ac may continue with another frame exchange (asked by LHcfFs; true here)
    virtual bool canContinueTxop(AccessCategory ac) { return true; }
    // a BlockAckReq is due for the frames of ac
    virtual bool isBlockAckReqPending(AccessCategory ac);
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif
