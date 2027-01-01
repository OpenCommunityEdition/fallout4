#pragma once
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/tesforms/world/tesweatherlist.h"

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
    const TESTexture * GetTexture(TESClimate::TextureType aeTxType) const;
    const char * GetNightSkyModel() const;
    unsigned char GetTransTime(TESClimate::TransTime aeTT) const;
    unsigned char GetVolatilityIndex() const;
    TESWeather * GetRandomWeather();
    TESWeather * GetWeatherOfType(unsigned int auiFlagNum) const;
    unsigned int GetMoonPhaseDays() const;
    bool UsesMasser() const;
    bool UsesSecunda() const;
    bool UsesWeather(TESWeather * apWeather) const;
private:
    void SetMoonPhaseDays(unsigned int auiDays);
    void SetUsesMasser(bool abUses);
    void SetUsesSecunda(bool abUses);
public:
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    void MakeDefault();
protected:
    TESModel mNightSky;  // 0x20
    TESWeatherList weatherList;  // 0x50
    TESTexture txSkyObjects[2];  // 0x60
    unsigned char ucData[6];  // 0x80
};
