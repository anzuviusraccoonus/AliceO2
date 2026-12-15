#ifndef ALICEO2_FOCAL_EVENTDATA_H
#define ALICEO2_FOCAL_EVENTDATA_H

#include <Rtypes.h>
#include <vector>

#include "CommonDataFormat/InteractionRecord.h"
#include "DataFormatsFOCAL/Constants.h"
#include "DataFormatsFOCAL/Readout.h"

namespace o2::focal::h2gcroc
{

/// \class CRUSample
/// \brief Container for event sample data on one CRU link
/// Simple container class that holds part of an event
/// corresponding to one specific CRU link. Specifically,
/// it is used by the Decoder to write per-CRU sample data into.
/// When the H2GCROC is ran in Characterization mode, multiple
/// samples per event may be obtained. In that case, an instance
/// of this class represents all the data belonging to one sample,
/// and one CRU link.
class CRUSample {
  public:
    GBTLink& getGBTLink(size_t idx);
    const GBTLink& getGBTLink(size_t idx) const;

  private:
    std::array<GBTLink, constants::NUM_GBTLINKS_PER_CRU> mGBTLinks;

  ClassDefNV(CRUSample, 1);
};

/// \class CRUData
/// \brief Container for data across multiple samples, but for one CRU link
/// Used by the Decoder class to hold data from multiple samples belonging
/// to the same triggered event.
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

/// \class Sample
/// \brief Container for sample data across multiple CRU links
/// Purpose of this class is to provide an intuitive layout of
/// parsed/decoded H2GCROC event data. An instance of this class
/// contains data from all CRU links for a single sample.
class Sample {
  public:
    CRUSample& getCRU(size_t idx);
    const CRUSample& getCRU(size_t idx) const;

  private:
    std::array<CRUSample, 4> mCRUs; // TODO: figure out how to deal with # of CRUs

  ClassDefNV(Sample, 1);
};

/// \class EventData
/// \brief Top-level container for parsed H2GCROC event data
/// This class represents one trigger and the complete readout
/// data from all CRU links, and all (if more than one) sample.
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

} // namespace o2::focal::h2gcroc

#endif
