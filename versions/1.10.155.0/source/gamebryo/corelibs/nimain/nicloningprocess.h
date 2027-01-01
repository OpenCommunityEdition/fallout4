#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiObject;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;

class NiCloningProcess {
public:
    template <class T, class U>
    struct TableType : public BSTScatterTable<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256> {
        typedef BSTScatterTable<T, U, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 256>
            BaseType;
        TableType(unsigned int) {}
        TableType() {}
    };
    typedef BSTHashMap<NiObject *, NiObject *, TableType> CloneMapType;
    typedef BSTHashMap<NiObject *, bool, TableType> ProcessMapType;
    NiCloningProcess(unsigned int uiHashSize = 256)
        : m_eCopyType(NiObjectNET::GetDefaultCopyType()), m_cAppendChar(NiObjectNET::GetDefaultAppendCharacter()), Scale(NiPoint3::UNIT_ALL) {}
    ~NiCloningProcess() {}
    const NiPoint3 &QScale() const;
    float QScaleU() { return Scale.x; }
    void SetScale(float afScale) {
        Scale.z = afScale;
        Scale.y = afScale;
        Scale.x = afScale;
    }
    void SetScale(NiPoint3 &afScale);
    bool QFull() { return Scale == NiPoint3::UNIT_ALL; }
    BSTHashMap<NiObject *, NiObject *, TableType> m_kCloneMap;
    BSTHashMap<NiObject *, bool, TableType> m_kProcessMap;
    NiObjectNET::CopyType m_eCopyType;
    char m_cAppendChar;
protected:
    NiPoint3 Scale;
};
