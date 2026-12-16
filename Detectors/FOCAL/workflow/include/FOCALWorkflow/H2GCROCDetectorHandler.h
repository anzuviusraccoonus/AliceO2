#ifndef ALICEO2_FOCAL_H2GCROCDETECTORHANDLER_H
#define ALICEO2_FOCAL_H2GCROCDETECTORHANDLER_H

#include "DataFormatsFOCAL/EventData.h"
#include "FOCALReconstruction/Decoder.h"
#include "FOCALWorkflow/DetectorHandler.h"

namespace o2::focal
{

class H2GCROCDetectorHandler : public DetectorHandler {
  public:
    H2GCROCDetectorHandler(size_t numCRUs);

    void processPage(const o2::header::RDHAny& rdh, std::span<const char> payload) override;
    void endTimeframe(o2::framework::ProcessingContext& ctx) override;

  private:

    /// \brief Takes parsed event data from one CRU to be combined later
    /// \param cruID The ID of the CRU link that the data belongs to
    /// \param data Parsed event data from a single CRU (= from one Decoder)
    /// \see o2::focal::h2gcroc::Decoder
    void addCRUData(size_t cruID, h2gcroc::CRUData&& data);

    std::vector<h2gcroc::Decoder> mDecoders;
    std::map<o2::InteractionRecord, h2gcroc::EventData> mPendingEvents;
};

} // namespace o2::focal

#endif
