#pragma once
#include "shared/regions/tesregiondatadef.h"
#include "shared/regions/tesregionobjectbase.h"
#include "shared/tesforms/objects/tesgrass.h"

class NiPoint3;
class TESForm;
class TESGrass;
class TESLandTexture;
class TESRegionGrassObject;
class TESWorldSpace;

class TESRegionGrassObject : public TESRegionObjectBase {
public:
    enum REGION_GRASS_OBJECT_VALID {
        RGOV_VALID,
        RGOV_INVALID_GENERAL,
        RGOV_INVALID_DELETED,
        RGOV_INVALID_NOT_GRASS,
        RGOV_INVALID_MODEL_LENGTH,
    };
    struct GenGrass {
        TESRegionGrassObject * pForm;  // 0x0
        float fdensity;  // 0x8
    };
    struct REGION_GRASS_OBJECT_FILE_DATA {
        unsigned int iFormID;  // 0x0
        unsigned int iParentFormID;  // 0x4
    };
    virtual TESLandTexture * GetParentTexture() const { return pParent; }
    virtual void SetParentTexture(TESLandTexture * apLandTexture) { pParent = apLandTexture; }
    virtual TESRegionGrassObject * Copy(TESRegionGrassObject * apCopyInto) const;
    virtual float GetGenerateChance(const NiPoint3 & arWorldLoc, TESWorldSpace * apWorldSpace, bool abRegionTest);
    TESRegionGrassObject(TESRegionGrassObject & apObjectData);
    TESRegionGrassObject(TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA * apObjectData);
    TESRegionGrassObject(TESGrass * apObject, TESLandTexture * apParent);
    virtual ~TESRegionGrassObject();
    virtual REGION_OBJECT_ID GetID() const { return REGION_OBJECT_GRASS_ID; }
    virtual TESForm *GetObjectA() const { return pObject; }
    static TESRegionGrassObject::REGION_GRASS_OBJECT_VALID ValidObject(TESGrass * apObject);
protected:
    TESGrass * pObject;  // 0x8
    TESLandTexture * pParent;  // 0x10
};
