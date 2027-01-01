#pragma once
#include "bscore/bscoremessage.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

#ifdef BETAVERSION
namespace BSCoreMessage {
void Warning(WARNING_TYPES aeType, const char *apFormat, ...);
}
#endif

class BSGeometry;
class NiNode;
class NiTexture;
class Sky;
class TESWeather;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

class Clouds : public SkyObject {
protected:
    void ZeroGeo() {
        for (int i = 0; i < 32; ++i)
            spClouds[i] = 0;
    }
public:
    Clouds();
    virtual ~Clouds();
    void Init(NiNode * apSkyRoot);
    virtual void Update(Sky * apSky, float afSecondsPassed);
    void RemoveTextures();
    void ClearTransTextures();
    void ForceTransTextureUpdate() { bForceUpdate = true; }
    void SetTransTexture(int, NiTexture *);
    BSGeometry *GetCloudsGeo(int aiLayer) const { return spClouds[aiLayer]; }
    int GetNumLayers() const { return usNumLayers; }
    void SetNumLayers(int aiNumLayers) {
        int inumLayers = aiNumLayers;
        if (inumLayers > MAX_LAYERS) {
            BSWARNING(WARN_MODELS, "Too many cloud layers");
            inumLayers = MAX_LAYERS;
        }
        usNumLayers = inumLayers;
    }
    void SetColor(int aiLayer, NiColor &aColor) { pColors[aiLayer] = aColor; }
    const NiColor &GetColor(int aiLayer) const { return pColors[aiLayer]; }
    void SetAlpha(int aiLayer, float afAlpha) { fAlpha[aiLayer] = afAlpha; }
    float GetAlpha(int aiLayer) const { return fAlpha[aiLayer]; }
    void SetBaseTexturesFromWeather(const TESWeather & arWeather);
protected:
    static const int MAX_LAYERS = 32;
    NiPointer<BSGeometry> spClouds[32];  // 0x10
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hTransTexture[32];  // 0x110
    NiPointer<NiTexture> spTransTexture[32];  // 0x210
    NiColor pColors[32];  // 0x310
    float fAlpha[32];  // 0x490
    unsigned short usNumLayers;  // 0x510
    bool bForceUpdate;  // 0x512
};
