#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

class BSFogProperty;
class BSTriShape;
class NiNode;
class Sky;

class Atmosphere : public SkyObject {
public:
    Atmosphere();
    virtual ~Atmosphere();
    BSFogProperty * GetFog() const;
    BSTriShape * GetAthmosphereGeo() const;
    BSTriShape * GetSkyQuadGeo() const;
    void UpdateFogDistance(bool abUpdateFogDistance) { bUpdateFogDistance = abUpdateFogDistance; }
    void Init(NiNode * apSkyRoot, BSFogProperty * apFog);
    virtual void Update(Sky * apSky, float afSecondsPassed);
    static bool bOverrideFogDistance;
protected:
    NiPointer<BSTriShape> spAtmosphere;  // 0x10
    NiPointer<BSFogProperty> spFog;  // 0x18
    NiPointer<NiNode> spSkyQuadNode;  // 0x20
    NiPointer<BSTriShape> spSkyQuad;  // 0x28
    bool bUpdateFogDistance;  // 0x30
};
