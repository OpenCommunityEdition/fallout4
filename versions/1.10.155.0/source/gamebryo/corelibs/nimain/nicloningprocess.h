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
    struct TableType : public BSTScatterTable<NiObject *, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256> {
        TableType(unsigned int);
        TableType();
    };
    typedef BSTHashMap<NiObject *, NiObject *, NiCloningProcess::TableType> CloneMapType;
    typedef BSTHashMap<NiObject *, bool, NiCloningProcess::TableType> ProcessMapType;
    typedef NiCloningProcess::TableType<NiObject *, NiObject *> ?$TableType@PEAVNiObject@@PEAV1@;
    typedef NiCloningProcess::TableType<NiObject *, bool> ?$TableType@PEAVNiObject@@_N;
    NiCloningProcess(unsigned int uiHashSize);
    ~NiCloningProcess();
    const NiPoint3 & QScale() const;
    float QScaleU();
    void SetScale(float afScale);
    void SetScale(NiPoint3 & afScale);
    bool QFull();
    BSTHashMap<NiObject *, NiObject *, NiCloningProcess::TableType> m_kCloneMap;  // 0x0
    BSTHashMap<NiObject *, bool, NiCloningProcess::TableType> m_kProcessMap;  // 0x30
    NiObjectNET::CopyType m_eCopyType;  // 0x60
    char m_cAppendChar;  // 0x64
protected:
    NiPoint3 Scale;  // 0x68
};
