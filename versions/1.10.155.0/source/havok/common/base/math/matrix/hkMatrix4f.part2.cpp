// @f4 0x14197d820
// hkMatrix4f::set   hkmatrix4f.cpp:244
#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_f
#include "hkPlanarPrelude.h"
// src: PC_PDB_2019 0x14197d830
void hkMatrix4f::set(hkQTransformf const& qt){
 hkTransformf t;
 t.getRotation().set(qt.getRotation());
 t.setTranslation(qt.getTranslation());
 set(t);
}
