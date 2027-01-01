#include "bscore/bssimplelist.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesweatherlist.h"

unsigned int WeatherEntry::GetChance() const {
    if (pChanceVar)
        return static_cast<unsigned int>(static_cast<__int64>(pChanceVar->GetValue()));
    return uiChance;
}

TESWeatherList::TESWeatherList() {
    m_item = 0;
    m_pkNext = 0;
    FlushList();
}

TESWeatherList::~TESWeatherList() {
    FlushList();
}
