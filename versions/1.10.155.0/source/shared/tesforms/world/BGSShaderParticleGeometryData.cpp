#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"

BGSShaderParticleGeometryData::~BGSShaderParticleGeometryData() {}

void BGSShaderParticleGeometryData::GetWindVector(float afWindMagnitude, float afWindAngle, NiPoint3 &arWindVectorOut) {
    arWindVectorOut = NiPoint3::ZERO;
    arWindVectorOut.x = cosf(afWindAngle) * afWindMagnitude;
    arWindVectorOut.y = sinf(afWindAngle) * afWindMagnitude;
    arWindVectorOut.z = afWindMagnitude * arWindVectorOut.z;
}
