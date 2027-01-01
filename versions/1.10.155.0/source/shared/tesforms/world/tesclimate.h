#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/world/tesweatherlist.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

class TESFile;
class TESWeather;

class TESClimate : public TESForm {
public:
    enum TextureType {
        TX_SUN,
        TX_GLARE,
        NUM_TEXTURES,
    };
    enum TransTime {
        SUNRISE_BEGIN,
        SUNRISE_END,
        SUNSET_BEGIN,
        SUNSET_END,
        NUM_TRANS_TIMES,
    };
    enum MiscData {
        VOLATILITY = 4,
        MOON_DATA,
        NUM_SLIDERS,
    };
    TESClimate();
    virtual ~TESClimate();
    const TESTexture *GetTexture(TESClimate::TextureType aeTxType) const { return aeTxType < 2 ? &txSkyObjects[aeTxType] : 0; }
    const char *GetNightSkyModel() const { return mNightSky.GetModel(); }
    unsigned char GetTransTime(TESClimate::TransTime aeTT) const {
        if (static_cast<unsigned int>(aeTT) <= 3)
            return ucData[aeTT];
        return 0;
    }
    unsigned char GetVolatilityIndex() const { return ucData[4]; }
    TESWeather *GetRandomWeather() { return weatherList.GetRandomWeather(); }
    TESWeather *GetWeatherOfType(unsigned int auiFlagNum) const { return weatherList.GetWeatherOfType(auiFlagNum); }
    unsigned int GetMoonPhaseDays() const { return ucData[5] & 0x3F; }
    bool UsesMasser() const { return (ucData[5] & 0x80) != 0; }
    bool UsesSecunda() const { return (ucData[5] >> 6) & 1; }
    bool UsesWeather(TESWeather *apWeather) const { return weatherList.UsesWeather(apWeather); }
private:
    void SetMoonPhaseDays(unsigned int auiDays) {
        ucData[5] &= 0xC0;
        const unsigned char ucmax = 0x3F;
        const unsigned char ucdays = auiDays;
        ucData[5] |= ucdays < ucmax ? ucdays : ucmax;
    }
    void SetUsesMasser(bool abUses) {
        if (abUses)
            ucData[5] |= 0x80;
        else
            ucData[5] &= ~0x80;
    }
    void SetUsesSecunda(bool abUses) {
        if (abUses)
            ucData[5] |= 0x40;
        else
            ucData[5] &= ~0x40;
    }
public:
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    void MakeDefault();
protected:
    TESModel mNightSky;
    TESWeatherList weatherList;
    TESTexture txSkyObjects[2];
    unsigned char ucData[6];
#ifdef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> strName;
#endif
};
