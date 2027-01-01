#pragma once
#include "bscore/bstarray.h"
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"

class BGSMusicType;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class TESFile;
class TESRegion;
class TESRegionDataSound;
struct TESRegionSound;
namespace BSStreamer { class ScrapStreamer; }

struct TESRegionSound {
    TESRegionSound(BGSSoundDescriptorForm * apIn);
    TESRegionSound();
    unsigned int QWeatherFlags() const;
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    static unsigned int GetSaveSize() { return 12; }
    BGSSoundDescriptorForm * pSound;  // 0x0
    unsigned int uiFlags;  // 0x8
    float fChance;  // 0xc
};

class TESRegionDataSound : public TESRegionData {
public:
    virtual bool LoadRegionDataSound(TESFile * apFile);
    TESRegionDataSound(const TESRegionData & arData);
    TESRegionDataSound(const TESRegionDataSound & arData);
    TESRegionDataSound();
    virtual ~TESRegionDataSound();
    virtual void Initialize(TESRegion * apRegion);
    void ClearSoundList();
    const BSTArray<TESRegionSound *, BSTArrayHeapAllocator> & QSounds() const { return SoundsA; }
    BGSMusicType * QMusicType() const { return pMusicType; }
    bool SetMusicType(BGSMusicType * apType);
    virtual REGION_DATA_ID GetID() const;
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    BGSMusicType * pMusicType;  // 0x10
    BSTArray<TESRegionSound *, BSTArrayHeapAllocator> SoundsA;  // 0x18
};
