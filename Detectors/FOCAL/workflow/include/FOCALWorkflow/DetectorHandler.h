#ifndef ALICEO2_FOCAL_DETECTORHANDLER_H
#define ALICEO2_FOCAL_DETECTORHANDLER_H

#include "DetectorsRaw/RDHUtils.h"
#include "Framework/ProcessingContext.h"
#include "Framework/DataProcessorSpec.h"

namespace o2::focal 
{

class DetectorHandler {
  public:
    virtual ~DetectorHandler() = default;

    virtual void processPage(const o2::header::RDHAny& rdh, std::span<const char> payload) = 0;
    virtual void endTimeframe(o2::framework::ProcessingContext& ctx) = 0;
};

} // namespace o2::focal

#endif
