#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyradiodata.h"
#include "game/interface/pipboythrottlemanager.h"

namespace RadioManager { void UnregisterPipboyFrequencyDetectionSink(BSTEventSink<PipboyFrequencyDetectionEvent> *); }
namespace RadioManager { void UnregisterPipboyRadioTuningSink(BSTEventSink<PipboyRadioTuningEvent> *); }

const BSFixedString PipboyRadioData::StationNameKeySC("text");
const BSFixedString PipboyRadioData::StationFrequencyKeySC("frequency");
const BSFixedString PipboyRadioData::StationActiveKeySC("active");
const BSFixedString PipboyRadioData::StationInRangeKeySC("inRange");

PipboyRadioData::PipboyRadioData(PipboyThrottleManager &arThrottleManager, PipboyArray &arRadioStationArray) :
                                 PipboyDataGroup(arThrottleManager, arRadioStationArray), rRadioStations(arRadioStationArray) {}

void PipboyRadioData::DoClearData() {
    rRadioStations.Clear();
}

void PipboyRadioData::DoClearSink() {
    RadioManager::UnregisterPipboyFrequencyDetectionSink(this);
    RadioManager::UnregisterPipboyRadioTuningSink(this);
}
