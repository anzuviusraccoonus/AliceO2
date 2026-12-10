#include "FOCALWorkflow/H2GCROCDetectorHandler.h"

using namespace o2::focal;

H2GCROCDetectorHandler::H2GCROCDetectorHandler(size_t numCRUs)
  : mDecoders(numCRUs) {}

void H2GCROCDetectorHandler::processPage(const o2::header::RDHAny& rdh, std::span<const char> payload) {
  const int cru = o2::raw::RDHUtils::getCRUID(rdh);
  mDecoders[cru].decodeBuffer(payload);
}

void H2GCROCDetectorHandler::addCRUData(size_t cruID, h2gcroc::CRUData&& data) {
  const auto ir = data.getInteractionRecord();
  auto [it, inserted] = mPendingEvents.try_emplace(ir);

  if (inserted) {
    it->second.setInteractionRecord(ir);
  }

  it->second.addCRUData(cruID, std::move(data));
}

void H2GCROCDetectorHandler::endTimeframe(o2::framework::ProcessingContext& ctx) {
  for (size_t cruID = 0; cruID < mDecoders.size(); ++cruID) {
    std::vector<h2gcroc::CRUData> cruEvents = mDecoders[cruID].takeEvents();

    for (h2gcroc::CRUData& data : cruEvents) {
      addCRUData(cruID, std::move(data));
    }
  }

  for (const auto& [ir, event] : mPendingEvents) {
    ctx.outputs().snapshot(framework::Output{o2::header::gDataOriginFOC,
                                             "EVENTDATA", 0},
                           event);
  }

  mPendingEvents.clear();
}
