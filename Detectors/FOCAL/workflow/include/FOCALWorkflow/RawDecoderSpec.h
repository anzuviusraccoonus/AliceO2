#ifndef ALICEO2_FOCAL_RAWDECODERSPEC_H
#define ALICEO2_FOCAL_RAWDECODERSPEC_H

#include "FOCALReconstruction/Decoder.h"
#include "FOCALWorkflow/DetectorHandler.h"
#include "Framework/DataProcessorSpec.h"
#include "Framework/Task.h"

namespace o2::focal
{

class RawDecoderSpec : public framework::Task {
  public:
    RawDecoderSpec() = default;
    RawDecoderSpec(bool debug) : mDebugMode(debug) {}

    ~RawDecoderSpec() = default;

    void init(framework::InitContext& ctx);
    void run(framework::ProcessingContext& ctx);
    void endOfStream(framework::EndOfStreamContext& ctx);

  private:
    void sendOutput(framework::ProcessingContext& ctx);

    std::unique_ptr<DetectorHandler> mHCalHandler;
    std::unique_ptr<DetectorHandler> mPadsHandler; // NYI
    std::unique_ptr<DetectorHandler> mPixelsHandler; // NYI

    bool mDebugMode;
};

framework::DataProcessorSpec getRawDecoderSpec(bool debug);

} // namespace o2::focal

#endif
