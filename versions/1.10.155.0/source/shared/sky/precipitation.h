#pragma once
#include <directxmath.h>
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSShaderParticleGeometryData;
class BSCullingProcess;
class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSShaderAccumulator;
class NiCamera;
class NiNode;
class NiPoint3;
class NiTexture;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class Precipitation {
public:
    struct OcclusionMapData {
        OcclusionMapData();
        ~OcclusionMapData();
        DirectX::XMFLOAT4X4A kProjection;  // 0x0
        NiPointer<NiCamera> spCamera;  // 0x40
        NiPointer<BSShaderAccumulator> spAccumulator;  // 0x48
        int iOcclusionMap;  // 0x50
        BSCullingProcess * pCullingProcess;  // 0x58
    };
private:
    virtual ~Precipitation();
public:
    static void RenderOcclusionMap();
    static void ToggleRainOcclusion();
    static void ToggleRainSplashes();
    static bool QRainOcclusion() { return bRainOcclusion; }
    static NiPoint3 &QRainDirection() { return kRainDirection; }
    static float QRainDistance();
    void SetWetnessEnvMap(const BSFixedString & arName);
    void UpdateWetnessEnvMap();
    bool QActiveGeom();
    float QPrevWetness() { return PrevWetness; }
    void SetPrevWetness(float aPrevWetness) { PrevWetness = aPrevWetness; }
private:
    Precipitation();
    void Update(float afSecondsPassed);
    void FlushAll();
    static void CreatePrecip(NiPointer<BSGeometry> & arGeom, const BGSShaderParticleGeometryData & arData, float & arfCubeSize, float & arfParticleDensity);
    static NiNode * QParentNode();
    void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter * apEmitter);
    void ComputeProjection(NiPointer<NiCamera> aspCamera) const;
    void UpdateRainOcclusionData(const BGSShaderParticleGeometryData * apData);
    static bool bRainOcclusion;
    static bool bClearOcclusionMap;
    static NiPoint3 kRainDirection;
    static float fCurrentCubeSize;
    Precipitation::OcclusionMapData kOcclusionData;  // 0x10
    BSFixedString WaterEnvMapName;  // 0x70
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hWaterEnvMapTexture;  // 0x78
    NiPointer<BSGeometry> spCurrentPrecip;  // 0x80
    NiPointer<BSGeometry> spLastPrecip;  // 0x88
    float fLastCubeSize;  // 0x90
    float fCurrentParticleDensity;  // 0x94
    float fLastParticleDensity;  // 0x98
    float PrevWetness;  // 0x9c
};
