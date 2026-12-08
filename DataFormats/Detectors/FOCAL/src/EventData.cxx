#include "DataFormatsFOCAL/EventData.h"

using namespace o2::focal;
using namespace o2::focal::readout;

readout::GBTLink& CRUSample::getGBTLink(size_t idx) {
  return mGBTLinks.at(idx);
}

const readout::GBTLink& CRUSample::getGBTLink(size_t idx) const {
  return mGBTLinks.at(idx);
}


void CRUData::addSample() {
  mSamples.emplace_back();
}

CRUSample& CRUData::getSample(size_t idx) {
  return mSamples.at(idx);
}

size_t CRUData::getNumberOfSamples() const {
  return mSamples.size();
}

void CRUData::setInteractionRecord(o2::InteractionRecord ir) {
  mInteractionRecord = ir;
}

const o2::InteractionRecord& CRUData::getInteractionRecord() const {
  return mInteractionRecord;
}


CRUSample& Sample::getCRU(size_t idx) {
  return mCRUs.at(idx);
}

const CRUSample& Sample::getCRU(size_t idx) const {
  return mCRUs.at(idx);
}


void EventData::addCRUData(size_t cruID, CRUData&& data) {
  const size_t nSamples = data.getNumberOfSamples();
  if (mSamples.size() < nSamples) {
    mSamples.resize(nSamples);
  }

  for (size_t i = 0; i < nSamples; ++i) {
    mSamples[i].getCRU(cruID) = std::move(data.getSample(i));
  }
}

void EventData::setInteractionRecord(o2::InteractionRecord ir) {
  mInteractionRecord = ir;
}

const o2::InteractionRecord& EventData::getInteractionRecord() const {
  return mInteractionRecord;
}

const Sample& EventData::getSample(size_t idx) const {
  return mSamples[idx];
}

const size_t EventData::getNumberOfSamples() const {
  return mSamples.size();
}
