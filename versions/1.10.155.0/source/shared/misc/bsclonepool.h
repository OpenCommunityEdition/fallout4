#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSClonePools;
class BSTArrayHeapAllocator;
class NiAVObject;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSClonePools : public BSTSingletonSDM<BSClonePools, BSTSingletonSDMOpStaticBuffer> {
public:
    class ClonePool : public BSIntrusiveRefCounted {
    public:
        ClonePool(NiAVObject * apBaseObject, unsigned int uiInitialClones);
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AvailableClones;  // 0x8
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> UsedClones;  // 0x20
        NiPointer<NiAVObject> spBaseObject;  // 0x38
        unsigned int uiDesiredClones;  // 0x40
    };
    typedef BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount> ClonePoolSmartPtr;
    BSClonePools();
    ~BSClonePools();
    void Update();
    void MakeClones(NiAVObject * apKey, unsigned int auiCloneCount);
    void KillClones(NiAVObject * apKey, unsigned int auiCloneRemoveCount);
    bool RequestClone(NiAVObject * apKey, NiPointer<NiAVObject> & aspClone);
    void ReleaseClone(NiAVObject * apKey, NiAVObject * apClone);
protected:
    BSTHashMap<unsigned __int64, BSTSmartPointer<BSClonePools::ClonePool, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> Pools;  // 0x8
    BSNonReentrantSpinLock Lock;  // 0x38
};

class BSCloneReserver : public NiRefObject {
protected:
    BSCloneReserver();
public:
    BSCloneReserver(NiAVObject * apKey, unsigned int aiCloneCount);
    virtual ~BSCloneReserver();
protected:
    NiPointer<NiAVObject> spModel;  // 0x10
    int iCloneCount;  // 0x18
};
