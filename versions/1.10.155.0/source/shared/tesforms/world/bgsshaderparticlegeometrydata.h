#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class NiCamera;
class NiPoint2;
class NiPoint3;
class TESFile;
template <class T> class NiPointer;
union SETTING_VALUE;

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
    float QDataF(BGSShaderParticleGeometryData::DataID aeID) const;
    unsigned int QDataU(BGSShaderParticleGeometryData::DataID aeID) const;
    void SetData(BGSShaderParticleGeometryData::DataID aeID, unsigned int auiVal);
    void SetData(BGSShaderParticleGeometryData::DataID aeID, float auiVal);
    void GetGravityVelocity(NiPoint3 &aVelocityVectorOut) const;
    void GetParticleSize(NiPoint2 &) const;
    bool QIsRain() const;
    bool QIsSnow() const;
    const BSFixedString &GetMaterialName() const;
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl() { SetInitialized(true); }
    virtual void InitializeData();
    virtual void ClearData();
    static bool IsFloatData(BGSShaderParticleGeometryData::DataID aeID) {
        return static_cast<unsigned int>(aeID) <= 6 || aeID == DATA_PARTICLE_DENSITY;
    }
    static bool IsUIntData(BGSShaderParticleGeometryData::DataID aeID);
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
