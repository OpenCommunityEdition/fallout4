#pragma once

class NiBoundingVolume;
class NiPoint3;
class NiSphereBV;

class NiCollisionConvert {
public:
    static NiBoundingVolume * ConvertToSphereBV_Fast(float fRadius, const NiPoint3 & kCenter);
    static NiBoundingVolume * ConvertToSphereBV_Safe(float fRadius, const NiPoint3 & kCenter);
    static NiBoundingVolume * ConvertToBoxBV(unsigned short usQuantity, const NiPoint3 * pkVertex);
protected:
    static NiSphereBV ms_kSphereABV;
};
