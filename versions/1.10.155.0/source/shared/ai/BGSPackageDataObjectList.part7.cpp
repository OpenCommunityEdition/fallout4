#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1406b0460
// BGSPackageDataObjectList::BGSPackageDataObjectList   bgspackagedataobjectlist.h:161
namespace f4m_1406b0470 {
class BSFixedString { public: BSFixedString(); const char* data; };
class IAIWorldLocationHandle { public: virtual ~IAIWorldLocationHandle(); };
class IPackageData { public: virtual ~IPackageData(); };
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
template<class Base> class BGSNamedPackageData : public Base {
public:
    uint64_t NameAndFlags;
    __forceinline BGSNamedPackageData() : NameAndFlags(1) { new(&NameAndFlags) BSFixedString; }
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
struct ObjectListArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ObjectListArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    void* IterInterface;
    ObjectListArray Array;
    float fRadius;
    BGSPackageDataObjectList();
};
// src: PC_PDB_2019 0x1406b0470
BGSPackageDataObjectList::BGSPackageDataObjectList() : fRadius(0) { IterInterface = this; }
}   // namespace f4m_1406b0470
