#include "shared/regions/tesregiongrassobject.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/world/teslandtexture.h"

TESRegionGrassObject::TESRegionGrassObject(TESGrass *apObject, TESLandTexture *apParent) : pObject(apObject), pParent(apParent) {}

TESRegionGrassObject::TESRegionGrassObject(TESRegionGrassObject &apObjectData) : pObject(apObjectData.pObject),
                                           pParent(apObjectData.pParent) {}

TESRegionGrassObject::~TESRegionGrassObject() {}
