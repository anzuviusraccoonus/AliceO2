#ifndef ALICEO2_FOCAL_CHANNELDATA_H
#define ALICEO2_FOCAL_CHANNELDATA_H

#include <cstdint>

#include "DataFormatsFOCAL/DataStructs.h"

namespace o2::focal::h2gcroc 
{

enum class ChannelDataType {
  Undefined,             
  Characterization, // Case 4
  ADC,              // Case 1 & 2
  TOT               // Case 3
};

/// \class ChannelData
/// \brief Helper class to extract available data from H2GCROC words
/// Interpretation of the data in an H2GCROC channel word depends on:
/// 1) whether the H2GCROC is in normal or characterization mode and
/// 2) if in normal mode, whether the data is ADC, TOT or Calibration.
/// This helper class exists to handle that interpretation and 
/// provide methods to extract whichever data is available,
/// according to the configuration used.
class ChannelData {
  public:
    ChannelData(DAQDataWord word, H2GCROCMode mode);
    ChannelData(uint32_t word, H2GCROCMode mode);

    DAQDataWord raw() const;
    H2GCROCMode mode() const;
    ChannelDataType type() const;

    bool tc() const;
    bool tp() const;
   
    /// \brief Test for presense of current-bunch-crossing ADC
    bool hasADC() const;

    /// \brief Test for presense of time-over-threshold
    bool hasTOT() const;

    /// \brief Test for presense of time-of-arrival
    bool hasTOA() const;

    /// \brief Test for presense of previous-bunch-crossing ADC
    bool hasPrevADC() const;

    /// \brief Retrieve current-bunch-crossing ADC value, if available
    uint16_t adc() const;

    /// \brief Retrieve previous-bunch-crossing ADC value, if available
    uint16_t prevAdc() const;

    /// \brief Retrieve time-over-threshold value, if available
    uint16_t tot() const;

    /// \brief Retrieve time-of-arrive value, if available
    uint16_t toa() const;

  private:
    DAQDataWord mWord;
    H2GCROCMode mMode;
};

} // namespace o2::focal::h2gcroc

#endif
