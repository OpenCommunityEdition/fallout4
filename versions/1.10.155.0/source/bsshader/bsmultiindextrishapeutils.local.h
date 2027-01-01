#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"

class BSFadeNode;
class BSGeometry;
class BSMaterialObject;
class BSMultiIndexTriShape;
class NiAVObject;
class NiProperty;
template <class T> class NiPointer;
namespace BSMultiIndexTriShapeUtils { class DoProcessMultiIndexGeometry; }

namespace BSMultiIndexTriShapeUtils {

class DoProcessMultiIndexGeometry {
public:
    DoProcessMultiIndexGeometry(const NiPoint3 & avWorldDirection, float afThreshold, bool & abProcessed);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    BSMultiIndexTriShapeUtils::DoProcessMultiIndexGeometry & operator=(const BSMultiIndexTriShapeUtils::DoProcessMultiIndexGeometry &);
    NiPoint3 vWorldDirection;  // 0x0
    float fThreshold;  // 0xc
    bool & bProcessed;  // 0x10
};

class DoProcessMultiIndexProjection {
public:
    DoProcessMultiIndexProjection(const NiPoint3 & avWorldDirection, const NiTransform & akReferenceWorldTransform, NiAVObject * apRoot);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeom);
private:
    NiPoint3 vWorldDirection;  // 0x0
    NiTransform kReferenceWorldTransform;  // 0x10
    NiAVObject * pRoot;  // 0x50
};

class DoSetShaderProperty {
public:
    DoSetShaderProperty(BSMultiIndexTriShape * apMITriShape, BSFadeNode * apFadeNode);
    BSContainer::ForEachResult operator()(NiPointer<NiProperty> & aspProp);
private:
    BSMultiIndexTriShape * pMITriShape;  // 0x0
    BSFadeNode * pFadeNode;  // 0x8
};

class DoProcessShaderProperty {
public:
    DoProcessShaderProperty(BSMaterialObject * apMaterial, BSFadeNode * apFadeNode);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    BSMaterialObject * pMaterial;  // 0x0
    BSFadeNode * pFadeNode;  // 0x8
};

class DoClearMultiIndexData {
public:
    DoClearMultiIndexData();
    BSVisit::BSVisitControl operator()(BSGeometry * apGeom);
};

}  // namespace BSMultiIndexTriShapeUtils
