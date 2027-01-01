#include "bsshader/bsfogproperty.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "shared/sky/atmosphere.h"

BSFogProperty *Atmosphere::GetFog() const {
    return spFog;
}

BSTriShape *Atmosphere::GetAthmosphereGeo() const {
    return spAtmosphere;
}

BSTriShape *Atmosphere::GetSkyQuadGeo() const {
    return spSkyQuad;
}
