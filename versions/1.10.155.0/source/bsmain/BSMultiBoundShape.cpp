#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

BSMultiBoundShape::BSMultiBoundShape() : kCullResult(BS_CULL_UNTESTED) {}

bool BSMultiBoundShape::GetPointWithin(const NiPoint3 &arPoint3) const {
    return false;
}

void BSMultiBoundShape::SetCenter(const NiPoint3 &arPoint3) {}

bool BSMultiBoundShape::MoveToWorld(const NiTransform &akWorld) {
    return true;
}

NiObject *BSMultiBoundShape::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSMultiBoundShape::CopyMembers(BSMultiBoundShape *pDest, NiCloningProcess &arCloneData) {
    NiObject::CopyMembers(pDest, arCloneData);
    pDest->kCullResult = kCullResult;
}

void BSMultiBoundShape::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
}

void BSMultiBoundShape::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

void BSMultiBoundShape::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
}

bool BSMultiBoundShape::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

#ifdef BETAVERSION
void BSMultiBoundShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    NiObject::GetViewerStrings(apStrings);
}
#endif
