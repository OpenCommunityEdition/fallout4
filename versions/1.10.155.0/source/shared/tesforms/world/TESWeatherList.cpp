#include <string.h>
#include "bscore/bssimplelist.h"
#include "bscore/bstarrayalg.inl"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesweather.h"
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

void TESWeatherList::CopyComponent(const TESWeatherList *apCopyWL, bool abAppend) {
    if (apCopyWL) {
        if (!abAppend)
            FlushList();
        if (!const_cast<TESWeatherList *>(apCopyWL)->IsEmpty()) {
            const TESWeatherList *pNode = apCopyWL;
            do {
                WeatherEntry *pNewEntry = static_cast<WeatherEntry *>(memcpy(new WeatherEntry,
                    const_cast<TESWeatherList *>(pNode)->GetItem(), 24));
                AddTail(pNewEntry, 0, 0);
                pNode = static_cast<const TESWeatherList *>(const_cast<TESWeatherList *>(pNode)->GetNext());
            } while (pNode);
        }
    }
}

TESWeather *TESWeatherList::GetRandomWeather() {
    unsigned int uiSum = 0;
    for (TESWeatherList *n = this; n; n = static_cast<TESWeatherList *>(n->GetNext())) {
        if (n->m_item)
            uiSum += n->m_item->pChanceVar ? static_cast<__int64>(n->m_item->pChanceVar->GetValue()) : n->m_item->uiChance;
    }
    if (!this || !uiSum)
        return 0;
    unsigned int uiLow = BSRandom::UnsignedInt(0xFFFFFFFF) % uiSum;
    unsigned int uiHigh = 0;
    unsigned int uiRand = 0xFFFFFFFF;
    WeatherEntry *pEntry;
    for (TESWeatherList *pWeatherList = this; pWeatherList; pWeatherList = static_cast<TESWeatherList *>(pWeatherList->GetNext())) {
        pEntry = pWeatherList->m_item;
        unsigned int w = !pEntry ? 0 : pEntry->pChanceVar ? static_cast<__int64>(pEntry->pChanceVar->GetValue()) : pEntry->uiChance;
        if (w) {
            uiRand += w;
            if (uiHigh <= uiLow && uiLow <= uiRand)
                break;
            uiHigh += w;
        }
    }
    if (pEntry)
        return pEntry->pWeather;
    return 0;
}

TESWeather *TESWeatherList::GetWeatherOfType(unsigned int auiFlagNum) const {
    TESWeather *pmatch = 0;
    unsigned int uilowChance = 0xFFFFFFFF;
    for (const TESWeatherList *pNode = this; pNode; pNode = static_cast<const TESWeatherList *>(pNode->GetNext())) {
        WeatherEntry *pEntry = pNode->m_item;
        if (!pEntry)
            break;
        TESGlobal *pChanceVar = static_cast<TESGlobal *>(pEntry->pChanceVar);
        TESWeather *ptestWeather = static_cast<TESWeather *>(pEntry->pWeather);
        __int64 fValue = pChanceVar ? static_cast<__int64>(pChanceVar->GetValue()) : pEntry->uiChance;
        if (ptestWeather && 1 << auiFlagNum & ptestWeather->GetWeatherDataRaw(TESWeather::WD_FLAGS)
            && static_cast<unsigned int>(fValue) < uilowChance) {
            pmatch = ptestWeather;
            uilowChance = fValue;
        }
    }
    return pmatch;
}
