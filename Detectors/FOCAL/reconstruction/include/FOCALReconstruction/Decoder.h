#ifndef ALICEO2_FOCAL_DECODER_H
#define ALICEO2_FOCAL_DECODER_H

#include <span>
#include <vector>

#include "DataFormatsFOCAL/Constants.h"
#include "DataFormatsFOCAL/DataStructs.h"
#include "DataFormatsFOCAL/Readout.h"
#include "DataFormatsFOCAL/EventData.h"

namespace o2::focal::h2gcroc
{

/// \struct GBTLinkContext
/// \brief State machine for decoder algorithm
struct GBTLinkContext {
  enum class State {
    WaitingForFrame,
    ReadingFrame,
    EndOfFrame,
    Finished,
    Errored,
  };

  State state   = State::WaitingForFrame;
  int   lines   = 0;
  int   samples = 0;
  int   id      = -1; // currently unused
};

/// \class Decoder
/// \brief Decoder algorithm for H2GCROC payload data
/// This class is used for decoding (or parsing) of H2GCROC data
/// from a single CRU link. It is designed as a state machine,
/// so payload data can be given at any point - it does not have
/// to be a full event, heartbeat frame or timeframe worth of data.
/// Data from different LpGBT links are handled similarly and
/// independently. The only requirement is that a dedicated 
/// "trigger line" or packet is present to indicate the start of
/// a new event - this is provided by the CRU firmware when the payload
/// is sent.
class Decoder {
  public:
    Decoder() = default;
    ~Decoder() = default;

    /// \brief Reset the decoder to initial state
    /// Clears any decoded event data including the "current" event,
    /// if applicable. Also sets all variables of the GBTLinkContext
    /// state machines to their initial values.
    void reset();

    /// \brief Decodes data in the given buffer
    /// Casts the buffer to a vector of GBTLines (32 byte packets)
    /// and iterates over them, reading the event data present.
    /// The buffer is not required to contain a full event, timeframe, 
    /// or similar. Calling decodeBuffer multiple times with e.g. 10
    /// parts of an event results in the same output as calling it
    /// once with the entire event.
    void decodeBuffer(std::span<const char> buffer);

    /// \brief Get the decoded data for the last decoded event
    /// \return Read-only reference to last decoded event
    /// Get a read-only reference to the latest decoded event.
    /// This event may be incomplete; in the case where not
    /// all payload data for an event has been read yet,
    /// that data will be missing from this event.
    const CRUData& getEvent() const;

    /// \brief Get the decoded data for a specific event
    /// \param Index of event to get
    /// \return Read-only reference to specific event
    const CRUData& getEvent(int index) const;

    /// \brief Get the decoded data for all events
    /// \return Read-only reference to vector of events
    const std::vector<CRUData>& getEvents() const;

    bool checkCRC(const DataLink&);

    /// \brief Take the decoded data of all events
    /// \return Vector of parsed event data
    /// This function "takes" the data as opposed to merely
    /// returning a reference to it, like with "getEvents".
    /// After returning, the decoded event data on this Decoder
    /// is no longer valid. Prefer to use this function in
    /// the raw-data-reader workflow.
    std::vector<CRUData> takeEvents();
  
  private:
    void processLine(const GBTLine& line);
    void prepareNewEvent(const GBTLine& triggerLine);

    std::array<GBTLinkContext, constants::NUM_GBTLINKS_PER_CRU> mLinkContexts;

    CRUData* mCurrentEvent;
    std::vector<CRUData> mEvents;
};

} // namespace o2::focal::h2gcroc

#endif 
