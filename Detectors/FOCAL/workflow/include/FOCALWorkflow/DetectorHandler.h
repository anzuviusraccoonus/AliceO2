#ifndef ALICEO2_FOCAL_DETECTORHANDLER_H
#define ALICEO2_FOCAL_DETECTORHANDLER_H

#include "DetectorsRaw/RDHUtils.h"
#include "Framework/ProcessingContext.h"
#include "Framework/DataProcessorSpec.h"

namespace o2::focal 
{

/// \class DetectorHandler
/// \brief Common interface for detector-specific raw data handling
/// Simple class to help keep the workflows a little more clean.
/// This class provides the interface used by RawDecoderSpec to dispatch
/// raw data / payload to their appropriate detector implementations.
/// Each sub-detector should derive this class and provide the proper processing
/// functionality and logic themselves, keeping it out of the workflows.
class DetectorHandler {
  public:
    virtual ~DetectorHandler() = default;

    /// \brief Process one DMA page (= one HBF) of payload data
    /// \param rdh RDH of the current page / hbf
    /// \param payload Payload bytes following the RDH
    virtual void processPage(const o2::header::RDHAny& rdh, std::span<const char> payload) = 0;

    /// \brief Finalize processing of the current timeframe
    /// \param ctx Processing context used for output publication
    virtual void endTimeframe(o2::framework::ProcessingContext& ctx) = 0;
};

} // namespace o2::focal

#endif
