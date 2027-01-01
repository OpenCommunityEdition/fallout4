#pragma once
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"

class TESFile;
class TESRegionDataLandscape;
class TESTexture;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESRegionDataLandscape : public TESRegionData {
public:
    virtual bool LoadRegionDataLandscape(TESFile * apFile);
    virtual void GetCanopyShadowTexture(BSStringT<char, -1, DynamicMemoryManagementPol> & aDest) const;
    virtual bool SetCanopyShadowTexture(const BSStringT<char, -1, DynamicMemoryManagementPol> & aCanopyShadowTexture);
    TESRegionDataLandscape(const TESRegionData & aData);
    TESRegionDataLandscape(const TESRegionDataLandscape & aData);
    TESRegionDataLandscape();
    virtual ~TESRegionDataLandscape();
    virtual REGION_DATA_ID GetID() const;
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    TESTexture * pCanopyShadowTexture;  // 0x10
};
