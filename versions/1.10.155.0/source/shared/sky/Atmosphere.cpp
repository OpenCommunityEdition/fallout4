#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/sky/atmosphere.h"

Atmosphere::Atmosphere() {
    spAtmosphere = 0;
    spSkyQuad = 0;
    spSkyQuadNode = 0;
    spFog = 0;
    bUpdateFogDistance = true;
}

BSFogProperty *Atmosphere::GetFog() const {
    return spFog;
}

BSTriShape *Atmosphere::GetAthmosphereGeo() const {
    return spAtmosphere;
}

BSTriShape *Atmosphere::GetSkyQuadGeo() const {
    return spSkyQuad;
}
