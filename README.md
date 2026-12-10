# Wi-Fi 7 Multi-Link Operation in OMNeT++

An OMNeT++/INET simulation model of **IEEE 802.11be (Wi-Fi 7) multi-link operation (MLO)**. A multi-link device (MLD)
has one 802.11 interface per link, e.g. on 2.4 and 5 GHz, under a common upper MAC that decides on which link each frame
is sent and presents the links as one interface to the layers above. The model is built on the 802.11 mechanisms of
INET and is the base of several projects that study what MLO can offer, such as redundancy, time-aware shaping, and
target wake time.

## Overview

<p align="center"><img src="images/mlo-omnet.png" alt="architecture" height="390" width="550"></p>

The **upper MAC (U-MAC)** distributes the frames over the links and unifies the addresses of the links. Each **lower MAC
(L-MAC)** is an 802.11 interface of one link, with its own channel access, management, and radio. Station and access
point share the U-MAC and the L-MACs.

## Modules

| Module | Purpose |
|---|---|
| `node/MLOStation`, `node/MLOAccessPoint` | MLO station and access point; extend the station through `protocolbase/MLOLinkLayerNodeBase`. |
| `umac/UMac` | U-MAC that sends every frame on its default link; base of the other U-MACs. |
| `umac/RandomUMac` | Sends every frame on a random link (link aggregation). |
| `umac/RedundancyUMac` | Sends a copy of every frame on every link that is up. |
| `lmac/Ieee80211LInterface` | The 802.11 interface of one link (L-MAC). |
| `lmac/mac/`, `lmac/mgmt/`, `lmac/llc/`, `lmac/portal/` | INET's 802.11 MAC, management, LLC and portal, adapted to MLO and with corrections of INET (see `CHANGELOG.md`). |
| `relay/MLOIeee8021dRelay` | INET's 802.1D relay of the access point; forwards a frame on the interface it arrived on and leaves the choice of the link to the U-MAC. |

## Simulation Scenarios

`simulations/omnetpp.ini`: MLO stations around an MLO access point with a 2.4 and a 5 GHz link, with UDP traffic
between the stations; the U-MAC type selects single-link operation, link aggregation, or redundancy.

## Getting Started

Requires [OMNeT++ 6.4](https://omnetpp.org/) and [INET 4.7.0](https://inet.omnetpp.org/), side by side in one
workspace as `inet-4.7.0` and `mlo`, with `inet-4.7.0` as a referenced project. The project settings are part of the
repository (`.nedfolders`, `.nedexclusions`, `.oppbuildspec`):

<p align="center"><img src="images/project-settings.png" alt="settings" height="390" width="550"></p>

## Citation

```bibtex
@inproceedings{ergenc2025open,
  author = {Ergen{\c{c}}, Doganalp and Dressler, Falko},
  title = {{An Open Source Implementation of Wi-Fi 7 Multi-Link Operation in OMNeT++}},
  pages = {131--134},
  publisher = {IEEE},
  isbn = {978-3-903176-71-3},
  address = {Hintertux, Austria},
  booktitle = {20th IEEE/IFIP Wireless On-demand Network systems and Services Conference (WONS 2025)},
  month = {1},
  year = {2025},
}
```

## Acknowledgements

Thanks Andras Varga ([andras](https://github.com/avarga)) for the fixes on protocol dependencies.

## License

GNU Lesser General Public License v3.0 (LGPL-3.0).
