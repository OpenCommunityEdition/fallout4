#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\tesforms\\world\\BGSShaderParticleGeometryData.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class NiCamera;
class NiPoint2;
class NiPoint3;
class TESFile;
template <class T> class NiPointer;

class BGSShaderParticleGeometryData : public TESForm {
public:
    enum DataID {
        DATA_GRAVITY_VELOCITY,
        DATA_ROTATION_VELOCITY,
        DATA_PARTICLE_SIZE_X,
        DATA_PARTICLE_SIZE_Y,
        DATA_CENTER_OFFSET_MIN,
        DATA_CENTER_OFFSET_MAX,
        DATA_START_ROTATION_RANGE,
        DATA_NUM_SUBTEXTURES_X,
        DATA_NUM_SUBTEXTURES_Y,
        DATA_PARTICLE_TYPE,
        DATA_BOX_SIZE,
        DATA_PARTICLE_DENSITY,
        DATA_ID_COUNT,
    };
    enum ParticleType {
        PT_RAIN,
        PT_SNOW,
    };
    BGSShaderParticleGeometryData();
    virtual ~BGSShaderParticleGeometryData();
    float QDataF(BGSShaderParticleGeometryData::DataID aeID) const {
        BSASSERT(81, IsFloatData(aeID), "BGSShaderParticleGeometryData : Unexpected data type - float");
        return Data[aeID].f;
    }
    unsigned int QDataU(BGSShaderParticleGeometryData::DataID aeID) const {
        BSASSERT(82, IsUIntData(aeID), "BGSShaderParticleGeometryData : Unexpected data type - uint");
        return Data[aeID].u;
    }
    void SetData(BGSShaderParticleGeometryData::DataID aeID, unsigned int auiVal) {
        BSASSERT(85, IsUIntData(aeID), "BGSShaderParticleGeometryData : Unexpected data type - uint");
        Data[aeID].u = auiVal;
    }
    void SetData(BGSShaderParticleGeometryData::DataID aeID, float auiVal) {
        BSASSERT(84, IsFloatData(aeID), "BGSShaderParticleGeometryData : Unexpected data type - float");
        Data[aeID].f = auiVal;
    }
    void GetGravityVelocity(NiPoint3 &aVelocityVectorOut) const {
        aVelocityVectorOut.x = 0.0f;
        aVelocityVectorOut.y = 0.0f;
        aVelocityVectorOut.z = -Data[0].f;
    }
    void GetParticleSize(NiPoint2 &) const;
    bool QIsRain() const { return QDataU(DATA_PARTICLE_TYPE) == 0; }
    bool QIsSnow() const;
    const BSFixedString &GetMaterialName() const;
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl() { SetInitialized(true); }
    virtual void InitializeData();
    virtual void ClearData();
    static bool IsFloatData(BGSShaderParticleGeometryData::DataID aeID) {
        return static_cast<unsigned int>(aeID) <= 6 || aeID == DATA_PARTICLE_DENSITY;
    }
    static bool IsUIntData(BGSShaderParticleGeometryData::DataID aeID) {
        bool buint = false;
        switch (aeID) {
        case DATA_NUM_SUBTEXTURES_X:
        case DATA_NUM_SUBTEXTURES_Y:
        case DATA_PARTICLE_TYPE:
        case DATA_BOX_SIZE:
            buint = true;
            break;
        }
        return buint;
    }
    static unsigned int QDefaultBoxSize() { return 0x1000; }
    void CreateShaderGeometry(float afWindMagnitude, float afWindAngle, NiPointer<BSGeometry> &aspOutGeom) const;
    static void UpdateShaderGeometry(BSGeometry *apGeometry, NiCamera *apCamera, float afTime, float afCubeSize, float afDensity, float afWindMagnitude, float afWindAngle);
    static void GetWindVector(float afWindMagnitude, float afWindAngle, NiPoint3 &arWindVectorOut);
    static const unsigned int uiTypeID = SPGD_ID;
protected:
    BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> Data;
    TESTexture rParticleTexture;
    BSFixedString MaterialName;
};

inline BGSShaderParticleGeometryData::DataID &operator++(BGSShaderParticleGeometryData::DataID &areDataID) {
    areDataID = static_cast<BGSShaderParticleGeometryData::DataID>(areDataID + 1);
    return areDataID;
}
