// @f4 0x141871260
// hkQsTransformf::get4x4ColumnMajor   hkqstransformf.cpp:73
#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_f
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x141871270
void hkQsTransformf::get4x4ColumnMajor(float* p) const {
 hkRotationf rotation;rotation.set(m_rotation);
 hkMatrix3f diagonal;diagonal.setDiagonalMul(m_scale,hkMatrix3f::getIdentity());
 hkRotationf scaled;scaled.setMul(rotation,diagonal);
 hkTransformf transform;
 transform.getRotation()=scaled;
 transform.setTranslation(m_translation);
 transform.get4x4ColumnMajor(p);
}
