#pragma once
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiColor;
class SetEmittanceFunctor;
class SetExternalEmittanceFunctor;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;

class SetEmittanceFunctor {
public:
    SetEmittanceFunctor(const NiColor & arEmitColor);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    SetEmittanceFunctor & operator=(const SetEmittanceFunctor &);
    const NiColor & EmitColor;  // 0x0
};

class SetExternalEmittanceFunctor {
public:
    SetExternalEmittanceFunctor(NiColor * apExternalEmitColor);
    BSVisit::BSVisitControl operator()(BSGeometry * apGeometry);
private:
    SetExternalEmittanceFunctor & operator=(const SetExternalEmittanceFunctor &);
    NiColor * pEmitColor;  // 0x0
};

class DoAddToInstanceMap {
public:
    struct DataBuffer {
        unsigned int uiFeature;  // 0x0
        unsigned int uiDiffuseCRC;  // 0x4
        unsigned int uiNormalCRC;  // 0x8
        unsigned int uiRimSoftCRC;  // 0xc
        unsigned int uiBackCRC;  // 0x10
        unsigned int uiEnvCRC;  // 0x14
        unsigned int uiGlowCRC;  // 0x18
        NiAlphaProperty::AlphaFunction kSrcAlpha;  // 0x1c
        NiAlphaProperty::AlphaFunction kDstAlpha;  // 0x20
        bool bBlending;  // 0x24
        bool bDecal;  // 0x25
        bool bModelSpaceNormals;  // 0x26
        bool bTreeAnim;  // 0x27
    };
    DoAddToInstanceMap(BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> * aInstanceMap);
    BSVisit::BSVisitControl operator()(NiAVObject * apAVObject);
private:
    BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> * pInstanceMap;  // 0x0
};
