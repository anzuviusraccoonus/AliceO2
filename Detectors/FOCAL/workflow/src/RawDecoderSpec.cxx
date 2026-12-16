#include <iostream>

#include "DataFormatsFOCAL/EventData.h"
#include "DataFormatsFOCAL/Readout.h"
#include "DetectorsRaw/RDHUtils.h"
#include "FOCALWorkflow/H2GCROCDetectorHandler.h"
#include "FOCALWorkflow/RawDecoderSpec.h"
#include "Framework/DataRefUtils.h"
#include "Framework/InputRecordWalker.h"

using namespace o2::focal;
using namespace o2::framework;

void RawDecoderSpec::init(InitContext& ctx) {
  mHCalHandler = std::make_unique<H2GCROCDetectorHandler>(4);
}

void RawDecoderSpec::run(ProcessingContext& ctx) {
  size_t nMessages = 0;

  // Loop over incoming messages (HBFs)
  for (const auto& msgData : framework::InputRecordWalker(ctx.inputs())) {
    ++nMessages;
    
    const int msgSize = DataRefUtils::getPayloadSize(msgData);
    const o2::header::DataHeader* msgHeader = DataRefUtils::getHeader<o2::header::DataHeader*>(msgData);

    if (mDebugMode) {
      std::cout << "Message " << nMessages
                << " | TF: " << msgHeader->tfCounter
                << " | 1st orbit: " << msgHeader->firstTForbit
                << " | Origin: " << msgHeader->dataOrigin.str
                << " | Subspec: " << msgHeader->subSpecification
                << " | Desc: " << msgHeader->dataDescription.str
                << " | Size: " << msgSize
                << std::endl;
    }

    gsl::span<const char> databuffer(msgData.payload, msgSize);
    size_t pos = 0;

    // Iterate over all pages in this message (HBF)
    while (pos < databuffer.size()) {
      auto      rdh             = reinterpret_cast<const o2::header::RDHAny*>(databuffer.data() + pos);
      auto      ir              = o2::raw::RDHUtils::getTriggerIR(rdh);
      const int pageHeaderSize  = o2::raw::RDHUtils::getHeaderSize(rdh);
      const int pagePayloadSize = o2::raw::RDHUtils::getMemorySize(rdh) - pageHeaderSize;
      auto      pagePayload     = databuffer.subspan(pos + pageHeaderSize, pagePayloadSize);

      const int pageFEEID       = o2::raw::RDHUtils::getFEEID(rdh);
      const int pageLinkID      = o2::raw::RDHUtils::getLinkID(rdh);
      const int pageCRUID       = o2::raw::RDHUtils::getCRUID(rdh);
      const int pageEPID        = o2::raw::RDHUtils::getEndPointID(rdh);
      const int pageCounter     = o2::raw::RDHUtils::getPageCounter(rdh);
      const int pageOrbit       = o2::raw::RDHUtils::getTriggerOrbit(rdh);
      const int pagePacketCntr  = o2::raw::RDHUtils::getPacketCounter(rdh);
      const int pageTrigger     = o2::raw::RDHUtils::getTriggerType(rdh);
      const int pageStopBit     = o2::raw::RDHUtils::getStop(rdh);

      if (mDebugMode) {
        std::cout << "  Page " << pageCounter
                  << " | IR: " << ir
                  << " | CRU: " << pageCRUID
                  << " | FEE: " << pageFEEID
                  << " | Payload size: " << pagePayloadSize
                  << " | Packet counter: " << pagePacketCntr
                  << " | Trigger: " << pageTrigger
                  << " | Stop bit: " << pageStopBit
                  << std::endl;
      }
   
      DetectorHandler* handler = nullptr;

      switch (pageFEEID) {
        case 0xBEEF: // HCal
          handler = mHCalHandler.get();
          break;

        case 0xCAFE: // Pads
          handler = mPadsHandler.get();
          break;

        default:     // "All other FEEs are pixel FEEs" (doubt)
          handler = mPixelsHandler.get();
          break;
      }

      if (handler) {
        handler->processPage(*rdh, pagePayload);
      }

      pos += o2::raw::RDHUtils::getOffsetToNext(rdh);
    }
  }

  sendOutput(ctx);
}

void RawDecoderSpec::endOfStream(EndOfStreamContext& ctx) {
}

void RawDecoderSpec::sendOutput(ProcessingContext& ctx) {
  mHCalHandler->endTimeframe(ctx);
  //mPadsHandler->endTimeframe(ctx);
  //mPixelsHandler->endTimeframe(ctx);
}

DataProcessorSpec o2::focal::getRawDecoderSpec(bool debug) {
  constexpr o2::header::DataOrigin origin = o2::header::gDataOriginFOC;

  std::vector<InputSpec> inputs;
  std::vector<OutputSpec> outputs;

  inputs.emplace_back("stf", 
                      ConcreteDataTypeMatcher{origin, o2::header::gDataDescriptionRawData}, 
                      Lifetime::Timeframe);

  // Workflow outputs. TODO: implement for pads, pixels
  outputs.emplace_back(origin, "HCALEVENTS", 0, Lifetime::Timeframe);

  return DataProcessorSpec{"FOCALRawDecoderSpec", inputs, outputs,
                           adaptFromTask<RawDecoderSpec>(debug),
                           Options{}};
}
