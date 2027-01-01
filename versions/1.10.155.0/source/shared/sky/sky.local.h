#pragma once
#include "bscore/bscoretypes.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/tesforms/world/tesweather.h"

class SkyStaticFindFunctor;
class TESBoundObject;
class TESObjectSTAT;

class SkyStaticFindFunctor : public TESWeather::SkyStaticFunctor {
public:
    SkyStaticFindFunctor(const TESBoundObject & arTargetObj);
    virtual BSContainer::ForEachResult operator()(TESObjectSTAT * apSkyStaticBase);
private:
    SkyStaticFindFunctor & operator=(const SkyStaticFindFunctor &);
public:
    const TESBoundObject & rTargetObj;  // 0x8
    bool bFound;  // 0x10
};

class TempLoadGameBuffer : public BGSLoadGameBuffer {
public:
    virtual unsigned char GetVersion();
};
