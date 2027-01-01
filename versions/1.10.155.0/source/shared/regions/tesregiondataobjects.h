#pragma once
#include "shared/regions/tesregiondata.h"
#include "shared/sharedenums.h"

class TESFile;
class TESRegionDataObjects;
class TESRegionObjectList;

class TESRegionDataObjects : public TESRegionData {
public:
    virtual bool LoadRegionDataObjectsOld(TESFile * apFile);
    virtual bool LoadRegionDataObjects(TESFile * apFile);
    virtual TESRegionObjectList * GetObjectList() { return pObjects; }
    virtual bool GetGeneratedObjects() { return bGeneratedObjects; }
    virtual void SetGeneratedObjects(bool abGeneratedObjects) { bGeneratedObjects = abGeneratedObjects; }
    TESRegionDataObjects(const TESRegionData & aData);
    TESRegionDataObjects(const TESRegionDataObjects & aData);
    TESRegionDataObjects();
    virtual ~TESRegionDataObjects();
    virtual REGION_DATA_ID GetID() const { return REGION_DATA_OBJECTS_ID; }
    virtual TESRegionData * Copy() const;
    virtual TESRegionData * Blend(const TESRegionData * apRegionData) const;
    virtual void BlendInto(const TESRegionData * apRegionData, unsigned int aiTotalBlending);
    virtual bool Validate() const;
protected:
    TESRegionObjectList * pObjects;  // 0x10
    bool bGeneratedObjects;  // 0x18
};
