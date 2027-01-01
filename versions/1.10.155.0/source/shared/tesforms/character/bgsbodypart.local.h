#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;
struct PART_DATA;
namespace BSStreamer { class ScrapStreamer; }

struct OLD_PART_DATA {
    OLD_PART_DATA();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    void CopyTo(PART_DATA & arData);
    float fDamageMult;  // 0x0
    BGSDebris * pExplosionGenericDebris;  // 0x8
    BGSExplosion * pExplosion;  // 0x10
    float fExplosionGenericDebrisScale;  // 0x18
    BGSDebris * pDismemberGenericDebris;  // 0x20
    BGSExplosion * pDismemberExplosion;  // 0x28
    float fDismemberGenericDebrisScale;  // 0x30
    NiPoint3 kGoreTranslate;  // 0x34
    NiPoint3 kGoreRotate;  // 0x40
    BGSImpactDataSet * pDismemberImpactDataSet;  // 0x50
    BGSImpactDataSet * pExplosionImpactDataSet;  // 0x58
    float fExplosionSpecialDebrisScale;  // 0x60
    unsigned char cFlags;  // 0x64
    unsigned char cType;  // 0x65
    unsigned char cHealthPercent;  // 0x66
    char cActorValue;  // 0x67
    unsigned char cToHitChance;  // 0x68
    unsigned char cExplosionChance;  // 0x69
    unsigned char cDismemberGenericDebrisCount;  // 0x6a
    unsigned char cExplosionGenericDebrisCount;  // 0x6b
    unsigned char cDismemberDecalCount;  // 0x6c
    unsigned char cExplosionDecalCount;  // 0x6d
    unsigned char cGeometrySegmentIndex;  // 0x6e
};
