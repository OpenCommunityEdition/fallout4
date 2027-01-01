#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
struct PART_DATA;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_PART_DATA {
    OLD_PART_DATA();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    void CopyTo(PART_DATA &arData);
    float fDamageMult;
    BGSDebris *pExplosionGenericDebris;
    BGSExplosion *pExplosion;
    float fExplosionGenericDebrisScale;
    BGSDebris *pDismemberGenericDebris;
    BGSExplosion *pDismemberExplosion;
    float fDismemberGenericDebrisScale;
    NiPoint3 kGoreTranslate;
    NiPoint3 kGoreRotate;
    BGSImpactDataSet *pDismemberImpactDataSet;
    BGSImpactDataSet *pExplosionImpactDataSet;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags;
    unsigned char cType;
    unsigned char cHealthPercent;
    char cActorValue;
    unsigned char cToHitChance;
    unsigned char cExplosionChance;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    unsigned char cExplosionDecalCount;
    unsigned char cGeometrySegmentIndex;
};
