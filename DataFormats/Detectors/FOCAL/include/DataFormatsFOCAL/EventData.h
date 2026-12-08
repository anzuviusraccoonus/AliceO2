#ifndef ALICEO2_FOCAL_EVENTDATA_H
#define ALICEO2_FOCAL_EVENTDATA_H

#include <Rtypes.h>
#include <vector>

#include "CommonDataFormat/InteractionRecord.h"
#include "DataFormatsFOCAL/Constants.h"
#include "DataFormatsFOCAL/Readout.h"

namespace o2::focal
{

class CRUSample {
  public:
    readout::GBTLink& getGBTLink(size_t idx);
    const readout::GBTLink& getGBTLink(size_t idx) const;

  private:
    std::array<readout::GBTLink, constants::NUM_GBTLINKS_PER_CRU> mGBTLinks;

  ClassDefNV(CRUSample, 1);
};

class CRUData {
  public:
    void addSample();

    CRUSample& getSample(size_t idx);
    size_t getNumberOfSamples() const;

    void setInteractionRecord(o2::InteractionRecord ir);
    const o2::InteractionRecord& getInteractionRecord() const;

  private:
    std::vector<CRUSample> mSamples;
    o2::InteractionRecord mInteractionRecord;

  ClassDefNV(CRUData, 1);
};

class Sample {
  public:
    CRUSample& getCRU(size_t idx);
    const CRUSample& getCRU(size_t idx) const;

  private:
    std::array<CRUSample, 4> mCRUs; // TODO: figure out how to deal with # of CRUs

  ClassDefNV(Sample, 1);
};

class EventData {
  public:
    void addCRUData(size_t cruID, CRUData&& data);

    void setInteractionRecord(o2::InteractionRecord ir);
    const o2::InteractionRecord& getInteractionRecord() const;

    const Sample& getSample(size_t idx) const;

    const size_t getNumberOfSamples() const;

  private:
    std::vector<Sample> mSamples;
    o2::InteractionRecord mInteractionRecord;

  ClassDefNV(EventData, 1);
};

} // namespace o2::focal

#endif
