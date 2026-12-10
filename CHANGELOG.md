# Changelog

All notable changes to this project are documented in this file. The format is based on
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

Corrections of INET's 802.11 MAC in the `L*` classes of this project (INET itself is not patched); dependent projects stay bit-identical, except where marked *may change results* or *off by default*.

### Fixed

- `Ieee80211LMac`: the destructor clears `pendingRadioConfigMsg` after deleting it; the destructor of INET's `Ieee80211Mac` deleted it a second time (crash at the end of a run with a radio mode change pending).
- `LHcf`: block ack is used, as the ack policy is now written into the data frame header (`applyOriginatorAckPolicy`, default true, *may change results*).
- `LHcf`: the Duration/ID field and the rate of a frame are computed from the header after the ack policy update.
- `LHcf`, `LHcfFs`, `LTxOpFs`: a pending BlockAckReq continues the TXOP or starts one, instead of waiting for new data.
- `LOriginatorQosAckPolicy`: the BlockAckReq of a receiver follows its last queued frame, not a threshold of outstanding frames.
- `QosNoAckHandler`: a BlockAckReq marks only the frames of its own receiver as waiting for a BlockAck.
- `QosNoAckHandler`: a lost BlockAck repeats only the BlockAckReq, up to `barRetryLimit` times (default 7; 0 as INET).
- `LHcf::handleInternalCollision()`: an access category without a frame to transmit no longer dereferences a null frame.
- `LOriginatorBlockAckAgreementHandler`: a failed ADDBA is removed after `addbaFailureTimeout` and requested again (default 1 s, *may change results*; 0 s as INET).
- `LRecipientBlockAckAgreementHandler`, `LRecipientBlockAckProcedure`, `LBlockAckRecord`: a lost frame across the sequence number wrap is no longer reported as received.
- `LRecipientQosMacDataService`: the receive buffer passes up all consecutive complete frames and releases held frames after `reorderTimeout` (default 100 ms, *may change results*; 0 s as INET).
- `LOriginatorQosMacDataService`: management, non-QoS, and group addressed frames take the next value of one sequence number counter.
- `LSingleProtectionMechanism`: with `checkFinalFrame`, the final frame of a TXOP no longer announces an exchange that does not follow (*off by default*).

### Added

- `MLOIeee8021dRelay`: keeps the stream and sequence number of an IEEE 802.1CB stream (`StreamInd`, `SequenceNumberInd`) of a relayed frame, so that FRER can replicate it again after the relay (bit-identical without FRER).
- `Ieee80211LMgmtSta.maxBeaconsMissed`: beacon intervals without a beacon before a station considers its AP lost (default 3.5, as INET).
- `LHcf` hooks for subclasses that restrict the channel access: `classifyUpperFrame()`, `acceptChannelGrant()`, `canContinueTxop()`, `handleTxopEnd()`, and virtual `handleInternalCollision()` and `startFrameSequence()`.

### Not fixed (known INET limitations)

- `TxopProcedure::getRemaining()` returns the elapsed instead of the remaining TXOP time; `LSingleProtectionMechanism` computes the rest itself.
- `LHcf::handleInternalCollision()` counts an internally collided management frame against the retry counters of AC_BE.
