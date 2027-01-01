#pragma once
#include "bscore/bssimplelist.h"
#include "shared/formcomponents/tesformdef.h"

class TESFile;
class TESForm;
class TESGlobal;
class TESWeather;
class TESWeatherList;
struct WeatherEntry;

struct WeatherEntry {
    WeatherEntry();
    unsigned int GetChance() const;
    TESWeather *pWeather;
    unsigned int uiChance;
    TESGlobal *pChanceVar;
};

struct TmpWeatherEntry {
    TmpWeatherEntry();
    TmpWeatherEntry(unsigned int, unsigned int, unsigned int);
    unsigned int uiNumericID;
    unsigned int uiChance;
    unsigned int uiGlobalID;
};

class TESWeatherList : public BSSimpleList<WeatherEntry *> {
public:
    enum WarningStatus {
        ENABLED,
        DISABLED,
        SKIP,
    };
    TESWeatherList();
    ~TESWeatherList();
    void CopyComponent(const TESWeatherList *apCopyWL, bool abAppend);
    void FlushList();
    TESWeather *GetRandomWeather();
    TESWeather *GetWeatherOfType(unsigned int auiFlagNum) const;
    bool UsesWeather(TESWeather *apWeather) const;
    static bool IsWeatherListChunk(CHUNK_ID);
    static void LoadWeatherListChunk(TESWeatherList *apWeatherList, TESFile *apFile, TESForm *pForm);
    static int SortCompare(WeatherEntry *p1, WeatherEntry *p2);
};
