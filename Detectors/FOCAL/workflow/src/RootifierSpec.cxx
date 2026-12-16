#include <TBranch.h>

#include "DetectorsRaw/RDHUtils.h"
#include "Framework/DataRefUtils.h"
#include "Framework/InputRecordWalker.h"

#include "DataFormatsFOCAL/Readout.h"
#include "FOCALWorkflow/RootifierSpec.h"

using namespace o2::focal;
using namespace o2::framework;

void RootifierSpec::init(InitContext& ctx) {
  mFile = new TFile("focalevents.root", "RECREATE");
  mTree = new TTree("qa", "description goes here");
  
  mTree->Branch("datalinks", &mEventRecord.dataLinks);
  mTree->Branch("channels", &mEventRecord.channels);
}

void RootifierSpec::run(ProcessingContext& ctx) {
  auto numParts = ctx.inputs().getNofParts(ctx.inputs().getPos("hcaldata"));

  for (size_t i = 0; i < numParts; ++i) {
    auto events = ctx.inputs().get<std::vector<h2gcroc::EventData>*>("hcaldata", i);

    for (const auto& event : *events) {
      records::flattenEvent(event, mEventRecord);
      mTree->Fill();
    }
  }
}

void RootifierSpec::endOfStream(EndOfStreamContext& ctx) {
  mTree->Write();
  mFile->Close();
}

DataProcessorSpec o2::focal::getRootifierSpec() {
  constexpr o2::header::DataOrigin origin = o2::header::gDataOriginFOC;

  std::vector<InputSpec> inputs;
  std::vector<OutputSpec> outputs;

  inputs.emplace_back("hcaldata", 
                      ConcreteDataTypeMatcher{origin, "HCALEVENTS"});
  
  return DataProcessorSpec{"FOCALRootifierSpec", inputs, outputs,
                           adaptFromTask<RootifierSpec>(),
                           Options{}};
}
