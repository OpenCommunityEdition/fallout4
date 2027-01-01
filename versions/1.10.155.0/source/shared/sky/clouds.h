#pragma once
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

class BSGeometry;
class NiNode;
class NiTexture;
class Sky;
class TESWeather;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class Clouds : public SkyObject {
protected:
    void ZeroGeo();
public:
    Clouds();
    virtual ~Clouds();
    void Init(NiNode * apSkyRoot);
    virtual void Update(Sky * apSky, float afSecondsPassed);
    void RemoveTextures();
    void ClearTransTextures();
    void ForceTransTextureUpdate();
    void SetTransTexture(int, NiTexture *);
    BSGeometry * GetCloudsGeo(int aiLayer) const;
    int GetNumLayers() const;
    void SetNumLayers(int aiNumLayers);
    void SetColor(int aiLayer, NiColor & aColor);
    const NiColor & GetColor(int aiLayer) const;
    void SetAlpha(int aiLayer, float afAlpha);
    float GetAlpha(int aiLayer) const;
    void SetBaseTexturesFromWeather(const TESWeather & arWeather);
protected:
    static const int MAX_LAYERS;
    NiPointer<BSGeometry> spClouds[32];  // 0x10
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hTransTexture[32];  // 0x110
    NiPointer<NiTexture> spTransTexture[32];  // 0x210
    NiColor pColors[32];  // 0x310
    float fAlpha[32];  // 0x490
    unsigned short usNumLayers;  // 0x510
    bool bForceUpdate;  // 0x512
};
