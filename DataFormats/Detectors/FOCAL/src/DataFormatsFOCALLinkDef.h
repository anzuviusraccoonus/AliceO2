// Copyright 2019-2020 CERN and copyright holders of ALICE O2.
// See https://alice-o2.web.cern.ch/copyright for details of the copyright holders.
// All rights not expressly granted are reserved.
//
// This software is distributed under the terms of the GNU General Public
// License v3 (GPL Version 3), copied verbatim in the file "COPYING".
//
// In applying this license CERN does not waive the privileges and immunities
// granted to it by virtue of its status as an Intergovernmental Organization
// or submit itself to any jurisdiction.

#ifdef __CLING__

#pragma link off all globals;
#pragma link off all classes;
#pragma link off all functions;

#pragma link C++ class o2::focal::Event+;
#pragma link C++ class o2::focal::PadLayerEvent+;
#pragma link C++ class o2::focal::PadLayerEvent::Header+;
#pragma link C++ class o2::focal::PadLayerEvent::Channel+;
#pragma link C++ class o2::focal::PadLayerEvent::TriggerWindow+;
#pragma link C++ class o2::focal::PixelLayerEvent+;
#pragma link C++ class o2::focal::PixelHit+;
#pragma link C++ class o2::focal::PixelChip+;
#pragma link C++ class o2::focal::PixelChipRecord+;
#pragma link C++ class o2::focal::TriggerRecord+;

#pragma link C++ class std::vector<o2::focal::Event>+;
#pragma link C++ class std::vector<o2::focal::PadLayerEvent>+;
#pragma link C++ class std::vector<o2::focal::PixelHit>+;
#pragma link C++ class std::vector<o2::focal::PixelChip>+;
#pragma link C++ class std::vector<o2::focal::PixelChipRecord>+;
#pragma link C++ class std::vector<o2::focal::TriggerRecord>+;

#pragma link C++ class o2::focal::h2gcroc::GBTLink+;
#pragma link C++ class o2::focal::h2gcroc::ReadoutChip+;
#pragma link C++ class o2::focal::h2gcroc::DataLink+;

#pragma link C++ struct o2::focal::h2gcroc::Word+;
#pragma link C++ struct o2::focal::h2gcroc::DAQHeaderWord+;
#pragma link C++ struct o2::focal::h2gcroc::DAQDataWord+;
#pragma link C++ struct o2::focal::h2gcroc::GBTLine+;

#pragma link C++ class o2::focal::h2gcroc::CRUSample+;
#pragma link C++ class o2::focal::h2gcroc::CRUData+;
#pragma link C++ class o2::focal::h2gcroc::Sample+;
#pragma link C++ class o2::focal::h2gcroc::EventData+;

#pragma link C++ class std::vector<o2::focal::h2gcroc::CRUSample>+;
#pragma link C++ class std::vector<o2::focal::h2gcroc::CRUData>+;
#pragma link C++ class std::vector<o2::focal::h2gcroc::Sample>+;
#pragma link C++ class std::vector<o2::focal::h2gcroc::EventData>+;

#pragma link C++ namespace o2::focal::records;

#pragma link C++ class o2::focal::records::DataLinkRecord+;
#pragma link C++ class o2::focal::records::ChannelRecord+;
#pragma link C++ class o2::focal::records::Event+;

#pragma link C++ class std::vector<o2::focal::records::DataLinkRecord>+;
#pragma link C++ class std::vector<o2::focal::records::ChannelRecord>+;

#endif
