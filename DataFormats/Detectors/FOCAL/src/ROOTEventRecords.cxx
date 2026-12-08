#include "DataFormatsFOCAL/Readout.h"
#include "DataFormatsFOCAL/ROOTEventRecords.h"

using namespace o2::focal;
using namespace o2::focal::readout;

void records::flattenEvent(const EventData& input, records::Event& output) {
  output.clear();

  for (size_t sample = 0; sample < input.getNumberOfSamples(); ++sample) {
    const Sample& sampleData = input.getSample(sample);

    for (size_t cru = 0; cru < 4; ++cru) { // TODO: figure out how to deal with # of CRUs
      const CRUSample& cruData = sampleData.getCRU(cru);

      for (size_t gbt = 0; gbt < constants::NUM_GBTLINKS_PER_CRU; ++gbt) {
        const GBTLink& gbtData = cruData.getGBTLink(gbt);

        for (size_t roc = 0; roc < GBTLink::NUM_READOUTCHIPS; ++roc) {
          const ReadoutChip& rocData = gbtData.getROC(roc);

          for (size_t link = 0; link < ReadoutChip::NUM_DATALINKS; ++link) {
            const DataLink& linkData = rocData.getDataLink(link);

            output.dataLinks.push_back({sample,
                                        cru,
                                        gbt,
                                        roc,
                                        link,
                                        linkData.getHeader(),
                                        linkData.getCommonMode(),
                                        linkData.getCalibration(),
                                        linkData.getCRC()
                                        });

            for (size_t chn = 0; chn < DataLink::NUM_CHANNELS; ++chn) {
              const DAQDataWord& channel = linkData.getChannel(chn);

              output.channels.push_back({sample,
                                         cru,
                                         gbt,
                                         roc,
                                         link,
                                         chn,
                                         channel.bit31(),
                                         channel.bit30(),
                                         channel.field1(),
                                         channel.field2(),
                                         channel.field3()
                                         });
            }
          }
        }
      }
    }
  }
}
