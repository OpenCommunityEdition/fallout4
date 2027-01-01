#pragma once
#include "shared/regions/tesregiondatadef.h"
#include "shared/regions/tesregionobjectbase.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/teslandtexture.h"

class NiPoint3;
class TESForm;
class TESRegionObject;
class TESRegionObjectList;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESRegionObject : public TESRegionObjectBase {
public:
    enum REGION_OBJECT_WATER_STATE {
        ROWS_ABOVE_ONLY_ATLEAST,
        ROWS_ABOVE_ONLY_ATMOST,
        ROWS_BELOW_ONLY_ATLEAST,
        ROWS_BELOW_ONLY_ATMOST,
        ROWS_BOTH_ATLEAST,
        ROWS_BOTH_ATMOST,
        ROWS_BOTH_ATMOST_ABOVE,
        ROWS_BOTH_ATMOST_BELOW,
        ROWS_COUNT,
    };
    enum REGION_OBJECT_VALID {
        ROV_VALID,
        ROV_INVALID_GENERAL,
        ROV_INVALID_DELETED,
        ROV_INVALID_NOT_ICON,
        ROV_INVALID_ICON_LENGTH,
        ROV_INVALID_NOT_OBJECT,
        ROV_INVALID_NOT_MODEL,
        ROV_INVALID_MODEL_LENGTH,
    };
    struct REGION_OBJECT_DATA_OLD {
        unsigned char cDensity;  // 0x0
        unsigned char cCluster;  // 0x1
        unsigned char cMinSlopeDegrees;  // 0x2
        unsigned char cMaxSlopeDegrees;  // 0x3
        unsigned short sParentRadius;  // 0x4
        unsigned short sGenerateNearRadius;  // 0x6
        unsigned short sDistanceFromWaterLevel;  // 0x8
        TESRegionObject::REGION_OBJECT_WATER_STATE eUnderwater;  // 0xc
    };
    struct REGION_OBJECT_FILE_DATA_OLD {
        unsigned int iFormID;  // 0x0
        short sParentIndex;  // 0x4
        TESRegionObject::REGION_OBJECT_DATA_OLD Data;  // 0x8
    };
    struct REGION_OBJECT_DATA {
        float fDensity;  // 0x0
        unsigned char cCluster;  // 0x4
        unsigned char cMinSlopeDegrees;  // 0x5
        unsigned char cMaxSlopeDegrees;  // 0x6
        unsigned char cObjectFlags;  // 0x7
        unsigned short sParentRadius;  // 0x8
        unsigned short sGenerateNearRadius;  // 0xa
        float fMinimumZ;  // 0xc
        float fMaximumZ;  // 0x10
        float fSinkBase;  // 0x14
        float fSinkVariance;  // 0x18
        float fScaleVariance;  // 0x1c
        short sXAngleVariance;  // 0x20
        short sYAngleVariance;  // 0x22
        short sZAngleVariance;  // 0x24
        unsigned int dVertexColor;  // 0x28
    };
    struct REGION_OBJECT_FILE_DATA {
        unsigned int iFormID;  // 0x0
        short sParentIndex;  // 0x4
        TESRegionObject::REGION_OBJECT_DATA Data;  // 0x8
    };
    struct REGION_OBJECT_SAVE_ARRAY_DATA {
        TESRegionObject::REGION_OBJECT_FILE_DATA * pArray;  // 0x0
        unsigned int iSize;  // 0x8
        unsigned int iObjectCount;  // 0xc
        unsigned int iResizes;  // 0x10
    };
    static void ConvertOldToNew(TESRegionObject::REGION_OBJECT_DATA_OLD & aOld, TESRegionObject::REGION_OBJECT_DATA & aNew);
protected:
    void AddToSaveArray(TESRegionObject::REGION_OBJECT_SAVE_ARRAY_DATA * apData, int aiParentIndex);
public:
    TESRegionObject(TESRegionObject & aObject);
    TESRegionObject(TESRegionObject * apParent, TESRegionObject::REGION_OBJECT_FILE_DATA * apObjectDataOld);
    TESRegionObject(TESRegionObject * apParent, TESRegionObject::REGION_OBJECT_FILE_DATA_OLD * apObjectDataOld);
    TESRegionObject(TESRegionObject * apParent, TESForm * apForm, short asRadius);
    virtual ~TESRegionObject();
    virtual REGION_OBJECT_ID GetID() const { return REGION_OBJECT_OBJECT_ID; }
    virtual TESForm * GetObjectA() const { return pForm; }
    TESRegionObjectList * GetChildren() const { return pChildren; }
    TESRegionObject * GetParent() const;
    void SetParent(TESRegionObject * apNewParent) { pParent = apNewParent; }
    float GetDensity() const { return Data.fDensity; }
    bool SetDensity(const float afDensity);
    unsigned char GetCluster() const { return Data.cCluster; }
    bool SetCluster(const unsigned char acCluster);
    unsigned char GetMinSlopeDegrees() const { return Data.cMinSlopeDegrees; }
    bool SetMinSlopeDegrees(const unsigned char acMinSlopeDegrees);
    unsigned char GetMaxSlopeDegrees() const { return Data.cMaxSlopeDegrees; }
    bool SetMaxSlopeDegrees(const unsigned char acMaxSlopeDegrees);
    float GetMinSlope() const;
    float GetMaxSlope() const;
    unsigned short GetParentRadius() const { return Data.sParentRadius; }
    bool SetParentRadius(const unsigned short asParentRadius);
    unsigned short GetGenerateNearRadius() const { return Data.sGenerateNearRadius; }
    bool SetGenerateNearRadius(const unsigned short asGenerateNearRadius);
    float GetMinimumZ() const { return Data.fMinimumZ; }
    bool SetMinimumZ(const float afMinimumZ);
    float GetMaximumZ() const { return Data.fMaximumZ; }
    bool SetMaximumZ(const float afMaximumZ);
    float GetSinkVariance() const { return Data.fSinkVariance; }
    void SetSinkVariance(float afSinkVariance);
    float GetSizeVariance() const { return Data.fScaleVariance; }
    void SetSizeVariance(float afSizeVariance);
    float GetSink() const { return Data.fSinkBase; }
    void SetSink(float afSink);
    unsigned char GetFlags() const { return Data.cObjectFlags; }
    void SetFlags(const unsigned char acFlags) { Data.cObjectFlags = acFlags; }
    void SetAngleVariances(short asX, short asY, short asZ);
    void GetAngleVariances(short & asX, short & asY, short & asZ) const;
    bool GetSizeUnsigned() const;
    void SetSizeUnsigned(bool);
    bool GetDXUnsigned() const;
    void SetDXUnsigned(bool);
    bool GetDYUnsigned() const;
    void SetDYUnsigned(bool);
    bool GetDZUnsigned() const;
    void SetDZUnsigned(bool);
    bool GetTreeSpacing() const;
    void SetTreeSpacing(bool);
    bool GetHugeRock() const;
    void SetHugeRock(bool);
    bool GetSlopeMatch() const;
    void SetSlopeMatch(bool);
    bool GetHasColoredVerts() const;
    void SetHasColoredVerts(bool);
    unsigned char GetColorFalloff() const { return Data.dVertexColor >> 24; }
    void SetColorFalloff(unsigned int aiIn) { Data.dVertexColor = (Data.dVertexColor | 0xff000000) & ((aiIn << 24) | 0xffffff); }
    unsigned int GetVertColor() const { return Data.dVertexColor & 0xFFFFFF; }
    void SetVertColor(unsigned int adIN) { Data.dVertexColor = (Data.dVertexColor | 0xffffff) & (adIN | 0xff000000); }
    float GetDimension(bool abX, bool abY) const;
    void ConstrainData();
    bool Find(TESRegionObject * apObject, bool abSearchInChildren);
    TESRegionObject * Copy(bool abCopyChildren, TESRegionObject * apCopyInto) const;
    bool IsFormLandTexture() const;
    bool IsFormBoundObject() const;
    static TESRegionObject::REGION_OBJECT_VALID ValidObject(TESForm * apForm);
    static float ConvertNormalToAngle(NiPoint3 aNormal);
    static void GetTextForWaterState(TESRegionObject::REGION_OBJECT_WATER_STATE aState, BSStringT<char, -1, DynamicMemoryManagementPol> & aOutString);
protected:
    TESForm * pForm;  // 0x8
    TESRegionObject::REGION_OBJECT_DATA Data;  // 0x10
    TESRegionObjectList * pChildren;  // 0x40
    TESRegionObject * pParent;  // 0x48
};
