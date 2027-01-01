#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include <Windows.h>
#include <type_traits>
#include <float.h>

// @f4 0x1400b71a0
// ExtraAnimGraphManager::ExtraAnimGraphManager   extradataobjects.cpp:160
namespace f4m_1400b71a0 {
// The class vtable.  src: RTTI (??_7ExtraAnimGraphManager@@6B@)
extern "C" void* DAT_142c53110[];

// The reference-counted object held by the argument.  src: reasoned name
struct RefCounted {
    uint8_t m_pad00[8];
    volatile long m_lCount;   // +0x08
};

// The argument record.  src: reasoned name
struct Arg {
    RefCounted* m_pRef;   // +0x00
};

// The extra animation graph manager.  src: RTTI (ExtraAnimGraphManager)
struct ExtraAnimGraphManager {
    void* m_pVTable;          // +0x00
    uint64_t m_uField08;      // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad13[5];
    RefCounted* m_pField18;   // +0x18
    uint32_t m_uField20;      // +0x20
    uint8_t m_ucField24;      // +0x24
    uint8_t m_pad25[3];
};

// Initialises the manager.  src: RTTI (ExtraAnimGraphManager)
ExtraAnimGraphManager* ExtraAnimGraphManager_ctor(ExtraAnimGraphManager* self, Arg* arg)
{
    void** pVTable = &self->m_pVTable;
    self->m_ucField12 = 0x10;
    *pVTable = DAT_142c53110;
    self->m_uField08 = 0;
    self->m_uField10 = 0;
    self->m_pField18 = arg->m_pRef;
    if (arg->m_pRef)
        _InterlockedIncrement(&arg->m_pRef->m_lCount);
    self->m_uField20 = 0;
    self->m_ucField24 = 0;
    return self;
}
}   // namespace f4m_1400b71a0

// @f4 0x1400b7250
// ExtraAnimGraphManager::QAnimationGraphManager   extradataobjects.cpp:171
namespace f4m_1400b7250 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1400b7250_34 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

bool ExtraAnimGraphManager_QAnimationGraphManager(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == value101)) {
        if (!(value61 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2) = value61;
        if (!(value101 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value101);
                reinterpret_cast<DispatchInterface1400b7250_34*>(value101)->Invoke(1);
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
    return value561 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1400b7250

// @f4 0x1400b72a0
// ExtraAnimGraphManager::SetAnimationGraphManager   extradataobjects.cpp:177
namespace f4m_1400b72a0 {
struct RefCounted_1400b72a0
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_1400b72a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_1400b72a0* object;   
};

void ExtraAnimGraphManager_SetAnimationGraphManager(Holder_1400b72a0* holder, RefCounted_1400b72a0** source)
{
    RefCounted_1400b72a0* incoming = *source;
    RefCounted_1400b72a0* previous = holder->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_1400b72a0

// @f4 0x1400b76a0
// ExtraDismemberedLimbs::RemoveLimb   extradataobjects.cpp:271
namespace f4m_1400b76a0 {
extern "C" {

}

// src: reasoned name
void SetEntryFlagByType(void* owner, uint32_t type, uint8_t flag)
{
    uint8_t* object = static_cast<uint8_t*>(owner);
    for (uint32_t index = 0; index < *reinterpret_cast<uint32_t*>(object + 0x30); ++index) {
        uint8_t* entry = (*reinterpret_cast<uint8_t***>(object + 0x20))[index];
        if (entry && entry[0x24] == type) {
            entry[0x27] = flag;
        }
    }
}
}   // namespace f4m_1400b76a0

// @f4 0x1400b76f0
// ExtraDismemberedLimbs::GetDismemberedLimb   extradataobjects.cpp:283
namespace f4m_1400b76f0 {
// src: PC_PDB_2019 type names and layouts
namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
enum CAUSE_OF_DEATH : int;
}

class BGSObjectInstance;
class TESForm;

// src: modding community
class BSFixedString {
    const char* data; // src: modding community
};

// src: modding community
class BSExtraData {
public:
    virtual ~BSExtraData();

private:
    BSExtraData* next; // src: modding community
    unsigned short flags; // src: PC_PDB_2019 SetFlags
};

// src: PC_PDB_2019 array type and allocator
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the index of the first matching element
    template <class Predicate>
    unsigned int FindIndex(const Predicate& matches) const
    {
        const unsigned int notFound = static_cast<unsigned int>(-1);
        unsigned int foundIndex = notFound;
        for (unsigned int index = 0; index < this->size && foundIndex == notFound; index++) {
            if (matches((*this)[index])) {
                foundIndex = index;
            }
        }
        return foundIndex;
    }

    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 layout
class DismemberedLimb {
public:
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};

// src: PC_PDB_2019 layout
class ExtraDismemberedLimbs : public BSExtraData {
public:
    DismemberedLimb* GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;

private:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm* pDeathObject;
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;
};

namespace {
// src: reasoned name for the limb index predicate
struct MatchesLimb {
    BGSBodyPartDefs::LIMB_ENUM limbType;

    bool operator()(const DismemberedLimb* limb) const
    {
        return limb && limb->cLimb == limbType;
    }
};
}

// src: PC_PDB_2019 0x1400b76f0
DismemberedLimb* ExtraDismemberedLimbs::GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const
{
    const MatchesLimb matches = {aeLimb};
    const unsigned int foundIndex = DismemberedLimbs.FindIndex(matches);
    return foundIndex < DismemberedLimbs.size ? DismemberedLimbs[foundIndex] : nullptr;
}
}   // namespace f4m_1400b76f0

// @f4 0x1400b7760
// ExtraDismemberedLimbs::GetExplodedTorso   extradataobjects.cpp:325
namespace f4m_1400b7760 {
struct Item {
    uint8_t pad0[0x24];
    uint8_t flag24;
    uint8_t flag25;
};

struct List {
    uint8_t pad0[0x20];
    Item** data;
    uint8_t pad28[0x8];
    uint32_t count;

    bool Check();
};

bool List::Check()
{
    Item** it = 0;
    if (count != 0)
        it = data;
    Item** end = 0;
    if (count != 0)
        end = data + count;
    for (; it != end; ++it) {
        if ((*it)->flag24 == 0 && (*it)->flag25 != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b7760

// @f4 0x1400b77a0
// ExtraDismemberedLimbs::CheckDismemberedLimbsIdentical   extradataobjects.cpp:294
namespace f4m_1400b77a0 {
// Compares the payloads of two entries.  src: traced callee
extern "C" bool CompareArrays_f(void* left, void* right);

// One entry's payload: a key at +0x18 and four tag bytes at +0x24.
// src: reasoned name
struct EntryPayload {
    char pad00[0x18];
    uint64_t key18;    // +0x18
    char pad20[4];
    uint8_t tag24;     // +0x24
    uint8_t tag25;     // +0x25
    uint8_t tag26;     // +0x26
    uint8_t tag27;     // +0x27
};

// The object compared: a form word, its entry pointers and the entry count.
// src: reasoned name
struct EntryList {
    char pad00[0x18];
    uint16_t form18;         // +0x18
    char pad1a[6];
    EntryPayload** items20;  // +0x20
    char pad28[8];
    uint32_t count30;        // +0x30
};

// Reports whether two entry lists hold the same entries in the same order.
// src: reasoned name
bool ExtraDismemberedLimbs_CheckDismemberedLimbsIdentical(EntryList* left, EntryList* right)
{
    if (right->form18 != left->form18)
        return false;

    uint32_t count = left->count30;
    if (right->count30 != count)
        return false;

    uint32_t i = 0;
    if (count != 0) {
        EntryPayload** pb = right->items20;
        EntryPayload** pa = left->items20;
        for (; i < count; ++i) {
            EntryPayload* a = pa[i];
            EntryPayload* b = pb[i];

            if (a->tag24 != b->tag24)
                return false;
            if (a->tag25 != b->tag25)
                return false;
            if (a->tag26 != b->tag26)
                return false;
            if (a->tag27 != b->tag27)
                return false;
            if (a->key18 != b->key18)
                return false;
            if (!CompareArrays_f(a, b))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400b77a0

// @f4 0x1400b7860
// ExtraCulledBone::ExtraCulledBone   extradataobjects.cpp:366
namespace f4m_1400b7860 {
struct FixedString;

struct BoneArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct BoneArrayCount
{
    uint32_t count;
};

struct ExtraCulledBone
{
    const void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    BoneArrayStorage storage;
    BoneArrayCount length;

    ExtraCulledBone* ExtraCulledBone_ctor(const FixedString& nodeName, const FixedString& boneName);
};

extern const void* const DAT_142c52048[];
BoneArrayStorage* BSTArrayHeapAllocator_ctor(BoneArrayStorage* storage);
BoneArrayCount* BSTArrayBase_ctor(BoneArrayCount* count);
uint32_t BSTArray_Add(BoneArrayStorage* storage, const FixedString& nodeName, const FixedString& boneName);

ExtraCulledBone* ExtraCulledBone::ExtraCulledBone_ctor(const FixedString& nodeName, const FixedString& boneName)
{
    type = 0xc1;
    next = 0;
    flags = 0;
    vtable = DAT_142c52048;
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&length);
    BSTArray_Add(&storage, nodeName, boneName);
    return this;
}
}   // namespace f4m_1400b7860

// @f4 0x1400b78e0
// ExtraCulledBone::~ExtraCulledBone   extradataobjects.cpp:372
namespace f4m_1400b78e0 {
extern "C" char DAT_142c52048[];
extern "C" char DAT_142c4bdf0[];
extern "C" void BSTArray_dtor(void* p);
struct S { void* vtbl; };
void ExtraCulledBone_dtor(S* self) {
    self->vtbl = DAT_142c52048;
    BSTArray_dtor((char*)self + 0x18);
    self->vtbl = DAT_142c4bdf0;
}
}   // namespace f4m_1400b78e0

// @f4 0x1400b7920
// ExtraCulledBone::AddCulledBone   extradataobjects.cpp:379
namespace f4m_1400b7920 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pData;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pData == aRhs.m_pData; }
};

// src: PC_PDB_2019 (BSTTuple<A,B>)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)data)[auiIndex]; }

    // Forwarding references: Add(arCulledBoneC, arParentBoneC) deduces
    // T1 = T2 = BSFixedString const&, which is what the game's decorated name
    // (??$Add@AEBVBSFixedString@@AEBV1@@…) records.
    template <class A, class B>
    unsigned int Add(A&& aA, B&& aB);
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData {
public:
    virtual void Unk00();
    uint8_t m_pad008[0x10];   // to +0x18
};

// src: PC_PDB_2019 0x1400b7920 (ExtraCulledBone)
class ExtraCulledBone : public BSExtraData {
public:
    void AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC);

    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> CulledBoneA;   // +0x18
};

// Adds the (bone, parent) pair unless the bone is already listed.
//
// Two source details are load-bearing:
//  - the comparison's left operand is the *reference* (`arCulledBoneC ==
//    rBones[i].first`), which is what makes the game's `cmp [r11],rdx`;
//  - the found case is an early `return`, leaving the Add as the last
//    statement — so it becomes the tail `jmp` and arParentBoneC stays in r8
//    (no rdi save).
void ExtraCulledBone::AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC)
{
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& rBones = CulledBoneA;

    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < rBones.GetSize() && index == (unsigned int)-1; ++i)
    {
        if (arCulledBoneC == rBones[i].first)
            index = i;
    }

    if (index != (unsigned int)-1)
        return;

    rBones.Add(arCulledBoneC, arParentBoneC);
}
}   // namespace f4m_1400b7920

// @f4 0x1400b7980
// ExtraCulledBone::RemoveCulledBone   extradataobjects.cpp:388
namespace f4m_1400b7980 {
// src: PC_PDB_2019 0x1400b7980

class BSFixedString_0b7980
{
public:
	const char* pData;
};

template <class T1, class T2>
class BSTTuple
{
public:
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	void Remove(unsigned int auiIndex, unsigned int auiCount);

	unsigned int GetSize() const
	{
		return size;
	}

	T* GetData()
	{
		return (T*)data;
	}

	T& operator[](unsigned int auiIndex)
	{
		return ((T*)data)[auiIndex];
	}
};

class ExtraCulledBone
{
public:
	void RemoveCulledBone(const BSFixedString_0b7980& arCulledBoneC);

	unsigned char m_uiUnk00[0x18];
	BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator> m_kCulledBones;
};

void BSTArray_Remove(BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator>* array, unsigned int index, unsigned int count);

void ExtraCulledBone::RemoveCulledBone(const BSFixedString_0b7980& arCulledBoneC)
{
	BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator>& bones = m_kCulledBones;
	unsigned int uiIndex = (unsigned int)-1;
	unsigned int uiCount = bones.GetSize();
	for (unsigned int i = 0; i < uiCount; i++)
	{
		if (uiIndex != (unsigned int)-1)
			break;
		if (arCulledBoneC.pData == bones[i].first.pData)
			uiIndex = i;
	}

	if (uiIndex != (unsigned int)-1)
		BSTArray_Remove(&bones, uiIndex, 1);
}
}   // namespace f4m_1400b7980

// @f4 0x1400b79e0
// ExtraCulledBone::RemoveCulledBonesForParent   extradataobjects.cpp:395
namespace f4m_1400b79e0 {
extern "C" void BSTArray_ConditionalRemove(void* self, void* arg, bool flag);
void ExtraCulledBone_RemoveCulledBonesForParent(void* self, void* arg) {
    void* local = arg;
    BSTArray_ConditionalRemove((char*)self + 0x18, &local, true);
}
}   // namespace f4m_1400b79e0

// @f4 0x1400b7a10
// ExtraCulledBone::SaveGame   extradataobjects.cpp:6092
namespace f4m_1400b7a10 {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x1400b7a10 (declaration types; members are read and written at byte offsets)

uint8_t* BSFixedString_QString(uint8_t*);
void BGSSaveGameBuffer_SaveString(uint8_t*, uint8_t*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue(uint8_t*, uint32_t);

void ExtraCulledBone_SaveGame(uint8_t* self, uint8_t* a1)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint8_t* r1;
    v0 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? (*(uint32_t*)(self + 0x28)) : (0));
    v1 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? ((self + 0x18)) : (0));
    BGSSaveGameBuffer_SaveVariableSizedValue(a1, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            t0 = *(uint64_t*)(v1);
            r1 = BSFixedString_QString((uint8_t*)(t0 + v2));
            BGSSaveGameBuffer_SaveString(a1, r1, 0);
            v2 = (v2 + (uint64_t)0x10);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}
}   // namespace f4m_1400b7a10

// @f4 0x1400b7a90
// ExtraCulledBone::LoadGame   extradataobjects.cpp:6099
namespace f4m_1400b7a90 {
extern "C" {
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* reader);
void BSTArray_SetSize(BSTArrayHeapAllocator* allocator, uint32_t count);
void BGSLoadGameBuffer_LoadStringA(void* reader, void* entry);
}

// src: reasoned name
void ReadArrayEntries(void* owner, void* reader)
{
    const uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<uint8_t*>(owner) + 0x18);
    BSTArray_SetSize(allocator, count);

    if (count != 0) {
        uint64_t remaining = count;
        size_t offset = 0;
        do {
            BGSLoadGameBuffer_LoadStringA(reader, static_cast<uint8_t*>(allocator->data) + offset);
            offset += 0x10;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1400b7a90

// @f4 0x1400b7b10
// ExtraBiped::ExtraBiped   extradataobjects.cpp:408
namespace f4m_1400b7b10 {
struct InterlockedWord4At0 {
    volatile long value;
};

extern unsigned char DAT_142c53150[];

uint64_t ExtraBiped_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x11;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53150);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value7 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value7)->value);
    return arg1;
}
}   // namespace f4m_1400b7b10

// @f4 0x1400b7b50
// ExtraBiped::~ExtraBiped   extradataobjects.cpp:413
namespace f4m_1400b7b50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class Shared_FUN_1401bdc10
{
public:
	~Shared_FUN_1401bdc10() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

struct Handle_1400b7b50
{
	Handle_1400b7b50() throw() : p(0) {}
	~Handle_1400b7b50() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	void Reset() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s)
		{
			p = 0;
			if (_InterlockedDecrement(&s->refCount) == 0)
				delete s;
		}
	}
	Shared_FUN_1401bdc10* p;
};

// src: RTTI (class name)
class ExtraBiped : public BSExtraData
{
public:
	virtual ~ExtraBiped() throw();

	Handle_1400b7b50 shared;   // 0x18
};

ExtraBiped::~ExtraBiped() throw()
{
	shared.Reset();
}
}   // namespace f4m_1400b7b50

// @f4 0x1400b7c20
// ExtraLight::ExtraLight   extradataobjects.cpp:430
namespace f4m_1400b7c20 {
// vftable of ExtraLight.  src: RTTI
extern const void* const DAT_142c53170[];

// NiRefObject: vftable, then the reference count.
struct RefObject1400b7c20 {
    const void* const* vftable;   // 00
    volatile long refCount;       // 08
};

// NiPointer<T>: a counted reference.
struct NiPointer1400b7c20 {
    RefObject1400b7c20* object;
    void Construct(const NiPointer1400b7c20& other) { object = other.object; RefObject1400b7c20* p = other.object; if (p) _InterlockedIncrement(&p->refCount); object = p; }
};

// ExtraLight's light data: the light, its owner, and the flags.
struct LightData1400b7c20 {
    NiPointer1400b7c20 light;   // 00
    NiPointer1400b7c20 owner;   // 08
    uint32_t flags;             // 10
};

// src: RTTI - ExtraLight (BSExtraData type 0x29).
struct ExtraLight1400b7c20 {
    const void* const* vftable;   // 00
    void* next;                   // 08
    uint16_t pad10;               // 10
    uint8_t type;                 // 12
    LightData1400b7c20 data;      // 18

    ExtraLight1400b7c20* ExtraLight_ctor(const LightData1400b7c20& lightData);
};

// src: RTTI - ExtraLight constructor from the light data.
ExtraLight1400b7c20* ExtraLight1400b7c20::ExtraLight_ctor(const LightData1400b7c20& lightData)
{
    type = 0x29;
    next = NULL;
    pad10 = 0;
    vftable = DAT_142c53170;
    data.light.Construct(lightData.light);
    data.owner.Construct(lightData.owner);
    data.flags = lightData.flags;
    return this;
}
}   // namespace f4m_1400b7c20

// @f4 0x1400b7c80
// ExtraLight::~ExtraLight   extradataobjects.cpp:435
namespace f4m_1400b7c80 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7ExtraLight@@6B@ at DAT_142c53170 and ??_7BSExtraData@@6B@ at DAT_142c4bdf0, the vtables of
// ExtraLight and of its base BSExtraData).
extern const void* DAT_142c53170;
extern const void* DAT_142c4bdf0;

// ExtraLight's layout: BSExtraData (vtable, next, type) then two reference-counted pointers at +0x18 and +0x20.
struct ExtraLightLayout
{
	const void*            m_vtable;  // 00
	void*                  m_next;    // 08
	void*                  m_type;    // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void ExtraLight_dtor();
};

// ExtraLight's destructor, written out because the target must carry the FUN_ name: releases the pointers at +0x20
// and +0x18, then leaves the object as a BSExtraData.
void ExtraLightLayout::ExtraLight_dtor()
{
	m_vtable = &DAT_142c53170;
	m_second.Release();
	m_first.Release();
	m_vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400b7c80

// @f4 0x1400b7ce0
// ExtraFollower::RemoveNonFollowers   extradataobjects.cpp:650
namespace f4m_1400b7ce0 {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext
{
    uint32_t value;
};

struct ItemArray
{
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;

    void BSTArray_ConditionalRemove_2(void* const& item, bool flag);
};

struct ItemOwner
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    ItemArray items;

    void ExtraFollower_RemoveNonFollowers(void* item);
};

// Runs the array update for one item under memory context 0x5e.
void ItemOwner::ExtraFollower_RemoveNonFollowers(void* item)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x5e;
    void* value = item;
    items.BSTArray_ConditionalRemove_2(value, false);
    etMemContextS = saved.value;
}
}   // namespace f4m_1400b7ce0

// @f4 0x1400b7d40
// REFR_LOCK::GetLockLevel   extradataobjects.cpp:443
namespace f4m_1400b7d40 {
struct Reference;
struct PlayerCharacter;
struct Key;

extern uint8_t DAT_1436d2c60;
extern float DAT_1436d2ab0;
extern PlayerCharacter* pPlayer;

uint16_t TESObjectREFR_GetCalcLevel(Reference* reference, bool useMinimumLevel);
uint16_t Actor_GetLevel(PlayerCharacter* player);
int32_t REFR_LOCK_NumericValueToEnum(int32_t difficulty);

struct LockData
{
    uint8_t baseDifficulty;
    Key* key;
    uint8_t flags;
};

int32_t REFR_LOCK_GetLockLevel(const LockData& lock, Reference* reference)
{
    int32_t difficulty = lock.baseDifficulty;
    if (static_cast<uint8_t>(difficulty) != DAT_1436d2c60 && (lock.flags & 4))
    {
        const uint16_t level = reference ? TESObjectREFR_GetCalcLevel(reference, false) : Actor_GetLevel(pPlayer);
        difficulty += static_cast<int32_t>(DAT_1436d2ab0) * level;
        if (difficulty > 99)
            difficulty = 99;
    }
    return REFR_LOCK_NumericValueToEnum(difficulty);
}
}   // namespace f4m_1400b7d40

// @f4 0x1400b7db0
// REFR_LOCK::GetLevel   extradataobjects.cpp:451
namespace f4m_1400b7db0 {
extern "C" {
extern uint8_t DAT_1436d2c60;
extern float DAT_1436d2ab0;
extern void* pPlayer;

uint16_t TESObjectREFR_GetCalcLevel(void* context, uint32_t index);
uint16_t Actor_GetLevel(void* manager);
}

// src: reasoned name
int GetAdjustedLevel(const uint8_t* data, void* context)
{
    int level = data[0];
    if (static_cast<uint8_t>(level) != DAT_1436d2c60 && (data[0x10] & 4)) {
        uint16_t referenceLevel;
        if (context)
            referenceLevel = TESObjectREFR_GetCalcLevel(context, 0);
        else
            referenceLevel = Actor_GetLevel(pPlayer);

        level += static_cast<int>(DAT_1436d2ab0) * referenceLevel;
        if (level > 99)
            level = 99;
    }
    return level;
}
}   // namespace f4m_1400b7db0

// @f4 0x1400b7e10
// REFR_LOCK::SetLocked   extradataobjects.cpp:471
namespace f4m_1400b7e10 {
struct S_1400b7e10 {
    unsigned char unk00[0x10];
    unsigned char flags;  // 0x10
    unsigned int unk14;   // 0x14
};

void REFR_LOCK_SetLocked(S_1400b7e10* self, bool set)
{
    if (set) {
        self->flags |= 1;
    } else {
        self->flags &= 0xfe;
        self->unk14 = 0;
    }
}
}   // namespace f4m_1400b7e10

// @f4 0x1400b7e90
// REFR_LOCK::IsInaccessible   extradataobjects.cpp:533
namespace f4m_1400b7e90 {
bool REFR_LOCK_IsInaccessible(unsigned int x)
{
    if (((x - 5u) & ~3u) == 0) {
        if (x != 6u)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b7e90

// @f4 0x1400b7eb0
// REFR_LOCK::NumericValueToEnum   extradataobjects.cpp:549
namespace f4m_1400b7eb0 {
extern int DAT_1436d2ba0; // iLockLevelMaxEasy
extern int DAT_1436d2bb8; // iLockLevelMaxAverage
extern int DAT_1436d2bd0; // iLockLevelMaxHard
extern int DAT_1436d2be8; // iLockLevelMaxVeryHard
extern int DAT_1436d2c00; // iLockLevelMaxBarred
extern int DAT_1436d2c18; // iLockLevelMaxChained
extern int DAT_1436d2c30; // iLockLevelMaxTerminal
extern int DAT_1436d2c48; // iLockLevelMaxInaccessible

// src: the iLockLevelMax settings define inclusive limits for the lock categories.
int ClassifyLockLevel(int level)
{
    if (level <= DAT_1436d2ba0)
        return 0;
    if (level <= DAT_1436d2bb8)
        return 1;
    if (level <= DAT_1436d2bd0)
        return 2;
    if (level <= DAT_1436d2be8)
        return 3;
    if (level <= DAT_1436d2c00)
        return 7;
    if (level <= DAT_1436d2c18)
        return 8;
    if (level <= DAT_1436d2c30)
        return 6;
    return level <= DAT_1436d2c48 ? 5 : 4;
}
}   // namespace f4m_1400b7eb0

// @f4 0x1400b7f30
// REFR_LOCK::EnumToNumericValue   extradataobjects.cpp:581
namespace f4m_1400b7f30 {
extern uint8_t DAT_1436d2ba0;
extern uint8_t DAT_1436d2bb8;
extern uint8_t DAT_1436d2bd0;
extern uint8_t DAT_1436d2be8;
extern uint8_t DAT_1436d2c00;
extern uint8_t DAT_1436d2c18;
extern uint8_t DAT_1436d2c30;
extern uint8_t DAT_1436d2c48;
extern uint8_t DAT_1436d2c60;

uint8_t REFR_LOCK_EnumToNumericValue(int value)
{
    uint8_t result = 0;
    switch (value)
    {
    case 0: result = DAT_1436d2ba0; break;
    case 1: result = DAT_1436d2bb8; break;
    case 2: result = DAT_1436d2bd0; break;
    case 3: result = DAT_1436d2be8; break;
    case 4: result = DAT_1436d2c60; break;
    case 5: result = DAT_1436d2c48; break;
    case 7: result = DAT_1436d2c00; break;
    case 8: result = DAT_1436d2c18; break;
    case 6: result = DAT_1436d2c30; break;
    }
    return result;
}
}   // namespace f4m_1400b7f30

// @f4 0x1400b7fe0
// ExtraLock::ExtraLock   extradataobjects.cpp:622
namespace f4m_1400b7fe0 {
class ExtraLock  // src: RTTI ??_7ExtraLock@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLock() {}
    ExtraLock() {}
};

ExtraLock* ExtraLock_ctor(ExtraLock* self, uint64_t a)
{
    self->type = 0x2a;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLock::ExtraLock();
    return self;
}
}   // namespace f4m_1400b7fe0

// @f4 0x1400b8010
// ExtraLock::~ExtraLock   extradataobjects.cpp:627
namespace f4m_1400b8010 {
struct MemoryManager;
struct LockData;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

class ExtraLock : public BSExtraData
{
public:
    ~ExtraLock() throw();
    void ExtraLock_dtor();

    LockData* lock;
};

inline ExtraLock::~ExtraLock() throw()
{
    LockData* data = lock;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, data, 0);
}

void ExtraLock::ExtraLock_dtor()
{
    this->ExtraLock::~ExtraLock();
}
}   // namespace f4m_1400b8010

// @f4 0x1400b8080
// ExtraLock::CompareImpl   extradataobjects.cpp:635
namespace f4m_1400b8080 {
// src: PC_PDB_2019 0x1400b8080

// The lock levels a reference can be locked at, in the order the game's numeric lock values map onto them.
enum LOCK_LEVEL
{
	kLockLevel_Unlocked = 0,
	kLockLevel_VeryEasy = 1,
	kLockLevel_Easy = 2,
	kLockLevel_Average = 3,
	kLockLevel_Hard = 4,
	kLockLevel_VeryHard = 5,
	kLockLevel_Inaccessible = 6,
	kLockLevel_RequiresKey = 7,
	kLockLevel_Barred = 8
};

class TESKey;

// The lock state of one reference: its level code, the key that opens it, its flags and its lock value.
class REFR_LOCK
{
public:
	static LOCK_LEVEL NumericValueToEnum(int iValue);

	uint8_t		ucLevel;	// 0x00
	TESKey*		pKey;		// 0x08
	uint8_t		ucFlags;	// 0x10
	int32_t		iValue;		// 0x14
};

class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData& arCompare) const;

	BSExtraData*	pNext;		// 0x08
	uint16_t		usFlags;	// 0x10
	uint8_t			cEtype;		// 0x12
};

class ExtraLock : public BSExtraData
{
private:
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
	REFR_LOCK*		pLock;		// 0x18
};

// True when the two locks differ: their flags, their key, their level or their lock value.
bool ExtraLock::CompareImpl(const BSExtraData& arCompare) const
{
	REFR_LOCK* pOtherLock = ((const ExtraLock&)arCompare).pLock;
	REFR_LOCK* pThisLock = pLock;
	if (pThisLock->ucFlags != pOtherLock->ucFlags)
		return true;
	if (pThisLock->pKey != pOtherLock->pKey)
		return true;
	LOCK_LEVEL eThisLevel = REFR_LOCK::NumericValueToEnum(pThisLock->ucLevel);
	if (eThisLevel != REFR_LOCK::NumericValueToEnum(pOtherLock->ucLevel))
		return true;
	if (pThisLock->iValue != pOtherLock->iValue)
		return true;
	return false;
}
}   // namespace f4m_1400b8080

// @f4 0x1400b80f0
// ExtraLeveledCreature::ExtraLeveledCreature   extradataobjects.cpp:858
namespace f4m_1400b80f0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The base and template a leveled actor was built from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraLeveledCreature : public BSExtraData {
public:
    ExtraLeveledCreature();
    ~ExtraLeveledCreature();

    void* originalBase;
    uint8_t templates[0x68];
};

// src: modding community (Buffout 4 PDB)
ExtraLeveledCreature::ExtraLeveledCreature() : BSExtraData(0x2d), originalBase(0)
{
    memset(templates, 0, sizeof(templates));
}
}   // namespace f4m_1400b80f0

// @f4 0x1400b8140
// ExtraTeleport::ExtraTeleport   extradataobjects.cpp:869
namespace f4m_1400b8140 {
class ExtraTeleport  // src: RTTI ??_7ExtraTeleport@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraTeleport() {}
    ExtraTeleport() {}
};

ExtraTeleport* ExtraTeleport_ctor(ExtraTeleport* self, uint64_t a)
{
    self->type = 0x2b;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTeleport::ExtraTeleport();
    return self;
}
}   // namespace f4m_1400b8140

// @f4 0x1400b8200
// ExtraTeleport::CompareImpl   extradataobjects.cpp:880
namespace f4m_1400b8200 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool DoorTeleportData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool ExtraTeleport_CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::ExtraTeleport_CompareImpl(const BSExtraData& other) const
{
    return DoorTeleportData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400b8200

// @f4 0x1400b8220
// ExtraTeleportName::CompareImpl   extradataobjects.cpp:888
namespace f4m_1400b8220 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraTeleportName_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraTeleportName_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8220

// @f4 0x1400b8240
// ExtraMapMarker::ExtraMapMarker   extradataobjects.cpp:897
namespace f4m_1400b8240 {
class ExtraMapMarker  // src: RTTI ??_7ExtraMapMarker@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraMapMarker() {}
    ExtraMapMarker() {}
};

ExtraMapMarker* ExtraMapMarker_ctor(ExtraMapMarker* self, uint64_t a)
{
    self->type = 0x2c;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMapMarker::ExtraMapMarker();
    return self;
}
}   // namespace f4m_1400b8240

// @f4 0x1400b8300
// ExtraMapMarker::CompareImpl   extradataobjects.cpp:908
namespace f4m_1400b8300 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool MapMarkerData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool ExtraMapMarker_CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::ExtraMapMarker_CompareImpl(const BSExtraData& other) const
{
    return MapMarkerData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400b8300

// @f4 0x1400b8320
// ExtraAction::ExtraAction   extradataobjects.cpp:917
namespace f4m_1400b8320 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAction : BSExtraData { unsigned char m18; char pad0[7]; void* m20; ExtraAction(); virtual ~ExtraAction(); };
ExtraAction::ExtraAction() : BSExtraData(0xd), m18(1), m20(0) {}
}   // namespace f4m_1400b8320

// @f4 0x1400b8350
// ExtraAction::ExtraAction   extradataobjects.cpp:925
namespace f4m_1400b8350 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraAction : public BSExtraData
{
public:
    ExtraAction(uint8_t action);
    virtual ~ExtraAction();

    uint8_t action;   // 18
    void* actionRef;   // 20
};

ExtraAction::ExtraAction(uint8_t action) : BSExtraData(0xd), action(action), actionRef(0)
{}
}   // namespace f4m_1400b8350

// @f4 0x1400b8380
// ExtraAction::ExtraAction   extradataobjects.cpp:932
namespace f4m_1400b8380 {
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* ExtraAction_ctor(ExtraAction* self, uint64_t a)
{
    self->type = 0xd;
    self->unk18 = 1;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = a;
    return self;
}
}   // namespace f4m_1400b8380

// @f4 0x1400b83b0
// ExtraAction::ExtraAction   extradataobjects.cpp:941
namespace f4m_1400b83b0 {
class ExtraAction  // src: RTTI ??_7ExtraAction@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
    uint64_t unk20;

    virtual ~ExtraAction() {}
    ExtraAction() {}
};

ExtraAction* ExtraAction_ctor_2(ExtraAction* self, uint8_t a, uint64_t b)
{
    self->type = 0xd;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraAction::ExtraAction();
    self->unk20 = b;
    return self;
}
}   // namespace f4m_1400b83b0

// @f4 0x1400b83e0
// ExtraAction::CompareImpl   extradataobjects.cpp:947
namespace f4m_1400b83e0 {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSExtraData.h (slots 00-01 and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& compare) const;

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI (ExtraAction)
class ExtraAction : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint8_t unknown018;   // 18
};

bool ExtraAction::CompareImpl(const BSExtraData& compare) const
{
    return static_cast<const ExtraAction&>(compare).unknown018 != unknown018;
}
}   // namespace f4m_1400b83e0

// @f4 0x1400b8400
// ExtraStartingPosition::ExtraStartingPosition   extradataobjects.cpp:342
namespace f4m_1400b8400 {
class BGSLocation;

struct TESObjectREFR {
    char _pad[0xc0];
    uint32_t vC0;
    uint32_t vC4;
    uint32_t vC8;
    char _pad2[4];
    uint32_t vD0;
    uint32_t vD4;
    uint32_t vD8;
    BGSLocation* GetCurrentLocation() const;
};

struct ExtraStartingPositionBase {
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    ExtraStartingPositionBase() {
        unk12 = 0x0e;
        unk08 = 0;
        unk10 = 0;
    }
};

class ExtraStartingPosition : public ExtraStartingPositionBase {
public:
    uint32_t field18;
    uint32_t field1c;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    void* location;
    ExtraStartingPosition(TESObjectREFR* refr);
    virtual ~ExtraStartingPosition() {}
};

// src: PDB 1.10.155
ExtraStartingPosition::ExtraStartingPosition(TESObjectREFR* refr) {
    field18 = refr->vD0;
    field1c = refr->vD4;
    field20 = refr->vD8;
    field24 = refr->vC0;
    field28 = refr->vC4;
    field2c = refr->vC8;
    location = refr->GetCurrentLocation();
    return;
}
}   // namespace f4m_1400b8400

// @f4 0x1400b8480
// ExtraStartingPosition::CompareImpl   extradataobjects.cpp:357
namespace f4m_1400b8480 {
extern "C" int __cdecl memcmp(const void*, const void*, size_t);

// Position and rotation of the starting placement.
struct Placement_1400b8480
{
    float x, y, z;
    float rx, ry, rz;
};

// ExtraStartingPosition (owner of this virtual, slot 1 = IsNotEqual)
struct StartingPosition_1400b8480
{
    char reserved1[24];
    Placement_1400b8480 pos;
    void* location;
};

bool ExtraStartingPosition_CompareImpl(const StartingPosition_1400b8480& self, const StartingPosition_1400b8480& rhs)
{
    return rhs.location != self.location || memcmp(&self.pos, &rhs.pos, sizeof(self.pos)) != 0;
}
}   // namespace f4m_1400b8480

// @f4 0x1400b84c0
// ExtraOriginalReference::CompareImpl   extradataobjects.cpp:958
namespace f4m_1400b84c0 {
bool ExtraOriginalReference_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b84c0

// @f4 0x1400b84d0
// ExtraOwnership::Load   extradataobjects.cpp:1042
namespace f4m_1400b84d0 {
extern "C" void TESFile_GetChunkData(void* reader, void* buffer, uint32_t size);

// src: reasoned name
void ReadRecordFields(void* record, void* reader)
{
    uint32_t fields[3];
    fields[0] = 0;
    fields[1] = 0;
    reinterpret_cast<uint8_t*>(fields)[8] = 0;

    TESFile_GetChunkData(reader, fields, sizeof(fields));

    uint8_t* destination = static_cast<uint8_t*>(record);
    *reinterpret_cast<uint64_t*>(destination + 0x18) = fields[0];
    *reinterpret_cast<uint32_t*>(destination + 0x20) = fields[1];
    destination[0x24] = reinterpret_cast<const uint8_t*>(fields)[8];
}
}   // namespace f4m_1400b84d0

// @f4 0x1400b8520
// ExtraOwnership::SetOwner   extradataobjects.cpp:972
namespace f4m_1400b8520 {
struct TESObjectREFR;

// src: PDB 1.10.155 (TESForm virtual table layout)
struct TESForm;

struct TESFormVtbl
{
	void* slot0_50[51];
	TESObjectREFR* (*IsReference_2)(TESForm*); // slot 51 -> 0x198
};

// src: PDB 1.10.155
struct TESForm
{
	TESFormVtbl* vtable;
	unsigned char pad0[0xC];
	unsigned int iFormID; // 0x14
};

// src: PDB 1.10.155
struct OWNERSHIP_DATA
{
	TESForm* pOwner;
	unsigned int uiRefOwnerID;
};

// src: PDB 1.10.155
struct ExtraOwnership
{
	unsigned char base[0x18];
	OWNERSHIP_DATA Data; // 0x18
};

// src: PDB 1.10.155 ExtraOwnership::SetOwner
void ExtraOwnership_SetOwner(ExtraOwnership* apThis, TESForm* apOwner)
{
	if (apOwner != nullptr && apOwner->vtable->IsReference_2(apOwner) != nullptr)
	{
		apThis->Data.pOwner = nullptr;
		apThis->Data.uiRefOwnerID = apOwner->iFormID;
	}
	else
	{
		apThis->Data.pOwner = apOwner;
		apThis->Data.uiRefOwnerID = 0;
	}
}
}   // namespace f4m_1400b8520

// @f4 0x1400b8580
// ExtraOwnership::SetOwnerFormID   extradataobjects.cpp:965
namespace f4m_1400b8580 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 uiValue;
	int iCount;
};

void ExtraOwnership_SetOwnerFormID(Object* apThis, unsigned int auiValue)
{
	apThis->iCount = 0;
	apThis->uiValue = auiValue;
}
}   // namespace f4m_1400b8580

// @f4 0x1400b85a0
// ExtraOwnership::CompareImpl   extradataobjects.cpp:994
namespace f4m_1400b85a0 {
struct ExtraCmp85A0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

bool ExtraOwnership_CompareImpl(const ExtraCmp85A0* a, const ExtraCmp85A0* b)
{
    return b->unk18 != a->unk18 || b->unk20 != a->unk20 || b->unk24 != a->unk24;
}
}   // namespace f4m_1400b85a0

// @f4 0x1400b85d0
// ExtraLockList::ExtraLockList   extradataobjects.cpp:1051
namespace f4m_1400b85d0 {
class ExtraLockList  // src: RTTI ??_7ExtraLockList@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLockList() {}
    ExtraLockList() {}
};

ExtraLockList* ExtraLockList_ctor(ExtraLockList* self, uint64_t a)
{
    self->type = 0xa3;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLockList::ExtraLockList();
    return self;
}
}   // namespace f4m_1400b85d0

// @f4 0x1400b8600
// ExtraLockList::CompareImpl   extradataobjects.cpp:1059
namespace f4m_1400b8600 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLockList_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLockList_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8600

// @f4 0x1400b8620
// ExtraGlobal::ExtraGlobal   extradataobjects.cpp:1068
namespace f4m_1400b8620 {
class ExtraGlobal  // src: RTTI ??_7ExtraGlobal@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraGlobal() {}
    ExtraGlobal() {}
};

ExtraGlobal* ExtraGlobal_ctor(ExtraGlobal* self, uint64_t a)
{
    self->type = 0x22;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGlobal::ExtraGlobal();
    return self;
}
}   // namespace f4m_1400b8620

// @f4 0x1400b8650
// ExtraGlobal::CompareImpl   extradataobjects.cpp:1076
namespace f4m_1400b8650 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraGlobal_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraGlobal_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b8650

// @f4 0x1400b8670
// ExtraRank::ExtraRank   extradataobjects.cpp:1083
namespace f4m_1400b8670 {
class ExtraRank  // src: RTTI ??_7ExtraRank@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint32_t unk18;

    virtual ~ExtraRank() {}
    ExtraRank() {}
};

ExtraRank* ExtraRank_ctor(ExtraRank* self, uint32_t a)
{
    self->type = 0x23;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRank::ExtraRank();
    return self;
}
}   // namespace f4m_1400b8670

// @f4 0x1400b86a0
// ExtraRank::CompareImpl   extradataobjects.cpp:1091
namespace f4m_1400b86a0 {
bool ExtraRank_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b86a0

// @f4 0x1400b86b0
// ExtraCount::ExtraCount   extradataobjects.cpp:1097
namespace f4m_1400b86b0 {
class ExtraCount  // src: RTTI ??_7ExtraCount@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;

    virtual ~ExtraCount() {}
    ExtraCount() {}
};

ExtraCount* ExtraCount_ctor(ExtraCount* self, uint16_t a)
{
    self->type = 0x24;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCount::ExtraCount();
    return self;
}
}   // namespace f4m_1400b86b0

// @f4 0x1400b86e0
// ExtraCount::CompareImpl   extradataobjects.cpp:1105
namespace f4m_1400b86e0 {
// Compares this extra data with another of the same type: true when they differ.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSExtraData.h (slots 00-01 and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& compare) const;

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI (ExtraCount)
class ExtraCount : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    uint16_t count;   // 18 (our word)
};

bool ExtraCount::CompareImpl(const BSExtraData& compare) const
{
    return static_cast<const ExtraCount&>(compare).count != count;
}
}   // namespace f4m_1400b86e0

// @f4 0x1400b8700
// ExtraGhost::ExtraGhost   extradataobjects.cpp:1205
namespace f4m_1400b8700 {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* ExtraGhost_ctor(ExtraGhost* self)
{
    self->type = 0x1f;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace f4m_1400b8700

// @f4 0x1400b8730
// ExtraGhost::ExtraGhost   extradataobjects.cpp:1210
namespace f4m_1400b8730 {
class ExtraGhost  // src: RTTI ??_7ExtraGhost@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    uint8_t unk18;

    virtual ~ExtraGhost() {}
    ExtraGhost() {}
};

ExtraGhost* ExtraGhost_ctor_2(ExtraGhost* self, uint8_t a)
{
    self->type = 0x1f;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraGhost::ExtraGhost();
    return self;
}
}   // namespace f4m_1400b8730

// @f4 0x1400b8760
// ExtraShouldWear::ExtraShouldWear   extradataobjects.cpp:1216
namespace f4m_1400b8760 {
class ExtraShouldWear  // src: RTTI ??_7ExtraShouldWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraShouldWear() {}
    ExtraShouldWear() {}
};

ExtraShouldWear* ExtraShouldWear_ctor(ExtraShouldWear* self)
{
    self->type = 0x96;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraShouldWear::ExtraShouldWear();
    return self;
}
}   // namespace f4m_1400b8760

// @f4 0x1400b8790
// ExtraShouldWear::~ExtraShouldWear   extradataobjects.cpp:1220
namespace f4m_1400b8790 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400b8790(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8790

// @f4 0x1400b87b0
// ExtraCannotWear::ExtraCannotWear   extradataobjects.cpp:1225
namespace f4m_1400b87b0 {
class ExtraCannotWear  // src: RTTI ??_7ExtraCannotWear@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;

    virtual ~ExtraCannotWear() {}
    ExtraCannotWear() {}
};

ExtraCannotWear* ExtraCannotWear_ctor(ExtraCannotWear* self)
{
    self->type = 0x3d;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCannotWear::ExtraCannotWear();
    return self;
}
}   // namespace f4m_1400b87b0

// @f4 0x1400b87e0
// ExtraHealth::ExtraHealth   extradataobjects.cpp:1140
namespace f4m_1400b87e0 {
// src: RTTI (class ExtraHealth, type descriptor ??_R0?AVExtraHealth@@@8); method name reasoned from the class.
// Vtable of ExtraHealth, bound by address.
extern char DAT_142c521e8[];

struct ExtraHealth {
    void*    vtable;     // 0x00
    uint64_t unk08;      // 0x08
    uint16_t unk10;      // 0x10
    uint8_t  typeTag;    // 0x12
    uint8_t  unk13;      // 0x13
    uint32_t unk14;      // 0x14
    float    health;     // 0x18

    ExtraHealth* Init(float value);
};

ExtraHealth* ExtraHealth::Init(float value) {
    this->health = value;
    this->typeTag = 0x25;
    this->unk08 = 0;
    this->unk10 = 0;
    this->vtable = DAT_142c521e8;
    return this;
}
}   // namespace f4m_1400b87e0

// @f4 0x1400b8830
// ExtraTimeLeft::ExtraTimeLeft   extradataobjects.cpp:1154
namespace f4m_1400b8830 {
class ExtraTimeLeft  // src: RTTI ??_7ExtraTimeLeft@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t unk13;
    uint32_t unk14;
    float unk18;

    virtual ~ExtraTimeLeft() {}
    ExtraTimeLeft() {}
};

ExtraTimeLeft* ExtraTimeLeft_ctor(ExtraTimeLeft* self, float a)
{
    self->unk18 = a;
    self->type = 0x27;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTimeLeft::ExtraTimeLeft();
    return self;
}
}   // namespace f4m_1400b8830

// @f4 0x1400b8880
// ExtraCharge::ExtraCharge   extradataobjects.cpp:1169
namespace f4m_1400b8880 {
struct ExtraCharge {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    float unk18;

    ExtraCharge() {}
};

ExtraCharge* ExtraCharge_ctor(ExtraCharge* self, float f) {
    self->unk18 = f;
    self->type12 = 0x28;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCharge::ExtraCharge();
    return self;
}
}   // namespace f4m_1400b8880

// @f4 0x1400b88d0
// ExtraSoul::ExtraSoul   extradataobjects.cpp:1183
namespace f4m_1400b88d0 {
struct ExtraSoul {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSoul() {}
};

ExtraSoul* ExtraSoul_ctor(ExtraSoul* self, uint8_t v) {
    self->type12 = 0x9c;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSoul::ExtraSoul();
    return self;
}
}   // namespace f4m_1400b88d0

// @f4 0x1400b8900
// ExtraSoul::CompareImpl   extradataobjects.cpp:1191
namespace f4m_1400b8900 {
// The object whose byte at +0x18 is compared.  src: reasoned name
struct TaggedA {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// The other object whose byte at +0x18 is compared.  src: reasoned name
struct TaggedB {
    char pad00[0x18];
    uint8_t m_ucTag;   // +0x18
};

// Reports whether the two tags differ.  src: reasoned name
bool ExtraSoul_CompareImpl(TaggedA* pLeft, TaggedB* pRight)
{
    return pRight->m_ucTag != pLeft->m_ucTag;
}
}   // namespace f4m_1400b8900

// @f4 0x1400b8940
// ExtraFavorite::CompareImpl   extradataobjects.cpp:1233
namespace f4m_1400b8940 {
struct Record_1400b8940
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer(const Record_1400b8940* left, const Record_1400b8940* right)
{
    return right->value != left->value;
}
}   // namespace f4m_1400b8940

// @f4 0x1400b8960
// ExtraSeed::ExtraSeed   extradataobjects.cpp:1240
namespace f4m_1400b8960 {
struct ExtraSeed {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint8_t unk18;

    ExtraSeed() {}
};

ExtraSeed* ExtraSeed_ctor(ExtraSeed* self, uint8_t v) {
    self->type12 = 0x30;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraSeed::ExtraSeed();
    return self;
}
}   // namespace f4m_1400b8960

// @f4 0x1400b8990
// ExtraSeed::CompareImpl   extradataobjects.cpp:1248
namespace f4m_1400b8990 {
struct Record_1400b8990
{
    unsigned __int64 field00, field08, field10;
    unsigned char value;
};

// src: reasoned - compares the records' byte values for inequality.
bool RecordBytesDiffer_1400b8990(const Record_1400b8990* left, const Record_1400b8990* right)
{
    return right->value != left->value;
}
}   // namespace f4m_1400b8990

// @f4 0x1400b89b0
// ExtraPackageStartLocation::ExtraPackageStartLocation   extradataobjects.cpp:1252
namespace f4m_1400b89b0 {
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* ExtraPackageStartLocation_ctor(ExtraPackageStartLocation* self) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    return self;
}
}   // namespace f4m_1400b89b0

// @f4 0x1400b89e0
// ExtraPackageStartLocation::ExtraPackageStartLocation   extradataobjects.cpp:1259
namespace f4m_1400b89e0 {
struct ExtraPackageStartLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;

    ExtraPackageStartLocation() {}
};

ExtraPackageStartLocation* ExtraPackageStartLocation_ctor_2(ExtraPackageStartLocation* self, void* a2, void* a3, uint32_t* a4, float a5) {
    self->type12 = 0x18;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPackageStartLocation::ExtraPackageStartLocation();
    self->unk18 = a2 ? a2 : a3;
    self->unk20 = a4[0];
    self->unk24 = a4[1];
    self->unk28 = a4[2];
    self->unk2c = a5;
    return self;
}
}   // namespace f4m_1400b89e0

// @f4 0x1400b8a30
// ExtraPackageStartLocation::CompareImpl   extradataobjects.cpp:1273
namespace f4m_1400b8a30 {
class TESForm;

// Where a package starts: a location form, a position and an angle.
struct PackageStartLocation {
    TESForm* location;
    NiPoint3 position;
    float angle;
};

// Extra data holding where a package starts.  src: RTTI
class ExtraPackageStartLocation {
public:
    bool ExtraPackageStartLocation_CompareImpl(const ExtraPackageStartLocation& other) const;

    void* vtable;
    void* next;
    uint64_t unk10;
    PackageStartLocation start;
};

// True when the two extras hold a different start location.
bool ExtraPackageStartLocation::ExtraPackageStartLocation_CompareImpl(const ExtraPackageStartLocation& other) const {
    return memcmp(&start, &other.start, sizeof(start)) != 0;
}
}   // namespace f4m_1400b8a30

// @f4 0x1400b8a60
// ExtraReferenceHandles::CompareImpl   extradataobjects.cpp:1281
namespace f4m_1400b8a60 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class ExtraReferenceHandles : public BSExtraData
{
public:
    bool ExtraReferenceHandles_CompareImpl(const BSExtraData& other) const;
private:
    uint32_t originalRef;
    uint32_t containerRef;
};

bool ExtraReferenceHandles::ExtraReferenceHandles_CompareImpl(const BSExtraData& other) const
{
    const ExtraReferenceHandles& handles = static_cast<const ExtraReferenceHandles&>(other);
    return handles.originalRef != originalRef || handles.containerRef != containerRef;
}
}   // namespace f4m_1400b8a60

// @f4 0x1400b8a80
// ExtraMasterFileCell::ExtraMasterFileCell   extradataobjects.cpp:1315
namespace f4m_1400b8a80 {
struct ExtraMasterFileCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterFileCell() {}
};

ExtraMasterFileCell* ExtraMasterFileCell_ctor(ExtraMasterFileCell* self, uint64_t v) {
    self->type12 = 0x33;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterFileCell::ExtraMasterFileCell();
    return self;
}
}   // namespace f4m_1400b8a80

// @f4 0x1400b8ab0
// ExtraLocation::ExtraLocation   extradataobjects.cpp:1295
namespace f4m_1400b8ab0 {
struct ExtraLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraLocation() {}
};

ExtraLocation* ExtraLocation_ctor(ExtraLocation* self, uint64_t v) {
    self->type12 = 0x89;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLocation::ExtraLocation();
    return self;
}
}   // namespace f4m_1400b8ab0

// @f4 0x1400b8ae0
// ExtraLocation::CompareImpl   extradataobjects.cpp:1302
namespace f4m_1400b8ae0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSLocation;

class ExtraLocation : public BSExtraData
{
public:
    bool ExtraLocation_CompareImpl(const BSExtraData& other) const;
private:
    BGSLocation* location;
};

bool ExtraLocation::ExtraLocation_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraLocation&>(other).location != location;
}
}   // namespace f4m_1400b8ae0

// @f4 0x1400b8b00
// ExtraMasterLocation::ExtraMasterLocation   extradataobjects.cpp:1309
namespace f4m_1400b8b00 {
struct ExtraMasterLocation {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraMasterLocation() {}
};

ExtraMasterLocation* ExtraMasterLocation_ctor(ExtraMasterLocation* self, uint64_t v) {
    self->type12 = 0x8a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraMasterLocation::ExtraMasterLocation();
    return self;
}
}   // namespace f4m_1400b8b00

// @f4 0x1400b8b30
// ExtraPackage::ExtraPackage   extradataobjects.cpp:1320
namespace f4m_1400b8b30 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct ExtraPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint16_t unk28;
    uint8_t unk2a;

    ExtraPackage() {}
};

ExtraPackage* ExtraPackage_ctor(ExtraPackage* self) {
    self->type12 = 0x19;
    self->ExtraPackage::ExtraPackage();
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0xffffffff;
    self->unk24 = BSUntypedPointerHandle_hNull;
    self->unk28 = 0;
    self->unk2a = 0;
    return self;
}
}   // namespace f4m_1400b8b30

// @f4 0x1400b8b70
// ExtraPackage::ExtraPackage   extradataobjects.cpp:1326
namespace f4m_1400b8b70 {
// A package attached to a reference as extra data.  The class names, the extra-data type value
// (0x19) and the base vtable come from the executable's RTTI and vtables.  src: RTTI
class TESPackage;

class BSExtraData
{
public:
    BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 0x08
    uint16_t unk10;      // 0x10
    uint8_t type;        // 0x12
};

// The four-byte tag an ExtraPackage carries; a package that receives no tag starts with a zeroed one.
class PackageTag
{
public:
    PackageTag() : value(0) {}

    int32_t value;
};

class ExtraPackage : public BSExtraData
{
public:
    ExtraPackage(TESPackage* package, int32_t value, const PackageTag* tag, bool flagA, bool flagB, bool flagC);

    TESPackage* m_package;   // 0x18
    int32_t m_value;         // 0x20
    PackageTag m_tag;        // 0x24
    bool m_flagA;            // 0x28
    bool m_flagB;            // 0x29
    bool m_flagC;            // 0x2a
};

ExtraPackage::ExtraPackage(TESPackage* package, int32_t value, const PackageTag* tag, bool flagA, bool flagB, bool flagC)
    : BSExtraData(0x19)
{
    m_package = package;
    m_value = value;
    m_tag = *tag;
    m_flagA = flagA;
    m_flagB = flagB;
    m_flagC = flagC;
}
}   // namespace f4m_1400b8b70

// @f4 0x1400b8bc0
// ExtraTresPassPackage::ExtraTresPassPackage   extradataobjects.cpp:1336
namespace f4m_1400b8bc0 {
struct ExtraTresPassPackage {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraTresPassPackage() {}
};

ExtraTresPassPackage* ExtraTresPassPackage_ctor(ExtraTresPassPackage* self, uint64_t v) {
    self->type12 = 0x1a;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraTresPassPackage::ExtraTresPassPackage();
    return self;
}
}   // namespace f4m_1400b8bc0

// @f4 0x1400b8bf0
// ExtraTresPassPackage::~ExtraTresPassPackage   extradataobjects.cpp:1341
namespace f4m_1400b8bf0 {
struct TrespassPackage
{
    virtual ~TrespassPackage();
};

struct ExtraTrespassPackage
{
    const void* const* vtable;
    ExtraTrespassPackage* next;
    uint8_t type;
    uint32_t flags;
    TrespassPackage* package;
};

extern const void* DAT_142c522e8;
extern const void* DAT_142c4bdf0;

void TESPackage_SetIsCreated(TrespassPackage* package, bool terminate);

void ExtraTresPassPackage_dtor(ExtraTrespassPackage* extra)
{
    extra->vtable = &DAT_142c522e8;
    if (extra->package)
    {
        TESPackage_SetIsCreated(extra->package, true);
        delete extra->package;
    }
    extra->vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400b8bf0

// @f4 0x1400b8c40
// ExtraPlayerCrimeList::ExtraPlayerCrimeList   extradataobjects.cpp:1352
namespace f4m_1400b8c40 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c53330[];
void MemoryManager_UpdateInitState(void*, void*);

Object* ExtraPlayerCrimeList_ctor(Object* apThis)
{
	apThis->u12 = 0x34;
	apThis->pVtable = DAT_142c53330;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400b8c40

// @f4 0x1400b8cd0
// ExtraPlayerCrimeList::~ExtraPlayerCrimeList   extradataobjects.cpp:1363
namespace f4m_1400b8cd0 {
struct MemoryManager;
struct CrimeList;

struct ExtraPlayerCrimeList
{
    const void* vtable;
    void* nextExtra;
    uint8_t extraType;
    uint32_t flags;
    CrimeList* crimes;
};

extern const void* DAT_142c53330[];
extern const void* DAT_142c4bdf0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_dtor(CrimeList* list);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void ExtraPlayerCrimeList_dtor(ExtraPlayerCrimeList* extra)
{
    extra->vtable = DAT_142c53330;
    CrimeList* crimes = extra->crimes;
    if (crimes)
    {
        BSSimpleList_dtor(crimes);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, crimes, false);
    }
    extra->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8cd0

// @f4 0x1400b8d60
// ExtraPlayerCrimeList::ExtraPlayerCrimeList   extradataobjects.cpp:1357
namespace f4m_1400b8d60 {
struct Crime;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCrimeNode(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct CrimeNode
{
    Crime* crime;
    CrimeNode* next;

    CrimeNode(Crime* value = nullptr) : crime(value), next(nullptr) {}

};

extern const void* DAT_142c53330[];

struct ExtraPlayerCrimeList
{
    const void** vtable;
    ExtraPlayerCrimeList* next;
    uint16_t flags;
    uint8_t type;
    CrimeNode* crimes;
};

ExtraPlayerCrimeList* ExtraPlayerCrimeList_ctor_2(ExtraPlayerCrimeList* extra, Crime* crime)
{
    extra->type = 0x34;
    extra->vtable = DAT_142c53330;
    extra->next = nullptr;
    extra->flags = 0;

    void* storage = AllocateCrimeNode(sizeof(CrimeNode));
    extra->crimes = storage ? new (storage) CrimeNode : nullptr;
    if (crime)
    {
        CrimeNode* head = extra->crimes;
        if (head->crime)
        {
            void* followingStorage = AllocateCrimeNode(sizeof(CrimeNode));
            CrimeNode* following = followingStorage ? new (followingStorage) CrimeNode(head->crime) : nullptr;
            following->next = head->next;
            head->next = following;
        }
        head->crime = crime;
    }
    return extra;
}
}   // namespace f4m_1400b8d60

// @f4 0x1400b8e60
// ExtraLeveledItem::ExtraLeveledItem   extradataobjects.cpp:1369
namespace f4m_1400b8e60 {
struct ExtraLeveledItem {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint32_t unk18;

    ExtraLeveledItem() {}
};

ExtraLeveledItem* ExtraLeveledItem_ctor(ExtraLeveledItem* self, uint32_t v) {
    self->type12 = 0x2e;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLeveledItem::ExtraLeveledItem();
    return self;
}
}   // namespace f4m_1400b8e60

// @f4 0x1400b8e90
// ExtraOutfitItem::ExtraOutfitItem   extradataobjects.cpp:1374
namespace f4m_1400b8e90 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The outfit item an actor wears.  src: RTTI
class ExtraOutfitItem : public BSExtraData {
public:
    ExtraOutfitItem(uint32_t item);
    virtual ~ExtraOutfitItem();

    uint32_t item;
};

ExtraOutfitItem::ExtraOutfitItem(uint32_t item) : BSExtraData(0x8E), item(item)
{
}
}   // namespace f4m_1400b8e90

// @f4 0x1400b8ec0
// ExtraPersistentCell::ExtraPersistentCell   extradataobjects.cpp:1379
namespace f4m_1400b8ec0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPersistentCell : BSExtraData { void* m18; ExtraPersistentCell(); virtual ~ExtraPersistentCell(); };
ExtraPersistentCell::ExtraPersistentCell() : BSExtraData(0xb), m18(0) {}
}   // namespace f4m_1400b8ec0

// @f4 0x1400b8ef0
// ExtraPersistentCell::ExtraPersistentCell   extradataobjects.cpp:1385
namespace f4m_1400b8ef0 {
struct ExtraPersistentCell {
    virtual void vf();
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t pad13[5];
    uint64_t unk18;

    ExtraPersistentCell() {}
};

ExtraPersistentCell* ExtraPersistentCell_ctor(ExtraPersistentCell* self, uint64_t v) {
    self->type12 = 0xb;
    self->unk18 = v;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraPersistentCell::ExtraPersistentCell();
    return self;
}
}   // namespace f4m_1400b8ef0

// @f4 0x1400b8f20
// ExtraPersistentCell::~ExtraPersistentCell   extradataobjects.cpp:1399
namespace f4m_1400b8f20 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400b8f20(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400b8f20

// @f4 0x1400b8f40
// ExtraRagDollData::ExtraRagDollData   extradataobjects.cpp:1404
namespace f4m_1400b8f40 {
// src: RTTI ??_7ExtraRagDollData@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRagDollData : public BSExtraData {
public:
    uint64_t unk18;
    ExtraRagDollData() : BSExtraData(0) { unk18 = 0; }
};

ExtraRagDollData* ExtraRagDollData_ctor(ExtraRagDollData* self) {
    self->type12 = 0x14;
    self->ExtraRagDollData::ExtraRagDollData();
    return self;
}
}   // namespace f4m_1400b8f40

// @f4 0x1400b9000
// ExtraRagDollData::CompareImpl   extradataobjects.cpp:1418
namespace f4m_1400b9000 {
extern "C" bool RagDollData_Compare(const void* left, const void* right);

// src: reasoned name
bool CompareOptionalEntries(const void* const* left, const void* const* right)
{
    const void* leftEntry = left[3];
    if (!leftEntry) {
        if (right[3] != leftEntry) {
            return true;
        }
    } else if (RagDollData_Compare(leftEntry, right[3])) {
        return true;
    }

    return false;
}
}   // namespace f4m_1400b9000

// @f4 0x1400b9040
// ExtraEncounterZone::ExtraEncounterZone   extradataobjects.cpp:1437
namespace f4m_1400b9040 {
// ExtraEncounterZone's constructor: an empty extra-data entry of type 0x70 with no zone set.
// src: RTTI (??_7ExtraEncounterZone@@6B@)

class BGSEncounterZone;

class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();

    BGSEncounterZone* zone;
};

ExtraEncounterZone::ExtraEncounterZone() : BSExtraData(0x70), zone(0)
{
}
}   // namespace f4m_1400b9040

// @f4 0x1400b9070
// ExtraEncounterZone::CompareImpl   extradataobjects.cpp:1445
namespace f4m_1400b9070 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraEncounterZone_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraEncounterZone_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9070

// @f4 0x1400b9090
// MarkerUsedData::MarkerUsedData   extradataobjects.cpp:1457
namespace f4m_1400b9090 {
// src: PC_PDB_2019 0x1400b9090 (declaration types; members are read and written at byte offsets)

// BSPointerHandle<Actor>: a 32-bit handle into the object handle table.
struct ActorHandle_1400b9090
{
    ActorHandle_1400b9090(const ActorHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

// BSPointerHandle<TESObjectREFR>: built from an actor handle.
struct RefHandle_1400b9090
{
    RefHandle_1400b9090(const RefHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}
    RefHandle_1400b9090(const ActorHandle_1400b9090& a_rhs) : handle(a_rhs.handle) {}

    uint32_t handle;
};

extern float AITimer_fTimer;
extern const RefHandle_1400b9090 BSUntypedPointerHandle_hNull;

// A game-time stamp: unset until started.
struct Timer_1400b9090
{
    Timer_1400b9090() : value(-3.402823466e+38F) {}
    void Start(float a_delay) { value = AITimer_fTimer + a_delay; }

    float value;
};

struct Actor_1400b9090
{
    ActorHandle_1400b9090 Actor_GetActorHandle();
};

// MarkerUsedData(unsigned int, Actor*, float)
struct MarkerUsedData_ctor
{
    RefHandle_1400b9090 actor;
    uint32_t marker;
    Timer_1400b9090 time;

    MarkerUsedData_ctor(uint32_t a_marker, Actor_1400b9090* a_actor, float a_delay);
};

MarkerUsedData_ctor::MarkerUsedData_ctor(uint32_t a_marker, Actor_1400b9090* a_actor, float a_delay)
    : actor(a_actor ? a_actor->Actor_GetActorHandle() : BSUntypedPointerHandle_hNull), marker(a_marker)
{
    time.Start(a_delay);
}
}   // namespace f4m_1400b9090

// @f4 0x1400b9160
// ExtraUsedMarkers::HasUsedMarker   extradataobjects.cpp:1469
namespace f4m_1400b9160 {
struct Record_1400b9160
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned int value;
};

unsigned int ExtraUsedMarkers_HasUsedMarker(const Record_1400b9160* record)
{
    return record->value > 0u;
}
}   // namespace f4m_1400b9160

// @f4 0x1400b9170
// ExtraUsedMarkers::GetMarkerUsed   extradataobjects.cpp:1477
namespace f4m_1400b9170 {
// src: PC_PDB_2019 0x1400b9170
class Actor;
template<unsigned IndexBits, unsigned FlagBits>
class BSUntypedPointerHandle {
    unsigned iBits;
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class AITimeStamp {
    float fTimeStamp;
};
struct MarkerUsedData {
    BSPointerHandle<Actor> hActorinMarker;
    unsigned uiMarkerId;
    AITimeStamp Expiration;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
private:
    const T* pCurrent;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(empty() ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(empty() ? 0 : GetData() + size); }
};

class ExtraUsedMarkers : public BSExtraData {
public:
    bool GetMarkerUsed(unsigned int auiMarkerIndex) const;
    BSTArray<MarkerUsedData> UsedMarkerArray;
};

bool ExtraUsedMarkers::GetMarkerUsed(unsigned int auiMarkerIndex) const
{
    for (const MarkerUsedData& marker : UsedMarkerArray) {
        if (auiMarkerIndex == marker.uiMarkerId)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b9170

// @f4 0x1400b9400
// ExtraReservedMarkers::GetMarkerReserved   extradataobjects.cpp:1553
namespace f4m_1400b9400 {
struct MarkerUsedData_1400b9400
{
    uint32_t unk00;
    uint32_t markerIndex;
    float unk08;
};

struct ReservedMarkerArray_1400b9400
{
    MarkerUsedData_1400b9400* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class BSExtraData_1400b9400
{
public:
    virtual ~BSExtraData_1400b9400() {}
};

class ExtraReservedMarkers : public BSExtraData_1400b9400
{
public:
    bool GetMarkerReserved(unsigned int auiMarkerIndex) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    ReservedMarkerArray_1400b9400 ReservedMarkerArray;
};

extern float AITimer_fTimer;
bool ExtraReservedMarkers::GetMarkerReserved(unsigned int auiMarkerIndex) const
{
    bool result = false;
    unsigned int index = 0;
    unsigned int count = ReservedMarkerArray.size;
    if (count != 0)
    {
        const MarkerUsedData_1400b9400* marker = ReservedMarkerArray.data;
        do
        {
            if (auiMarkerIndex == marker->markerIndex)
            {
                if (marker->unk08 - AITimer_fTimer > 0.0f)
                    result = true;
                break;
            }
            ++index;
            ++marker;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1400b9400

// @f4 0x1400b96a0
// ExtraReservedMarkers::GetMarkerReserver   extradataobjects.cpp:1573
namespace f4m_1400b96a0 {
// A handle to a reference: a 21-bit table index, a 5-bit age and a live bit.
struct ReferenceHandle
{
    ReferenceHandle() : value(0) {}

    uint32_t value;
};

struct HandleTarget
{
    void* vtable;
    uint32_t referenceAndIndex;     // 0x08: the owning table index is stored in bits 11 and up
};

struct HandleTableEntry
{
    uint32_t state;
    HandleTarget* object;           // 0x08
};

extern HandleTableEntry BSPointerHandleManager_HandleEntries[];
extern float AITimer_fTimer;         // the current game time

// True when the handle still names a live object in the handle table.
inline bool IsLiveHandle(const ReferenceHandle& handle)
{
    uint32_t index = handle.value & 0x1fffff;
    const HandleTableEntry& entry = BSPointerHandleManager_HandleEntries[index];
    if ((entry.state & 0x04000000) && ((handle.value ^ entry.state) & 0x03e00000) == 0)
        return (entry.object->referenceAndIndex >> 11) == index;
    return false;
}

// A reference remembered under a key until a given time.
struct TimedReference
{
    ReferenceHandle handle;
    uint32_t key;                   // 0x04
    float expiresAt;                // 0x08
};

struct TimedReferenceList
{
    ReferenceHandle ExtraReservedMarkers_GetMarkerReserver(uint32_t key) const;

    char pad00[0x18];
    TimedReference* entries;        // 0x18
    uint32_t capacity;              // 0x20
    uint32_t allocatorState;        // 0x24
    uint32_t count;                 // 0x28
};

// Returns the reference stored under key if it has not expired and is still live, otherwise an empty handle.
ReferenceHandle TimedReferenceList::ExtraReservedMarkers_GetMarkerReserver(uint32_t key) const
{
    ReferenceHandle result;
    for (uint32_t i = 0; i < count; ++i)
    {
        const TimedReference& entry = entries[i];
        if (key == entry.key)
        {
            if (entry.expiresAt - AITimer_fTimer > 0.0f && IsLiveHandle(entry.handle))
                result = entry.handle;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400b96a0

// @f4 0x1400b9740
// ExtraRunOncePacks::ExtraRunOncePacks   extradataobjects.cpp:1627
namespace f4m_1400b9740 {
extern const unsigned char DAT_142c533f0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(char* buffer, unsigned* initFence);
void* MemoryManager_Allocate(char* buffer, unsigned size, unsigned align, bool alignFromTop);

struct BSExtraDataVtbl;

struct BSExtraData
{
    BSExtraDataVtbl* __vftable;
    BSExtraData* pNext;
    unsigned __int16 usFlags;
    unsigned __int8 cEtype;
};

struct RunOncePackList
{
    void* m_item;
    RunOncePackList* m_pkNext;
};

struct ExtraRunOncePacks : BSExtraData
{
    RunOncePackList* pPackageList;
};

// ExtraRunOncePacks::ExtraRunOncePacks  // src: PDB 1.10.155
ExtraRunOncePacks* ExtraRunOncePacks_ctor(ExtraRunOncePacks* inst)
{
    inst->cEtype = 27;
    inst->__vftable = (BSExtraDataVtbl*)DAT_142c533f0;
    inst->pNext = 0;
    inst->usFlags = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);

    RunOncePackList* list = (RunOncePackList*)MemoryManager_Allocate((char*)DAT_1438cc980, 16u, 0, false);
    if (list != 0)
    {
        list->m_item = 0;
        list->m_pkNext = 0;
        inst->pPackageList = list;
    }
    else
    {
        inst->pPackageList = 0;
    }
    return inst;
}
}   // namespace f4m_1400b9740

// @f4 0x1400b97d0
// ExtraRunOncePacks::~ExtraRunOncePacks   extradataobjects.cpp:1632
namespace f4m_1400b97d0 {
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c533f0[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void BSSimpleList_dtor_2(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 ExtraRunOncePacks_dtor(__int64 obj)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    ptr = *(__int64*)((char*)obj + 0x18);
    *(__int64*)obj = (__int64)DAT_142c533f0;
    if (ptr != 0) {
        again:
        value = *(__int64*)ptr;
        if (value != 0) {
            if (*(int*)DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            MemoryManager_Deallocate((__int64)DAT_1438cc980, value, 0);
            ptr = *(__int64*)((char*)ptr + 8);
            if (ptr != 0) goto again;
        }
        ptr2 = *(__int64*)((char*)obj + 0x18);
        if (*(__int64*)((char*)ptr2 + 8) != 0) {
            do {
                ptr3 = *(__int64*)((char*)ptr2 + 8);
                value2 = *(__int64*)((char*)ptr3 + 8);
                *(__int64*)((char*)ptr3 + 8) = 0;
                value3 = *(__int64*)((char*)ptr2 + 8);
                if (value3 != 0) {
                    BSSimpleList_dtor_2(value3);
                    if (*(int*)DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                    }
                    MemoryManager_Deallocate((__int64)DAT_1438cc980, value3, 0);
                }
                *(__int64*)((char*)ptr2 + 8) = value2;
            } while (value2 != 0);
        }
        *(__int64*)ptr2 = 0;
        value4 = *(__int64*)((char*)obj + 0x18);
        if (value4 != 0) {
            BSSimpleList_dtor_2(value4);
            if (*(int*)DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
            }
            MemoryManager_Deallocate((__int64)DAT_1438cc980, value4, 0);
        }
        *(__int64*)obj = (__int64)DAT_142c4bdf0;
        return (__int64)DAT_142c4bdf0;
    }
    *(__int64*)obj = (__int64)DAT_142c4bdf0;
    return (__int64)DAT_142c4bdf0;
}
}   // namespace f4m_1400b97d0

// @f4 0x1400b9a80
// ExtraDistantData::ExtraDistantData   extradataobjects.cpp:1683
namespace f4m_1400b9a80 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// Distant (LOD) data of a reference.  src: RTTI
class ExtraDistantData : public BSExtraData {
public:
    ExtraDistantData();
    virtual ~ExtraDistantData();

    struct Values {
        Values() : unk00(nullptr), unk08(0.97f) {}

        void* unk00;
        float unk08;
    } values;
};

ExtraDistantData::ExtraDistantData() : BSExtraData(0x13)
{
}
}   // namespace f4m_1400b9a80

// @f4 0x1400b9ab0
// ExtraDistantData::ExtraDistantData   extradataobjects.cpp:1688
namespace f4m_1400b9ab0 {
// src: RTTI ??_7ExtraDistantData@@6B@
class ExtraDistantData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    uint8_t unk13;
    uint8_t unk14, unk15, unk16, unk17;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    virtual ~ExtraDistantData() {}
    ExtraDistantData() {}
};

struct Args { uint32_t a, b, c; };

ExtraDistantData* ExtraDistantData_ctor(ExtraDistantData* self, Args* arg) {
    self->type12 = 0x13;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraDistantData::ExtraDistantData();
    self->unk18 = arg->a;
    self->unk1c = arg->b;
    self->unk20 = arg->c;
    return self;
}
}   // namespace f4m_1400b9ab0

// @f4 0x1400b9af0
// ExtraDistantData::UpdateFromLand   extradataobjects.cpp:1695
namespace f4m_1400b9af0 {
struct NavigationQuery;
struct NavigationMesh;

struct Position
{
    float x;
    float y;
    float z;
};

struct ExtraData
{
    void* vtable;
    ExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

struct ExtraPlacement : ExtraData
{
    Position position;
};

bool TESObjectLAND_IsLoaded(const NavigationMesh* mesh);
bool TESObjectLAND_GetLandNormal(NavigationMesh* mesh, const NavigationQuery& query, Position* position,
                   Position* alternatePosition);

void ExtraDistantData_UpdateFromLand(ExtraPlacement* placement, NavigationMesh* mesh, const NavigationQuery& query)
{
    if (mesh && TESObjectLAND_IsLoaded(mesh))
    {
        Position position;
        Position alternatePosition;
        if (TESObjectLAND_GetLandNormal(mesh, query, &position, &alternatePosition))
        {
            placement->position.x = position.x;
            placement->position.y = position.y;
            placement->position.z = position.z;
        }
    }
}
}   // namespace f4m_1400b9af0

// @f4 0x1400b9b70
// ExtraEnableStateParent::ExtraEnableStateParent   extradataobjects.cpp:1706
namespace f4m_1400b9b70 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraEnableStateParent : public BSExtraData
{
public:
    ExtraEnableStateParent();
    virtual ~ExtraEnableStateParent();

    bool flag;   // 18
    Field<uint32_t> value;   // 1c
};

ExtraEnableStateParent::ExtraEnableStateParent() : BSExtraData(0x36)
{
    flag = false;
}
}   // namespace f4m_1400b9b70

// @f4 0x1400b9ba0
// ExtraEnableStateParent::CompareImpl   extradataobjects.cpp:1713
namespace f4m_1400b9ba0 {
struct Obj {
    uint64_t u00, u08, u10;
    uint8_t f18;
    uint8_t u19, u1a, u1b;
    uint32_t f1c;
};

bool ExtraEnableStateParent_CompareImpl(Obj* a, Obj* b) {
    return (b->f1c != a->f1c) || (b->f18 != a->f18);
}
}   // namespace f4m_1400b9ba0

// @f4 0x1400b9bc0
// ExtraEnableStateChildren::ExtraEnableStateChildren   extradataobjects.cpp:1721
namespace f4m_1400b9bc0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEnableStateChildren : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraEnableStateChildren(); virtual ~ExtraEnableStateChildren(); };
ExtraEnableStateChildren::ExtraEnableStateChildren() : BSExtraData(0x37), m18(0), m20(0) {}
}   // namespace f4m_1400b9bc0

// @f4 0x1400b9bf0
// ExtraEnableStateChildren::~ExtraEnableStateChildren   extradataobjects.cpp:1727
namespace f4m_1400b9bf0 {
class MemoryManager {
public:
    void Deallocate(void* ptr, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*) throw();

struct List;
void BSSimpleList_dtor_3(List* list) throw();

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

struct List {
    int count;
    List* head;

    __forceinline void Clear() {
        while (head != nullptr)
        {
            List* next = head->head;
            head->head = nullptr;
            delete head;
            head = next;
        }
        count = 0;
    }

    ~List() {
        BSSimpleList_dtor_3(this);
    }

    void operator delete(void* ptr) {
        FreeMemory(ptr);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint64_t a;
    uint64_t b;
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ~ExtraEnableStateChildren();
    List list;
};

ExtraEnableStateChildren::~ExtraEnableStateChildren()
{
    list.Clear();
}
}   // namespace f4m_1400b9bf0

// @f4 0x1400b9cb0
// ExtraAttachRef::CompareImpl   extradataobjects.cpp:1735
namespace f4m_1400b9cb0 {
bool ExtraAttachRef_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400b9cb0

// @f4 0x1400b9cc0
// ExtraRandomTeleportMarker::ExtraRandomTeleportMarker   extradataobjects.cpp:1740
namespace f4m_1400b9cc0 {
// src: RTTI ??_7ExtraRandomTeleportMarker@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraRandomTeleportMarker : public BSExtraData {
public:
    uint64_t unk18;

    ExtraRandomTeleportMarker() : BSExtraData(0) { unk18 = 0; }
};

ExtraRandomTeleportMarker* ExtraRandomTeleportMarker_ctor(ExtraRandomTeleportMarker* self) {
    self->type12 = 0x3a;
    self->ExtraRandomTeleportMarker::ExtraRandomTeleportMarker();
    return self;
}
}   // namespace f4m_1400b9cc0

// @f4 0x1400b9cf0
// ExtraRandomTeleportMarker::CompareImpl   extradataobjects.cpp:1747
namespace f4m_1400b9cf0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraRandomTeleportMarker_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraRandomTeleportMarker_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9cf0

// @f4 0x1400b9d10
// ExtraAshPileRef::ExtraAshPileRef   extradataobjects.cpp:2069
namespace f4m_1400b9d10 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraAshPileRef : BSExtraData { W<unsigned int> m18; ExtraAshPileRef(); virtual ~ExtraAshPileRef(); };
ExtraAshPileRef::ExtraAshPileRef() : BSExtraData(0x85), m18(0) {}
}   // namespace f4m_1400b9d10

// @f4 0x1400b9d40
// ExtraLocationRefType::ExtraLocationRefType   extradataobjects.cpp:2042
namespace f4m_1400b9d40 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor
// Allocates room for the first items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: RTTI
class BSExtraData
{
public:
    BSExtraData() : next(NULL), unk10(0) {}
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint16_t     unk10; // 0x10
    uint8_t      type;  // 0x12
};

struct RefArray_1400b9d40
{
    // Constructs the array with room for the given number of items.
    void Construct(uint32_t count)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, count, 8);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class ExtraLocationRefType : public BSExtraData
{
public:
    ExtraLocationRefType() { type = 0x8B; }
    virtual ~ExtraLocationRefType() {}
    ExtraLocationRefType* ExtraLocationRefType_ctor();

    RefArray_1400b9d40 refTypes; // 0x18
};

// Constructor: an empty list with room for one item.
ExtraLocationRefType* ExtraLocationRefType::ExtraLocationRefType_ctor()
{
    this->ExtraLocationRefType::ExtraLocationRefType();
    refTypes.Construct(1);
    return this;
}
}   // namespace f4m_1400b9d40

// @f4 0x1400b9dd0
// ExtraLocationRefType::CompareImpl   extradataobjects.cpp:2048
namespace f4m_1400b9dd0 {
class BGSLocationRefType;

// The block every extra data of an object is chained from.  src: PDB 2019-10-20
class BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext; // 0x08
    uint16_t usFlags;   // 0x10
    uint8_t cEtype;     // 0x12
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return ((const T*)data)[aiIndex]; }
};

// The location reference types a placed reference carries.  src: PDB 2019-10-20
class ExtraLocationRefType : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocRefTypeA; // 0x18
};

// True when the two blocks hold different location reference types.
// src: PC_PDB_2019 0x1400b9dd0
bool ExtraLocationRefType::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraLocationRefType& rhs = (const ExtraLocationRefType&)arCompare;
    bool bEqual = false;
    if (LocRefTypeA.size == rhs.LocRefTypeA.size)
    {
        bEqual = true;
        for (uint32_t i = 0; i < rhs.LocRefTypeA.size && bEqual; ++i)
            bEqual = rhs.LocRefTypeA[i] == LocRefTypeA[i];
    }
    return !bEqual;
}
}   // namespace f4m_1400b9dd0

// @f4 0x1400b9e40
// ExtraLeveledItemBase::ExtraLeveledItemBase   extradataobjects.cpp:2055
namespace f4m_1400b9e40 {
// src: RTTI ??_7ExtraLeveledItemBase@@6B@
class BSExtraData {
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type12;
    virtual ~BSExtraData() {}
    BSExtraData(uint64_t z) : unk08(z), unk10(0) {}
};

class ExtraLeveledItemBase : public BSExtraData {
public:
    uint64_t unk18;

    ExtraLeveledItemBase() : BSExtraData(0) { unk18 = 0; }
};

ExtraLeveledItemBase* ExtraLeveledItemBase_ctor(ExtraLeveledItemBase* self) {
    self->type12 = 0x90;
    self->ExtraLeveledItemBase::ExtraLeveledItemBase();
    return self;
}
}   // namespace f4m_1400b9e40

// @f4 0x1400b9e70
// ExtraLeveledItemBase::CompareImpl   extradataobjects.cpp:2062
namespace f4m_1400b9e70 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLeveledItemBase_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLeveledItemBase_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400b9e70

// @f4 0x1400b9e90
// ExtraLinkedRef::ExtraLinkedRef   extradataobjects.cpp:1780
namespace f4m_1400b9e90 {
// ExtraLinkedRef vtable.  src: RTTI (??_7ExtraLinkedRef@@6B@)
extern "C" char DAT_142c534f0[];

// The array base constructor.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* pBase);

// The extra linked-reference object.  src: RTTI (ExtraLinkedRef)
struct ExtraLinkedRef {
    void* m_pVTable;          // +0x00
    void* m_pField08;         // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad013[5];
    uint32_t m_uField18;      // +0x18
    uint8_t m_pad01c[0x14];
    uint8_t m_pad030[8];
    uint8_t m_ucField38;      // +0x38
};

// Constructs the extra linked-reference object.  src: RTTI (ExtraLinkedRef)
ExtraLinkedRef* ExtraLinkedRef_ctor(ExtraLinkedRef* self)
{
    self->m_ucField12 = 0x50;
    self->m_pField08 = 0;
    self->m_uField10 = 0;

    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c534f0;
    self->m_uField18 = 0x80000000;

    BSTArrayBase_ctor((char*)self + 0x30);
    self->m_ucField38 = 0;
    return self;
}
}   // namespace f4m_1400b9e90

// @f4 0x1400b9ee0
// ExtraLinkedRef::LinkedRef::IsTransient   extradataobjects.cpp:2036
namespace f4m_1400b9ee0 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

struct Obj { void* ptr; };

bool ExtraLinkedRef_LinkedRef_IsTransient(Obj* self) {
    void* p = self->ptr;
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400b9ee0

// @f4 0x1400b9f20
// ExtraLinkedRef::GetLinkedRef   extradataobjects.cpp:1808
namespace f4m_1400b9f20 {
class TESObjectREFR;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void Func00(); virtual void Func01(); virtual void Func02(); virtual void Func03(); virtual void Func04();
    virtual void Func05(); virtual void Func06(); virtual void Func07(); virtual void Func08(); virtual void Func09();
    virtual void Func10(); virtual void Func11(); virtual void Func12(); virtual void Func13(); virtual void Func14();
    virtual void Func15(); virtual void Func16(); virtual void Func17(); virtual void Func18(); virtual void Func19();
    virtual void Func20(); virtual void Func21(); virtual void Func22(); virtual void Func23(); virtual void Func24();
    virtual void Func25(); virtual void Func26(); virtual void Func27(); virtual void Func28(); virtual void Func29();
    virtual void Func30(); virtual void Func31(); virtual void Func32(); virtual void Func33(); virtual void Func34();
    virtual void Func35(); virtual void Func36(); virtual void Func37(); virtual void Func38(); virtual void Func39();
    virtual void Func40(); virtual void Func41(); virtual void Func42(); virtual void Func43(); virtual void Func44();
    virtual void Func45(); virtual void Func46(); virtual void Func47(); virtual void Func48(); virtual void Func49();
    virtual void Func50();
    virtual TESObjectREFR* AsReference();   // 0x198
};
class BGSKeyword : public TESForm {};

extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;   // 08
    uint8_t ucType;       // 10
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* data() const { return (uiCapacity & 0x80000000) ? (T*)&Local : Heap; }
    T* begin() const { return uiSize == 0 ? 0 : data(); }
    T* end() const { return uiSize == 0 ? 0 : data() + uiSize; }
    uint32_t uiCapacity;  // 00
    union
    {
        T* Heap;
        T Local[N];
    };                    // 08
    uint32_t uiSize;      // 18
};

class ExtraLinkedRef : public BSExtraData
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        union
        {
            TESObjectREFR* pRef;
            unsigned int uiFormID;
        };
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword)
    {
        const BGSKeyword* pKeyword1 = DAT_1458df790;
        const BGSKeyword* pKeyword2 = DAT_1458df6b0;
        return (pKeyword1 && apKeyword == pKeyword1) || (pKeyword2 && apKeyword == pKeyword2);
    }
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKey, bool abWarn) const;

protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abWarn) const
    {
        TESObjectREFR* pRef = 0;
        if (!bTransientRefs && !IsTransientLinkedRefKeyword(arData.pKeyword))
            pRef = arData.pRef;
        else if (arData.uiFormID)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(arData.uiFormID);
            if (pForm)
                pRef = pForm->AsReference();
        }
        return pRef;
    }

public:
    BSTSmallArray<LinkedRef, 1> LinkedRefsA;   // 18
    bool bTransientRefs;                        // 38
};

// src: PC_PDB_2019 0x1400b9f20
TESObjectREFR* ExtraLinkedRef::GetLinkedRef(BGSKeyword* apKey, bool abWarn) const
{
    TESObjectREFR* pResult = 0;
    for (const LinkedRef* pIt = LinkedRefsA.begin(), *pEnd = LinkedRefsA.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKey)
        {
            pResult = GetReferenceFromData(*pIt, abWarn);
            break;
        }
    }
    return pResult;
}
}   // namespace f4m_1400b9f20

// @f4 0x1400b9ff0
// ExtraLinkedRef::HasLinkedRef   extradataobjects.cpp:1827
namespace f4m_1400b9ff0 {
class BGSKeyword;
class TESObjectREFR;

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

template <class T, uint32_t InlineCount>
class BSTSmallArrayHeapAllocator {
public:
    const T* QBuffer() const
    {
        if (capacity & 0x80000000u)
            return reinterpret_cast<const T*>(inlineBuffer);
        return data;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        T* data;
        uint8_t inlineBuffer[sizeof(T) * InlineCount];
    };
};

template <class T, uint32_t InlineCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, InlineCount>, public BSTArrayBase {
public:
    uint32_t QSize() const { return this->size; }

    const T* begin() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer();
    }

    const T* end() const
    {
        if (!QSize())
            return 0;
        return this->QBuffer() + QSize();
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pLinkedRef;
    };

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;

    bool HasLinkedRef(BGSKeyword* apKey) const;
};

// src: PC_PDB_2019 0x1400b9ff0
bool ExtraLinkedRef::HasLinkedRef(BGSKeyword* apKey) const
{
    bool found = false;
    for (const LinkedRef* it = LinkedRefsA.begin(), *end = LinkedRefsA.end(); it != end; ++it) {
        if (it->pKeyword == apKey) {
            found = it->pLinkedRef != 0;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400b9ff0

// @f4 0x1400ba1d0
// ExtraLinkedRef::SaveGame   extradataobjects.cpp:2000
namespace f4m_1400ba1d0 {
class TESForm;
class BGSKeyword;
class TESObjectREFR;

extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
    void SaveVariableSizedValue(unsigned int auiValue);

    uint8_t pad00[0x18];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    uint8_t Header[0x10];
    TESForm* pForm;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint8_t pad10[0x08];
};

template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        T InlineData[N];
    };

    T* Data() {
        return (uiCapacity & 0x80000000u) ? InlineData : pData;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return this->Data()[auiIndex];
    }
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        union {
            TESObjectREFR* pRef;
            uint32_t uiRefFormID;
        };
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

static inline uint32_t GetArraySize(const BSTSmallArray<ExtraLinkedRef::LinkedRef, 1>* apArray) {
    return apArray ? apArray->size : 0;
}

static inline bool IsTransientKeyword(BGSKeyword* apKeyword) {
    BGSKeyword* pKw1 = DAT_1458df790;
    BGSKeyword* pKw2 = DAT_1458df6b0;
    return (pKw1 && apKeyword == pKw1) || (pKw2 && apKeyword == pKw2);
}

// src: PC_PDB_2019 0x1400ba1d0
void ExtraLinkedRef::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    uint32_t uiCount = GetArraySize(&LinkedRefsA);
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        LinkedRef* pRef = &LinkedRefsA[i];
        apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pKeyword), 0);
        if (bTransientRefs || IsTransientKeyword(pRef->pKeyword)) {
            apSaveGameBuffer->SaveFormID(pRef->uiRefFormID, 0);
        } else {
            apSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(pRef->pRef), 0);
        }
    }
}
}   // namespace f4m_1400ba1d0

// @f4 0x1400ba2c0
// ExtraLinkedRef::LoadGame   extradataobjects.cpp:2015
namespace f4m_1400ba2c0 {
class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {};
class TESObjectREFR : public TESForm {};

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);

    template <class T>
    bool LoadFormID(T*& arpForm) {
        unsigned int uiFormID = 0;
        bool bResult = LoadFormID(uiFormID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
        return bResult;
    }
};

// Its fields are not used here.
class BGSLoadFormData {};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->GetData())[index];
    }
    bool SetSize(unsigned int auiSize);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class ExtraLinkedRef : public BSExtraData {
public:
    struct LinkedRef {
        BGSKeyword* pKeyword;
        TESObjectREFR* pReference;
    };

    static bool IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword);
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

// Keywords whose linked references are saved as plain form IDs (real names unknown).
extern BGSKeyword* DAT_1458df790;
extern BGSKeyword* DAT_1458df6b0;

inline bool ExtraLinkedRef::IsTransientLinkedRefKeyword(const BGSKeyword* apKeyword) {
    const BGSKeyword* pFirst = DAT_1458df790;
    const BGSKeyword* pSecond = DAT_1458df6b0;
    return (pFirst && apKeyword == pFirst) || (pSecond && apKeyword == pSecond);
}

// src: PC_PDB_2019 0x1400ba2c0
void ExtraLinkedRef::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    LinkedRefsA.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        LinkedRef& kRef = LinkedRefsA[i];
        apLoadGameBuffer->LoadFormID(kRef.pKeyword);
        if (bTransientRefs || IsTransientLinkedRefKeyword(kRef.pKeyword)) {
            // Transient references are kept as their form ID until they are looked up.
            unsigned int uirefID = 0;
            apLoadGameBuffer->LoadFormID(uirefID);
            kRef.pReference = reinterpret_cast<TESObjectREFR*>(static_cast<uintptr_t>(uirefID));
        } else {
            apLoadGameBuffer->LoadFormID(kRef.pReference);
        }
    }
}
}   // namespace f4m_1400ba2c0

// @f4 0x1400ba410
// ExtraLinkedRef::IsTransientLinkedRefKeyword   extradataobjects.cpp:1771
namespace f4m_1400ba410 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

bool ExtraLinkedRef_IsTransientLinkedRefKeyword(void* p) {
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400ba410

// @f4 0x1400ba440
// ExtraLinkedRef::CompareImpl   extradataobjects.cpp:1787
namespace f4m_1400ba440 {
extern "C" {
void QuickSort_f(void* data);
bool CompareArrays_2(void* lhs, void* rhs);
}

// src: reasoned name
bool DifferInValueOrData(uint8_t* lhs, uint8_t* rhs)
{
    bool different = *reinterpret_cast<const uint32_t*>(lhs + 0x30) !=
                     *reinterpret_cast<const uint32_t*>(rhs + 0x30);
    if (!different) {
        uint8_t* lhsData = lhs + 0x18;
        QuickSort_f(lhsData);
        QuickSort_f(rhs + 0x18);
        different = !CompareArrays_2(lhsData, rhs + 0x18);
    }
    return different;
}
}   // namespace f4m_1400ba440

// @f4 0x1400ba4a0
// ExtraLinkedRef::GetReferenceFromData   extradataobjects.cpp:1892
namespace f4m_1400ba4a0 {
class TESForm;
struct Result;

class TESForm
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual Result* GetResult();  // slot 51
};

extern TESForm* DAT_1458df790;
extern TESForm* DAT_1458df6b0;

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Entry naming its owner form and either the resolved result or the result's form ID.
struct ResultEntry
{
    TESForm* owner;
    union
    {
        Result* result;
        uint32_t resultFormID;
    };  // 0x08
};

struct ResultSource
{
    uint8_t unk00[0x38];
    bool loadedFromSave;  // 0x38

    Result* ExtraLinkedRef_GetReferenceFromData(const ResultEntry* entry);
};

// The entry's result: stored directly unless loading from a save or owned by one of the two special forms,
// in which case it is looked up by form ID.
Result* ResultSource::ExtraLinkedRef_GetReferenceFromData(const ResultEntry* entry)
{
    if (!loadedFromSave)
    {
        TESForm* first = DAT_1458df790;
        TESForm* owner = entry->owner;
        TESForm* second = DAT_1458df6b0;
        if (!(first && owner == first) && !(second && owner == second))
            return entry->result;
    }
    uint32_t formID = entry->resultFormID;
    if (formID)
    {
        TESForm* form = TESForm_GetFormByNumericID(formID);
        if (form)
            return form->GetResult();
    }
    return 0;
}
}   // namespace f4m_1400ba4a0

// @f4 0x1400ba5c0
// ExtraPowerLinks::Load   extradataobjects.cpp:7194
namespace f4m_1400ba5c0 {
// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
        return uiIndex;
    }
};

enum CHUNK_ID {
    CHUNK_XPLK = 0x4B4C5058 // 'XPLK'
};

class BSFile;
class TESBitArrayFile;
class TESObjectCELL;

// Only the fields up to the chunk size are modelled.  src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t uiUnknown10; // the file map: meaning of its parts unknown here
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260]; // fixed-size path buffers in the real class
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    // m_currentform (FORM, 24 bytes): parts unknown
    uint32_t uiUnknown29C;
    uint32_t uiUnknown2A0;
    uint32_t uiUnknown2A4;
    uint32_t uiUnknown2A8;
    uint32_t uiUnknown2AC;
    uint32_t uiUnknown2B0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t uiUnknown10; // meaning unknown
    uint8_t cType;
};

class ExtraPowerLinks : public BSExtraData {
public:
    struct Element {
        Element() : uiUnknown0(0), uiUnknown4(0) {}
        Element(const Element& aRhs) : uiUnknown0(aRhs.uiUnknown0), uiUnknown4(aRhs.uiUnknown4) {}
        uint32_t uiUnknown0; // meaning unknown
        uint32_t uiUnknown4; // meaning unknown
    };

    void Load(TESFile* apFile);

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

// src: PC_PDB_2019 0x1400ba5c0
void ExtraPowerLinks::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_XPLK) {
        Element element;
        if (apFile->m_actualChunkSize != 8)
            apFile->GetChunkData(&element, 4);
        else
            apFile->GetChunkData(&element, 8);
        PowerLinksA.Add(element);
    }
}
}   // namespace f4m_1400ba5c0

// @f4 0x1400ba670
// ExtraPowerLinks::SaveGame   extradataobjects.cpp:7271
namespace f4m_1400ba670 {
struct SaveBuffer;
void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer* buffer, uint32_t count);
void BGSSaveGameBuffer_SaveFormID(SaveBuffer* buffer, uint32_t formID, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t size);

struct SaveBuffer {
    __forceinline void WriteUInt32(uint32_t value) {
        uint32_t end = position + 4;
        if (end > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *reinterpret_cast<uint32_t*>(data + position) = value;
        position = end;
    }

    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t position;
};

struct FormCount {
    uint32_t formID;
    uint32_t count;
};

struct FormCountArray {
    FormCount* data;
    uint64_t unk08;
    uint32_t size;
};

struct FormCountOwner {
    void ExtraPowerLinks_SaveGame(SaveBuffer* buffer);

    uint8_t unk00[0x18];
    FormCountArray counts;
};

// Saves every form/count pair.
void FormCountOwner::ExtraPowerLinks_SaveGame(SaveBuffer* buffer) {
    FormCountArray* array = &counts;
    uint32_t total = array ? counts.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, total);
    for (uint32_t i = 0; i < total; ++i) {
        FormCount* items = array->data;
        BGSSaveGameBuffer_SaveFormID(buffer, items[i].formID, 0);
        buffer->WriteUInt32(items[i].count);
    }
}
}   // namespace f4m_1400ba670

// @f4 0x1400ba920
// GetActivateDataFromList   extradataobjects.cpp:2075
namespace f4m_1400ba920 {
class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400ba920
REF_ACTIVATE_DATA* GetActivateDataFromList(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace f4m_1400ba920

// @f4 0x1400ba980
// FreeActivateList   extradataobjects.cpp:2125
namespace f4m_1400ba980 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node_1400ba980
{
    void* first;                // 0x00
    Node_1400ba980* next;       // 0x08
};

struct PairTest
{
    void* first;                // 0x00
    Node_1400ba980* second;     // 0x08
};

bool PairTest_IsEmpty(PairTest* pair);
void BSSimpleList_RemoveAll(Node_1400ba980* node, void* a, void* b);

static void Free_1400ba980(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

void FreeActivateList_f(PairTest* pair)
{
    if (pair)
    {
        while (!PairTest_IsEmpty(pair))
        {
            Free_1400ba980(pair->first);
            Node_1400ba980* node = pair->second;
            if (node)
            {
                pair->second = node->next;
                pair->first = node->first;
                node->next = 0;
                BSSimpleList_RemoveAll(node, 0, 0);
                Free_1400ba980(node);
            }
            else
            {
                pair->first = 0;
            }
        }
    }
}
}   // namespace f4m_1400ba980

// @f4 0x1400baa70
// ExtraActivateRef::ExtraActivateRef   extradataobjects.cpp:2150
namespace f4m_1400baa70 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI
class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef();
    virtual ~ExtraActivateRef();

    bool flag;   // 18
    Field<void*> first;   // 20
    Field<void*> second;   // 28
};

ExtraActivateRef::ExtraActivateRef() : BSExtraData(0x52)
{
    flag = false;
}
}   // namespace f4m_1400baa70

// @f4 0x1400baaa0
// ExtraActivateRef::~ExtraActivateRef   extradataobjects.cpp:2155
namespace f4m_1400baaa0 {
extern "C" { void FreeActivateList_f(void* a); void BSSimpleList_dtor_4(void* a); }
class ExtraActivateRef { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void ExtraActivateRef_dtor(char* self)
{
    ((ExtraActivateRef*)self)->ExtraActivateRef::ExtraActivateRef();
    FreeActivateList_f(self + 0x20);
    BSSimpleList_dtor_4(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400baaa0

// @f4 0x1400bac70
// ExtraActivateRef::GetData   extradataobjects.cpp:2161
namespace f4m_1400bac70 {
// 4-byte typed reference handle, a plain bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
struct RefHandle {
    unsigned int iBits;
};

// One entry of a reference's activate data: the handle of the activating
// reference and how long its activation stays delayed.
// src: PDB 1.10.155 REF_ACTIVATE_DATA
struct ActivateRefData {
    RefHandle hActivateRef;
    float fActivateDelay;
};

// Intrusive singly linked list cell used by the extra-data list.
// src: PDB 1.10.155 BSSimpleList<REF_ACTIVATE_DATA *>
struct ActivateRefNode {
    ActivateRefData* m_item;
    ActivateRefNode* m_pkNext;
};

// Extra data holding the list of activating parents.
// src: PDB 1.10.155 ExtraActivateRef : BSExtraData
struct ExtraActivateRefData {
    unsigned char gap0[0x20];    // vtbl, BSExtraData::m_pkNext, cActivateFlags, padding
    ActivateRefNode ParentList;
};

struct TESObjectREFR; // src: PDB 1.10.155

void TESObjectREFR_GetHandle(TESObjectREFR* apRef, RefHandle* ahHandleOut);

// ExtraActivateRef::GetData // src: PDB 1.10.155
ActivateRefData* ExtraActivateRef_GetData(ExtraActivateRefData* apActivateRef, TESObjectREFR* apRef)
{
    if (apRef != nullptr)
    {
        RefHandle handle;
        TESObjectREFR_GetHandle(apRef, &handle);

        ActivateRefNode* node = &apActivateRef->ParentList;
        if (node != nullptr)
        {
            ActivateRefNode* next;
            do
            {
                next = node->m_pkNext;
                if (next == nullptr && node->m_item == nullptr)
                    break;
                ActivateRefData* item = node->m_item;
                if (item->hActivateRef.iBits == handle.iBits)
                    return item;
                node = next;
            } while (next != nullptr);
        }
    }
    return nullptr;
}
}   // namespace f4m_1400bac70

// @f4 0x1400bace0
// ExtraActivateRef::GetData   extradataobjects.cpp:2166
namespace f4m_1400bace0 {
// Finds the activation data a reference has in an activate-ref extra data: the reference's handle is compared with
// the handle of each entry of the parent list. No reference, or no matching entry, gives null.
// Names from the PDB (src: PDB 1.10.155): ExtraActivateRef with GetData, cActivateFlags and ParentList,
// REF_ACTIVATE_DATA with hActivateRef and fActivateDelay, BSSimpleList with m_item, m_pkNext, GetItem, GetNext and
// IsEmpty, TESObjectREFR::GetHandle (in a comment), the pointer handle types with iBits and operator==; class names
// also from RTTI. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155 (member and comparison)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& other) const { return iBits == other.iBits; }

    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: RTTI
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> TESObjectREFR_GetHandle();   // TESObjectREFR::GetHandle (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (members)
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR> hActivateRef;
    float                          fActivateDelay;
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    const T& GetItem() const { return m_item; }
    BSSimpleList* GetNext() const { return m_pkNext; }
    bool IsEmpty() const { return !m_pkNext && !m_item; }

    T             m_item;
    BSSimpleList* m_pkNext;
};

// src: RTTI
class BSExtraData
{
public:
    virtual ~BSExtraData();

    uint8_t unknown008[0x10];
};

// src: RTTI; members from PDB 1.10.155
class ExtraActivateRef : public BSExtraData
{
public:
    const REF_ACTIVATE_DATA* GetData(TESObjectREFR* ref) const;

    uint8_t                         cActivateFlags;   // 18
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;      // 20
};

const REF_ACTIVATE_DATA* ExtraActivateRef::GetData(TESObjectREFR* ref) const
{
    if (ref)
    {
        BSPointerHandle<TESObjectREFR> handle = ref->TESObjectREFR_GetHandle();
        for (const BSSimpleList<REF_ACTIVATE_DATA*>* node = &ParentList; node && !node->IsEmpty(); node = node->GetNext())
        {
            REF_ACTIVATE_DATA* data = node->GetItem();
            if (data->hActivateRef == handle)
                return data;
        }
    }
    return 0;
}
}   // namespace f4m_1400bace0

// @f4 0x1400baee0
// ExtraActivateRefChildren::ExtraActivateRefChildren   extradataobjects.cpp:2138
namespace f4m_1400baee0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraActivateRefChildren : BSExtraData { void* m18; void* m20; W<unsigned int> m28; ExtraActivateRefChildren(); virtual ~ExtraActivateRefChildren(); };
ExtraActivateRefChildren::ExtraActivateRefChildren() : BSExtraData(0x53), m18(0), m20(0), m28(0) {}
}   // namespace f4m_1400baee0

// @f4 0x1400baf10
// ExtraActivateRefChildren::~ExtraActivateRefChildren   extradataobjects.cpp:2143
namespace f4m_1400baf10 {
extern "C" { void FreeActivateList_f(void* a); void BSSimpleList_dtor_4(void* a); }
class ExtraActivateRefChildren { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void ExtraActivateRefChildren_dtor(char* self)
{
    ((ExtraActivateRefChildren*)self)->ExtraActivateRefChildren::ExtraActivateRefChildren();
    FreeActivateList_f(self + 0x18);
    BSSimpleList_dtor_4(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400baf10

// @f4 0x1400bb0c0
// ExtraReflectedRefs::ClearReferenceData   extradataobjects.cpp:2368
namespace f4m_1400bb0c0 {
// Thread-local marker at .tls + 0x9c0: the extra-data type currently being authored.
extern __declspec(thread) int etMemContextS;

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5e; }
};

// Reflected-reference list: the heap block and the element count of a
// BSTArray<RefHandle, BSTArrayHeapAllocator>.
struct RefList : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155 ExtraReflectedRefs : BSExtraData
struct ExtraReflectedRefs
{
    char gap0[0x18];   // vtbl, BSExtraData::m_pkNext, type, flags
    RefList RefListData;

    void ClearReferenceData();   // src: PDB 1.10.155
};

// Drops the reflected-reference list and resets the thread-local marker.
// src: PDB 1.10.155
void ExtraReflectedRefs::ClearReferenceData()
{
    Marker marker;

    RefList *pRefList = &this->RefListData;
    if (pRefList->data != nullptr)
    {
        pRefList->Deallocate();
        pRefList->size = 0;
    }

    etMemContextS = marker.saved;
}
}   // namespace f4m_1400bb0c0

// @f4 0x1400bb130
// ExtraReflectedRefs::RemoveReference   extradataobjects.cpp:2341
namespace f4m_1400bb130 {
struct ObjectReference;
struct ReferenceHandle
{
    uint32_t value;
};

ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* output);
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_Remove_2(uint32_t index, uint32_t count);

    uint32_t Find(const ReferenceHandle& handle) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
        {
            if (entries[index].value == handle.value)
                found = index;
        }
        return found;
    }
};

struct ReferenceList
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    HandleArray handles;

    void ExtraReflectedRefs_RemoveReference(ObjectReference* reference);
};

void ReferenceList::ExtraReflectedRefs_RemoveReference(ObjectReference* reference)
{
    AllocationContext context;
    context.Enter(0x5e);
    if (reference)
    {
        ReferenceHandle handle;
        const uint32_t index = handles.Find(*TESObjectREFR_GetHandle(reference, &handle));
        if (index < UINT32_MAX)
            handles.BSTArray_Remove_2(index, 1);
    }
    context.Leave();
}
}   // namespace f4m_1400bb130

// @f4 0x1400bb200
// ExtraReflectedRefs::AddReference   extradataobjects.cpp:2355
namespace f4m_1400bb200 {
extern __declspec(thread) int etMemContextS;

int* TESObjectREFR_GetHandle(void* key, void* out) throw();
void BSTArray_Add_2(void* arr, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

struct IntArray {
    uint8_t pad0[0x18];
    uint32_t* data;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t count;
};

void ExtraReflectedRefs_AddReference(IntArray* a, void* b)
{
    ContextGuard guard(0x5e);
    if (b) {
        uint64_t tmp;
        int* key = TESObjectREFR_GetHandle(b, &tmp);
        uint32_t found = 0xffffffff;
        uint32_t n = a->count;
        for (uint32_t i = 0; i < n; i++) {
            if (found != 0xffffffff)
                break;
            if (a->data[i] == (uint32_t)*key)
                found = i;
        }
        if (found == 0xffffffff) {
            int* k2 = TESObjectREFR_GetHandle(b, &tmp);
            BSTArray_Add_2((uint8_t*)a + 0x18, k2);
        }
    }
}
}   // namespace f4m_1400bb200

// @f4 0x1400bb2c0
// ExtraReflectedRefs::CompareImpl   extradataobjects.cpp:2305
namespace f4m_1400bb2c0 {
// src: reasoned name
bool HaveArrayContentsChanged(const void* left, const void* right)
{
    const char* leftBytes = static_cast<const char*>(left);
    const char* rightBytes = static_cast<const char*>(right);
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(leftBytes + 0x28)->size;

    if (count != reinterpret_cast<const BSTArrayBase*>(rightBytes + 0x28)->size)
        return true;

    uint32_t index = 0;
    if (index < count) {
        const uint32_t* leftItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(leftBytes + 0x18)->data);
        const uint32_t* rightItem = static_cast<const uint32_t*>(
            reinterpret_cast<const BSTArrayHeapAllocator*>(rightBytes + 0x18)->data);

        do {
            if (*leftItem != *rightItem)
                return true;
            ++index;
            ++leftItem;
            ++rightItem;
        } while (index < count);
    }

    return false;
}
}   // namespace f4m_1400bb2c0

// @f4 0x1400bb5c0
// ExtraReflectorRefs::ClearReferenceData   extradataobjects.cpp:2508
namespace f4m_1400bb5c0 {
struct ArrayAllocation
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_Deallocate(ArrayAllocation* allocation);

struct ExtraDataArray : ArrayAllocation
{
    uint32_t count;

    void Clear()
    {
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
    }
};

struct ExtraArrayRecord
{
    void* dispatchTable;
    ExtraArrayRecord* next;
    uint8_t type;
    uint32_t flags;
    ExtraDataArray array;

    void ExtraReflectorRefs_ClearReferenceData();
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraArrayRecord::ExtraReflectorRefs_ClearReferenceData()
{
    AllocationContextScope scope;
    scope.Enter(0x5e);
    array.Clear();
    scope.Leave();
}
}   // namespace f4m_1400bb5c0

// @f4 0x1400bb630
// ExtraReflectorRefs::RemoveReference   extradataobjects.cpp:2481
namespace f4m_1400bb630 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1400bb630
{
    explicit ScopedMemoryContext_1400bb630(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400bb630() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct IdArray_1400bb630
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

struct Form_1400bb630;

struct Owner_1400bb630
{
    char pad00[0x18];
    IdArray_1400bb630 ids;  // 0x18
    void ExtraReflectorRefs_RemoveReference(Form_1400bb630* form);
};

uint32_t* TESObjectREFR_GetHandle(Form_1400bb630* form, void* tmp) throw();
void BSTArray_Remove_2(IdArray_1400bb630* array, uint32_t index, uint32_t count) throw();

void Owner_1400bb630::ExtraReflectorRefs_RemoveReference(Form_1400bb630* form)
{
    ScopedMemoryContext_1400bb630 scope(0x5e);
    if (form)
    {
        char tmp[8];
        uint32_t* id = TESObjectREFR_GetHandle(form, tmp);
        IdArray_1400bb630* array = &ids;
        uint32_t count = array->size;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
        {
            if (array->data[i] == *id)
                found = i;
        }
        if (found < 0xffffffff)
            BSTArray_Remove_2(array, found, 1);
    }
}
}   // namespace f4m_1400bb630

// @f4 0x1400bb7c0
// ExtraReflectorRefs::CompareImpl   extradataobjects.cpp:2456
namespace f4m_1400bb7c0 {
// src: reasoned name
bool HaveDifferentArrayContents(const uint8_t* left, const uint8_t* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 0x28)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 0x28)->size == count) {
        equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            const uint32_t* rightItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18)->data);
            const uint32_t* leftItems = static_cast<const uint32_t*>(
                reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18)->data);
            equal = leftItems[index] == rightItems[index];
        }
    }

    return !equal;
}
}   // namespace f4m_1400bb7c0

// @f4 0x1400bb830
// ExtraWaterLightRefs::~ExtraWaterLightRefs   extradataobjects.cpp:2376
namespace f4m_1400bb830 {
class TESObjectREFR;

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, uint32_t* fence);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
void BSSimpleList_RemoveAll_2(BSSimpleList<TESObjectREFR*>* list, void (*callback)(TESObjectREFR*, void*), void* arg);
void BSSimpleList_dtor_5(BSSimpleList<TESObjectREFR*>* list);
}

// The engine's base extra-data object; its destructor restores the base vtable.  src: PC_PDB_2019
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    unsigned char reserved[0x10];
};

// src: PC_PDB_2019 0x1400bb830
class ExtraWaterLightRefs : public BSExtraData {
public:
    virtual ~ExtraWaterLightRefs();
    BSSimpleList<TESObjectREFR*> RefList;
};

ExtraWaterLightRefs::~ExtraWaterLightRefs()
{
    BSSimpleList<TESObjectREFR*>* list = &RefList;
    BSSimpleList<TESObjectREFR*>* const empty = nullptr;
    if (list->m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = list->m_pkNext->m_pkNext;
            list->m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = list->m_pkNext;
            if (node) {
                BSSimpleList_RemoveAll_2(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            }
            list->m_pkNext = next;
            if (!next)
                break;
        }
    }
    list->m_item = nullptr;

    if (RefList.m_pkNext) {
        for (;;) {
            BSSimpleList<TESObjectREFR*>* next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = empty;
            BSSimpleList<TESObjectREFR*>* node = RefList.m_pkNext;
            if (node) {
                BSSimpleList_dtor_5(node);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            }
            RefList.m_pkNext = next;
            if (!next)
                break;
        }
    }
    RefList.m_item = nullptr;
}
}   // namespace f4m_1400bb830

// @f4 0x1400bb950
// ExtraWaterLightRefs::Copy   extradataobjects.cpp:2406
namespace f4m_1400bb950 {
struct PackageData;

struct PackageDataNode
{
    PackageData* data;
    PackageDataNode* next;

    bool HasData() const
    {
        return next || data;
    }
};

struct PackageDataList
{
    void* vtable;
    void* owner;
    uint16_t index;
    uint8_t type;
    PackageDataNode head;
};

extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

void ExtraWaterLightRefs_ClearReferenceData(PackageDataList* list);
void ExtraWaterLightRefs_AddReference(PackageDataList* list, PackageData* data);

void ExtraWaterLightRefs_Copy(PackageDataList* list, const PackageDataList* source)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (list->type == source->type)
    {
        ExtraWaterLightRefs_ClearReferenceData(list);
        for (const PackageDataNode* node = &source->head; node && node->HasData(); node = node->next)
        {
            ExtraWaterLightRefs_AddReference(list, node->data);
        }
    }
    context.Leave();
}
}   // namespace f4m_1400bb950

// @f4 0x1400bba00
// ExtraWaterLightRefs::ClearReferenceData   extradataobjects.cpp:2446
namespace f4m_1400bba00 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Thread-local extra-data type marker, at TLS offset 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

struct TESObjectREFR;  // src: PDB 1.10.155

template <class T>
struct BSSimpleList {
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// Shared header of every extra-data record: vtable, chain pointer, flags, type.
// src: PDB 1.10.155 BSExtraData
struct BSExtraData {
    void* m_pVtbl;
    BSExtraData* m_pNext;
    uint16_t m_usFlags;
    uint8_t m_ucType;
};

// Extra data holding the water light references a placed water object owns.
// src: PDB 1.10.155 ExtraWaterLightRefs : BSExtraData
struct ExtraWaterLightRefs : BSExtraData {
    BSSimpleList<TESObjectREFR*> RefList;

    void ClearReferenceData();
};

// Saves the thread-local extra-data type on construction and puts a new one on.
// src: PDB 1.10.155
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

extern void BSSimpleList_RemoveAll_2(void* apList, void* apArg, void* apFunction);  // BSSimpleList<TESObjectREFR*>::RemoveAll
extern void MemoryManager_Deallocate(void* apHeap, void* apBlock, bool abNoFlags);   // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* apState, void* apFence);                 // MemoryManager::UpdateInitState

// Clears the reference list one node at a time, destroying each node's list
// contents before the node memory goes back to the heap.
// ExtraWaterLightRefs::ClearReferenceData  // src: PDB 1.10.155
void ExtraWaterLightRefs::ClearReferenceData()
{
    // Every node released here belongs to the extra-data type 0x5e.
    AllocationTagScope scope(0x5e);

    BSSimpleList<TESObjectREFR*>* next;
    BSSimpleList<TESObjectREFR*>* node;
    if (RefList.m_pkNext != nullptr)
    {
        do
        {
            next = RefList.m_pkNext->m_pkNext;
            RefList.m_pkNext->m_pkNext = nullptr;
            node = RefList.m_pkNext;
            if (node != nullptr)
            {
                BSSimpleList_RemoveAll_2(node, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, node, false);
            }
            RefList.m_pkNext = next;
        } while (next != nullptr);
    }

    RefList.m_item = nullptr;
    etMemContextS = scope.saved;
}
}   // namespace f4m_1400bba00

// @f4 0x1400bbad0
// ExtraWaterLightRefs::RemoveReference   extradataobjects.cpp:2428
namespace f4m_1400bbad0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

extern __declspec(thread) unsigned int etMemContextS;
void BSSimpleList_Remove(void*, void*, unsigned int, unsigned int);

void ExtraWaterLightRefs_RemoveReference(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5e;
	BSSimpleList_Remove(&apThis->k18, &auiArg1, 0, 0);
	etMemContextS = v0;
}
}   // namespace f4m_1400bbad0

// @f4 0x1400bbb30
// ExtraWaterLightRefs::AddReference   extradataobjects.cpp:2437
namespace f4m_1400bbb30 {
class TESObjectREFR;

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraWaterLightRefs : public BSExtraData
{
public:
    void AddReference(TESObjectREFR* apRef);

    BSSimpleList<TESObjectREFR*> RefList;    // 0x18
};

static __forceinline BSSimpleList<TESObjectREFR*>* MakeNode(void* memory, TESObjectREFR* item) throw()
{
    BSSimpleList<TESObjectREFR*>* node = (BSSimpleList<TESObjectREFR*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x1400bbb30
void ExtraWaterLightRefs::AddReference(TESObjectREFR* apRef)
{
    ScopedMemoryContext scope(0x5e);
    BSSimpleList<TESObjectREFR*>* head = &RefList;
    for (BSSimpleList<TESObjectREFR*>* node = head; node; node = node->m_pkNext)
    {
        if (node->m_item == apRef)
            return;
    }
    if (apRef)
    {
        if (head->m_item)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            BSSimpleList<TESObjectREFR*>* node = memory ? MakeNode(memory, head->m_item) : 0;
            node->m_pkNext = head->m_pkNext;
            head->m_pkNext = node;
        }
        head->m_item = apRef;
    }
}
}   // namespace f4m_1400bbb30

// @f4 0x1400bbc20
// ExtraWaterLightRefs::CompareImpl   extradataobjects.cpp:2384
namespace f4m_1400bbc20 {
class TESObjectREFR;

class BSExtraData
{
public:
    virtual void Unk00();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// src: PC_PDB_2019 0x1400bbc20
class ExtraWaterLightRefs : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSSimpleList<TESObjectREFR*> RefList;
};

bool ExtraWaterLightRefs::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterLightRefs& other = static_cast<const ExtraWaterLightRefs&>(arCompare);
    int countA = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countA;
    int countB = 0;
    for (const BSSimpleList<TESObjectREFR*>* n = &other.RefList; n; n = n->m_pkNext)
        if (n->m_item)
            ++countB;
    if (countA != countB)
        return true;
    const BSSimpleList<TESObjectREFR*>* b = &other.RefList;
    while (b && (b->m_pkNext || b->m_item))
    {
        const BSSimpleList<TESObjectREFR*>* a = &RefList;
        while (a && a->m_item != b->m_item)
            a = a->m_pkNext;
        if (!a)
            return true;
        b = b->m_pkNext;
    }
    return false;
}
}   // namespace f4m_1400bbc20

// @f4 0x1400bbcb0
// ExtraLitWaterRefs::~ExtraLitWaterRefs   extradataobjects.cpp:2516
namespace f4m_1400bbcb0 {
extern "C" {
    extern void* DAT_142c52408;
    extern void* DAT_142c4bdf0;
    void BSSimpleList_RemoveAll_2(void* self, int a, int b);
}

void ExtraLitWaterRefs_dtor(char* self)
{
    *(void**)self = &DAT_142c52408;
    BSSimpleList_RemoveAll_2(self + 0x18, 0, 0);
    *(void**)self = &DAT_142c4bdf0;
}
}   // namespace f4m_1400bbcb0

// @f4 0x1400bbfc0
// ExtraLitWaterRefs::Copy   extradataobjects.cpp:2545
namespace f4m_1400bbfc0 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

struct ListedForm;

class ExtraFormList
{
public:
	void ExtraLitWaterRefs_ClearReferenceData();  // clear
	void ExtraLitWaterRefs_AddReference(ListedForm* a_form);  // add
	void ExtraLitWaterRefs_Copy(const ExtraFormList* a_source);

	uint64_t                  vtable;  // 00
	uint64_t                  next;    // 08
	uint16_t                  flags;   // 10
	uint8_t                   type;    // 12
	uint8_t                   pad13[5];
	BSSimpleList<ListedForm*> forms;   // 18
};

void ExtraFormList::ExtraLitWaterRefs_Copy(const ExtraFormList* a_source)
{
	AllocContext context(0x5E);
	if (type == a_source->type) {
		ExtraLitWaterRefs_ClearReferenceData();
		for (const BSSimpleList<ListedForm*>* node = &a_source->forms; node && (node->m_pkNext || node->m_item); node = node->m_pkNext)
			ExtraLitWaterRefs_AddReference(node->m_item);
	}
	context.Restore();
}
}   // namespace f4m_1400bbfc0

// @f4 0x1400bc140
// ExtraLitWaterRefs::RemoveReference   extradataobjects.cpp:2567
namespace f4m_1400bc140 {
// Stand-in for one entry of the linked list stored at object + 0x18: the 64-bit
// key compared by the removal helper and the link to the next entry.
struct ListEntry_1400bc140 {
    uint64_t key;                       // +0x00: key compared against the caller's value
    ListEntry_1400bc140* next;          // +0x08: next entry
};

// Stand-in for the object whose field at +0x18 starts the list.
struct Obj_1400bc140 {
    uint64_t unk00;                     // +0x00
    uint64_t unk08;                     // +0x08
    uint64_t unk10;                     // +0x10
    ListEntry_1400bc140 field18;        // +0x18: list head
};

// Per-thread guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS[1];

// Removes the entry whose key equals *key from the list; a nonzero callback is
// invoked with the removed entry and the context instead of the default free.
extern void BSSimpleList_Remove(void* list, const void* key, void (*callback)(void*, void*), void* context);

// src: reasoned name (guard-wrapped list removal, no RTTI provenance)
void ExtraLitWaterRefs_RemoveReference(Obj_1400bc140* self, uint64_t key)
{
    int saved = etMemContextS[0];
    etMemContextS[0] = 0x5e;
    BSSimpleList_Remove(&self->field18, &key, 0, 0);
    etMemContextS[0] = saved;
}
}   // namespace f4m_1400bc140

// @f4 0x1400bc1a0
// ExtraLitWaterRefs::AddReference   extradataobjects.cpp:2576
namespace f4m_1400bc1a0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_1400bc1a0
{
    explicit ScopedMemoryContext_1400bc1a0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400bc1a0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ListNode_1400bc1a0
{
    ListNode_1400bc1a0(void* i) throw() { next = 0; item = i; }
    void* item;
    ListNode_1400bc1a0* next;
};

struct ListOwner_1400bc1a0
{
    char pad00[0x18];
    ListNode_1400bc1a0 list;    // 0x18
};

void ExtraLitWaterRefs_AddReference(ListOwner_1400bc1a0* self, void* item)
{
    ScopedMemoryContext_1400bc1a0 scope(0x5e);
    ListNode_1400bc1a0* head = &self->list;
    for (ListNode_1400bc1a0* node = head; node; node = node->next)
    {
        if (node->item == item)
            return;
    }
    if (item)
    {
        if (head->item)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
            ListNode_1400bc1a0* node = memory ? new (memory) ListNode_1400bc1a0(head->item) : 0;
            node->next = head->next;
            head->next = node;
        }
        head->item = item;
    }
}
}   // namespace f4m_1400bc1a0

// @f4 0x1400bc290
// ExtraLitWaterRefs::CompareImpl   extradataobjects.cpp:2523
namespace f4m_1400bc290 {
// One node of the reference list: the referenced object and the next link.
struct WaterRefNode {
    void* m_item;
    WaterRefNode* m_pkNext;
};

// ExtraLitWaterRefs  // src: PDB 1.10.155
struct ExtraLitWaterRefs {
    char pad0[0x18];
    WaterRefNode RefList;
};

// CompareImpl  // src: PDB 1.10.155
char ExtraLitWaterRefs_CompareImpl(ExtraLitWaterRefs* this_, const ExtraLitWaterRefs* arCompare) {
    WaterRefNode* pRefList = &this_->RefList;
    int otherCount = 0;
    int thisCount = 0;
    for (WaterRefNode* node = pRefList; node != nullptr; node = node->m_pkNext) {
        void* item = node->m_item;
        if (item != nullptr)
            ++thisCount;
    }

    const WaterRefNode* compareCursor = &arCompare->RefList;
    for (const WaterRefNode* node = compareCursor; node != nullptr; node = node->m_pkNext) {
        if (node->m_item != nullptr)
            ++otherCount;
    }

    if (thisCount != otherCount)
        return 1;

    const WaterRefNode* compareNode = compareCursor;
    if (compareNode != nullptr) {
        do {
            if (compareNode->m_pkNext == nullptr && compareNode->m_item == nullptr)
                break;
            WaterRefNode* refListHead = &this_->RefList;
            WaterRefNode* search = refListHead;
            if (refListHead == nullptr)
                return 1;
            void* targetItem = compareNode->m_item;
            while (search->m_item != targetItem && (search = search->m_pkNext) != nullptr)
                ;
            if (search == nullptr)
                return 1;
            compareNode = compareNode->m_pkNext;
        } while (compareNode != nullptr);
    }
    return 0;
}
}   // namespace f4m_1400bc290

// @f4 0x1400bc320
// ExtraLevCreaModifier::ExtraLevCreaModifier   extradataobjects.cpp:2618
namespace f4m_1400bc320 {
// src: RTTI vtable ??_7ExtraLevCreaModifier@@6B@ = 0x142c53570 in f4decomp_symbols.json
extern "C" char DAT_142c53570[];

struct ExtraLevCreaModifier {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18
};

ExtraLevCreaModifier* ExtraLevCreaModifier_ctor(ExtraLevCreaModifier* self) {
    self->f12 = 0x1e;
    self->f18 = 4;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = DAT_142c53570;
    return self;
}
}   // namespace f4m_1400bc320

// @f4 0x1400bc350
// ExtraLevCreaModifier::GetMultiplier   extradataobjects.cpp:2633
namespace f4m_1400bc350 {
// src: pLevCreaModMult is the table of four value-type records; +8 holds the float
extern "C" char pLevCreaModMult[];
// src: DAT_142c48d60 is the default float returned for out-of-range indices
extern "C" float DAT_142c48d60;

struct Record350 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: value-type table lookup, with a default for out-of-range indices
float ExtraLevCreaModifier_GetMultiplier(int idx) {
    Record350** table = (Record350**)pLevCreaModMult;
    if ((unsigned)idx <= 3) return table[idx]->f08;
    return DAT_142c48d60;
}
}   // namespace f4m_1400bc350

// @f4 0x1400bc380
// ExtraLevCreaModifier::GetMultiplier   extradataobjects.cpp:2644
namespace f4m_1400bc380 {
// src: pLevCreaModMult is the table of four value-type records; +8 holds the float
extern "C" char pLevCreaModMult[];
// src: DAT_142c48d60 is the default float returned for out-of-range indices
extern "C" float DAT_142c48d60;

struct Record380 {
    void* f00; // 0x00
    float f08; // 0x08
};

// src: holder carries the table index at +0x18
struct Holder380 {
    unsigned char pad[0x18];
    int           idx; // 0x18
};

// src: value-type table lookup, with a default for out-of-range indices
float ExtraLevCreaModifier_GetMultiplier_2(Holder380* self) {
    int idx = self->idx;
    Record380** table = (Record380**)pLevCreaModMult;
    if ((unsigned)idx <= 3) return table[idx]->f08;
    return DAT_142c48d60;
}
}   // namespace f4m_1400bc380

// @f4 0x1400bc3b0
// ExtraLevCreaModifier::GetAllBelowForce   extradataobjects.cpp:2650
namespace f4m_1400bc3b0 {
// src: holder carries the selector at +0x18
struct Holder3b0 {
    unsigned char pad[0x18];
    int           idx; // 0x18
};

// src: map the value-type selector to a compact code
int ExtraLevCreaModifier_GetAllBelowForce(Holder3b0* self) {
    switch (self->idx) {
    case 0: return 1;
    case 3: return 2;
    case 4: return 0;
    default: return -1;
    }
}
}   // namespace f4m_1400bc3b0

// @f4 0x1400bc3e0
// ExtraLevCreaModifier::CompareImpl   extradataobjects.cpp:2625
namespace f4m_1400bc3e0 {
bool ExtraLevCreaModifier_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc3e0

// @f4 0x1400bc3f0
// ExtraPoison::~ExtraPoison   extradataobjects.cpp:2678
namespace f4m_1400bc3f0 {
struct Global_1400bc3f0
{
    char pad00[0x360];
    uint32_t flags;         // 0x360
    bool IsBit1() const { return (flags >> 1) & 1; }
};

extern Global_1400bc3f0* pSaveLoadGame;
extern void* DAT_1458d0788;

bool TESForm_IsCreated(void* obj) throw();
void BGSCreatedObjectManager_DecrementRef(void* manager, void* obj) throw();

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class ExtraPoison : public BSExtraData
{
public:
    virtual ~ExtraPoison() throw();

    char pad10[0x10];
    void* poison;           // 0x20
};

ExtraPoison::~ExtraPoison() throw()
{
    if (poison)
    {
        if (TESForm_IsCreated(poison))
        {
            Global_1400bc3f0* g = pSaveLoadGame;
            if (!g || !g->IsBit1())
                BGSCreatedObjectManager_DecrementRef(DAT_1458d0788, poison);
        }
        poison = 0;
    }
}
}   // namespace f4m_1400bc3f0

// @f4 0x1400bc460
// ExtraPoison::QPoison   extradataobjects.cpp:2693
namespace f4m_1400bc460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* ExtraPoison_QPoison(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1400bc460

// @f4 0x1400bc470
// ExtraPoison::SetPoison   extradataobjects.cpp:2699
namespace f4m_1400bc470 {
struct Object;
struct Type_145a73360;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* pSaveLoadGame;
extern unsigned __int64 DAT_1458d0788;
unsigned char TESForm_IsCreated(unsigned __int64);
void BGSCreatedObjectManager_DecrementRef(unsigned __int64, unsigned __int64);
void BGSCreatedObjectManager_IncrementRef(unsigned __int64, unsigned __int64);

void ExtraPoison_SetPoison(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u20;
	if (auiArg1 != v0)
	{
	if (v0)
	{
	unsigned char r0 = TESForm_IsCreated(v0);
	if ((unsigned char)r0)
	{
	Type_145a73360* v1 = pSaveLoadGame;
	if (!v1 || !((unsigned char)(v1->u360 >> 1) & 1))
	{
	BGSCreatedObjectManager_DecrementRef(DAT_1458d0788, apThis->u20);
	}
	}
	}
	apThis->u20 = auiArg1;
	if (auiArg1)
	{
	unsigned char r2 = TESForm_IsCreated(auiArg1);
	if ((unsigned char)r2)
	{
	Type_145a73360* v2 = pSaveLoadGame;
	if (!v2 || !((unsigned char)(pSaveLoadGame->u360 >> 1) & 1))
	{
	BGSCreatedObjectManager_IncrementRef(DAT_1458d0788, apThis->u20);
	}
	}
	}
	}
}
}   // namespace f4m_1400bc470

// @f4 0x1400bc510
// ExtraPoison::CompareImpl   extradataobjects.cpp:2686
namespace f4m_1400bc510 {
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair510 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    int            f18;         // 0x18
    unsigned char  pad1c[4];    // 0x1c..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool ExtraPoison_CompareImpl(Pair510* a, Pair510* b) {
    return b->f20 != a->f20 || b->f18 != a->f18;
}
}   // namespace f4m_1400bc510

// @f4 0x1400bc530
// ExtraEnchantment::CompareImpl   extradataobjects.cpp:2722
namespace f4m_1400bc530 {
// src: layout of the ExtraData comparison pair (offsets from the game)
struct Pair530 {
    unsigned char  pad00[0x18]; // 0x00..0x17
    unsigned short f18;         // 0x18
    unsigned char  f1a;         // 0x1a
    unsigned char  pad1b[5];    // 0x1b..0x1f
    void*          f20;         // 0x20
};

// src: inequality test shared by the Extra* value types
bool ExtraEnchantment_CompareImpl(Pair530* a, Pair530* b) {
    return b->f20 != a->f20 || b->f18 != a->f18 || b->f1a != a->f1a;
}
}   // namespace f4m_1400bc530

// @f4 0x1400bc560
// ExtraLastFinishedSequence::ExtraLastFinishedSequence   extradataobjects.cpp:2730
namespace f4m_1400bc560 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142c53590[];

uint64_t ExtraLastFinishedSequence_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x40;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53590);
    BSFixedString_ctor((arg1 + 0x18));
    return arg1;
}
}   // namespace f4m_1400bc560

// @f4 0x1400bc5a0
// ExtraLastFinishedSequence::~ExtraLastFinishedSequence   extradataobjects.cpp:2741
namespace f4m_1400bc5a0 {
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char DAT_142c53590[];
extern unsigned char DAT_142c4bdf0[];

uint64_t ExtraLastFinishedSequence_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(DAT_142c53590);
    BSFixedString_dtor((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
    return reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400bc5a0

// @f4 0x1400bc5e0
// ExtraLastFinishedSequence::ReplaceSequenceName   extradataobjects.cpp:2736
namespace f4m_1400bc5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void BSFixedString_op_shift_left(void*);

void ExtraLastFinishedSequence_ReplaceSequenceName(Object* apArg1)
{
    BSFixedString_op_shift_left(&apArg1->m18);
}
}   // namespace f4m_1400bc5e0

// @f4 0x1400bc5f0
// ExtraLastFinishedSequence::CompareImpl   extradataobjects.cpp:2748
namespace f4m_1400bc5f0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraLastFinishedSequence_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraLastFinishedSequence_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc5f0

// @f4 0x1400bc610
// ExtraSpawnContainer::ExtraSpawnContainer   extradataobjects.cpp:2769
namespace f4m_1400bc610 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

extern uint32_t BSUntypedPointerHandle_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
};

// src: RTTI
class ExtraSpawnContainer : public BSExtraData
{
public:
    ExtraSpawnContainer();
    virtual ~ExtraSpawnContainer();

    ObjectRefHandle container;   // 18
};

ExtraSpawnContainer::ExtraSpawnContainer() : BSExtraData(0x43)
{
    container.handle = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1400bc610

// @f4 0x1400bc640
// ExtraSpawnContainer::~ExtraSpawnContainer   extradataobjects.cpp:2775
namespace f4m_1400bc640 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc640(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc640

// @f4 0x1400bc660
// ExtraSpawnContainer::CompareImpl   extradataobjects.cpp:2782
namespace f4m_1400bc660 {
bool ExtraSpawnContainer_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc660

// @f4 0x1400bc670
// ExtraAcousticParent::ExtraAcousticParent   extradataobjects.cpp:2790
namespace f4m_1400bc670 {
// src: RTTI vtable ??_7ExtraAcousticParent@@6B@ = 0x142c535d0 in f4decomp_symbols.json
extern "C" char DAT_142c535d0[];
// src: global BSUntypedPointerHandle_hNull read by this constructor
extern "C" int BSUntypedPointerHandle_hNull;
struct ExtraAcousticParent {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    int              f18;   // 0x18
    
};

ExtraAcousticParent* ExtraAcousticParent_ctor(ExtraAcousticParent* self) {
    self->f12 = 0xbc;
    self->f08 = 0;
    self->f10 = 0;
    self->vtbl = DAT_142c535d0;
    self->f18 = BSUntypedPointerHandle_hNull;
    return self;
}
}   // namespace f4m_1400bc670

// @f4 0x1400bc6a0
// ExtraAcousticParent::~ExtraAcousticParent   extradataobjects.cpp:2795
namespace f4m_1400bc6a0 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc6a0(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc6a0

// @f4 0x1400bc6c0
// ExtraAcousticParent::CompareImpl   extradataobjects.cpp:2802
namespace f4m_1400bc6c0 {
bool ExtraAcousticParent_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bc6c0

// @f4 0x1400bc6d0
// ExtraEmittanceSource::ExtraEmittanceSource   extradataobjects.cpp:2808
namespace f4m_1400bc6d0 {
// src: RTTI vtable ??_7ExtraEmittanceSource@@6B@ = 0x142c535f0 in f4decomp_symbols.json
extern "C" char DAT_142c535f0[];

struct ExtraEmittanceSource {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraEmittanceSource* ExtraEmittanceSource_ctor(ExtraEmittanceSource* self) {
    self->f12 = 0x63;
    self->f08 = 0;
    self->vtbl = DAT_142c535f0;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc6d0

// @f4 0x1400bc700
// ExtraEmittanceSource::~ExtraEmittanceSource   extradataobjects.cpp:2814
namespace f4m_1400bc700 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bc700(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc700

// @f4 0x1400bc720
// ExtraEmittanceSource::CompareImpl   extradataobjects.cpp:2821
namespace f4m_1400bc720 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraEmittanceSource_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraEmittanceSource_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc720

// @f4 0x1400bc740
// ExtraMultiBoundData::ExtraMultiBoundData   extradataobjects.cpp:2842
namespace f4m_1400bc740 {
// src: RTTI vtable ??_7ExtraMultiBoundData@@6B@ = 0x142c53610 in f4decomp_symbols.json
extern "C" char DAT_142c53610[];

struct ExtraMultiBoundData {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraMultiBoundData* ExtraMultiBoundData_ctor(ExtraMultiBoundData* self) {
    self->f12 = 0x5f;
    self->f08 = 0;
    self->vtbl = DAT_142c53610;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc740

// @f4 0x1400bc770
// ExtraMultiBoundData::~ExtraMultiBoundData   extradataobjects.cpp:2847
namespace f4m_1400bc770 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c53610[];
extern void* DAT_142c4bdf0[];
void MemoryManager_UpdateInitState(void*, void*);

void ExtraMultiBoundData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142c53610;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc770

// @f4 0x1400bc7e0
// ExtraMultiBoundData::CompareImpl   extradataobjects.cpp:2854
namespace f4m_1400bc7e0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct MapMarkerData;
extern bool MultiBoundMarkerData_Compare(const MapMarkerData* marker, const MapMarkerData* other);

class ExtraMapMarker : public BSExtraData
{
public:
    bool ExtraMultiBoundData_CompareImpl(const BSExtraData& other) const;
private:
    MapMarkerData* mapMarkerData;
};

bool ExtraMapMarker::ExtraMultiBoundData_CompareImpl(const BSExtraData& other) const
{
    return MultiBoundMarkerData_Compare(mapMarkerData, static_cast<const ExtraMapMarker&>(other).mapMarkerData);
}
}   // namespace f4m_1400bc7e0

// @f4 0x1400bc800
// ExtraMultiBoundRef::ExtraMultiBoundRef   extradataobjects.cpp:2827
namespace f4m_1400bc800 {
// src: RTTI vtable ??_7ExtraMultiBoundRef@@6B@ = 0x142c53630 in f4decomp_symbols.json
extern "C" char DAT_142c53630[];

struct ExtraMultiBoundRef {
    void*            vtbl;  // 0x00
    unsigned __int64 f08;   // 0x08
    unsigned short   f10;   // 0x10
    unsigned char    f12;   // 0x12
    unsigned char    unk13; // 0x13
    unsigned char    unk14; // 0x14
    unsigned char    unk15; // 0x15
    unsigned char    unk16; // 0x16
    unsigned char    unk17; // 0x17
    void*            f18;   // 0x18
    
};

ExtraMultiBoundRef* ExtraMultiBoundRef_ctor(ExtraMultiBoundRef* self) {
    self->f12 = 0x60;
    self->f08 = 0;
    self->vtbl = DAT_142c53630;
    self->f10 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_1400bc800

// @f4 0x1400bc830
// ExtraMultiBoundRef::CompareImpl   extradataobjects.cpp:2836
namespace f4m_1400bc830 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraMultiBoundRef_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraMultiBoundRef_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bc830

// @f4 0x1400bc850
// ExtraMultiBound::ExtraMultiBound   extradataobjects.cpp:2860
namespace f4m_1400bc850 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraMultiBound : BSExtraData { W<void*> m18; ExtraMultiBound(); virtual ~ExtraMultiBound(); };
ExtraMultiBound::ExtraMultiBound() : BSExtraData(0x5e), m18(0) {}
}   // namespace f4m_1400bc850

// @f4 0x1400bc880
// ExtraMultiBound::~ExtraMultiBound   extradataobjects.cpp:2864
namespace f4m_1400bc880 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53650[];
extern void* DAT_142c4bdf0[];

void ExtraMultiBound_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c53650;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc880

// @f4 0x1400bc8c0
// ExtraPortal::ExtraPortal   extradataobjects.cpp:2874
namespace f4m_1400bc8c0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPortal : BSExtraData { W<void*> m18; ExtraPortal(); virtual ~ExtraPortal(); };
ExtraPortal::ExtraPortal() : BSExtraData(0x74), m18(0) {}
}   // namespace f4m_1400bc8c0

// @f4 0x1400bc8f0
// ExtraRoom::ExtraRoom   extradataobjects.cpp:2880
namespace f4m_1400bc8f0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRoom : BSExtraData { W<void*> m18; ExtraRoom(); virtual ~ExtraRoom(); };
ExtraRoom::ExtraRoom() : BSExtraData(0x75), m18(0) {}
}   // namespace f4m_1400bc8f0

// @f4 0x1400bc920
// ExtraRoom::~ExtraRoom   extradataobjects.cpp:2884
namespace f4m_1400bc920 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53690[];
extern void* DAT_142c4bdf0[];

void ExtraRoom_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c53690;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bc920

// @f4 0x1400bc960
// ExtraOcclusionShape::ExtraOcclusionShape   extradataobjects.cpp:2868
namespace f4m_1400bc960 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraOcclusionShape : BSExtraData { W<void*> m18; ExtraOcclusionShape(); virtual ~ExtraOcclusionShape(); };
ExtraOcclusionShape::ExtraOcclusionShape() : BSExtraData(0x6d), m18(0) {}
}   // namespace f4m_1400bc960

// @f4 0x1400bc990
// ExtraItemDropper::ExtraItemDropper   extradataobjects.cpp:2888
namespace f4m_1400bc990 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraItemDropper : BSExtraData { W<unsigned int> m18; ExtraItemDropper(); virtual ~ExtraItemDropper(); };
ExtraItemDropper::ExtraItemDropper() : BSExtraData(0x38), m18(0) {}
}   // namespace f4m_1400bc990

// @f4 0x1400bc9c0
// ExtraDroppedItemList::ExtraDroppedItemList   extradataobjects.cpp:2894
namespace f4m_1400bc9c0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDroppedItemList : BSExtraData { unsigned int m18; char pad0[4]; W<void*> m20; ExtraDroppedItemList(); virtual ~ExtraDroppedItemList(); };
ExtraDroppedItemList::ExtraDroppedItemList() : BSExtraData(0x39), m18(0), m20(0) {}
}   // namespace f4m_1400bc9c0

// @f4 0x1400bc9f0
// ExtraDroppedItemList::~ExtraDroppedItemList   extradataobjects.cpp:2899
namespace f4m_1400bc9f0 {
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned) throw();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state) throw();

static inline void HeapFree(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    BSExtraData* next; // 08
    uint16_t flags;    // 10
    uint8_t type;      // 12
};

void BSSimpleList_dtor_3(void* p) throw();

class ExtraDroppedItemList : public BSExtraData {
public:
    virtual ~ExtraDroppedItemList();
    BSSimpleList<uint32_t> items; // 18
};

// src: RTTI (ExtraDroppedItemList destructor)
ExtraDroppedItemList::~ExtraDroppedItemList()
{
    BSSimpleList<uint32_t>* list = &items;
    while (list->m_pkNext) {
        BSSimpleList<uint32_t>* rest = list->m_pkNext->m_pkNext;
        list->m_pkNext->m_pkNext = 0;
        BSSimpleList<uint32_t>* node = list->m_pkNext;
        if (node) {
            BSSimpleList_dtor_3(node);
            HeapFree(node);
        }
        list->m_pkNext = rest;
    }
    list->m_item = 0;
    BSSimpleList_dtor_3(&list->m_item);
}
}   // namespace f4m_1400bc9f0

// @f4 0x1400bcab0
// ExtraSavedAnimation::ExtraSavedAnimation   extradataobjects.cpp:2907
namespace f4m_1400bcab0 {
// Stand-in for the extra-data base (inline constructor taking the type byte).
class ExtraDataBase_1400bcab0
{
public:
    explicit ExtraDataBase_1400bcab0(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase_1400bcab0();

    ExtraDataBase_1400bcab0* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

struct AnimationPtr_1400bcab0
{
    void* pointer;

    AnimationPtr_1400bcab0() : pointer(0) {}
};

// src: RTTI (vtable ??_7ExtraSavedAnimation@@6B@); extra data type 0x41.
class ExtraSavedAnimation : public ExtraDataBase_1400bcab0
{
public:
    ExtraSavedAnimation();
    virtual ~ExtraSavedAnimation();

    AnimationPtr_1400bcab0 animation;   // 0x18
};

ExtraSavedAnimation::ExtraSavedAnimation() : ExtraDataBase_1400bcab0(0x41)
{
}
}   // namespace f4m_1400bcab0

// @f4 0x1400bcb50
// ExtraSavedAnimation::DeleteBuffer   extradataobjects.cpp:2916
namespace f4m_1400bcb50 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void ExtraSavedAnimation_DeleteBuffer(S* self)
{
    void* p = self->field18;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    self->field18 = nullptr;
}
}   // namespace f4m_1400bcb50

// @f4 0x1400bcbb0
// ExtraSavedHavokData::ExtraSavedHavokData   extradataobjects.cpp:2922
namespace f4m_1400bcbb0 {
struct Ptr { void* p; Ptr() : p(0) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraSavedHavokData : BSExtraData { Ptr data; ExtraSavedHavokData(); virtual ~ExtraSavedHavokData(); };
ExtraSavedHavokData::ExtraSavedHavokData() : BSExtraData(0x3c) {  }
}   // namespace f4m_1400bcbb0

// @f4 0x1400bcc50
// ExtraSavedHavokData::DeleteBuffer   extradataobjects.cpp:2931
namespace f4m_1400bcc50 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct S { char pad[0x18]; void* field18; };

void ExtraSavedHavokData_DeleteBuffer(S* self)
{
    void* p = self->field18;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    self->field18 = nullptr;
}
}   // namespace f4m_1400bcc50

// @f4 0x1400bcde0
// ExtraFriendHits::GetHitCount   extradataobjects.cpp:2960
namespace f4m_1400bcde0 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

extern __declspec(thread) unsigned int etMemContextS;
void ExtraFriendHits_RemoveOldHits(Object*);

unsigned int ExtraFriendHits_GetHitCount(Object* apThis)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x5e;
	ExtraFriendHits_RemoveOldHits(apThis);
	unsigned int v1 = apThis->u28;
	etMemContextS = v0;
	return v1;
}
}   // namespace f4m_1400bcde0

// @f4 0x1400bce40
// ExtraFriendHits::RemoveOldHits   extradataobjects.cpp:2969
namespace f4m_1400bce40 {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  src: reasoned name
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: reasoned name (the AI clock AITimeStamp values are measured against)
extern float AITimer_fTimer;
// src: reasoned name (how long a friendly hit is remembered)
extern float DAT_14371a868;

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float GetElapsed() const { return AITimer_fTimer - fTime; }

    float fTime;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T& operator[](uint32_t index) { return ((T*)allocator.data)[index]; }
    uint32_t GetSize() const { return base.size; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        uint32_t tail = base.size - index - count;
        if (tail < count)
            moveCount = tail;
        base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(T));
        base.size -= count;
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint16_t usFlags;           // 10
    uint8_t eType;              // 12
};

// src: PC_PDB_2019 (ExtraFriendHits)
class ExtraFriendHits : public BSExtraData
{
public:
    void RemoveOldHits() throw();

    BSTArray<AITimeStamp> Hits;   // 18
};

// src: PC_PDB_2019 0x1400bce40
void ExtraFriendHits::RemoveOldHits()
{
    MemoryContextScope scope(0x5e);
    for (uint32_t i = 0; i < Hits.GetSize(); ++i)
    {
        AITimeStamp hit = Hits[i];
        if (hit.GetElapsed() > DAT_14371a868)
        {
            Hits.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace f4m_1400bce40

// @f4 0x1400bcf20
// ExtraRefractionProperty::ExtraRefractionProperty   extradataobjects.cpp:2987
namespace f4m_1400bcf20 {
class ExtraRefractionProperty  // src: RTTI ??_7ExtraRefractionProperty@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    float unk18;
    virtual ~ExtraRefractionProperty() {}
    ExtraRefractionProperty() {}
};

ExtraRefractionProperty* ExtraRefractionProperty_ctor(ExtraRefractionProperty* self, float a)
{
    self->type = 0x47;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraRefractionProperty::ExtraRefractionProperty();
    return self;
}
}   // namespace f4m_1400bcf20

// @f4 0x1400bcf50
// ExtraStartingWorldOrCell::ExtraStartingWorldOrCell   extradataobjects.cpp:420
namespace f4m_1400bcf50 {
// src: RTTI
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(nullptr), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

// The world space or cell an actor starts in.  src: RTTI
class ExtraStartingWorldOrCell : public BSExtraData {
public:
    ExtraStartingWorldOrCell();
    virtual ~ExtraStartingWorldOrCell();

    void* startingWorldOrCell;
};

ExtraStartingWorldOrCell::ExtraStartingWorldOrCell() : BSExtraData(0x48), startingWorldOrCell(nullptr)
{
}
}   // namespace f4m_1400bcf50

// @f4 0x1400bcf80
// ExtraEditorRef3DData::ExtraEditorRef3DData   extradataobjects.cpp:2995
namespace f4m_1400bcf80 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraEditorRef3DData : BSExtraData { void* m18; W<void*> m20; ExtraEditorRef3DData(); virtual ~ExtraEditorRef3DData(); };
ExtraEditorRef3DData::ExtraEditorRef3DData() : BSExtraData(0x4a), m18(0), m20(0) {}
}   // namespace f4m_1400bcf80

// @f4 0x1400bcfb0
// ExtraEditorRef3DData::~ExtraEditorRef3DData   extradataobjects.cpp:2999
namespace f4m_1400bcfb0 {
extern uint8_t DAT_142c4bdf0;
extern uint8_t DAT_142c537b0;

inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void ExtraEditorRef3DData_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)(self + 0x18);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c537b0);
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t **)(self + 0x18);
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)(self + 0x18) = 0;
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    v2 = *(int64_t *)(self + 0x20);
    if (v2 != 0) {
        v3 = *(int64_t **)(v2 + 0x28);
        if (v3 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
        }
        v3 = *(int64_t **)(self + 0x20);
        if (v3 != (int64_t *)0x0) {
            *(uint64_t *)(self + 0x20) = 0;
            v1 = v3 + 1;
            if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
                (*(void (**)(int64_t *))(*v3 + 8))(v3);
            }
        }
    }
    v3 = *(int64_t **)(self + 0x20);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    v3 = *(int64_t **)(self + 0x18);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4bdf0);
    return;
}
}   // namespace f4m_1400bcfb0

// @f4 0x1400bd080
// ExtraEditorRefMoveData::ExtraEditorRefMoveData   extradataobjects.cpp:3030
namespace f4m_1400bd080 {
extern "C" const uint8_t DAT_142c537d0;

// src: vtable identifies ExtraEditorRefMoveData.
void* InitializeExtraEditorRefMoveData(void* storage, const void* reference)
{
    uint8_t* data = static_cast<uint8_t*>(storage);
    data[0x12] = 0x4B;
    *reinterpret_cast<uint64_t*>(data + 0x08) = 0;
    *reinterpret_cast<uint16_t*>(data + 0x10) = 0;
    *reinterpret_cast<const void**>(data) = &DAT_142c537d0;

    if (reference) {
        const uint8_t* source = static_cast<const uint8_t*>(reference);
        uint32_t* angles = reinterpret_cast<uint32_t*>(data + 0x18);
        const uint32_t* sourceAngles = reinterpret_cast<const uint32_t*>(source + 0xC0);
        angles[0] = sourceAngles[0];
        angles[1] = sourceAngles[1];
        angles[2] = sourceAngles[2];

        uint32_t* position = reinterpret_cast<uint32_t*>(data + 0x24);
        const uint32_t* sourcePosition = reinterpret_cast<const uint32_t*>(source + 0xD0);
        position[0] = sourcePosition[0];
        position[1] = sourcePosition[1];
        position[2] = sourcePosition[2];

        uint32_t* savedPosition = reinterpret_cast<uint32_t*>(data + 0x30);
        savedPosition[0] = position[0];
        savedPosition[1] = position[1];
        savedPosition[2] = position[2];
    }

    return storage;
}
}   // namespace f4m_1400bd080

// @f4 0x1400bd100
// ExtraHasNoRumors::ExtraHasNoRumors   extradataobjects.cpp:3040
namespace f4m_1400bd100 {
class ExtraHasNoRumors  // src: RTTI ??_7ExtraHasNoRumors@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraHasNoRumors() {}
    ExtraHasNoRumors() {}
};

ExtraHasNoRumors* ExtraHasNoRumors_ctor(ExtraHasNoRumors* self, uint8_t a)
{
    self->type = 0x4d;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraHasNoRumors::ExtraHasNoRumors();
    return self;
}
}   // namespace f4m_1400bd100

// @f4 0x1400bd130
// ExtraSound::ExtraSound   extradataobjects.cpp:3046
namespace f4m_1400bd130 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraSound : public BSExtraData
{
public:
    ExtraSound(BSSoundHandle handle);
    virtual ~ExtraSound();

    BSSoundHandle handle;   // 18
};

ExtraSound::ExtraSound(BSSoundHandle handle) : BSExtraData(0x4e)
{
    this->handle = handle;
}
}   // namespace f4m_1400bd130

// @f4 0x1400bd170
// ExtraSound::~ExtraSound   extradataobjects.cpp:3050
namespace f4m_1400bd170 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bd170(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bd170

// @f4 0x1400bd190
// ExtraCreatureAwakeSound::SaveGame   extradataobjects.cpp:3057
namespace f4m_1400bd190 {
struct SaveBuffer;

extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(SaveBuffer* buffer, const void* data, uint32_t size,
                   uint32_t elementSize, uint32_t flags);
}

// src: reasoned name
void SaveFloatAndField(const void* object, SaveBuffer* buffer)
{
    const uint8_t* fields = static_cast<const uint8_t*>(object);
    uint8_t* storage = reinterpret_cast<uint8_t*>(buffer);
    uint32_t& offset = *reinterpret_cast<uint32_t*>(storage + 0x14);
    const uint32_t end = offset + 4;
    const float value = *reinterpret_cast<const float*>(fields + 0x24);

    if (end > *reinterpret_cast<const uint32_t*>(storage + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);

    uint8_t* data = *reinterpret_cast<uint8_t**>(storage + 0x08);
    *reinterpret_cast<float*>(data + offset) = value;
    offset = end;
    BGSSaveGameBuffer_SaveDataEndian(buffer, fields + 0x28, 4, 4, 0);
}
}   // namespace f4m_1400bd190

// @f4 0x1400bd210
// ExtraCreatureAwakeSound::LoadGame   extradataobjects.cpp:3065
namespace f4m_1400bd210 {
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t alignment);

struct Object_1400bd210
{
    void ExtraCreatureAwakeSound_LoadGame(void* stream);

    char pad0[0x24];
    uint32_t first;     // 0x24
    uint32_t second;    // 0x28
};

void Object_1400bd210::ExtraCreatureAwakeSound_LoadGame(void* stream)
{
    BGSLoadGameBuffer_LoadDataEndian(stream, &first, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &second, 4, 4);
}
}   // namespace f4m_1400bd210

// @f4 0x1400bd260
// ExtraCreatureAwakeSound::CompareImpl   extradataobjects.cpp:3075
namespace f4m_1400bd260 {
extern "C" float DAT_142c4b194;

// src: reasoned name from the float tolerance and value comparison.
bool DifferInFloatOrValue(const void* left, const void* right)
{
    const uint8_t* lhs = static_cast<const uint8_t*>(left);
    const uint8_t* rhs = static_cast<const uint8_t*>(right);
    const float rightValue = *reinterpret_cast<const float*>(rhs + 0x24);
    const float leftValue = *reinterpret_cast<const float*>(lhs + 0x24);

    const bool withinTolerance = leftValue > rightValue
        ? !(leftValue - rightValue >= DAT_142c4b194)
        : !(rightValue - leftValue >= DAT_142c4b194);

    if (withinTolerance &&
        *reinterpret_cast<const uint32_t*>(lhs + 0x28) ==
        *reinterpret_cast<const uint32_t*>(rhs + 0x28))
        return false;

    return true;
}
}   // namespace f4m_1400bd260

// @f4 0x1400bd2b0
// ExtraCreatureMovementSound::ExtraCreatureMovementSound   extradataobjects.cpp:3083
namespace f4m_1400bd2b0 {
template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: modding community (CommonLibF4 BSSoundHandle)
struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    uint32_t soundID;     // 00
    bool assumeSuccess;   // 04
    int8_t state;         // 05
};

// src: RTTI
class ExtraCreatureMovementSound : public BSExtraData
{
public:
    ExtraCreatureMovementSound(BSSoundHandle handle);
    virtual ~ExtraCreatureMovementSound();

    BSSoundHandle handle;   // 18
};

ExtraCreatureMovementSound::ExtraCreatureMovementSound(BSSoundHandle handle) : BSExtraData(0x86)
{
    this->handle = handle;
}
}   // namespace f4m_1400bd2b0

// @f4 0x1400bd2f0
// ExtraActivateLoopSound::ExtraActivateLoopSound   extradataobjects.cpp:3088
namespace f4m_1400bd2f0 {
class __declspec(novtable) BSExtraData  // src: RTTI
{
public:
	BSExtraData(uint8_t a_type) : next(0), unk10(0), type(a_type) {}

	virtual void Unk00();

	BSExtraData* next;   // 08
	uint16_t     unk10;  // 10
	uint8_t      type;   // 12
};

struct BSSoundHandle
{
	BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

	uint32_t soundID;  // 00
	bool     assumeSuccess;  // 04
	uint8_t  state;          // 05
	uint16_t pad06;    // 06
};

// src: RTTI (ExtraActivateLoopSound) - constructor
class ExtraActivateLoopSound : public BSExtraData
{
public:
	ExtraActivateLoopSound(BSSoundHandle a_handle);

	virtual void Unk00();

	BSSoundHandle handle;  // 18
};

ExtraActivateLoopSound::ExtraActivateLoopSound(BSSoundHandle a_handle) :
	BSExtraData(0x83)
{
	handle = a_handle;
}
}   // namespace f4m_1400bd2f0

// @f4 0x1400bd330
// ExtraActivateLoopSound::~ExtraActivateLoopSound   extradataobjects.cpp:3092
namespace f4m_1400bd330 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400bd330(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bd330

// @f4 0x1400bd350
// ExtraCanTalkToPlayer::ExtraCanTalkToPlayer   extradataobjects.cpp:3100
namespace f4m_1400bd350 {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* ExtraCanTalkToPlayer_ctor(ExtraCanTalkToPlayer* self)
{
    self->type = 0x54;
    self->unk18 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace f4m_1400bd350

// @f4 0x1400bd380
// ExtraCanTalkToPlayer::ExtraCanTalkToPlayer   extradataobjects.cpp:3105
namespace f4m_1400bd380 {
class ExtraCanTalkToPlayer  // src: RTTI ??_7ExtraCanTalkToPlayer@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint8_t pad[5];
    uint8_t unk18;
    virtual ~ExtraCanTalkToPlayer() {}
    ExtraCanTalkToPlayer() {}
};

ExtraCanTalkToPlayer* ExtraCanTalkToPlayer_ctor_2(ExtraCanTalkToPlayer* self, uint8_t a)
{
    self->type = 0x54;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraCanTalkToPlayer::ExtraCanTalkToPlayer();
    return self;
}
}   // namespace f4m_1400bd380

// @f4 0x1400bd3d0
// ExtraFactionChanges::ExtraFactionChanges   extradataobjects.cpp:3119
namespace f4m_1400bd3d0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class ExtraDataBase_1400a95f0
{
public:
    explicit ExtraDataBase_1400a95f0(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase_1400a95f0();

    ExtraDataBase_1400a95f0* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};

class Array_1400bd3d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00 {};

class ExtraFactionChanges : public ExtraDataBase_1400a95f0
{
public:
    ExtraFactionChanges();
    virtual ~ExtraFactionChanges();

    uint8_t flag18;                                     // 0x18
    Array_1400bd3d0 entries;
    uint64_t field38;                                   // 0x38
};

ExtraFactionChanges::ExtraFactionChanges() : ExtraDataBase_1400a95f0(0x5b), flag18(0), field38(0)
{
}
}   // namespace f4m_1400bd3d0

// @f4 0x1400bd430
// ExtraFactionChanges::ExtraFactionChanges   extradataobjects.cpp:3123
namespace f4m_1400bd430 {
struct Object;
struct Arg1;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	unsigned char u18;
	char pad19[0x7];
	Member20_Object k20;
	unsigned __int64 u38;
};

struct Member20_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
	char pad19[0x7];
	Member20_Arg1 k20;
	unsigned __int64 u38;
};

extern void* DAT_142c53870[];
void BSTArray_ctor(void*, void*);

Object* ExtraFactionChanges_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u12 = 0x5b;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142c53870;
	apThis->u18 = (unsigned char)apArg1->u18;
	BSTArray_ctor(&apThis->k20, &apArg1->k20);
	apThis->u38 = apArg1->u38;
	return apThis;
}
}   // namespace f4m_1400bd430

// @f4 0x1400bd4f0
// ExtraFactionChanges::ExpelFromFaction   extradataobjects.cpp:3131
namespace f4m_1400bd4f0 {
extern __declspec(thread) unsigned int etMemContextS;
void ExtraFactionChanges_AddToFaction(void* heap, void* block, unsigned int flags) throw();
struct ContextScope {
    ContextScope(unsigned int context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = saved; }
    unsigned int saved;
};
void ExtraFactionChanges_ExpelFromFaction(void* heap, void* block)
{
    ContextScope scope(0x5e);
    if (block)
        ExtraFactionChanges_AddToFaction(heap, block, -1);
}
}   // namespace f4m_1400bd4f0

// @f4 0x1400bd5e0
// ExtraFactionChanges::SetFactionRank   extradataobjects.cpp:3141
namespace f4m_1400bd5e0 {
struct Entry
{
    const void* key;
    bool enabled;
    uint32_t metadata;
};

struct EntryList
{
    char listState[0x20];
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    bool ExtraFactionChanges_SetFactionRank(const void* key, bool enabled);
};

bool EntryList::ExtraFactionChanges_SetFactionRank(const void* key, bool enabled)
{
    uint32_t size = count;
    Entry* end = 0;
    Entry* current = end;
    if (size)
    {
        current = entries;
        end = current + size;
    }
    bool found = false;
    for (; current != end; ++current)
    {
        found = current->key == key;
        if (found)
        {
            current->enabled = enabled;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400bd5e0

// @f4 0x1400bd630
// ExtraFactionChanges::GetIsInFaction   extradataobjects.cpp:3171
namespace f4m_1400bd630 {
// Finds an entry with the given key in the object's entry range.
// src: PDB 1.10.155

struct Entry_1400bd630
{
    unsigned long long key; // +0x00
    unsigned long long pad; // +0x08
};

struct Object_1400bd630
{
    unsigned char pad00[0x20]; // +0x00..+0x1f
    Entry_1400bd630* entries;   // +0x20
    unsigned char pad28[8];     // +0x28..+0x2f
    unsigned int count;         // +0x30
};

bool ExtraFactionChanges_GetIsInFaction(Object_1400bd630* self, unsigned long long key)
{
    unsigned int count = self->count;
    Entry_1400bd630* end = 0;
    Entry_1400bd630* p = end;

    if (count != 0)
    {
        p = self->entries;
        end = p + count;
    }

    bool found = false;
    while (p != end)
    {
        found = (key == p->key);
        if (found)
            break;
        ++p;
    }

    return found;
}
}   // namespace f4m_1400bd630

// @f4 0x1400bd680
// ExtraFactionChanges::GetIsExpelled   extradataobjects.cpp:3177
namespace f4m_1400bd680 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

class TESFaction;

struct FACTION_RANK
{
    TESFaction* pFaction;   // 00
    signed char cRank;      // 08
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    uint64_t pNext;   // 08
    uint64_t unk10;   // 10
};

class ExtraFactionChanges : public BSExtraData
{
public:
    bool GetIsExpelled(const TESFaction* apFaction) const;
    bool bRemoveCrimeFaction;                    // 18
    BSTArray<FACTION_RANK> FactionChangesA;      // 20
    TESFaction* pCrimeFaction;                   // 38
};

// src: PC_PDB_2019 0x1400bd680
bool ExtraFactionChanges::GetIsExpelled(const TESFaction* apFaction) const
{
    FACTION_RANK* pIter = FactionChangesA.begin();
    FACTION_RANK* pEnd = FactionChangesA.end();
    bool bFound = false;
    for (; pIter != pEnd; ++pIter)
    {
        bFound = apFaction == pIter->pFaction;
        if (bFound)
            break;
    }
    return bFound && pIter->cRank == -1;
}
}   // namespace f4m_1400bd680

// @f4 0x1400bd6e0
// ExtraFactionChanges::GetFactionRank   extradataobjects.cpp:3188
namespace f4m_1400bd6e0 {
struct Element {
    void* key;          // +0x00
    int8_t value;       // +0x08
    uint8_t unk09[7];
};

struct ElementArray {
    uint8_t unk00[0x20];
    Element* data;      // +0x20
    uint8_t unk28[0x08];
    uint32_t count;     // +0x30

    Element* begin() const { return count ? data : nullptr; }
    Element* end() const { return count ? data + count : nullptr; }
};

// Looks up `key` and stores the element's value, or -1 when there is no such element.
bool ExtraFactionChanges_GetFactionRank(const ElementArray* self, const void* key, int* out) {
    *out = -1;
    Element* end = nullptr;
    Element* it = nullptr;
    if (self->count) {
        it = self->data;
        end = self->data + self->count;
    }
    bool found = false;
    for (; it != end; ++it) {
        found = (key == it->key);
        if (found) {
            *out = it->value;
            break;
        }
    }
    return found;
}
}   // namespace f4m_1400bd6e0

// @f4 0x1400bd900
// ExtraFactionChanges::AddFactionChanges   extradataobjects.cpp:3223
namespace f4m_1400bd900 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400bd900Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;

// A faction and the rank held in it.  src: PC_PDB_2019 0x1400bd900
struct FACTION_RANK {
    TESFaction* pFaction;
    int8_t cRank;
};

// A position in a BSTArray.
template <class T>
class Unknown1400bd900Iterator {
public:
    explicit Unknown1400bd900Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1400bd900Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1400bd900Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 0x1400bd900
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1400bd900Iterator<T> begin() const
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1400bd900Iterator<T>(first);
    }
    Unknown1400bd900Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1400bd900Iterator<T>(last);
    }

    void Add(const T& item)
    {
        Unknown1400bd900Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// The base of every extra data entry.
class BSExtraData {
public:
    void* vtable;
    BSExtraData* next;
    uint64_t unk10;
};

// The faction changes of a reference.  src: PC_PDB_2019 0x1400bd900
class ExtraFactionChanges : public BSExtraData {
public:
    void AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther);

    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;
};

// src: PC_PDB_2019 0x1400bd900
void ExtraFactionChanges::AddFactionChanges(const BSTArray<FACTION_RANK, BSTArrayHeapAllocator>& arOther)
{
    for (auto& other : arOther) {
        bool bFound = false;
        for (auto& change : FactionChangesA) {
            bFound = change.pFaction == other.pFaction;
            if (bFound) {
                change.cRank = other.cRank;
            }
        }
        if (!bFound) {
            FactionChangesA.Add(other);
        }
    }
}
}   // namespace f4m_1400bd900

// @f4 0x1400bda20
// ExtraAmmo::CompareImpl   extradataobjects.cpp:3338
namespace f4m_1400bda20 {
bool ExtraAmmo_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bda20

// @f4 0x1400bda30
// RADIO_DATA::Copy   extradataobjects.cpp:3250
namespace f4m_1400bda30 {
struct A
{
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint8_t fc;
};

void RADIO_DATA_Copy(A* dst, A* src)
{
    if (src)
    {
        dst->f0 = src->f0;
        dst->f4 = src->f4;
        dst->f8 = src->f8;
        dst->fc = src->fc;
    }
}
}   // namespace f4m_1400bda30

// @f4 0x1400bda60
// ExtraRadioData::CompareImpl   extradataobjects.cpp:3264
namespace f4m_1400bda60 {
struct A
{
    uint8_t unk00[0x18];
    uint64_t f18;
    uint64_t f20;
};

bool ExtraRadioData_CompareImpl(A* a, A* b)
{
    uint64_t d = a->f18 - b->f18;
    if (d == 0)
        d = a->f20 - b->f20;
    return d != 0;
}
}   // namespace f4m_1400bda60

// @f4 0x1400bda80
// ExtraCombatStyle::CompareImpl   extradataobjects.cpp:3274
namespace f4m_1400bda80 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraCombatStyle_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraCombatStyle_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bda80

// @f4 0x1400bdaa0
// ExtraPrimitive::SaveGame   extradataobjects.cpp:3284
namespace f4m_1400bdaa0 {
class TESForm;

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (NiColorA)
struct NiColorA
{
    float r, g, b, a;
};

// the color saved with every primitive (real name unknown)
extern const NiColorA BGSPrimitive_Color;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    // src: PC_PDB_2019 (BGSPrimitive::PRIMITIVE_TYPE)
    enum PRIMITIVE_TYPE
    {
    };

    virtual ~BGSPrimitive();

    // src: reasoned name
    PRIMITIVE_TYPE eType;   // 08
    // src: reasoned name
    NiPoint3 Radii;         // 0c
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraPrimitive)
class ExtraPrimitive : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BGSPrimitive* pPrimitive;   // 18
};

// src: PC_PDB_2019 0x1400bdaa0
void ExtraPrimitive::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    BGSPrimitive::PRIMITIVE_TYPE type = pPrimitive->eType;
    NiPoint3 radii = pPrimitive->Radii;
    NiColorA color = BGSPrimitive_Color;
    apSaveGameBuffer->SaveDataEndian(&type, 4, 4, 0);
    apSaveGameBuffer->Write(radii);
    apSaveGameBuffer->Write(color);
}
}   // namespace f4m_1400bdaa0

// @f4 0x1400bdbb0
// ExtraPrimitive::LoadGame   extradataobjects.cpp:3299
namespace f4m_1400bdbb0 {
struct Resource {
    virtual void Destroy(uint32_t flags);
};

struct ResourceHolder {
    void* field00;
    void* field08;
    void* field10;
    Resource* resource;
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Reader;
void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* output, uint32_t size, uint32_t alignment);
Resource* BGSPrimitive_CreateAbstract(uint32_t type, Vector3* firstVector, Vector4* secondVector);

void ExtraPrimitive_LoadGame(ResourceHolder* holder, Reader* reader)
{
    if (holder->resource) {
        holder->resource->Destroy(1);
    }
    holder->resource = 0;
    uint32_t type;
    Vector3 firstVector;
    Vector4 secondVector = { 0, 0, 0, 0 };
    BGSLoadGameBuffer_LoadDataEndian(reader, &type, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &firstVector, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &secondVector, 16, 4);
    holder->resource = BGSPrimitive_CreateAbstract(type, &firstVector, &secondVector);
}
}   // namespace f4m_1400bdbb0

// @f4 0x1400bdc60
// ExtraPrimitive::CompareImpl   extradataobjects.cpp:3319
namespace f4m_1400bdc60 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraPrimitive_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraPrimitive_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400bdc60

// @f4 0x1400bdc80
// ExtraPatrolRefData::~ExtraPatrolRefData   extradataobjects.cpp:5103
namespace f4m_1400bdc80 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c4bdf0[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

extern "C" char DAT_142c525e8[];
extern "C" void ExtraPatrolRefData_Clear(void*);
struct S { void* vtbl; };
void* ExtraPatrolRefData_dtor(S* self)
{
    self->vtbl = DAT_142c525e8;
    ExtraPatrolRefData_Clear(self);
    self->vtbl = DAT_142c4bdf0;
    return self->vtbl;
}
}   // namespace f4m_1400bdc80

// @f4 0x1400bdcb0
// ExtraPatrolRefData::Clear   extradataobjects.cpp:5109
namespace f4m_1400bdcb0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" char DAT_142c4bdf0[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

extern "C" void PatrolRefData_dtor(void*);
struct S { char pad[0x18]; void* field18; };
void ExtraPatrolRefData_Clear(S* self)
{
    void* p = self->field18;
    if (p) {
        PatrolRefData_dtor(p);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    }
    self->field18 = nullptr;
}
}   // namespace f4m_1400bdcb0

// @f4 0x1400bdd30
// ExtraPatrolRefData::CompareImpl   extradataobjects.cpp:5117
namespace f4m_1400bdd30 {
// Compares this patrol extra data with another: when both hold data, PatrolRefData_Compare compares them; when only one
// does, they differ; when neither does, true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

bool PatrolRefData_Compare(const void* data, const void* otherData);

// src: CommonLibF4 BSExtraData.h (slots 00-01 and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& compare) const;

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

// src: RTTI (ExtraPatrolRefData); its field is named by its offset
class ExtraPatrolRefData : public BSExtraData
{
public:
    bool CompareImpl(const BSExtraData& compare) const;   // src: CommonLibF4 BSExtraData.h (BSExtraData slot 01; vtable from the f4decomp symbol map)

    void* unknown018;   // 18
};

bool ExtraPatrolRefData::CompareImpl(const BSExtraData& compare) const
{
    const ExtraPatrolRefData& other = static_cast<const ExtraPatrolRefData&>(compare);
    if (unknown018)
    {
        if (other.unknown018)
            return PatrolRefData_Compare(unknown018, other.unknown018);
        return true;
    }
    return other.unknown018 == NULL ? true : false;
}
}   // namespace f4m_1400bdd30

// @f4 0x1400bdd60
// ExtraPatrolRefInUseData::ExtraPatrolRefInUseData   extradataobjects.cpp:3403
namespace f4m_1400bdd60 {
struct PatrolSrc_dd60 {
    char pad[0x14];
    uint32_t field14;
};

class ExtraPatrolRefInUseData {
public:
    virtual ~ExtraPatrolRefInUseData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
    uint32_t field18;
};

ExtraPatrolRefInUseData* ExtraPatrolRefInUseData_ctor(ExtraPatrolRefInUseData* self, PatrolSrc_dd60* src)
{
    self->unk08 = nullptr;
    self->type12 = 0x84;
    self->ExtraPatrolRefInUseData::ExtraPatrolRefInUseData();
    self->unk10 = 0;
    if (src) {
        self->field18 = src->field14;
        return self;
    }
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400bdd60

// @f4 0x1400bdda0
// ExtraPatrolRefInUseData::GetCanBeUsedBy   extradataobjects.cpp:3406
namespace f4m_1400bdda0 {
// Enumerations from the 1.10.155 symbols (not yet in a shared header).
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// TESForm::GetFormByNumericID (0x140152c90, static; not declared in shared TESForm.h).
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

// Actor::GetProcessLevel (0x140db8920; not bound in the shared symbol map).
PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);

// TESObjectREFR's vtable slots beyond TESForm (shared TESObjectREFR.h does not emit a vtable), up to IsDead at slot 192 (+0x600).
class PatrolRefDeadView : public TESObjectREFR
{
public:
    virtual void UnkVFunc4A();
    virtual void UnkVFunc4B();
    virtual void UnkVFunc4C();
    virtual void UnkVFunc4D();
    virtual void UnkVFunc4E();
    virtual void UnkVFunc4F();
    virtual void UnkVFunc50();
    virtual void UnkVFunc51();
    virtual void UnkVFunc52();
    virtual void UnkVFunc53();
    virtual void UnkVFunc54();
    virtual void UnkVFunc55();
    virtual void UnkVFunc56();
    virtual void UnkVFunc57();
    virtual void UnkVFunc58();
    virtual void UnkVFunc59();
    virtual void UnkVFunc5A();
    virtual void UnkVFunc5B();
    virtual void UnkVFunc5C();
    virtual void UnkVFunc5D();
    virtual void UnkVFunc5E();
    virtual void UnkVFunc5F();
    virtual void UnkVFunc60();
    virtual void UnkVFunc61();
    virtual void UnkVFunc62();
    virtual void UnkVFunc63();
    virtual void UnkVFunc64();
    virtual void UnkVFunc65();
    virtual void UnkVFunc66();
    virtual void UnkVFunc67();
    virtual void UnkVFunc68();
    virtual void UnkVFunc69();
    virtual void UnkVFunc6A();
    virtual void UnkVFunc6B();
    virtual void UnkVFunc6C();
    virtual void UnkVFunc6D();
    virtual void UnkVFunc6E();
    virtual void UnkVFunc6F();
    virtual void UnkVFunc70();
    virtual void UnkVFunc71();
    virtual void UnkVFunc72();
    virtual void UnkVFunc73();
    virtual void UnkVFunc74();
    virtual void UnkVFunc75();
    virtual void UnkVFunc76();
    virtual void UnkVFunc77();
    virtual void UnkVFunc78();
    virtual void UnkVFunc79();
    virtual void UnkVFunc7A();
    virtual void UnkVFunc7B();
    virtual void UnkVFunc7C();
    virtual void UnkVFunc7D();
    virtual void UnkVFunc7E();
    virtual void UnkVFunc7F();
    virtual void UnkVFunc80();
    virtual void UnkVFunc81();
    virtual void UnkVFunc82();
    virtual void UnkVFunc83();
    virtual void UnkVFunc84();
    virtual void UnkVFunc85();
    virtual void UnkVFunc86();
    virtual void UnkVFunc87();
    virtual void UnkVFunc88();
    virtual void UnkVFunc89();
    virtual void UnkVFunc8A();
    virtual void UnkVFunc8B();
    virtual void UnkVFunc8C();
    virtual void UnkVFunc8D();
    virtual void UnkVFunc8E();
    virtual void UnkVFunc8F();
    virtual void UnkVFunc90();
    virtual void UnkVFunc91();
    virtual void UnkVFunc92();
    virtual void UnkVFunc93();
    virtual void UnkVFunc94();
    virtual void UnkVFunc95();
    virtual void UnkVFunc96();
    virtual void UnkVFunc97();
    virtual void UnkVFunc98();
    virtual void UnkVFunc99();
    virtual void UnkVFunc9A();
    virtual void UnkVFunc9B();
    virtual void UnkVFunc9C();
    virtual void UnkVFunc9D();
    virtual void UnkVFunc9E();
    virtual void UnkVFunc9F();
    virtual void UnkVFuncA0();
    virtual void UnkVFuncA1();
    virtual void UnkVFuncA2();
    virtual void UnkVFuncA3();
    virtual void UnkVFuncA4();
    virtual void UnkVFuncA5();
    virtual void UnkVFuncA6();
    virtual void UnkVFuncA7();
    virtual void UnkVFuncA8();
    virtual void UnkVFuncA9();
    virtual void UnkVFuncAA();
    virtual void UnkVFuncAB();
    virtual void UnkVFuncAC();
    virtual void UnkVFuncAD();
    virtual void UnkVFuncAE();
    virtual void UnkVFuncAF();
    virtual void UnkVFuncB0();
    virtual void UnkVFuncB1();
    virtual void UnkVFuncB2();
    virtual void UnkVFuncB3();
    virtual void UnkVFuncB4();
    virtual void UnkVFuncB5();
    virtual void UnkVFuncB6();
    virtual void UnkVFuncB7();
    virtual void UnkVFuncB8();
    virtual void UnkVFuncB9();
    virtual void UnkVFuncBA();
    virtual void UnkVFuncBB();
    virtual void UnkVFuncBC();
    virtual void UnkVFuncBD();
    virtual void UnkVFuncBE();
    virtual void UnkVFuncBF();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

static inline bool IsFormDisabled(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 11) & 1) != 0;
}

static inline bool IsFormDeleted(const TESForm* apForm)
{
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

static inline Actor* CastToActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    bool GetCanBeUsedBy(const TESObjectREFR* apPotentialUser);

    unsigned int User;   // 0x18: form ID of the reference currently holding the patrol data
};

// src: PC_PDB_2019 0x1400bdda0
// Returns true if apPotentialUser already holds this patrol data, or if the recorded user is no longer a valid
// high-process active actor (in which case User is cleared to 0).
bool ExtraPatrolRefInUseData::GetCanBeUsedBy(const TESObjectREFR* apPotentialUser)
{
    bool bResult = false;
    if (apPotentialUser && apPotentialUser->GetFormID() == User)
    {
        bResult = true;
    }
    else
    {
        TESForm* pForm = TESForm_GetFormByNumericID(User);
        TESObjectREFR* pRef = pForm ? pForm->IsReference() : 0;
        // Q14: manual ref-counting avoids emitting an EH frame under /EHsc (the original unit was built without /EHsc).
        if (pRef)
        {
            pRef->IncRefCount();
        }

        // Q14: splitting the release conditions into three else-if arms causes the constant-zero CSE live range to
        // occupy rsi during register allocation before rematerialization, placing `this` in rbp as in the binary.
        if (!pRef || static_cast<PatrolRefDeadView*>(pRef)->IsDead(false) || IsFormDisabled(pRef) || IsFormDeleted(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (!CastToActor(pRef))
        {
            User = 0;
            bResult = true;
        }
        else if (CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_RESTRAINED
            || CastToActor(pRef)->nLifeState == ACTOR_LIFE_STATE_UNCONSCIOUS
            || Actor_GetProcessLevel(CastToActor(pRef)) != PROCESS_TYPE_HIGH)
        {
            User = 0;
            bResult = true;
        }

        if (pRef)
        {
            pRef->DecRefCount();
        }
    }
    return bResult;
}
}   // namespace f4m_1400bdda0

// @f4 0x1400bdea0
// ExtraPatrolRefInUseData::CompareImpl   extradataobjects.cpp:3452
namespace f4m_1400bdea0 {
bool ExtraPatrolRefInUseData_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400bdea0

// @f4 0x1400bdeb0
// ExtraOcclusionPlaneRefData::CompareImpl   extradataobjects.cpp:3459
namespace f4m_1400bdeb0 {
struct ExtraOcclusionPlaneRefData {
    uint8_t unknown_00[0x18];
    const uint32_t* values;
};

bool ExtraOcclusionPlaneRefData_CompareImpl(ExtraOcclusionPlaneRefData* self, const ExtraOcclusionPlaneRefData* other)
{
    if (!self->values && !other->values)
        return false;
    if (!self->values || !other->values)
        return true;

    const uint32_t* lhs = self->values;
    const uint32_t* rhs = other->values;
    for (int64_t i = 0; i < 4; ++i) {
        if (lhs[i] != rhs[i])
            return true;
    }
    return false;
}
}   // namespace f4m_1400bdeb0

// @f4 0x1400bdf00
// ExtraPortalRefData::CompareImpl   extradataobjects.cpp:3480
namespace f4m_1400bdf00 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    BSExtraData* pNext;         // 0x08
    uint16_t usFlags;           // 0x10
    uint8_t cEtype;             // 0x12
};

struct PortalLinkedRefData
{
    uint32_t refs[2];
};

// src: PC_PDB_2019 0x1400bdf00
class ExtraPortalRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    PortalLinkedRefData* pData;     // 0x18
};

bool ExtraPortalRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraPortalRefData& other = static_cast<const ExtraPortalRefData&>(arCompare);
    bool differ = false;
    if (!pData && !other.pData)
        return differ;
    if (!pData || !other.pData)
        return true;
    for (int i = 0; i < 2; ++i)
    {
        if (pData->refs[i] != other.pData->refs[i])
            return true;
    }
    return differ;
}
}   // namespace f4m_1400bdf00

// @f4 0x1400bdf50
// ExtraRoomRefData::ExtraRoomRefData   extradataobjects.cpp:4066
namespace f4m_1400bdf50 {
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* ExtraRoomRefData_ctor(ExtraRoomRefData* self)
{
    self->unk08 = nullptr;
    self->type12 = 0x77;
    self->ExtraRoomRefData::ExtraRoomRefData();
    self->unk10 = 0;
    self->field18 = 0;
    return self;
}
}   // namespace f4m_1400bdf50

// @f4 0x1400bdf80
// ExtraRoomRefData::ExtraRoomRefData   extradataobjects.cpp:4072
namespace f4m_1400bdf80 {
class ExtraRoomRefData {
public:
    virtual ~ExtraRoomRefData();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint64_t field18;
};

ExtraRoomRefData* ExtraRoomRefData_ctor_2(ExtraRoomRefData* self, uint64_t value)
{
    self->type12 = 0x77;
    self->field18 = value;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraRoomRefData::ExtraRoomRefData();
    return self;
}
}   // namespace f4m_1400bdf80

// @f4 0x1400bdfb0
// ExtraRoomRefData::CompareImpl   extradataobjects.cpp:4075
namespace f4m_1400bdfb0 {
class BGSLightingTemplate;
class TESImageSpace;
class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class RoomRefData
{
public:
    BSSimpleList<ObjectRefHandle> PortalList;
    BSSimpleList<ObjectRefHandle> RoomList;
    unsigned char cMaster;
    BGSLightingTemplate* pLightingTemplate;
    TESImageSpace* pImageSpace;
};

class ExtraRoomRefData : public BSExtraData
{
public:
    RoomRefData* pData;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400bdfb0
bool ExtraRoomRefData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraRoomRefData& kOther = static_cast<const ExtraRoomRefData&>(arCompare);
    bool bDifferent = false;

    if (pData || kOther.pData)
    {
        if (!pData || !kOther.pData)
            bDifferent = true;

        if (!bDifferent)
        {
            // Q14: bitwise xor matches the original's byte xor instruction on cMaster
            if (kOther.pData->cMaster ^ pData->cMaster)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            const BSSimpleList<ObjectRefHandle>* pThisNode = &pData->RoomList;
            const BSSimpleList<ObjectRefHandle>* pOtherNode = &kOther.pData->RoomList;

            if ((pThisNode == nullptr) != (pOtherNode == nullptr))
                bDifferent = true;

            if (!bDifferent)
            {
                while (!bDifferent)
                {
                    if (!pThisNode || !pOtherNode)
                        break;
                    if (!(pThisNode->m_item == pOtherNode->m_item))
                        bDifferent = true;
                    pOtherNode = pOtherNode->m_pkNext;
                    pThisNode = pThisNode->m_pkNext;
                }
            }
        }

        if (!bDifferent)
        {
            if (pData->pLightingTemplate != kOther.pData->pLightingTemplate)
                bDifferent = true;
        }

        if (!bDifferent)
        {
            if (pData->pImageSpace != kOther.pData->pImageSpace)
                bDifferent = true;
        }
    }

    return bDifferent;
}
}   // namespace f4m_1400bdfb0

// @f4 0x1400be080
// ExtraPackageData::~ExtraPackageData   extradataobjects.cpp:665
namespace f4m_1400be080 {
extern "C" {
extern const uintptr_t DAT_142c52648[];
extern const uintptr_t DAT_142c4bdf0[];
}

// src: reasoned name from ExtraPackageData and BSExtraData vtables
void DestroyExtraPackageData(void* self)
{
    const uintptr_t** vtable = static_cast<const uintptr_t**>(self);
    *vtable = DAT_142c52648;

    void* packageData = *reinterpret_cast<void**>(static_cast<unsigned char*>(self) + 0x18);
    if (packageData) {
        typedef void* (*DeletingDestructor)(void*, uint32_t);
        DeletingDestructor destroy = (*static_cast<DeletingDestructor**>(packageData))[0];
        destroy(packageData, 1);
    }

    *vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400be080

// @f4 0x1400be0c0
// ExtraCollisionData::CompareImpl   extradataobjects.cpp:672
namespace f4m_1400be0c0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint32_t* unknown018;
};

bool ExtraCollisionData_CompareImpl(const Object* left, const Object* right)
{
    if (left->unknown018 == nullptr && right->unknown018 == nullptr)
        return false;
    if (left->unknown018 == nullptr || right->unknown018 == nullptr)
        return true;
    if (*left->unknown018 != *right->unknown018)
        return true;
    return false;
}
}   // namespace f4m_1400be0c0

// @f4 0x1400be150
// ExtraGuardedRefData::~ExtraGuardedRefData   extradataobjects.cpp:692
namespace f4m_1400be150 {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct GuardedRefArray {
    ~GuardedRefArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraGuardedRefData : public BSExtraData {
public:
    virtual ~ExtraGuardedRefData() throw();

    GuardedRefArray guardedRefs;
};

// src: RTTI (ExtraGuardedRefData destructor)
ExtraGuardedRefData::~ExtraGuardedRefData() throw()
{
}
}   // namespace f4m_1400be150

// @f4 0x1400be3b0
// ExtraGuardedRefData::IsEmpty   extradataobjects.cpp:760
namespace f4m_1400be3b0 {
struct Obj {
    char m_pad_0x0[0x28];
    int m_value;
};

bool ExtraGuardedRefData_IsEmpty(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1400be3b0

// @f4 0x1400be3c0
// ExtraGuardedRefData::NotifyGuardsAboutActivation   extradataobjects.cpp:768
namespace f4m_1400be3c0 {
struct Form;
struct ActorState;
struct UpdateContext;

struct FormVTable
{
    void* inheritedMethods[51];
    Form* (*AsReference)(Form* form);
};

struct Form
{
    const FormVTable* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
};

struct Actor : Form
{
    uint64_t referenceState[92];
    ActorState* state;
};

struct PendingActorUpdate
{
    uint32_t formId;
    uint64_t timestamp;
    bool forceUpdate;
};

struct PendingActorUpdateStorage
{
    void* allocator;
    PendingActorUpdate* entries;
    uint32_t capacity;
};

struct PendingActorUpdates
{
    void* vtable;
    void* context;
    PendingActorUpdateStorage storage;
    uint32_t count;
};

extern uint64_t DAT_145b5b6d8;

Form* TESForm_GetFormByNumericID(uint32_t formId);
void AIProcess_NotifyGuardAboutActivation(ActorState* state, Actor* actor, Form* target, UpdateContext* context, bool forceUpdate);

void ExtraGuardedRefData_NotifyGuardsAboutActivation(const PendingActorUpdates* updates, UpdateContext* context, Form* target)
{
    for (uint32_t index = 0; index < updates->count; ++index)
    {
        const PendingActorUpdate& update = updates->storage.entries[index];
        if (update.timestamp - DAT_145b5b6d8 < 500 || update.forceUpdate)
        {
            Form* form = TESForm_GetFormByNumericID(update.formId);
            if (form)
            {
                Form* reference = form->vtable->AsReference(form);
                if (reference)
                {
                    const uint8_t actorFormType = 0x41;
                    Actor* actor = reference->formType == actorFormType ? static_cast<Actor*>(reference) : 0;
                    if (actor && actor->state)
                    {
                        AIProcess_NotifyGuardAboutActivation(actor->state, actor, target, context, update.forceUpdate);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1400be3c0

// @f4 0x1400be490
// ExtraGuardedRefData::GuardInfo::LoadGame   extradataobjects.cpp:807
namespace f4m_1400be490 {
struct SaveReader;
void BGSLoadGameBuffer_LoadFormID(SaveReader* reader, uint32_t* formId);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t bytes, uint32_t fieldSize);

struct SavedFormEntry
{
    uint32_t formId;
    uint64_t value;
    uint8_t flags;

    void ExtraGuardedRefData_GuardInfo_LoadGame(SaveReader* reader);
};

void SavedFormEntry::ExtraGuardedRefData_GuardInfo_LoadGame(SaveReader* reader)
{
    BGSLoadGameBuffer_LoadFormID(reader, &formId);
    BGSLoadGameBuffer_LoadDataEndian(reader, &value, sizeof(value), sizeof(value));
    return BGSLoadGameBuffer_LoadDataEndian(reader, &flags, sizeof(flags), sizeof(flags));
}
}   // namespace f4m_1400be490

// @f4 0x1400be4f0
// ExtraGuardedRefData::GuardInfo::SaveGame   extradataobjects.cpp:816
namespace f4m_1400be4f0 {
struct SaveBuffer;

void BGSSaveGameBuffer_SaveFormID(SaveBuffer* buffer, uint32_t formId, uint32_t options);
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t required);

struct SaveBuffer
{
    void* dispatch;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t length;

    template <class T>
    void Write(T value)
    {
        const uint32_t newLength = length + sizeof(value);
        if (newLength > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, newLength);
        memcpy(bytes + length, &value, sizeof(value));
        length = newLength;
    }
};

struct SavedReference
{
    uint32_t formId;
    uint64_t handle;
    uint8_t flags;
};

void ExtraGuardedRefData_GuardInfo_SaveGame(const SavedReference* reference, SaveBuffer* buffer)
{
    BGSSaveGameBuffer_SaveFormID(buffer, reference->formId, 0);
    buffer->Write(reference->handle);
    buffer->Write(reference->flags);
}
}   // namespace f4m_1400be4f0

// @f4 0x1400be580
// ExtraGuardedRefData::FindGuardByFormIDFunc   extradataobjects.cpp:828
namespace f4m_1400be580 {
bool ExtraGuardedRefData_FindGuardByFormIDFunc(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}
}   // namespace f4m_1400be580

// @f4 0x1400be590
// ExtraGuardedRefData::CompareImpl   extradataobjects.cpp:699
namespace f4m_1400be590 {
// src: PC_PDB_2019 0x1400be590

// One guard of a guarded reference: the form it names, the form it resolves to
// and the guard's flags.
struct GuardInfo
{
    uint32_t uiFormID;   // 0x00
    void*    pForm;      // 0x08
    uint8_t  ucFlags;    // 0x10
};

// The engine's dynamic array: the heap block and its capacity come from the
// allocator, the element count follows them.
template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    uint32_t size;       // 0x10

    T*       GetData()       { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
};

// The base of every extra data object a reference carries.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // 0x08
    uint16_t     usFlags;    // 0x10
    uint8_t      cEtype;     // 0x12
};

// The guards of a reference.
class ExtraGuardedRefData : public BSExtraData
{
public:
    virtual bool CompareImpl(BSExtraData const& arCompare) const;

    BSTArray<GuardInfo> Guards;   // 0x18
};

// True when this extra data differs from arCompare: both have to hold the same
// number of guards and every guard here has to appear in arCompare.
bool ExtraGuardedRefData::CompareImpl(BSExtraData const& arCompare) const
{
    const ExtraGuardedRefData& compare = static_cast<const ExtraGuardedRefData&>(arCompare);

    if (compare.Guards.size != Guards.size)
        return true;

    const uint32_t& compareCount = compare.Guards.size;

    for (uint32_t i = 0; i < Guards.size; i++)
    {
        const GuardInfo* guard = Guards.GetData() + i;
        int32_t found = -1;

        for (uint32_t j = 0; j < compareCount && found == -1; j++)
        {
            const GuardInfo* theirs = compare.Guards.GetData() + j;

            if (theirs->uiFormID == guard->uiFormID &&
                theirs->pForm == guard->pForm &&
                theirs->ucFlags == guard->ucFlags)
                found = static_cast<int32_t>(j);
        }

        if (found == -1)
            return true;
    }

    return false;
}
}   // namespace f4m_1400be590

// @f4 0x1400be640
// ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay   extradataobjects.cpp:3345
namespace f4m_1400be640 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c538f0[];
void MemoryManager_UpdateInitState(void*, void*);

Object* ExtraSayTopicInfoOnceADay_ctor(Object* apThis)
{
	apThis->u12 = 0x6f;
	apThis->pVtable = DAT_142c538f0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400be640

// @f4 0x1400be6d0
// ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay   extradataobjects.cpp:3350
namespace f4m_1400be6d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* mgr, int* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct TopicNode {
    void* item;
    TopicNode* next;
};

struct ExtraDataBase {
    virtual void Vfunc0();
    void* link;
    uint16_t flags;
    uint8_t type;
};

struct ExtraSayTopicInfoOnceADay : ExtraDataBase {
    TopicNode* topics;
    ExtraSayTopicInfoOnceADay(void* topic);
    virtual void Vfunc0();
};

inline TopicNode* NewNode() {
    TopicNode* node = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
    if (node) {
        node->item = 0;
        node->next = 0;
        return node;
    }
    return 0;
}

ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay(void* topic) {
    link = 0;
    flags = 0;
    type = 0x6f;
    topics = NewNode();
    if (topic) {
        TopicNode* head = topics;
        if (head->item) {
            TopicNode* copy = (TopicNode*)GetMemoryManager()->Allocate(sizeof(TopicNode), 0, false);
            if (copy) {
                copy->item = head->item;
                copy->next = 0;
            } else {
                copy = 0;
            }
            copy->next = head->next;
            head->next = copy;
        }
        head->item = topic;
    }
}
}   // namespace f4m_1400be6d0

// @f4 0x1400be910
// ExtraSayToTopicInfo::ExtraSayToTopicInfo   extradataobjects.cpp:3370
namespace f4m_1400be910 {
// src: PC_PDB_2019 0x1400be910 (class layouts from the same build)
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo();

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo()
    : BSExtraData(0x71), pTopic(0), pItem(0), pExclusiveBranch(0), pSoundOutput(0), pCategory(0), fVoiceTimer(0.0f),
      fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace f4m_1400be910

// @f4 0x1400be970
// ExtraSayToTopicInfo::ExtraSayToTopicInfo   extradataobjects.cpp:3376
namespace f4m_1400be970 {
// src: PC_PDB_2019 0x1400be970 (class layouts from the same build)
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;

class BSExtraData
{
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;   // 08
    uint16_t flags;      // 10
    uint8_t type;        // 12
};

class BSSoundHandle
{
public:
    BSSoundHandle() : unk00(0xffffffff), unk04(false), unk05(0) {}

    uint32_t unk00;    // 00
    bool unk04;   // 04
    int8_t unk05;         // 05
};

struct RHandleType
{
    RHandleType() : unk00(0) {}

    void* unk00;   // 00
};

class ExtraSayToTopicInfo : public BSExtraData
{
public:
    ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);

    TESTopic* pTopic;                          // 18
    DialogueItem* pItem;                       // 20
    BGSDialogueBranch* pExclusiveBranch;       // 28
    BSSoundHandle SoundHandle;                 // 30
    const BGSSoundOutput* pSoundOutput;        // 38
    const BGSSoundCategory* pCategory;         // 40
    float fVoiceTimer;                         // 48
    float fVoiceLengthTotal;                   // 4C
    bool bVoicePaused;                         // 50
    bool bVoiceDone;                           // 51
    unsigned int SoundID;                      // 54
    NiControllerSequence* pTalkingSequence;    // 58
    RHandleType hLipFile;                      // 60
};

ExtraSayToTopicInfo::ExtraSayToTopicInfo(DialogueItem* apItem, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory)
    : BSExtraData(0x71), pTopic(0), pItem(apItem), pExclusiveBranch(0), pSoundOutput(apOutput), pCategory(apCategory),
      fVoiceTimer(0.0f), fVoiceLengthTotal(0.0f), bVoicePaused(false), bVoiceDone(true), SoundID(0), pTalkingSequence(0)
{
}
}   // namespace f4m_1400be970

// @f4 0x1400bea70
// ExtraSayToTopicInfo::SetTopic   extradataobjects.cpp:3386
namespace f4m_1400bea70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraSayToTopicInfo_SetTopic(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1400bea70

// @f4 0x1400bea80
// ExtraSayToTopicInfo::SetVoiceDone   extradataobjects.cpp:3391
namespace f4m_1400bea80 {
void ExtraSayToTopicInfo_SetVoiceDone(unsigned char* owner, unsigned char value)
{
    owner[0x51] = value;
}
}   // namespace f4m_1400bea80

// @f4 0x1400bea90
// ExtraIgnoredBySandbox::ExtraIgnoredBySandbox   extradataobjects.cpp:3397
namespace f4m_1400bea90 {
class ExtraIgnoredBySandbox {
public:
    virtual ~ExtraIgnoredBySandbox();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
};

ExtraIgnoredBySandbox* ExtraIgnoredBySandbox_ctor(ExtraIgnoredBySandbox* self)
{
    self->type12 = 0x7c;
    self->unk08 = nullptr;
    self->unk10 = 0;
    self->ExtraIgnoredBySandbox::ExtraIgnoredBySandbox();
    return self;
}
}   // namespace f4m_1400bea90

// @f4 0x1400beac0
// ExtraFollowerSwimBreadcrumb::ExtraFollowerSwimBreadcrumb   extradataobjects.cpp:3498
namespace f4m_1400beac0 {
void* ExtraFollowerSwimBreadcrumb_ctor(void* owner)
{
    return owner;
}
}   // namespace f4m_1400beac0

// @f4 0x1400bead0
// ExtraFollowerSwimBreadcrumb::~ExtraFollowerSwimBreadcrumb   extradataobjects.cpp:3502
namespace f4m_1400bead0 {
// Does nothing (an empty override or callback).
void ExtraFollowerSwimBreadcrumb_dtor()
{
}
}   // namespace f4m_1400bead0

// @f4 0x1400beae0
// ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs   extradataobjects.cpp:3509
namespace f4m_1400beae0 {
// src: PC_PDB_2019 0x1400beae0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class ExtraFollowerSwimBreadcrumb;

class BSExtraData
{
public:
    BSExtraData() : unk08(0), unk10(0), unk12((uint8_t)0x87) {}
    virtual ~BSExtraData();

    uint64_t unk08;   // 08
    uint16_t unk10;   // 10
    uint8_t unk12;   // 12
    uint8_t pad13[0x5];
};

struct BREADCRUMB_STATE
{
    BREADCRUMB_STATE() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_ZERO;

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    ExtraFollowerSwimBreadcrumbs();

    BREADCRUMB_STATE eLeaderState;   // 18 BREADCRUMB_STATE
    NiPoint3 LeaderLocation;   // 1C NiPoint3
    unsigned int LeaderNavMeshID;   // 28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;   // 30
};

ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs()
    : eLeaderState(), LeaderLocation(NiPoint3_ZERO), LeaderNavMeshID(0)
{
    CrumbList.m_item = 0;
    CrumbList.m_pkNext = 0;
}
}   // namespace f4m_1400beae0

// @f4 0x1400beb40
// ExtraFollowerSwimBreadcrumbs::~ExtraFollowerSwimBreadcrumbs   extradataobjects.cpp:3514
namespace f4m_1400beb40 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct SwimBreadcrumb;

// Singly linked list whose head node is stored inline (BSSimpleList).
struct BreadcrumbList
{
    SwimBreadcrumb* item;
    BreadcrumbList* next;  // 0x08
};

void BSSimpleList_dtor_6(BreadcrumbList* list) throw();

// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint8_t pad10[0x20];
};

// Breadcrumb trail a follower leaves while swimming.
class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    __forceinline ~ExtraFollowerSwimBreadcrumbs()
    {
        for (BreadcrumbList* node = &breadcrumbs; node; node = node->next)
        {
            if (node->item)
                GameHeapFree(node->item);
        }
        BSSimpleList_dtor_6(&breadcrumbs);
    }

    void ExtraFollowerSwimBreadcrumbs_dtor();

    BreadcrumbList breadcrumbs;  // 0x30
};

// Destructor: frees every breadcrumb, then the list nodes.
void ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs_dtor()
{
    this->ExtraFollowerSwimBreadcrumbs::~ExtraFollowerSwimBreadcrumbs();
}
}   // namespace f4m_1400beb40

// @f4 0x1400bebe0
// ExtraFollowerSwimBreadcrumbs::UpdateLeaderInfo   extradataobjects.cpp:3542
namespace f4m_1400bebe0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

class MemoryManager
{
public:
    void* Allocate(size_t aSize, uint32_t auiAlignment, bool abAlignmentRequired) throw();
};

static __forceinline void* HeapAllocate(size_t aSize) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(aSize, 0, false);
}

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
};

enum BREADCRUMB_STATE
{
    BREADCRUMB_STATE_NONE = 0,
    BREADCRUMB_STATE_ONE = 1,
    BREADCRUMB_STATE_TWO = 2
};

struct ExtraFollowerSwimBreadcrumb
{
    NiPoint3 StartLocation;
    unsigned int StartNavMeshID;
    NiPoint3 EndLocation;
    unsigned int EndNavMeshID;
    bool bSwimming;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint32_t pad10;
    uint32_t pad14;
};

static __forceinline BSSimpleList<ExtraFollowerSwimBreadcrumb*>* MakeNode(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node, ExtraFollowerSwimBreadcrumb* item) throw()
{
    node->m_item = item;
    node->m_pkNext = 0;
    return node;
}

static __forceinline void AddTail(BSSimpleList<ExtraFollowerSwimBreadcrumb*>* apList, ExtraFollowerSwimBreadcrumb* apItem) throw()
{
    BSSimpleList<ExtraFollowerSwimBreadcrumb*>* last = apList;
    while (last->m_pkNext)
        last = last->m_pkNext;
    if (last->m_item) {
        BSSimpleList<ExtraFollowerSwimBreadcrumb*>* node = (BSSimpleList<ExtraFollowerSwimBreadcrumb*>*)HeapAllocate(sizeof(BSSimpleList<ExtraFollowerSwimBreadcrumb*>));
        last->m_pkNext = node ? MakeNode(node, apItem) : 0;
    } else {
        last->m_item = apItem;
    }
}

class ExtraFollowerSwimBreadcrumbs : public BSExtraData
{
public:
    bool UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);

    BREADCRUMB_STATE eLeaderState;                         // 0x18
    NiPoint3 LeaderLocation;                               // 0x1c
    unsigned int LeaderNavMeshID;                          // 0x28
    BSSimpleList<ExtraFollowerSwimBreadcrumb*> CrumbList;  // 0x30
};

// src: PC_PDB_2019 0x1400bebe0
bool ExtraFollowerSwimBreadcrumbs::UpdateLeaderInfo(BREADCRUMB_STATE aeLeaderState, NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID)
{
    ScopedMemoryContext scope(0x5e);
    if (aeLeaderState == BREADCRUMB_STATE_NONE)
        return false;
    bool bAdded = false;
    if (aeLeaderState != eLeaderState && eLeaderState != BREADCRUMB_STATE_NONE) {
        ExtraFollowerSwimBreadcrumb* pCrumb = (ExtraFollowerSwimBreadcrumb*)HeapAllocate(sizeof(ExtraFollowerSwimBreadcrumb));
        pCrumb->StartLocation = LeaderLocation;
        pCrumb->StartNavMeshID = LeaderNavMeshID;
        pCrumb->EndLocation = aLeaderLocation;
        pCrumb->EndNavMeshID = aLeaderNavMeshID;
        pCrumb->bSwimming = aeLeaderState == BREADCRUMB_STATE_TWO;
        AddTail(&CrumbList, pCrumb);
        bAdded = true;
    }
    LeaderLocation = aLeaderLocation;
    LeaderNavMeshID = aLeaderNavMeshID;
    eLeaderState = aeLeaderState;
    return bAdded;
}
}   // namespace f4m_1400bebe0

// @f4 0x1400bed90
// ExtraFollowerSwimBreadcrumbs::GetFirstCrumb   extradataobjects.cpp:3525
namespace f4m_1400bed90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1400bed90

// @f4 0x1400befd0
// BGSRefAliasInstanceData::SaveGame   extradataobjects.cpp:3802
namespace f4m_1400befd0 {
// src: PC_PDB_2019 0x1400befd0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (the virtual destructor, member, QID, the static uiInvalidAliasIDC; its value from the game's
// code; the size, 0x28)
class BGSBaseAlias
{
public:
    static const unsigned int uiInvalidAliasIDC = 0xFFFFFFFF;

    virtual ~BGSBaseAlias();

    unsigned int QID() const { return uiAliasID; }

private:
    uint8_t unknown008[0x10];
    unsigned int uiAliasID;
    uint8_t unknown01c[0xC];
};

// src: PDB 1.10.155 (base)
class BGSRefAlias : public BGSBaseAlias
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x18)
struct BGSRefAliasInstanceData
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    uint8_t unknown010[0x8];
};

// Saves the quest, then the alias's id, or the invalid id when there is no alias. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void BGSRefAliasInstanceData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    unsigned int iid = pAlias ? pAlias->QID() : BGSBaseAlias::uiInvalidAliasIDC;
    apSaveGameBuffer->SaveData(&iid, sizeof(iid), 0);
}
}   // namespace f4m_1400befd0

// @f4 0x1400bf0a0
// ExtraAliasInstanceArray::~ExtraAliasInstanceArray   extradataobjects.cpp:3595
namespace f4m_1400bf0a0 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct ExtraAliasInstanceArray {
    void* vftable;
    uint8_t pad8[0x10];
    PtrArr pAliasArrayA;
    uint8_t pad38[0x8];
};

extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53970[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        BSTArrayHeapAllocator_Deallocate((BSTArrayHeapAllocator*)a);
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)a);
}

void ExtraAliasInstanceArray_dtor(ExtraAliasInstanceArray* apThis)
{
    apThis->vftable = DAT_142c53970;
    ClearArr(&apThis->pAliasArrayA);
    DestroyArr(&apThis->pAliasArrayA);
    apThis->vftable = DAT_142c4bdf0;
}
}   // namespace f4m_1400bf0a0

// @f4 0x1400bf2a0
// ExtraAliasInstanceArray::RemoveAlias   extradataobjects.cpp:3631
namespace f4m_1400bf2a0 {
extern __declspec(thread) uint32_t etMemContextS;

struct BSReadWriteLock {
    volatile int32_t writerThread;
    volatile int32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();  // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();  // unlock for write

struct BSWriteLockerB0 {
    BSWriteLockerB0(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSWriteLockerB0()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
    BSReadWriteLock* lock;
};

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct LockedItemList {
    char header[0x18];
    char items[0x18];
    BSReadWriteLock lock;
};

void BSTArray_ConditionalRemove_3(void* items, void** item, uint32_t flags) throw();

// src: reasoned name (adds an item to the list under its write lock, in memory context 0x5e)
void ExtraAliasInstanceArray_RemoveAlias(LockedItemList* list, void* item)
{
    ScopedMemoryContext context(0x5e);
    BSWriteLockerB0 locker(&list->lock);
    void* entry = item;
    BSTArray_ConditionalRemove_3(list->items, &entry, 0);
}
}   // namespace f4m_1400bf2a0

// @f4 0x1400bf500
// ExtraAliasInstanceArray::FindSpectatorOverrideInteruptPackage   extradataobjects.cpp:3688
namespace f4m_1400bf500 {
class BGSBaseAlias;
class BGSListForm;
class TESPackage;
class Actor;

class TESNPC {
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apPackageList);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t writerThread;
    uint32_t lockValue;
};

struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock* apLock) {
        lock = apLock;
        lock->LockForRead();
    }
    void Leave() {
        if (lock) {
            lock->UnlockRead();
        }
    }
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    BGSBaseAlias* pAlias;
    void* pExtra;
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct SpectatorOverrideData {
    void* unk00;
    BGSListForm* pPackageList;
};

struct SpectatorOverrideEntry {
    BGSBaseAlias* key;
    SpectatorOverrideData* value;
    SpectatorOverrideEntry* next;
};

struct SpectatorOverrideMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    SpectatorOverrideEntry* sentinel;
    uint64_t allocator;
    SpectatorOverrideEntry* entries;

    SpectatorOverrideEntry* FindEntry(BGSBaseAlias* key) const {
        if (!entries) {
            return 0;
        }
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1);
        SpectatorOverrideEntry* entry = &entries[idx];
        if (!entry || !entry->next) {
            return 0;
        }
        SpectatorOverrideEntry* found = 0;
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    SpectatorOverrideData* GetValue(BGSBaseAlias* key) const {
        SpectatorOverrideData* value = 0;
        SpectatorOverrideEntry* entry = FindEntry(key);
        if (entry) {
            value = entry->value;
        }
        return value;
    }
};

extern SpectatorOverrideMap BGSRefAlias_AllOverridePacksMap;

class BSExtraData {
public:
    void* vtable;
    BSExtraData* next;
    uint8_t type;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    TESPackage* FindSpectatorOverrideInteruptPackage(Actor* apActor);
};

// src: PC_PDB_2019 0x1400bf500
TESPackage* ExtraAliasInstanceArray::FindSpectatorOverrideInteruptPackage(Actor* apActor) {
    TESNPC* pNPC = apActor->GetNPC();
    TESPackage* pResult = 0;

    AutoReadLock lock;
    lock.Enter(&AliasArrayLock);

    BGSRefAliasInstanceData* pEnd = pAliasArrayA.end();
    for (BGSRefAliasInstanceData* pIt = pAliasArrayA.begin(); pIt != pEnd && !pResult; ++pIt) {
        if (BGSRefAlias_AllOverridePacksMap.GetValue(pIt->pAlias)) {
            SpectatorOverrideData* pData = BGSRefAlias_AllOverridePacksMap.GetValue(pIt->pAlias);
            pResult = pNPC->ComputePackage(apActor, pData->pPackageList);
        }
    }

    lock.Leave();
    return pResult;
}
}   // namespace f4m_1400bf500

// @f4 0x1400bf690
// ExtraAliasInstanceArray::FindCorpseOverrideInteruptPackage   extradataobjects.cpp:3705
namespace f4m_1400bf690 {
class Actor;
class BGSListForm;
class BGSRefAlias;
class TESNPC;
class TESPackage;
class TESQuest;

class Actor {
public:
  TESNPC *GetNPC() const throw();
};

class TESNPC {
public:
  TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

struct BGSRefAliasInstanceData {
  TESQuest *pQuest;
  BGSRefAlias *pAlias;
  void *pInstancedPackages;
};

template <class T> class AliasArray {
public:
  T *begin() const { return uiSize == 0 ? 0 : pData; }
  T *end() const { return uiSize == 0 ? 0 : pData + uiSize; }
  T *pData;
  unsigned int uiCapacity;
  unsigned int uiPad;
  unsigned int uiSize;
};

struct AliasCorpseData {
  void *pUnk00;
  void *pUnk08;
  BGSListForm *pCorpseOverrideList;
};

template <class T> struct AliasMap {
  struct Entry {
    BGSRefAlias *key;
    T value;
    Entry *next;
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(BGSRefAlias *key) const {
    if (!entries)
      return 0;
    unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
    Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
    if (!entry || !entry->next)
      return 0;
    while (entry) {
      if (entry->key == key)
        break;
      entry = entry->next;
      if (entry && entry == sentinel)
        return 0;
    }
    return entry;
  }
  T get(BGSRefAlias *key) const {
    T value = 0;
    Entry *entry = find(key);
    if (entry)
      value = entry->value;
    return value;
  }
};
extern AliasMap<AliasCorpseData *> DAT_1437142b8;

class ExtraAliasInstanceArray {
public:
  char extraData[0x18];
  AliasArray<BGSRefAliasInstanceData> pAliasArrayA;
  BSReadWriteLock AliasArrayLock;
  TESPackage *FindCorpseOverrideInteruptPackage(Actor *apActor);
};

// src: PC_PDB_2019 0x1400bf690
TESPackage *ExtraAliasInstanceArray::FindCorpseOverrideInteruptPackage(Actor *apActor) {
  TESNPC *pNPC = apActor->GetNPC();
  TESPackage *pPackage = 0;
  BSAutoReadLock lock(&AliasArrayLock);
  BGSRefAliasInstanceData *pEnd = pAliasArrayA.end();
  for (BGSRefAliasInstanceData *pInst = pAliasArrayA.begin(); pInst != pEnd && !pPackage; ++pInst) {
    BGSRefAliasInstanceData &rInst = *pInst;
    if (DAT_1437142b8.get(rInst.pAlias))
      pPackage = pNPC->ComputePackage(apActor, DAT_1437142b8.get(rInst.pAlias)->pCorpseOverrideList);
  }
  return pPackage;
}
}   // namespace f4m_1400bf690

// @f4 0x1400bf820
// ExtraAliasInstanceArray::FindGuardWarnOverrideInteruptPackage   extradataobjects.cpp:3724
namespace f4m_1400bf820 {
class Actor;
class BGSListForm;
class BGSRefAlias;
class TESQuest;
class TESNPC;
class TESPackage;

class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};
class TESNPC {
public:
    TESPackage *ComputePackage(Actor *apActor, BGSListForm *apFormList) throw();
};
class Actor {
public:
    TESNPC *GetNPC() const throw();
};

struct BGSRefAliasInstanceData {
    TESQuest *pQuest;
    BGSRefAlias *pAlias;
    void *pInstancedPackages;
};
struct AliasPackageOverrides {
    void *unk00[3];
    BGSListForm *pGuardWarnOverrideList;
};

template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        unsigned hash = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(key) >> 3);
        Entry *entry = entries + (static_cast<unsigned __int64>(hash) & (capacity - 1));
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern AliasMap<AliasPackageOverrides *> DAT_1437142b8;

class ExtraAliasInstanceArray {
public:
    TESPackage *FindGuardWarnOverrideInteruptPackage(Actor *apActor);
    char extraData[0x18];
    BGSRefAliasInstanceData *pAliasesA;
    unsigned int uiCapacity;
    unsigned int uiPad24;
    unsigned int uiSize;
    unsigned int uiPad2c;
    BSReadWriteLock AliasArrayLock;
    BGSRefAliasInstanceData *begin() const { return uiSize == 0 ? 0 : pAliasesA; }
    BGSRefAliasInstanceData *end() const { return uiSize == 0 ? 0 : pAliasesA + uiSize; }
};

// src: PC_PDB_2019 0x1400bf820
TESPackage *ExtraAliasInstanceArray::FindGuardWarnOverrideInteruptPackage(Actor *apActor) {
    TESNPC *npc = apActor->GetNPC();
    TESPackage *package = 0;
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData *e = end();
    for (BGSRefAliasInstanceData *it = begin(); it != e; ++it) {
        if (package)
            break;
        if (DAT_1437142b8.get(it->pAlias))
            package = npc->ComputePackage(apActor, DAT_1437142b8.get(it->pAlias)->pGuardWarnOverrideList);
    }
    return package;
}
}   // namespace f4m_1400bf820

// @f4 0x1400bf9b0
// ExtraAliasInstanceArray::FindEnterCombatOverrideInteruptPackage   extradataobjects.cpp:3741
namespace f4m_1400bf9b0 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();

    uint64_t unk00;
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct HandlerInfo
{
    uint8_t unk00[0x20];
    void* handler;  // 20
};

struct HandlerEntry
{
    const void* key;       // 00
    HandlerInfo* value;    // 08
    HandlerEntry* next;    // 10
};

struct HandlerIterator
{
    HandlerEntry* entry;
    HandlerIterator(HandlerEntry* e) : entry(e) {}
};

struct HandlerTable
{
    uint64_t unk00;          // 00
    uint32_t unk08;          // 08
    uint32_t capacity;       // 0C
    uint32_t free;           // 10
    uint32_t good;           // 14
    HandlerEntry* sentinel;  // 18
    uint64_t unk20;          // 20
    HandlerEntry* entries;   // 28

    HandlerIterator Find(const void* key)
    {
        HandlerEntry* found = 0;
        if (entries)
        {
            uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3);
            HandlerEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return HandlerIterator(found);
    }

    HandlerInfo* GetValue(const void* key)
    {
        HandlerInfo* value = 0;
        HandlerIterator it = Find(key);
        if (it.entry)
            value = it.entry->value;
        return value;
    }
};

extern HandlerTable BGSRefAlias_AllOverridePacksMap;

struct EventSource;
struct EventTarget;

void* Actor_GetNPC(EventSource* source);
EventTarget* TESNPC_ComputePackage(void* context, EventSource* source, void* handler);

struct EventRegistration
{
    uint64_t unk00;     // 00
    const void* key;    // 08
    uint64_t unk10;     // 10
};

struct EventRegistrationArray : BSTArrayHeapAllocator, BSTArrayBase
{
    EventRegistration* begin() { return size == 0 ? 0 : static_cast<EventRegistration*>(data); }
    EventRegistration* end() { return size == 0 ? 0 : static_cast<EventRegistration*>(data) + size; }
};

struct EventDispatcher
{
    uint8_t unk00[0x18];
    EventRegistrationArray registrations;  // 18
    BSReadWriteLock lock;                  // 30

    EventTarget* ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(EventSource* source);
};

EventTarget* EventDispatcher::ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(EventSource* source)
{
    void* context = Actor_GetNPC(source);
    ReadLockScope scope = { &lock };
    EventTarget* result = 0;
    scope.lock->BSReadWriteLock_LockForRead();
    EventRegistration* last = registrations.end();
    for (EventRegistration* current = registrations.begin(); current != last; ++current)
    {
        EventRegistration& registration = *current;
        if (result)
            break;
        HandlerIterator it = BGSRefAlias_AllOverridePacksMap.Find(registration.key);
        if (it.entry && it.entry->value)
        {
            result = TESNPC_ComputePackage(context, source, BGSRefAlias_AllOverridePacksMap.GetValue(registration.key)->handler);
        }
    }
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_1400bf9b0

// @f4 0x1400c0110
// ExtraAliasInstanceArray::HasQuestObject   extradataobjects.cpp:3908
namespace f4m_1400c0110 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct AliasForm_1400c0110
{
    uint8_t pad00[0x1c];
    uint32_t flags;
};

struct BGSRefAliasInstanceData_1400c0110
{
    uint64_t unk00;
    AliasForm_1400c0110* form;
    uint64_t unk10;
};

struct BSAutoReadLock_1400c0110
{
    explicit BSAutoReadLock_1400c0110(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400c0110() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSExtraData_1400c0110
{
    void* vtbl;
    BSExtraData_1400c0110* next;
    uint8_t pad10[8];
};

struct ExtraAliasInstanceArray : BSExtraData_1400c0110
{
    BGSRefAliasInstanceData_1400c0110* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData_1400c0110* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData_1400c0110* end() const { return size == 0 ? 0 : data + size; }

    bool HasQuestObject() const;
};

// src: PC_PDB_2019 0x1400c0110
// src: PC_PDB_2019 0x1400c0110
bool ExtraAliasInstanceArray::HasQuestObject() const
{
    BSAutoReadLock_1400c0110 guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    bool result = false;
    BGSRefAliasInstanceData_1400c0110* last = end();
    for (BGSRefAliasInstanceData_1400c0110* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->flags >> 2) & 1) != 0;
    }
    return result;
}
}   // namespace f4m_1400c0110

// @f4 0x1400c01b0
// ExtraAliasInstanceArray::HasNonStartsEnabledAlias   extradataobjects.cpp:3876
namespace f4m_1400c01b0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESQuest {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint32_t unk0F0;
    uint16_t usFlags;

    bool IsStartGameEnabled() const { return (usFlags & 0x10) != 0; }
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    TESQuest* pOwningQuest;
};

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasNonStartsEnabledAlias() const;
};

// src: PC_PDB_2019 0x1400c01b0
bool ExtraAliasInstanceArray::HasNonStartsEnabledAlias() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias) {
            const TESQuest* quest = it->pAlias->pOwningQuest;
            found = quest && !quest->IsStartGameEnabled();
        }
    }
    return found;
}
}   // namespace f4m_1400c01b0

// @f4 0x1400c0260
// ExtraAliasInstanceArray::IsEssential   extradataobjects.cpp:3922
namespace f4m_1400c0260 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSBaseAlias {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint32_t unk018;
    uint32_t uiFlags;

    bool IsEssential() const { return (uiFlags & 0x40) != 0; }
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    const BGSBaseAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool IsEssential() const;
};

// src: PC_PDB_2019 0x1400c0260
bool ExtraAliasInstanceArray::IsEssential() const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->IsEssential();
    }
    return found;
}
}   // namespace f4m_1400c0260

// @f4 0x1400c0300
// ExtraAliasInstanceArray::IsProtected   extradataobjects.cpp:3949
namespace f4m_1400c0300 {
struct BSReadWriteLock
{
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct AliasForm_1400c0300
{
    uint8_t pad00[0x1c];
    uint32_t flags;
};

struct BGSRefAliasInstanceData_1400c0300
{
    uint64_t unk00;
    AliasForm_1400c0300* form;
    uint64_t unk10;
};

struct BSAutoReadLock_1400c0300
{
    explicit BSAutoReadLock_1400c0300(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400c0300() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSExtraData_1400c0300
{
    void* vtbl;
    BSExtraData_1400c0300* next;
    uint8_t pad10[8];
};

struct ExtraAliasInstanceArray : BSExtraData_1400c0300
{
    BGSRefAliasInstanceData_1400c0300* data;   // 0x18
    uint32_t capacity;                         // 0x20
    uint32_t pad24;
    uint32_t size;                             // 0x28
    uint32_t pad2c;
    BSReadWriteLock AliasArrayLock;            // 0x30

    BGSRefAliasInstanceData_1400c0300* begin() const { return size == 0 ? 0 : data; }
    BGSRefAliasInstanceData_1400c0300* end() const { return size == 0 ? 0 : data + size; }

    bool IsProtected() const;
};

// src: PC_PDB_2019 0x1400c0300
bool ExtraAliasInstanceArray::IsProtected() const
{
    bool result = false;
    BSAutoReadLock_1400c0300 guard(const_cast<BSReadWriteLock*>(&AliasArrayLock));
    BGSRefAliasInstanceData_1400c0300* last = end();
    for (BGSRefAliasInstanceData_1400c0300* it = begin(); it != last && !result; ++it)
    {
        if (it->form)
            result = ((it->form->flags >> 10) & 1) != 0;
    }
    return result;
}
}   // namespace f4m_1400c0300

// @f4 0x1400c03a0
// ExtraAliasInstanceArray::GetAliasID   extradataobjects.cpp:3936
namespace f4m_1400c03a0 {
class TESQuest;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t threadId;
    uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSBaseAlias {
public:
    void* vtable;
    void* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct BGSRefAliasInstanceData {
    TESQuest* quest;
    BGSBaseAlias* alias;
    void* packages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size ? static_cast<const T*>(data) : 0; }
    const T* end() const { return !size ? 0 : static_cast<const T*>(data) + size; }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    unsigned int GetAliasID(TESQuest* apQuest) const;

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400c03a0
unsigned int ExtraAliasInstanceArray::GetAliasID(TESQuest* apQuest) const {
    unsigned int result = 0xFFFFFFFFu;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* iter = pAliasArrayA.begin(); iter != end && result == 0xFFFFFFFFu; ++iter) {
        if (iter->alias && iter->quest == apQuest) {
            result = iter->alias->aliasID;
        }
    }

    return result;
}
}   // namespace f4m_1400c03a0

// @f4 0x1400c0440
// ExtraAliasInstanceArray::PrioritySortFunc   extradataobjects.cpp:3611
namespace f4m_1400c0440 {
struct Inner_0440 {
    char pad[0xf6];
    uint8_t field;
};
struct S_0440 {
    Inner_0440* p;
};

int ExtraAliasInstanceArray_PrioritySortFunc(S_0440* a, S_0440* b)
{
    uint8_t x = a->p->field;
    uint8_t y = b->p->field;
    return y > x ? 1 : (y < x ? -1 : 0);
}
}   // namespace f4m_1400c0440

// @f4 0x1400c0590
// ExtraPromotedRef::AddOwner   extradataobjects.cpp:3972
namespace f4m_1400c0590 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context
extern BSSpinLock ExtraPromotedRef_Lock;                  // guards the shared table

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock
void AddUnique(void* table, void** key) throw();

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// src: reasoned
struct Owner_1400c0590
{
    void ExtraPromotedRef_AddOwner(void* key);

    uint8_t unk00[0x18];
    uint8_t table[0x10]; // 0x18
};

// In memory context 0x5E and under the shared lock, adds the key to the owner's table.
void Owner_1400c0590::ExtraPromotedRef_AddOwner(void* key)
{
    MemoryContextScope context(0x5E);
    BSSpinLock_Lock(&ExtraPromotedRef_Lock, NULL);
    AddUnique(table, &key);
    uint32_t count = ExtraPromotedRef_Lock.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        ExtraPromotedRef_Lock.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&ExtraPromotedRef_Lock.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&ExtraPromotedRef_Lock.lockCount);
    }
}
}   // namespace f4m_1400c0590

// @f4 0x1400c0750
// ExtraAnimationSequencer::ExtraAnimationSequencer   extradataobjects.cpp:4008
namespace f4m_1400c0750 {
struct Object;
struct Result1;

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Result1* p18;
};

#pragma pack(push, 1)
struct Result1
{
	unsigned int u0;
	char pad04[0x10];
	unsigned __int64 u14;
	unsigned int u1c;
	char* p20;
	char pad28[0x8];
	unsigned __int64 u30;
};
#pragma pack(pop)

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_1436d2f10[];
extern void* DAT_142c539b0[];
void MemoryManager_UpdateInitState(void*, void*);

Object* ExtraAnimationSequencer_ctor(Object* apThis)
{
	apThis->u12 = 0x8d;
	apThis->pVtable = DAT_142c539b0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	r1->u0 = 0;
	r1->u14 = 0;
	r1->u1c = 0;
	r1->u30 = 0;
	r1->p20 = DAT_1436d2f10;
	apThis->p18 = r1;
	return apThis;
	}
	apThis->p18 = 0;
	return apThis;
}
}   // namespace f4m_1400c0750

// @f4 0x1400c0880
// ExtraLightData::CompareImpl   extradataobjects.cpp:4035
namespace f4m_1400c0880 {
struct S_0880 {
    char pad[0x18];
    uint64_t q18;
    uint64_t q20;
    uint64_t q28;
};

bool ExtraLightData_CompareImpl(S_0880* a, S_0880* b)
{
    uint64_t d = a->q18 - b->q18;
    if (!d) d = a->q20 - b->q20;
    if (!d) d = a->q28 - b->q28;
    return d != 0;
}
}   // namespace f4m_1400c0880

// @f4 0x1400c08b0
// ExtraSceneData::CompareImpl   extradataobjects.cpp:4045
namespace f4m_1400c08b0 {
class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraSceneData_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraSceneData_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c08b0

// @f4 0x1400c0910
// ExtraModRank::CompareImpl   extradataobjects.cpp:4508
namespace f4m_1400c0910 {
bool ExtraModRank_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c0910

// @f4 0x1400c0920
// ExtraTextDisplayData::ParseDisplayName   extradataobjects.cpp:4622
namespace f4m_1400c0920 {
// Stand-in for the polymorphic source object reached through the second argument.
struct SourceFunctor {
    virtual void step0();
    virtual void step1();
    virtual void step2();
    virtual void step3();
    virtual void step4();
    virtual void step5();
    virtual void step6();
    virtual void step7();
    virtual const char* GetText();
};

struct SourceArg {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SourceFunctor functor;
};

struct NameValue {
    void* value;
    int tag;
};

void BSStringT_Set(void* dst, const char* text, void* extra);
const char* TESFullName_GetFullName(const char* value);
void ReplaceTagsWithText_f(void* self, NameValue* value);
void MemoryManager_UpdateInitState(void* table, void* data);
void MemoryManager_Deallocate(void* table, void* item, void* extra);
void BGSQuestInstanceText_ParseString(void* self, void* data, int flags);
extern int DAT_1438cce00;
extern int DAT_1438cc980;

void ExtraTextDisplayData_ParseDisplayName(void* self, SourceArg* source, const char* name, void* data, int flags)
{
    const char* text = source->functor.GetText();
    BSStringT_Set(self, text, 0);

    if (name) {
        const char* resolved = TESFullName_GetFullName(name);
        NameValue value;
        value.value = 0;
        value.tag = 0;
        if (resolved && *resolved) {
            BSStringT_Set(&value, resolved, 0);
        }
        ReplaceTagsWithText_f(self, &value);

        void* item = value.value;
        if (item) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, item, 0);
        }
    }

    if (data) {
        BGSQuestInstanceText_ParseString(self, data, flags);
    }
}
}   // namespace f4m_1400c0920

// @f4 0x1400c0a00
// ExtraTextDisplayData::GetDisplayName   extradataobjects.cpp:4595
namespace f4m_1400c0a00 {
// Forward declarations for types from PDB 1.10.155
struct BSFixedStringCS {  // src: PDB 1.10.155
    void* pData;
};

struct DynamicMemoryManagementPol {};  // src: PDB 1.10.155

struct __declspec(align(8)) BSStringT : DynamicMemoryManagementPol {  // src: PDB 1.10.155
    char* pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

struct BGSMessage {};  // src: PDB 1.10.155
struct TESQuest {};  // src: PDB 1.10.155
struct TESBoundObject {};  // src: PDB 1.10.155

struct __declspec(align(8)) ExtraTextDisplayData : BSExtraData {  // src: PDB 1.10.155
    BSFixedStringCS DisplayName;       // offset 0x18
    BGSMessage* pDisplayNameText;      // offset 0x20
    TESQuest* pOwnerQuest;             // offset 0x28
    unsigned int uiOwnerInstance;      // offset 0x30
};

// Callee declarations
extern "C" int __fastcall BSFixedStringCS_QLength(const BSFixedStringCS* a);  // BSFixedStringCS::QLength
extern "C" void __fastcall ExtraTextDisplayData_StripCustomNameSuffix(ExtraTextDisplayData* thisPtr);  // StripCustomNameSuffix
extern "C" void __fastcall ExtraTextDisplayData_BuildDisplayName(ExtraTextDisplayData* thisPtr, BSStringT* outString, TESBoundObject* apBaseObject);  // BuildDisplayName
extern "C" void __fastcall BSFixedStringCS_op_shift_left(BSFixedStringCS* dest, const char* src);  // BSFixedStringCS::operator<<
extern "C" void __fastcall MemoryManager_UpdateInitState(void* a, void* b);  // MemoryManager::UpdateInitState
extern "C" void __fastcall MemoryManager_Deallocate(void* a, void* b, int c);  // MemoryManager::Deallocate

extern "C" const char DAT_142c4bb83[];
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// ExtraTextDisplayData::GetDisplayName  // src: PDB 1.10.155
const BSFixedStringCS* __fastcall ExtraTextDisplayData_GetDisplayName(ExtraTextDisplayData* thisPtr, TESBoundObject* apBaseObject) {
    BSFixedStringCS* pDisplayName = &thisPtr->DisplayName;
    if (BSFixedStringCS_QLength(pDisplayName) == 0) {
        if (thisPtr->pDisplayNameText == nullptr && thisPtr->pOwnerQuest == nullptr && thisPtr->uiOwnerInstance == -2) {
            ExtraTextDisplayData_StripCustomNameSuffix(thisPtr);
        }
        BSStringT displayname;
        displayname.pString = nullptr;
        displayname.sLen = 0;
        displayname.sMaxLen = 0;
        ExtraTextDisplayData_BuildDisplayName(thisPtr, &displayname, apBaseObject);
        const char* pString = DAT_142c4bb83;
        if (displayname.pString != nullptr) {
            pString = displayname.pString;
        }
        BSFixedStringCS_op_shift_left(pDisplayName, pString);
        char* pDisplayString = displayname.pString;
        if (pDisplayString != nullptr) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, pDisplayString, 0);
        }
    }
    return pDisplayName;
}
}   // namespace f4m_1400c0a00

// @f4 0x1400c0ad0
// ExtraTextDisplayData::ClearCachedName   extradataobjects.cpp:4752
namespace f4m_1400c0ad0 {
extern "C" {
extern uint64_t DAT_1458d0680;
extern uint32_t DAT_1458d0688;
extern const char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty();

void BSFixedStringCS_ctor(uint64_t* string, const char* text);
int atexit_f(void (*callback)());
void BSFixedStringCS_op_assign(void* destination, const uint64_t* source);
}

// src: reasoned name from the fixed-string initialization and assignment calls.
void AssignStaticFixedString(void* object)
{
    if ((DAT_1458d0688 & 1u) == 0) {
        DAT_1458d0688 |= 1u;
        BSFixedStringCS_ctor(&DAT_1458d0680, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedStringCS_op_assign(static_cast<uint8_t*>(object) + 0x18, &DAT_1458d0680);
}
}   // namespace f4m_1400c0ad0

// @f4 0x1400c0b30
// ExtraTextDisplayData::SetCustomName   extradataobjects.cpp:4761
namespace f4m_1400c0b30 {
extern "C" void BSFixedStringCS_op_shift_left(void* storage, const char* text);

// src: reasoned name
void InitializeTextIfEmpty(void* self, const char* text)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    if (*reinterpret_cast<const uint64_t*>(object + 0x20) == 0 &&
        *reinterpret_cast<const uint64_t*>(object + 0x28) == 0) {
        BSFixedStringCS_op_shift_left(object + 0x18, text);
        *reinterpret_cast<uint16_t*>(object + 0x40) =
            static_cast<uint16_t>(strlen(text));
        *reinterpret_cast<int32_t*>(object + 0x30) = -2;
    }
}
}   // namespace f4m_1400c0b30

// @f4 0x1400c0b90
// ExtraTextDisplayData::SetCustomName   extradataobjects.cpp:4773
namespace f4m_1400c0b90 {
extern void (*imp_strncpy_s)(__int64, __int64, __int64, int);
void BSFixedStringCS_op_shift_left(__int64, __int64);
void BSFixedStringCS_op_assign(__int64, __int64);
__declspec(noalias) __int64 BSFixedStringCS_QString(__int64);
unsigned int BSFixedStringCS_QLength(__int64);

struct U_lframe_1400c0b90 { __int64 q[34]; U_lframe_1400c0b90() {} }; void ExtraTextDisplayData_SetCustomName(__int64 a0, __int64 a1)
{
    U_lframe_1400c0b90 lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned short v1021;
    __int64 v1022;
    unsigned int v1027;
    unsigned short v1036;
    unsigned __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    unsigned int v1056;
    __int64 v1070;
    __int64 v1071;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 32) == (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 40) == (__int64)0) {
            if ((int)*(int*)((char*)((__int64)(a1)) + 48) == (int)(-2)) {
                v1006 = (__int64)((__int64)(a1) + (__int64)24);
                v1007 = (__int64)((__int64)(a0) + (__int64)24);
                BSFixedStringCS_op_assign((__int64)(v1007), (__int64)(v1006));
                v1021 = (unsigned int)(*(unsigned short*)((char*)(v1004) + 64));
                *(unsigned short*)((char*)(v1005) + 64) = (unsigned short)((unsigned short)(v1021));
                if ((__int64)*(__int64*)((char*)(v1005) + 32) == (__int64)0) {
                    if ((__int64)*(__int64*)((char*)(v1005) + 40) == (__int64)0) {
                        if ((int)*(int*)((char*)(v1005) + 48) == (int)(-2)) {
                            v1022 = (__int64)(v1005 + (__int64)24);
                            v1027 = (int)BSFixedStringCS_QLength((__int64)(v1022));
                            v1036 = (unsigned int)((unsigned short)(v1021));
                            if (v1027 > v1036) {
                                v1037 = (unsigned int)((int)259);
                                if ((unsigned short)(v1021) < (unsigned short)(v1037)) {
                                    v1037 = (unsigned int)((unsigned short)(v1021));
                                }
                                v1038 = (__int64)(v1005 + (__int64)24);
                                v1039 = (unsigned int)(v1037);
                                v1044 = (__int64)BSFixedStringCS_QString((__int64)(v1038));
                                v1053 = (__int64)(v1039 + (__int64)1);
                                v1054 = (__int64)((__int64)&lframe);
                                v1055 = (__int64)(v1044);
                                v1056 = (unsigned int)((unsigned int)(v1039));
                                imp_strncpy_s((__int64)(v1054), (__int64)(v1053), (__int64)(v1055), (int)((int)(v1056)));
                                v1070 = (__int64)((__int64)&lframe);
                                v1071 = (__int64)(v1005 + (__int64)24);
                                *(unsigned char*)((char*)((__int64)&lframe) + v1039) = (unsigned char)((unsigned char)0);
                                BSFixedStringCS_op_shift_left((__int64)(v1071), (__int64)(v1070));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_1400c0b90

// @f4 0x1400c0c70
// ExtraTextDisplayData::ReplaceTagsInString   extradataobjects.cpp:4682
namespace f4m_1400c0c70 {
// The object whose two payloads are forwarded.  src: reasoned name
struct PayloadOwner
{
    uint8_t m_auGap00[0x28];  // 0x00
    void* m_pFirst;           // 0x28
    uint32_t m_uFirst;        // 0x30
    void* m_pSecond;          // 0x38
};

extern "C" void BGSQuestInstanceText_ParseString(void* target, void* payload, uint32_t flags);
extern "C" void ReplaceTagsWithText_2(void* target, void* payload);

// Forwards both payloads of the owner to the given target.
// src: reasoned name
void ExtraTextDisplayData_ReplaceTagsInString(PayloadOwner* self, void* target)
{
    if (self->m_pFirst != NULL)
        BGSQuestInstanceText_ParseString(target, self->m_pFirst, self->m_uFirst);

    if (self->m_pSecond != NULL)
    {
        void* payload = self->m_pSecond;
        ReplaceTagsWithText_2(target, &payload);
    }
}
}   // namespace f4m_1400c0c70

// @f4 0x1400c0e30
// ExtraTextDisplayData::GetTextPairValue   extradataobjects.cpp:4732
namespace f4m_1400c0e30 {
struct Item {
    uint64_t key;
    void* value;
};

struct Array {
    Item* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Holder {
    uint8_t pad0[0x38];
    Array* array;
};

void* ExtraTextDisplayData_GetTextPairValue(Holder* holder, void** key)
{
    void* result = 0;
    Array* arr = holder->array;
    if (arr) {
        Item* it = arr->size == 0 ? 0 : arr->data;
        Item* last = arr->size == 0 ? 0 : arr->data + arr->size;
        for (; it != last; ++it) {
            if (it->key == (uint64_t)*key) {
                result = it->value;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1400c0e30

// @f4 0x1400c1310
// ExtraTextDisplayData::BuildDisplayName   extradataobjects.cpp:4642
namespace f4m_1400c1310 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 DynamicMemoryManagementPol_Allocate(__int64, int, __int64);
void BSStringT_Set(__int64, __int64, int);
void ReplaceTagsWithText_f(__int64, __int64);
__int64 ReplaceTagsWithText_2(__int64, __int64);
__int64 TESFullName_GetFullName(__int64);
void BGSQuestInstanceText_ParseString(__int64, __int64, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 BSFixedStringCS_QString(__int64);

__int64 ExtraTextDisplayData_BuildDisplayName(__int64 obj, __int64 obj2, __int64 value)
{
    struct Locals {
        __int64 first;
        int second;
        int unused;
    } locals;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 ptr;
    __int64 ptr2;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 result;
    __int64 value11;
    __int64 value12;
    value2 = *(__int64*)obj2;
    value3 = 1;
    if ((unsigned short)value3 > *(unsigned short*)((char*)obj2 + 0xa)) {
        value4 = DynamicMemoryManagementPol_Allocate(obj2, (unsigned int)value3, obj2);
        value5 = 65535;
        value6 = (unsigned int)((unsigned __int64)value4 <= (unsigned __int64)value5 ? (unsigned short)value4 : (unsigned short)value5);
        *(unsigned short*)((char*)obj2 + 0xa) = (unsigned short)value6;
        value3 = (unsigned __int64)value6 < (unsigned __int64)value3 ? (unsigned int)value6 : (unsigned int)value3;
    }
    ptr = *(__int64*)obj2;
    if (ptr != 0) {
        if (value3 != 0) {
            *(unsigned char*)ptr = 0;
            *(unsigned short*)((char*)obj2 + 8) = 0;
        } else {
            *(__int64*)obj2 = 0;
            *(int*)((char*)obj2 + 8) = 0;
        }
        if (value2 != *(__int64*)obj2) {
            if (value2 != 0) {
                if (*(int*)DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                }
                MemoryManager_Deallocate((__int64)DAT_1438cc980, value2, 0);
            }
        }
    }
    ptr2 = *(__int64*)((char*)obj + 0x20);
    if (ptr2 != 0) {
        value7 = ((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr2 + 0x20) + 0x40))(ptr2 + 32);
        BSStringT_Set(obj2, value7, 0);
        if (value == 0) goto done2;
        ptr3 = TESFullName_GetFullName(value);
        locals.first = 0;
        locals.second = (unsigned int)0;
        if (ptr3 != 0) {
            if (*(unsigned char*)ptr3 != 0) {
                BSStringT_Set((__int64)&locals, ptr3, 0);
            }
        }
        ReplaceTagsWithText_f(obj2, (__int64)&locals);
        value8 = locals.first;
        if (value8 == 0) goto done2;
        if (*(int*)DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        MemoryManager_Deallocate((__int64)DAT_1438cc980, value8, 0);
        goto done2;
    }
    if (*(__int64*)((char*)obj + 0x28) == 0) {
        if (*(int*)((char*)obj + 0x30) == -2) {
            value9 = BSFixedStringCS_QString(obj + 24);
            goto done;
        }
    }
    if (value == 0) goto done2;
    value9 = TESFullName_GetFullName(value);
    done:
    BSStringT_Set(obj2, value9, 0);
    done2:
    value10 = *(__int64*)((char*)obj + 0x28);
    if (value10 != 0) {
        BGSQuestInstanceText_ParseString(obj2, value10, (unsigned int)*(int*)((char*)obj + 0x30));
    }
    result = *(__int64*)((char*)obj + 0x38);
    if (result != 0) {
        value11 = (__int64)&value12;
        value12 = result;
        result = ReplaceTagsWithText_2(obj2, value11);
    }
    return result;
}
}   // namespace f4m_1400c1310

// @f4 0x1400c14f0
// ExtraTextDisplayData::StripCustomNameSuffix   extradataobjects.cpp:4784
namespace f4m_1400c14f0 {
class BGSMessage;
class TESQuest;
class TESForm;
class BSFixedString;
class BSTArrayHeapAllocator;
template <class T1, class T2> class BSTTuple;
template <class T, class Allocator> class BSTArray;

// Case-sensitive pooled string handle.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    BSFixedStringCS& operator<<(const char* apString);

    const char* pString;
};

// Base of every extra data node in an ExtraDataList.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char ucType;
};

class ExtraTextDisplayData : public BSExtraData
{
public:
    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned int uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    unsigned short usCustomNameLength;

protected:
    void StripCustomNameSuffix();
};

// Cuts the display name back to its first usCustomNameLength characters (at most MAX_PATH - 1).
// src: PC_PDB_2019 0x1400c14f0
void ExtraTextDisplayData::StripCustomNameSuffix()
{
    if (pDisplayNameText == 0 && pOwnerQuest == 0 && uiOwnerInstance == 0xFFFFFFFE)
    {
        unsigned short customName = usCustomNameLength;
        if (DisplayName.QLength() > customName)
        {
            char acBuffer[260];
            size_t uiLength = (unsigned int)(customName >= sizeof(acBuffer) - 1 ? sizeof(acBuffer) - 1 : customName);
            strncpy_s(acBuffer, uiLength + 1, DisplayName.QString(), uiLength);
            acBuffer[uiLength] = '\0';
            DisplayName << acBuffer;
        }
    }
}
}   // namespace f4m_1400c14f0

// @f4 0x1400c1590
// ExtraTextDisplayData::CompareImpl   extradataobjects.cpp:4870
namespace f4m_1400c1590 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraTextDisplayData_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraTextDisplayData_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c1590

// @f4 0x1400c15b0
// ExtraAttachedArrows3D::~ExtraAttachedArrows3D   extradataobjects.cpp:4242
namespace f4m_1400c15b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class RefCounted_1400c15b0
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    long count;
};

struct ArrowEntry_1400c15b0
{
    RefCounted_1400c15b0* object;
    char pad[0x10];
    ~ArrowEntry_1400c15b0() throw()
    {
        RefCounted_1400c15b0* p = object;
        if (p && AtomicDecrement(&p->count) == 0)
            p->DeleteThis();
    }
};

void ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(ArrowEntry_1400c15b0* entry);

class ArrowArray_1400c15b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~ArrowArray_1400c15b0() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                ArrowEntry_1400c15b0* e = (ArrowEntry_1400c15b0*)data;
                uint64_t i = n;
                do {
                    e->~ArrowEntry_1400c15b0();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

// src: RTTI (vtable ??_7ExtraAttachedArrows3D@@6B@)
class ExtraAttachedArrows3D : public BSExtraData
{
public:
    virtual ~ExtraAttachedArrows3D() throw();

    char pad10[8];
    ArrowArray_1400c15b0 arrows;    // 0x18
};

ExtraAttachedArrows3D::~ExtraAttachedArrows3D() throw()
{
    for (uint32_t i = 0; i < arrows.size; ++i)
        ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(&((ArrowEntry_1400c15b0*)arrows.data)[i]);
}
}   // namespace f4m_1400c15b0

// @f4 0x1400c1670
// ExtraAttachedArrows3D::Add   extradataobjects.cpp:4117
namespace f4m_1400c1670 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x18];
    Element* unknown018;
    uint8_t unknown020[0x8];
    uint32_t unknown028;
    uint8_t unknown02c[0x4];
    uint16_t unknown030;
    uint16_t unknown032;
};

bool ExtraAttachedArrows3D_DataItem_ReplaceWith(Element* element, uint32_t flags, uint32_t source);

void ExtraAttachedArrows3D_Add(Object* object, uint32_t flags, uint32_t source)
{
    Element* element = &object->unknown018[object->unknown030];
    if (ExtraAttachedArrows3D_DataItem_ReplaceWith(element, flags, source))
    {
        if (++object->unknown032 == object->unknown028)
            object->unknown032 = 0;
    }
    if (++object->unknown030 == object->unknown028)
        object->unknown030 = 0;
}
}   // namespace f4m_1400c1670

// @f4 0x1400c1930
// ExtraAttachedArrows3D::SaveGame   extradataobjects.cpp:4269
namespace f4m_1400c1930 {
struct ExtraAttachedArrows3D;
struct Object2;
struct BGSSaveFormBuffer;

struct ExtraAttachedArrows3D
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    unsigned short usNextStorage; // +0x30
    unsigned short usOldestStorage; // +0x32
};

struct Object2
{
    void* m0; // +0x0
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

void* ExtraAttachedArrows3D_DataItem_SaveGame(void*, void*);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void ExtraAttachedArrows3D_SaveGame(ExtraAttachedArrows3D* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    int value;
    if (&apThis->m18 != 0)
    {
        value = apThis->m28;
    }
    else
    {
        value = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, value);
    __int64 value7 = 0;
    unsigned __int64 value8 = value;
    if (value != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value;
        do
        {
            Object2* sub = (Object2*)&apThis->m18;
            ExtraAttachedArrows3D_DataItem_SaveGame((uint8_t*)sub->m0 + cur, apSaveGameBuffer);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur;
        value8 = cur2;
    }
    int value12 = apSaveGameBuffer->m14 + 2;
    int value13 = apThis->usNextStorage;
    if (((unsigned int)(apSaveGameBuffer->m14 + 2)) > apSaveGameBuffer->m10)
    {
        int value9 = apSaveGameBuffer->m14 + 2;
        int value10 = apThis->usNextStorage;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->m14 + 2);
        value12 = value9;
        value13 = value10;
    }
    void* value15 = apSaveGameBuffer->m8;
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value13;
    apSaveGameBuffer->m14 = value12;
    int value18 = apThis->usOldestStorage;
    if (((unsigned int)(value12 + 2)) > apSaveGameBuffer->m10)
    {
        int value16 = apThis->usOldestStorage;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, value12 + 2);
        value18 = value16;
    }
    (*(unsigned short*)((uint8_t*)apSaveGameBuffer->m8 + ((unsigned int)apSaveGameBuffer->m14))) = value18;
    apSaveGameBuffer->m14 = value12 + 2;
}
}   // namespace f4m_1400c1930

// @f4 0x1400c1a00
// ExtraAttachedArrows3D::LoadGame   extradataobjects.cpp:4278
namespace f4m_1400c1a00 {
// One 0x18-byte serialized element.  src: reasoned name
struct Element {
    char data[0x18];
};

// The object rebuilt from the stream.  src: reasoned name
struct Object {
    char pad00[0x18];
    Element* elements;    // +0x18
    char pad20[0x10];
    uint16_t field30;     // +0x30
    uint16_t field32;     // +0x32
};

extern "C" int32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* reader);
extern "C" void BSTArray_SetSize_2(Element** elements, uint32_t count);
extern "C" void ExtraAttachedArrows3D_DataItem_LoadGame(Element* element, void* reader);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* reader, void* destination, uint32_t size, uint32_t size2);

// Reads the element array and the two trailing words from the stream.
// src: reasoned name
void ExtraAttachedArrows3D_LoadGame(Object* self, void* reader)
{
    uint32_t count = (uint32_t)BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArray_SetSize_2(&self->elements, count);

    if (count != 0) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            ExtraAttachedArrows3D_DataItem_LoadGame((Element*)((char*)self->elements + offset), reader);
            offset += sizeof(Element);
        } while (--remaining != 0);
    }

    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field30, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field32, 2, 2);
}
}   // namespace f4m_1400c1a00

// @f4 0x1400c1ab0
// ExtraAttachedArrows3D::FinishLoadGame   extradataobjects.cpp:4287
namespace f4m_1400c1ab0 {
struct Elem_1400c1ab0 { char pad[0x18]; };

void ExtraAttachedArrows3D_DataItem_FinishLoadGame(Elem_1400c1ab0* elem, void* arg);

struct Holder_1400c1ab0
{
    char pad00[0x18];
    Elem_1400c1ab0* data;             // 0x18
    char pad20[8];
    uint32_t size;                    // 0x28

    Elem_1400c1ab0* begin() const { return size == 0 ? 0 : data; }
    Elem_1400c1ab0* end() const { return size == 0 ? 0 : data + size; }

    void ExtraAttachedArrows3D_FinishLoadGame(void* arg);
};

void Holder_1400c1ab0::ExtraAttachedArrows3D_FinishLoadGame(void* arg)
{
    Elem_1400c1ab0* it = begin();
    Elem_1400c1ab0* last = end();
    for (; it != last; ++it)
        ExtraAttachedArrows3D_DataItem_FinishLoadGame(it, arg);
}
}   // namespace f4m_1400c1ab0

// @f4 0x1400c1b10
// ExtraAttachedArrows3D::DataItem::ReplaceWith   extradataobjects.cpp:4172
namespace f4m_1400c1b10 {
// src: PC_PDB_2019 0x1400c1b10
// bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource)
// (Shared/ExtraData/ExtraDataObjects.cpp): in the extra-data memory context, detaches the arrow's old 3D from
// its parent (if it is attached), then stores the new 3D, the time and the source projectile, or clears the
// item when either is missing. Returns whether the item held an arrow before.

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;   // 08
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject : public NiRefObject
{
public:
    char unk10[0x28 - 0x10];
    NiNode* m_pkParent;   // 28
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* old = m_pObject;
        if (old != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSProjectile;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apObject);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

// src: PC_PDB_2019 (ExtraAttachedArrows3D::DataItem)
class ExtraAttachedArrows3D
{
public:
    class DataItem
    {
    public:
        bool ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw();

        NiPointer<NiAVObject> spArrow3D;    // 00
        unsigned __int64 uiTimeStamp;       // 08
        BGSProjectile* pSource;             // 10
    };
};

bool ExtraAttachedArrows3D::DataItem::ReplaceWith(NiAVObject* apNew3D, BGSProjectile* apSource) throw()
{
    MemoryContextScope scope(0x5e);
    bool bReplaced = false;
    if (spArrow3D) {
        bReplaced = true;
        if (spArrow3D->m_pkParent)
            TaskQueueInterface_pInstance->QueueNodeDetach(spArrow3D);
    }

    if (apNew3D && apSource) {
        spArrow3D = apNew3D;
        uiTimeStamp = GetTickCount64();
        pSource = apSource;
    } else {
        spArrow3D = 0;
        uiTimeStamp = 0;
        pSource = 0;
    }
    return bReplaced;
}
}   // namespace f4m_1400c1b10

// @f4 0x1400c1c00
// ExtraAttachedArrows3D::DataItem::IsExpired   extradataobjects.cpp:4207
namespace f4m_1400c1c00 {
// src: timed latch — reports whether an accumulated interval has reached its limit.
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern float DAT_142c4b1ec;
extern float DAT_1436d2e88;
extern float DAT_142c54438;

struct TimeoutTracker {
    void* unk00;
    unsigned __int64 lastTick;   // offset 8
};

bool ExtraAttachedArrows3D_DataItem_IsExpired(TimeoutTracker* tracker)
{
    __int64 delta = (__int64)(GetTickCount64() - tracker->lastTick);
    float elapsed = (float)delta;
    if (delta < 0)
        elapsed += DAT_142c4b1ec;
    return elapsed >= DAT_142c54438 * DAT_1436d2e88;
}
}   // namespace f4m_1400c1c00

// @f4 0x1400c1d50
// ExtraAttachedArrows3D::DataItem::FadeOut   extradataobjects.cpp:4234
namespace f4m_1400c1d50 {
// The flag word of a scene object. Individual bits are read through Flags,
// while fade transitions update the whole word through Flags64.
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];
    NiFlags m_uFlags;
};

struct DataItem
{
    NiAVObject* m_pObject;
};

// ExtraAttachedArrows3D::DataItem::FadeOut  // src: PDB 1.10.155
void ExtraAttachedArrows3D_DataItem_FadeOut(DataItem* item)
{
    NiAVObject* pObject = item->m_pObject;
    if (pObject != nullptr)
    {
        unsigned __int64 flags = pObject->m_uFlags.Flags64;
        if ((unsigned char)(flags >> 0xE) & 1)
        {
            NiAVObject* fadeNode = pObject->IsFadeNode();
            if (fadeNode != nullptr)
            {
                fadeNode->m_uFlags.Flags64 &= ~0x8000ULL;
                fadeNode->m_uFlags.Flags64 |= 0x4000000000ULL;
            }
        }
    }
}
}   // namespace f4m_1400c1d50

// @f4 0x1400c1da0
// ExtraAttachedArrows3D::DataItem::SaveGame   extradataobjects.cpp:4295
namespace f4m_1400c1da0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

// src: PC_PDB_2019 (NiMatrix3: three NiPoint4 rows)
class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

class NiNode;

// src: PC_PDB_2019 (vtable slots from the code)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    volatile long m_uiRefCount;     // 08
    uint8_t pad0c[0x28 - 0x0c];
    NiNode* m_pkParent;             // 28
    NiTransform m_kLocal;           // 30
};

// src: PC_PDB_2019
class bhkNPCollisionObject;

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apCollisionObject, bool abArg3,
                                        bool abArg4, bool abArg5);

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (vtable slots from the code)
class TESObjectREFR : public TESForm
{
public:
    virtual void vr01();
    virtual void vr02();
    virtual void vr03();
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr0a();
    virtual void vr0b();
    virtual void vr0c();
    virtual void vr0d();
    virtual void vr0e();
    virtual void vr0f();
    virtual void vr10();
    virtual void vr11();
    virtual void vr12();
    virtual void vr13();
    virtual void vr14();
    virtual void vr15();
    virtual void vr16();
    virtual void vr17();
    virtual void vr18();
    virtual void vr19();
    virtual void vr1a();
    virtual void vr1b();
    virtual void vr1c();
    virtual void vr1d();
    virtual void vr1e();
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual NiAVObject* Get3D() const;                     // slot 0x8c (MSVC orders overloads in reverse)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 0x8b
};

// src: PC_PDB_2019
class PlayerCharacter : public TESObjectREFR
{
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player reference
extern PlayerCharacter* pPlayer; // the player

// src: PC_PDB_2019 (vtable slots from the code)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual void vb01();
    virtual void vb02();
    virtual TESObjectREFR* GetReference() const;   // slot 3 (src: reasoned name)

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);
    void SaveData(const NiMatrix3* apMatrix, uint32_t auiSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019
class BGSProjectile : public TESForm
{
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        // Index of the arrow's collision object in the root's scene graph.  src: reasoned name
        bool GetArrowIndex(NiAVObject* apRoot3D, uint16_t& arIndex) const
        {
            bool bfound = false;
            if (spArrow3D.m_pObject && apRoot3D) {
                const int iindex = GetCollisionObjectIndexInSceneGraph(
                    apRoot3D, bhkUtilFunctions::FindFirstCollisionObject((NiAVObject*)spArrow3D->m_pkParent), true,
                    true, true);
                arIndex = (uint16_t)iindex;
                bfound = iindex >= 0;
            }
            return bfound;
        }

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// The reference's current 3D (the player's third-person 3D).  src: reasoned name
inline NiAVObject* GetCurrent3D(const TESObjectREFR* apRef)
{
    NiAVObject* p3D;
    if (apRef) {
        if (apRef == TESObjectREFR_pPlayerRefr)
            p3D = pPlayer->Get3D(false);
        else
            p3D = apRef->Get3D();
    } else {
        p3D = 0;
    }
    return p3D;
}

// src: PC_PDB_2019 0x1400c1da0
void ExtraAttachedArrows3D::DataItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSource, 0);
    if (pSource) {
        uint16_t usindex;
        bool bvalid = false;
        if (spArrow3D.m_pObject) {
            NiAVObject* proot3D = GetCurrent3D(apSaveGameBuffer->GetReference());
            bvalid = GetArrowIndex(proot3D, usindex);
        }
        if (!bvalid)
            usindex = 0xffff;
        apSaveGameBuffer->Write(usindex);
        if (bvalid) {
            const uint64_t ielapsed = GetTickCount64() - uiTimeStamp;
            apSaveGameBuffer->Write(ielapsed);
            apSaveGameBuffer->Write(spArrow3D->m_kLocal.m_Translate);
            apSaveGameBuffer->SaveData(&spArrow3D->m_kLocal.m_Rotate, sizeof(NiMatrix3), 0);
            const float fscale = spArrow3D->m_kLocal.m_fScale;
            apSaveGameBuffer->Write(fscale);
        }
    }
}
}   // namespace f4m_1400c1da0

// @f4 0x1400c1fb0
// ExtraAttachedArrows3D::DataItem::LoadGame   extradataobjects.cpp:4346
namespace f4m_1400c1fb0 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)


// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: reasoned name (Gamebryo absolute value helper)
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019 (NiPoint4)
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }

    void Set(float afX, float afY, float afZ, float afW)
    {
        x = afX;
        y = afY;
        z = afZ;
        w = afW;
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (NiMatrix3: three NiPoint4 rows)
class NiMatrix3
{
public:
    NiPoint4 entry[3];
};

// src: PC_PDB_2019
class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;         // 3c
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void LoadData(NiMatrix3* apMatrix, uint32_t auiSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESForm
{
};

// Reads a form ID and looks the form up.  src: reasoned name
template <class T>
T* LoadFormPointer(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
}

// src: PC_PDB_2019 (NiRefObject; vtable slots from the code)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
    uint8_t pad0c[0x30 - 0x0c];
    NiTransform m_kLocal;           // 30
    uint8_t pad70[0x110 - 0x70];
    uint64_t uiUserIndex;           // 110 (src: reasoned name)
    uint8_t pad118[0x120 - 0x118];
};

// src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    NiNode* NiNode_ctor(uint32_t auiChildArraySize);   // the NiNode(uint32_t) constructor

    uint8_t pad120[0x140 - 0x120];
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019
class ExtraAttachedArrows3D
{
public:
    // src: PC_PDB_2019
    class DataItem
    {
    public:
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        NiPointer<NiAVObject> spArrow3D;    // 00
        uint64_t uiTimeStamp;               // 08
        BGSProjectile* pSource;             // 10
    };
};

// src: PC_PDB_2019 0x1400c1fb0
void ExtraAttachedArrows3D::DataItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    pSource = LoadFormPointer<BGSProjectile>(apLoadGameBuffer);
    if (pSource) {
        uint16_t usindex;
        apLoadGameBuffer->LoadDataEndian(&usindex, sizeof(usindex), sizeof(usindex));
        if (usindex < 0xffff) {
            apLoadGameBuffer->LoadDataEndian(&uiTimeStamp, sizeof(uiTimeStamp), sizeof(uiTimeStamp));
            void* pmemory = MemoryManagerAccess::Get().Allocate(sizeof(NiNode), 16, true);
            spArrow3D = pmemory ? ((NiNode*)pmemory)->NiNode_ctor(0) : 0;
            NiPoint3 translate;
            apLoadGameBuffer->LoadDataEndian(&translate, sizeof(translate), sizeof(float));
            NiMatrix3 rotate;
            apLoadGameBuffer->LoadData(&rotate, sizeof(rotate));
            float fscale;
            apLoadGameBuffer->LoadDataEndian(&fscale, sizeof(fscale), sizeof(fscale));
            spArrow3D->uiUserIndex = usindex;
            spArrow3D->m_kLocal.m_Translate = translate;
            spArrow3D->m_kLocal.m_Rotate = rotate;
            spArrow3D->m_kLocal.m_fScale = NiAbs(fscale);
            return;
        }
    }
    spArrow3D = 0;
    uiTimeStamp = 0;
    pSource = 0;
}
}   // namespace f4m_1400c1fb0

// @f4 0x1400c24e0
// ExtraAttachedArrows3D::DataItem::GetTreeIndex   extradataobjects.cpp:4457
namespace f4m_1400c24e0 {
// src: RTTI
class NiAVObject;
// src: RTTI
class bhkNPCollisionObject;
// src: RTTI
class BGSProjectile;

// src: symbol map
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class NiAVObject
{
public:
    char Pad00[0x28];
    NiAVObject* m_pkParent;
};

namespace bhkUtilFunctions
{
    // src: PC_PDB_2019 0x141d8ce70
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PC_PDB_2019 0x1401cee10
int GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apObject, bool abA, bool abB, bool abC);

// src: RTTI
class ExtraAttachedArrows3D
{
public:
    class DataItem_1400c24e0
    {
    public:
        bool GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const;

        NiPointer<NiAVObject> spArrow3D;
        unsigned __int64 uiTimeStamp;
        BGSProjectile* pSource;
    };
};

// src: PC_PDB_2019 0x1400c24e0
bool ExtraAttachedArrows3D::DataItem_1400c24e0::GetTreeIndex(NiAVObject* ap3DRoot, unsigned short& arusIndex) const
{
    bool bResult = false;
    if (spArrow3D && ap3DRoot)
    {
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(spArrow3D->m_pkParent);
        int iIndex = GetCollisionObjectIndexInSceneGraph(ap3DRoot, pCollision, true, true, true);
        bResult = iIndex >= 0;
        arusIndex = (unsigned short)iIndex;
    }
    return bResult;
}
}   // namespace f4m_1400c24e0

// @f4 0x1400c2550
// ExtraAttachedArrows3D::CompareImpl   extradataobjects.cpp:4112
namespace f4m_1400c2550 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return ((const T*)Allocator::data)[index]; }
};

class ExtraAttachedArrows3D : public BSExtraData {
public:
    // One stored arrow: 24 bytes, the first two 8-byte values take part in the comparison.
    struct DataItem {
        uint64_t uiKey;
        uint64_t uiValue;
        uint64_t uiReserved;
    };

    BSTArray<DataItem, BSTArrayHeapAllocator> DataArray;
    uint16_t usNextStorage;
    uint16_t usOldestStorage;

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// Reports whether the arrow list of arCompare holds anything this list does not hold.
// src: PC_PDB_2019 0x1400c2550
bool ExtraAttachedArrows3D::CompareImpl(const BSExtraData& arCompare) const
{
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arCompareArray = ((const ExtraAttachedArrows3D&)arCompare).DataArray;
    const BSTArray<DataItem, BSTArrayHeapAllocator>& arThisArray = DataArray;
    uint32_t count = arThisArray.size;
    bool same = false;
    if (arCompareArray.size == count) {
        same = true;
        for (uint32_t i = 0; i < count && same; i++) {
            same = arThisArray[i].uiKey == arCompareArray[i].uiKey &&
                   arThisArray[i].uiValue == arCompareArray[i].uiValue;
        }
    }
    return !same;
}
}   // namespace f4m_1400c2550

// @f4 0x1400c25d0
// ExtraAlphaCutoff::CompareImpl   extradataobjects.cpp:4476
namespace f4m_1400c25d0 {
struct S_25d0 {
    char pad[0x18];
    uint8_t b18;
    uint8_t b19;
};

bool ExtraAlphaCutoff_CompareImpl(S_25d0* a, S_25d0* b)
{
    return b->b18 != a->b18 || b->b19 != a->b19;
}
}   // namespace f4m_1400c25d0

// @f4 0x1400c25f0
// ExtraHorse::CompareImpl   extradataobjects.cpp:4484
namespace f4m_1400c25f0 {
bool ExtraHorse_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c25f0

// @f4 0x1400c2600
// ExtraForcedTarget::CompareImpl   extradataobjects.cpp:4491
namespace f4m_1400c2600 {
bool ExtraForcedTarget_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c2600

// @f4 0x1400c2610
// ExtraForcedLandingMarker::CompareImpl   extradataobjects.cpp:4498
namespace f4m_1400c2610 {
bool ExtraForcedLandingMarker_CompareImpl(char* apA, char* apB)
{
	return *reinterpret_cast<int*>(apB + 0x18) != *reinterpret_cast<int*>(apA + 0x18);
}
}   // namespace f4m_1400c2610

// @f4 0x1400c2620
// ExtraUniqueID::CompareImpl   extradataobjects.cpp:2756
namespace f4m_1400c2620 {
struct S_2620 {
    char pad[0x18];
    uint16_t w18;
    uint32_t d1c;
};

bool ExtraUniqueID_CompareImpl(S_2620* a, S_2620* b)
{
    bool ret = false;
    if (b->w18 != a->w18)
        return true;
    if (b->d1c != a->d1c)
        ret = true;
    return ret;
}
}   // namespace f4m_1400c2620

// @f4 0x1400c2650
// ExtraFlags::LoadGame   extradataobjects.cpp:836
namespace f4m_1400c2650 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* a, void* b, uint32_t c, uint32_t d);

struct S { char pad[0x18]; uint32_t flags; };

void ExtraFlags_LoadGame(S* self, void* arg)
{
    BGSLoadGameBuffer_LoadDataEndian(arg, (char*)self + 0x18, 4, 4);
    self->flags &= 0xfffffffd;
}
}   // namespace f4m_1400c2650

// @f4 0x1400c2680
// ExtraFlags::SaveGame   extradataobjects.cpp:846
namespace f4m_1400c2680 {
struct SaveBuffer;
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredCapacity);

struct SaveBuffer
{
    void* dispatchTable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t position;

    void WriteFlags(uint32_t flags)
    {
        uint32_t nextPosition = position + sizeof(flags);
        if (nextPosition > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, nextPosition);
        memcpy(bytes + position, &flags, sizeof(flags));
        position = nextPosition;
    }
};

struct ExtraFlagsRecord
{
    void* dispatchTable;
    ExtraFlagsRecord* next;
    uint8_t type;
    uint32_t recordFlags;
    uint32_t flags;

    void ExtraFlags_SaveGame(SaveBuffer& buffer);
};

void ExtraFlagsRecord::ExtraFlags_SaveGame(SaveBuffer& buffer)
{
    const uint32_t transientFlag = 1u << 1;
    flags &= ~transientFlag;
    buffer.WriteFlags(flags);
}
}   // namespace f4m_1400c2680

// @f4 0x1400c26e0
// ExtraRefrPath::ExtraRefrPath   extradataobjects.cpp:4890
namespace f4m_1400c26e0 {
class ExtraRefrPath {
public:
    virtual ~ExtraRefrPath();
    void* unk08;
    uint16_t unk10;
    uint8_t type12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t field68;
};

ExtraRefrPath* ExtraRefrPath_ctor(ExtraRefrPath* self)
{
    self->unk08 = nullptr;
    self->type12 = 0xa1;
    self->ExtraRefrPath::ExtraRefrPath();
    self->unk10 = 0;
    self->field68 = 0;
    return self;
}
}   // namespace f4m_1400c26e0

// @f4 0x1400c3780
// ExtraRefrPath::LoadGame   extradataobjects.cpp:5139
namespace f4m_1400c3780 {
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(void* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(void* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace f4m_1400c3780

// @f4 0x1400c3890
// ExtraRefrPath::SaveGame   extradataobjects.cpp:5158
namespace f4m_1400c3890 {
// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraRefrPath)
class ExtraRefrPath : public BSExtraData
{
public:
    // src: PC_PDB_2019 (ExtraRefrPath::PATH_TYPE)
    enum PATH_TYPE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    NiPoint3 StartPos;          // 18
    NiPoint3 StartTangent;      // 24
    NiPoint3 StartEuler;        // 30
    NiPoint3 GoalPos;           // 3c
    NiPoint3 GoalTangent;       // 48
    NiPoint3 GoalEuler;         // 54
    float fSpeed;               // 60
    float fMaxRotSpeed;         // 64
    float fCurrentParameter;    // 68
    PATH_TYPE eType;            // 6c
};

// src: PC_PDB_2019 0x1400c3890
void ExtraRefrPath::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(StartPos);
    apSaveGameBuffer->Write(StartTangent);
    apSaveGameBuffer->Write(StartEuler);
    apSaveGameBuffer->Write(GoalPos);
    apSaveGameBuffer->Write(GoalTangent);
    apSaveGameBuffer->Write(GoalEuler);
    apSaveGameBuffer->Write(fSpeed);
    apSaveGameBuffer->Write(fMaxRotSpeed);
    apSaveGameBuffer->Write(fCurrentParameter);
    int32_t itype = eType;
    apSaveGameBuffer->Write(itype);
}
}   // namespace f4m_1400c3890

// @f4 0x1400c3ae0
// ExtraDecalGroup::ExtraDecalGroup   extradataobjects.cpp:4877
namespace f4m_1400c3ae0 {
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDecalGroup : BSExtraData { void* group; ExtraDecalGroup(); virtual ~ExtraDecalGroup(); };
ExtraDecalGroup::ExtraDecalGroup() : BSExtraData(0xa2), group(0) {}
}   // namespace f4m_1400c3ae0

// @f4 0x1400c3ba0
// ExtraCellWaterEnvMap::CompareImpl   extradataobjects.cpp:5313
namespace f4m_1400c3ba0 {
// src: reasoned name

void* TESTexture_CompareComponent(void*, void*);

void* ExtraCellWaterEnvMap_CompareImpl(char* rcx, char* rdx)
{
    return TESTexture_CompareComponent(rcx + 24, rdx + 24);
}
}   // namespace f4m_1400c3ba0

// @f4 0x1400c3c20
// ExtraInteraction::ExtraInteraction   extradataobjects.cpp:5174
namespace f4m_1400c3c20 {
extern "C" {
extern unsigned char DAT_142c53a30[];
extern unsigned char DAT_142c4a948[];
void* BSTArrayHeapAllocator_ctor(void*, const void*);
void* BSTArrayBase_ctor(void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
}

struct BSTSmartPointerIntrusiveRefCount {};

struct RefrInteraction {
    uint8_t pad0[8];
    volatile long refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        ptr = other.ptr;
        if (other.ptr != nullptr)
            _InterlockedIncrement(&other.ptr->refCount);
        return *this;
    }
};

struct InteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct Functor {
    void* vtable;
    void* allocator;
};

struct ExtraInteraction {
    void* vtable;
    void* field8;
    uint16_t field10;
    uint8_t field12;
    uint8_t pad13[5];
    InteractionArray InteractionsA;
};

ExtraInteraction* ExtraInteraction_ctor(ExtraInteraction* thisPtr, const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction)
{
    InteractionArray* interactions = (InteractionArray*)((uint8_t*)thisPtr + 0x18);
    thisPtr->field8 = nullptr;
    thisPtr->field10 = 0;
    thisPtr->field12 = 0xa9;
    thisPtr->vtable = DAT_142c53a30;

    BSTArrayHeapAllocator_ctor(interactions, &arspInteraction);
    BSTArrayBase_ctor(&interactions->size);

    uint32_t capacity = interactions->capacity;
    Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = interactions;

    uint32_t index = BSTArrayBase_AddUninitialized(&interactions->size, &functor, capacity, (uint32_t)sizeof(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>));
    if (index != 0xffffffffu)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>* slot =
            ((BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>*)interactions->data) + index;
        if (slot != nullptr)
        {
            *slot = arspInteraction;
        }
    }
    return thisPtr;
}
}   // namespace f4m_1400c3c20

// @f4 0x1400c3ce0
// ExtraInteraction::ShouldSave   extradataobjects.cpp:5202
namespace f4m_1400c3ce0 {
struct Localm18;
struct Object;
struct Local18;

struct Localm18
{
	void* p0;
	void* p8;
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Local18
{
	unsigned char u0;
};

void BSTArray_ForEach(void*, void*);

unsigned char ExtraInteraction_ShouldSave(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Local18 kLocal18;
	if (auiArg1)
	{
	kLocalm18.p0 = &auiArg1;
	kLocal18.u0 = 1;
	kLocalm18.p8 = &kLocal18;
	BSTArray_ForEach(&apThis->k18, &kLocalm18);
	return (unsigned char)kLocal18.u0;
	}
	return 0;
}
}   // namespace f4m_1400c3ce0

// @f4 0x1400c3d30
// ExtraInteraction::SaveGame   extradataobjects.cpp:5223
namespace f4m_1400c3d30 {
uint64_t RefrInteraction_SaveGame(uint64_t);

void ExtraInteraction_SaveGame(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    if (!(value1 <= 0)) {
        const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(value61);
        RefrInteraction_SaveGame(value101);
    }
}
}   // namespace f4m_1400c3d30

// @f4 0x1400c3d50
// ExtraInteraction::LoadGame   extradataobjects.cpp:5233
namespace f4m_1400c3d50 {
extern "C" void RefrInteraction_LoadGame(void* buffer);
// src: PC_PDB_2019 0x1400c3d50
void ExtraInteraction_LoadGame(void* buffer) { RefrInteraction_LoadGame(buffer); }
}   // namespace f4m_1400c3d50

// @f4 0x1400c3d60
// ExtraInteraction::FinishLoadGame   extradataobjects.cpp:5241
namespace f4m_1400c3d60 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Context_1400c3d60;

struct Item_1400c3d60
{
    virtual void DeleteThis(int flags);
    volatile long refCount;     // 0x08
    uint32_t pad;
    uint32_t id;                // 0x10
};

uint32_t* Actor_GetActorHandle(Context_1400c3d60* context, uint32_t* out);
void RefrInteraction_FinishLoadGame(Item_1400c3d60* item);

struct List_1400c3d60
{
    char pad00[0x18];
    Item_1400c3d60** items;     // 0x18
    char pad20[8];
    uint32_t count;             // 0x28

    void ExtraInteraction_FinishLoadGame(Context_1400c3d60* context);
};

void List_1400c3d60::ExtraInteraction_FinishLoadGame(Context_1400c3d60* context)
{
    if (count > 0) {
        Item_1400c3d60* item = items[0];
        if (item)
            _InterlockedIncrement(&item->refCount);
        if (context && item) {
            uint32_t tmp;
            uint32_t id = item->id;
            if (*Actor_GetActorHandle(context, &tmp) == id)
                RefrInteraction_FinishLoadGame(item);
        }
        if (item && AtomicDecrement(&item->refCount) == 0)
            item->DeleteThis(1);
    }
}
}   // namespace f4m_1400c3d60

// @f4 0x1400c3df0
// ExtraInteraction::CompareImpl   extradataobjects.cpp:5180
namespace f4m_1400c3df0 {
// src: reasoned name
bool CompareArrayEntryMismatches(const uint8_t* left, const uint8_t* right)
{
    const BSTArrayBase* leftArray = reinterpret_cast<const BSTArrayBase*>(left + 0x28);
    const BSTArrayBase* rightArray = reinterpret_cast<const BSTArrayBase*>(right + 0x28);
    const uint32_t count = leftArray->size;

    if (count == rightArray->size) {
        const BSTArrayHeapAllocator* leftAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(left + 0x18);
        const BSTArrayHeapAllocator* rightAllocator =
            reinterpret_cast<const BSTArrayHeapAllocator*>(right + 0x18);

        bool different = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!different)
                break;

            const uint64_t* rightItems = static_cast<const uint64_t*>(rightAllocator->data);
            const uint64_t* leftItems = static_cast<const uint64_t*>(leftAllocator->data);
            different = leftItems[i] != rightItems[i];
        }
        return different;
    }

    return false;
}
}   // namespace f4m_1400c3df0

// @f4 0x1400c3e40
// ExtraWaterData::ExtraWaterData   extradataobjects.cpp:5323
namespace f4m_1400c3e40 {
class RefTarget_1400c3e40
{
public:
    virtual ~RefTarget_1400c3e40() throw();
    volatile long refCount;
};

class Block_1400c3e40;

template <class T>
class NiPointer_1400c3e40
{
public:
    NiPointer_1400c3e40(T* p) throw() : object(p) { if (object) _InterlockedIncrement((long*)&object->refCount); }
    ~NiPointer_1400c3e40() throw();
    T* object;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;      // 0x08
    uint16_t flags;         // 0x10
    uint8_t type;           // 0x12
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
    ExtraWaterData(RefTarget_1400c3e40* water) throw();
    virtual ~ExtraWaterData() throw();

    NiPointer_1400c3e40<RefTarget_1400c3e40> ref;      // 0x18
    Block_1400c3e40* block;        // 0x20
};

ExtraWaterData::ExtraWaterData(RefTarget_1400c3e40* water) throw()
    : BSExtraData(0xaa), ref(water), block(0)
{
}
}   // namespace f4m_1400c3e40

// @f4 0x1400c3e80
// ExtraWaterData::~ExtraWaterData   extradataobjects.cpp:5328
namespace f4m_1400c3e80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class RefTarget_1400c3e80
{
public:
	virtual ~RefTarget_1400c3e80() throw();
	volatile long refCount;
};

// Stand-in for the owned block; its destructor is BSCurrent_ActionArray_dtor.
class Block_FUN_141ca9a00
{
public:
	~Block_FUN_141ca9a00() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	char data[16];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

// src: RTTI (class name)
class ExtraWaterData : public BSExtraData
{
public:
	virtual ~ExtraWaterData() throw();

	RefTarget_1400c3e80* ref;      // 0x18
	Block_FUN_141ca9a00* block;    // 0x20
};

ExtraWaterData::~ExtraWaterData() throw()
{
	delete block;
	RefTarget_1400c3e80* r = ref;
	if (r && _InterlockedDecrement((long*)&r->refCount) == 0)
		delete r;
}
}   // namespace f4m_1400c3e80

// @f4 0x1400c3f10
// ExtraWaterData::CompareImpl   extradataobjects.cpp:5334
namespace f4m_1400c3f10 {
// src: PC_PDB_2019 0x1400c3f10

// The water-current actions of a cell: a block of 16-byte vectors, the block's capacity and its element count.
struct WaterActionArray {
    __m128* pData;         // 0x00
    uint32_t uiCapacity;   // 0x08
    uint32_t uiSize;       // 0x0c
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

class ExtraWaterData : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    void* spWater;                        // 0x18 (BSTSmartPointer<BGSWaterUpdateI>)
    WaterActionArray* pCurrentArray;      // 0x20
};

// True when the two components hold different water currents: no array on one side only, a different element
// count, or any action vector whose bytes differ.
bool ExtraWaterData::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraWaterData& other = (const ExtraWaterData&)arCompare;
    bool bDiff = false;
    if (!pCurrentArray || !other.pCurrentArray) {
        if (pCurrentArray || other.pCurrentArray)
            bDiff = true;
    } else if (pCurrentArray->uiSize != other.pCurrentArray->uiSize) {
        bDiff = true;
    } else {
        for (uint32_t i = 0; !bDiff && i < pCurrentArray->uiSize; ++i) {
            __m128 vcomp = pCurrentArray->pData[i];
            __m128 vec = other.pCurrentArray->pData[i];
            bDiff = memcmp(&vcomp, &vec, sizeof(vcomp)) ? 1 : bDiff;
        }
    }
    return bDiff;
}
}   // namespace f4m_1400c3f10

// @f4 0x1400c4000
// ExtraGroupConstraint::ExtraGroupConstraint   extradataobjects.cpp:5378
namespace f4m_1400c4000 {
struct ExtraGroupConstraint;

struct ExtraGroupConstraint
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned char m12; // +0x12
    uint8_t pad13[0x5];
    int iConstraintType; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    float m40; // +0x40
    float m44; // +0x44
    unsigned int uiOriginalCollisionGroupB; // +0x48
    float fDynamicMassScaleB; // +0x4c
    ExtraGroupConstraint();
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142c53a70[];
void BSFixedString_ctor_2(void*);

ExtraGroupConstraint::ExtraGroupConstraint()
{
    this->m12 = 0xae;
    (&this->m0)[0] = DAT_142c53a70;
    this->m8 = 0;
    this->m10 = 0;
    this->iConstraintType = 0;
    this->m1c = BSUntypedPointerHandle_hNull;
    BSFixedString_ctor_2(&this->m20);
    BSFixedString_ctor_2(&this->m28);
    this->m30 = NiPoint3_ZERO;
    this->m34 = DAT_145c08da4;
    this->m38 = DAT_145c08da8;
    this->m3c = NiPoint3_ZERO;
    this->m40 = DAT_145c08da4;
    (&this->m44)[0] = DAT_145c08da8;
    this->uiOriginalCollisionGroupB = 0;
    this->fDynamicMassScaleB = 1.0f;
}
}   // namespace f4m_1400c4000

// @f4 0x1400c40b0
// ExtraGroupConstraint::ExtraGroupConstraint   extradataobjects.cpp:5401
namespace f4m_1400c40b0 {
extern uint8_t DAT_142c53a70;

void BSFixedString_ctor_3(void* destination, const void* source);

struct FixedString_1400c40b0
{
    void* unk00;                          
};

struct Point3_1400c40b0
{
    uint32_t x;                           
    uint32_t y;                           
    uint32_t z;                           
};

struct ConstraintState_1400c40b0
{
    void* vtable;                         
    uint64_t unk08;                       
    uint16_t unk10;                       
    uint8_t kind;                         
    uint8_t unk13;                        
    uint16_t unk14;                       
    uint16_t unk16;                       
    uint32_t value;                       
    uint32_t mappedValue;                 
    FixedString_1400c40b0 nameA;          
    FixedString_1400c40b0 nameB;          
    Point3_1400c40b0 positionA;           
    Point3_1400c40b0 positionB;           
    uint32_t extra;                       
    float factor;                         
};

ConstraintState_1400c40b0* ExtraGroupConstraint_ctor(ConstraintState_1400c40b0* object, uint32_t value,
                                         const uint32_t* sourceValue, const void* nameASource,
                                         const void* nameBSource,
                                         const Point3_1400c40b0* positionA,
                                         const Point3_1400c40b0* positionB,
                                         uint32_t extra, float factor)
{
    object->value = value;
    object->kind = 0xae;
    object->unk08 = 0;
    object->unk10 = 0;
    object->vtable = &DAT_142c53a70;
    object->mappedValue = *sourceValue;

    BSFixedString_ctor_3(&object->nameA, nameASource);
    BSFixedString_ctor_3(&object->nameB, nameBSource);

    __m128 factorReg = _mm_load_ss(&factor);

    object->positionA.x = positionA->x;
    object->positionA.y = positionA->y;
    object->positionA.z = positionA->z;
    object->positionB.x = positionB->x;
    object->positionB.y = positionB->y;
    object->positionB.z = positionB->z;
    object->extra = extra;
    ConstraintState_1400c40b0* result = object;
    _mm_store_ss(&object->factor, factorReg);
    return result;
}
}   // namespace f4m_1400c40b0

// @f4 0x1400c4150
// ExtraGroupConstraint::LoadGame   extradataobjects.cpp:5408
namespace f4m_1400c4150 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID_2(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadStringA(uint64_t, uint64_t);

uint64_t ExtraGroupConstraint_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x18, 4, 4);
    BGSLoadGameBuffer_LoadFormID_2(arg2, arg1 + 0x1c);
    BGSLoadGameBuffer_LoadStringA(arg2, arg1 + 0x20);
    BGSLoadGameBuffer_LoadStringA(arg2, arg1 + 0x28);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x30, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x3c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x48, 4, 4);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x4c, 4, 4);
}
}   // namespace f4m_1400c4150

// @f4 0x1400c4200
// ExtraGroupConstraint::SaveGame   extradataobjects.cpp:5422
namespace f4m_1400c4200 {
// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;     // 08
    uint8_t ucType;         // 10
    uint8_t pad11[0x18 - 0x11];
};

// src: PC_PDB_2019 (ExtraGroupConstraint)
class ExtraGroupConstraint : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    int32_t iConstraintType;                // 18
    ObjectRefHandle hEntityB;               // 1c
    BSFixedString AttachNodeNameA;          // 20
    BSFixedString AttachNodeNameB;          // 28
    NiPoint3 ConstraintOffsetA;             // 30
    NiPoint3 ConstraintOffsetB;             // 3c
    uint32_t uiOriginalCollisionGroupB;     // 48
    float fDynamicMassScaleB;               // 4c
};

// src: PC_PDB_2019 0x1400c4200
void ExtraGroupConstraint::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(iConstraintType);
    RefPointer entity = LookupRef(hEntityB);
    apSaveGameBuffer->SaveFormID(entity.m_pointer, 0);
    if (entity.m_pointer)
        entity.m_pointer->DecRefCount();
    apSaveGameBuffer->SaveString(AttachNodeNameA.QString(), 0);
    apSaveGameBuffer->SaveString(AttachNodeNameB.QString(), 0);
    apSaveGameBuffer->Write(ConstraintOffsetA);
    apSaveGameBuffer->Write(ConstraintOffsetB);
    apSaveGameBuffer->Write(uiOriginalCollisionGroupB);
    apSaveGameBuffer->Write(fDynamicMassScaleB);
}
}   // namespace f4m_1400c4200

// @f4 0x1400c43c0
// ExtraGroupConstraint::FinishLoadGame   extradataobjects.cpp:5436
namespace f4m_1400c43c0 {
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_FinishLoadGame()
{
}
}   // namespace f4m_1400c43c0

// @f4 0x1400c43d0
// ExtraGroupConstraint::Revert   extradataobjects.cpp:5443
namespace f4m_1400c43d0 {
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_Revert()
{
}
}   // namespace f4m_1400c43d0

// @f4 0x1400c43e0
// ExtraGroupConstraint::ConfigureConstraint   extradataobjects.cpp:5451
namespace f4m_1400c43e0 {
// Does nothing (an empty override or callback).
void ExtraGroupConstraint_ConfigureConstraint()
{
}
}   // namespace f4m_1400c43e0

// @f4 0x1400c43f0
// ExtraScriptedAnimDependence::ExtraScriptedAnimDependence   extradataobjects.cpp:5464
namespace f4m_1400c43f0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ArrayStorage();
};

struct ArrayLength
{
    uint32_t count;

    ArrayLength();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayLength* BSTArrayBase_ctor(ArrayLength* length);

inline ArrayStorage::ArrayStorage()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ArrayLength::ArrayLength()
{
    BSTArrayBase_ctor(this);
}

struct __declspec(novtable) ExtraRecord
{
    virtual void Release();
    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;

    explicit ExtraRecord(uint8_t recordType)
    {
        type = recordType;
        next = 0;
        flags = 0;
    }
};

struct DependencyArray
{
    ArrayStorage storage;
    ArrayLength length;
};

struct ExtraScriptedAnimDependence : ExtraRecord
{
    virtual void Release();
    DependencyArray dependencies;

    ExtraScriptedAnimDependence() : ExtraRecord(0xaf) {}
    ExtraScriptedAnimDependence* ExtraScriptedAnimDependence_ctor();
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::ExtraScriptedAnimDependence_ctor()
{
    this->ExtraScriptedAnimDependence::ExtraScriptedAnimDependence();
    return this;
}
}   // namespace f4m_1400c43f0

// @f4 0x1400c4440
// ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence   extradataobjects.cpp:5469
namespace f4m_1400c4440 {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct ScriptedAnimDependenceArray {
    ~ScriptedAnimDependenceArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public: // members
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraScriptedAnimDependence : public BSExtraData {
public: // members
    virtual ~ExtraScriptedAnimDependence() throw();

    ScriptedAnimDependenceArray dependences;
};

// src: RTTI (ExtraScriptedAnimDependence destructor)
ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence() throw()
{
}
}   // namespace f4m_1400c4440

// @f4 0x1400c44a0
// ExtraScriptedAnimDependence::LoadGame   extradataobjects.cpp:5476
namespace f4m_1400c44a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400c44a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1400c44a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// The buffer a saved game is read from.  src: f4decomp_symbols.json (BGSLoadGameBuffer)
class BGSLoadGameBuffer {
public:
    // src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    // src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadFormID)
    bool LoadFormID(uint32_t& auiFormID);
};

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESForm {
public:
    virtual ~TESForm();

    // src: f4decomp_symbols.json (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low ten bits of its count are references.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t QRefCount() const { return refCount & 0x3ff; }

    uint32_t refCount;
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.  src: PC_PDB_2019 0x1400c44a0 (BSPointerHandle<TESObjectREFR>)
struct Unknown1400c44a0Handle {
    Unknown1400c44a0Handle() {}

    uint32_t handle;
};

// The handle that points at nothing.
extern Unknown1400c44a0Handle BSUntypedPointerHandle_hNull;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle.  src: f4decomp_symbols.json
Unknown1400c44a0Handle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* apObject);

// The handle of an object; the null handle when the object is being destroyed.
inline Unknown1400c44a0Handle Unknown1400c44a0GetHandle(TESObjectREFR* apObject)
{
    if (apObject && apObject->QRefCount() == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return BSPointerHandleManagerInterface_CreateHandle(apObject);
}

// A reference and the value saved with it.  src: PC_PDB_2019 ExtraScriptedAnimDependence (BSTTuple)
struct Unknown1400c44a0Tuple {
    Unknown1400c44a0Tuple(const Unknown1400c44a0Handle& first, uint32_t second) : first(first), second(second) {}
    Unknown1400c44a0Tuple(const Unknown1400c44a0Tuple& other) : first(other.first), second(other.second) {}

    Unknown1400c44a0Handle first;
    uint32_t second;
};

// A BSTArray of tuples on the heap allocator.
struct Unknown1400c44a0Array {
public:
    void SetAllocSize(uint32_t count)
    {
        Unknown1400c44a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, sizeof(Unknown1400c44a0Tuple));
    }

    void Add(const Unknown1400c44a0Tuple& item)
    {
        Unknown1400c44a0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown1400c44a0Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1400c44a0Tuple*>(allocator.data) + index) Unknown1400c44a0Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The value read with each reference.
extern uint32_t uicount_f;

// The base of the extra data of a reference.  src: PC_PDB_2019 ExtraScriptedAnimDependence (base BSExtraData)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint32_t type;
};

// src: PC_PDB_2019 0x1400c44a0
class ExtraScriptedAnimDependence : public BSExtraData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1400c44a0Array DependentManagerA;
};

// Reads the references this one depends on from a saved game.
// src: PC_PDB_2019 0x1400c44a0
void ExtraScriptedAnimDependence::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = 0;
    apLoadGameBuffer->LoadDataEndian(&count, 4, 4);
    DependentManagerA.SetAllocSize(count);
    uicount_f = 0;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
        Unknown1400c44a0Handle refHandle = Unknown1400c44a0GetHandle(ref);
        Unknown1400c44a0Handle handle = refHandle;
        apLoadGameBuffer->LoadDataEndian(&uicount_f, 4, 4);
        DependentManagerA.Add(Unknown1400c44a0Tuple(handle, uicount_f));
    }
}
}   // namespace f4m_1400c44a0

// @f4 0x1400c4750
// ExtraScriptedAnimDependence::Revert   extradataobjects.cpp:5504
namespace f4m_1400c4750 {
// src: PC_PDB_2019 0x1400c4750

struct BSTSmartPointerIntrusiveRefCount {};
class HandleManager {};

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

template <class T, class P>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class TESObjectREFR;
class BSAnimationGraphManager;

class IAnimationGraphManagerHolder {
public:
    virtual void v0() throw();
    virtual void v1() throw();
    virtual void v2() throw();
    virtual void v3() throw();
    virtual bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& out) throw();
};

class TESObjectREFR {
public:
    unsigned char pad0[0x20];
    RefCountedBase m_refObject;
    unsigned char pad1[0x48 - 0x30];
    IAnimationGraphManagerHolder m_graphManagerHolder;
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    RefCountedBase* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(RefCountedBase*))rc->vtbl[1])(rc);
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

class BSAnimationGraphManager {
public:
    bool RemoveDependentManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> const& manager) throw();
};

struct DependentManagerEntry {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    unsigned int value;
};

struct RefrRef {
    TESObjectREFR* p;
};

class ExtraScriptedAnimDependence {
public:
    unsigned char pad0[0x18];
    DependentManagerEntry* DependentManagerA;
    unsigned char pad1[0x28 - 0x20];
    unsigned int DependentManagerACount;
    void Revert(TESObjectREFR& arRef) throw();
};

void ExtraScriptedAnimDependence::Revert(TESObjectREFR& arRef) throw()
{
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spdependentManager;

    if (arRef.m_graphManagerHolder.GetAnimationGraphManager(spselfManager)) {
        unsigned int i = 0;
        if (DependentManagerACount > 0) {
            do {
                NiPointer<TESObjectREFR> spdependentRefr;
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle =
                    DependentManagerA[i].handle;
                spdependentRefr.m_pObject = 0;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spdependentRefr);
                RefrRef refr = { spdependentRefr.m_pObject };
                if (refr.p) {
                    if (refr.p->m_graphManagerHolder.GetAnimationGraphManager(spdependentManager))
                        spselfManager.ptr->RemoveDependentManager(spdependentManager);
                    releaseRefr(refr.p);
                }
                ++i;
            } while (i < DependentManagerACount);
        }
    }
}
}   // namespace f4m_1400c4750

// @f4 0x1400c4860
// ExtraScriptedAnimDependence::FinishLoadGame   extradataobjects.cpp:5519
namespace f4m_1400c4860 {
struct GraphManager_1400c4860
{
    virtual void unk00(int flags);
    long refCount;
};

struct ManagerProvider_1400c4860
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool unk20(GraphManager_1400c4860*& manager);
};

struct HandleRef_1400c4860
{
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct ReferenceObject_1400c4860
{
    char unk00[0x20];
    HandleRef_1400c4860 handleRef;
    char unk30[0x18];
    ManagerProvider_1400c4860 provider;
};

struct ManagerHolder_1400c4860
{
    char unk00[0x48];
    ManagerProvider_1400c4860 provider;
};

struct Dependence_1400c4860
{
    char unk00[0x18];
    uint64_t* handles;
    char unk20[0x08];
    uint32_t count;
};

struct ReferenceSlot_1400c4860
{
    ReferenceObject_1400c4860* pointer;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint64_t* handle, ReferenceObject_1400c4860*& reference);
bool BSAnimationGraphManager_AddDependentManager(GraphManager_1400c4860* self, GraphManager_1400c4860** dependent, bool add);

static inline void ReleaseManager_1400c4860(GraphManager_1400c4860* manager)
{
    if (manager != 0 && _InterlockedDecrement(&manager->refCount) == 0)
        manager->unk00(1);
}

// src: PC_PDB_2019 0x1400c4860
void ExtraScriptedAnimDependence_FinishLoadGame(Dependence_1400c4860* dependence, ManagerHolder_1400c4860* holder)
{
    ReferenceSlot_1400c4860 referenceSlot;
    GraphManager_1400c4860* selfManager = 0;
    GraphManager_1400c4860* dependentManager = 0;

    if (holder->provider.unk20(selfManager))
    {
        uint32_t index = 0;
        if (index < dependence->count)
        {
            do
            {
                referenceSlot.pointer = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_2(&dependence->handles[index], referenceSlot.pointer);
                ReferenceObject_1400c4860* refr = referenceSlot.pointer;
                if (refr != 0)
                {
                    if (refr->provider.unk20(dependentManager))
                        BSAnimationGraphManager_AddDependentManager(selfManager, &dependentManager, true);

                    HandleRef_1400c4860* handleRef = &refr->handleRef;
                    long remaining = _InterlockedExchangeAdd(&handleRef->refCount, -1);
                    if ((remaining - 1) & 0x3ff)
                    {
                    }
                    else
                    {
                        handleRef->unk08();
                    }
                }
                ++index;
            } while (index < dependence->count);
        }
    }

    ReleaseManager_1400c4860(dependentManager);
    ReleaseManager_1400c4860(selfManager);
}
}   // namespace f4m_1400c4860

// @f4 0x1400c4970
// ExtraScriptedAnimDependence::AddScriptedDependentManager   extradataobjects.cpp:5541
namespace f4m_1400c4970 {
struct Object_1400c4970 {
    uint32_t key;    
    uint32_t count;  
};

struct EntryArray_1400c4970 {
    Object_1400c4970* entries;  
    uint64_t unk08;            
    uint32_t count;            
};

struct Table_1400c4970 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    EntryArray_1400c4970 array;  
};

void BSTArray_Add_3(EntryArray_1400c4970* array, uint32_t* key, int flags);

void ExtraScriptedAnimDependence_AddScriptedDependentManager(Table_1400c4970* table, uint32_t* key)
{
    EntryArray_1400c4970* array = &table->array;
    uint32_t count = array->count;
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (*key == array->entries[i].key)
            found = i;
        ++i;
    }
    if (found != 0xffffffff) {
        ++array->entries[found].count;
    } else {
        uint32_t localKey = *key;
        BSTArray_Add_3(array, &localKey, 1);
    }
}
}   // namespace f4m_1400c4970

// @f4 0x1400c49f0
// ExtraScriptedAnimDependence::RemoveScriptedDependentManager   extradataobjects.cpp:5552
namespace f4m_1400c49f0 {
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    Handle kHandle;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    bool IsEmpty() const { return size == 0; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (arItem == (*this)[i])
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: modding community (BSExtraData header)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char cType;
};

// src: PC_PDB_2019 (ExtraScriptedAnimDependence layout)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    typedef BSTTuple<BSPointerHandle<TESObjectREFR>, unsigned int> DependentManager;   // the manager and its use count

    bool RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle);

    BSTArray<DependentManager> DependentManagerA;   // 0x18
};

// A manager handle matches the tuple that holds it.
inline bool operator==(const BSPointerHandle<TESObjectREFR>& arHandle, const ExtraScriptedAnimDependence::DependentManager& arEntry)
{
    return arHandle == arEntry.first;
}

// Drops one use of a dependent manager, removing it when unused; true when none remain.
// src: PC_PDB_2019 0x1400c49f0
bool ExtraScriptedAnimDependence::RemoveScriptedDependentManager(BSPointerHandle<TESObjectREFR>& arHandle)
{
    const uint32_t uiIndex = DependentManagerA.GetItemIndex(arHandle);
    if (uiIndex != (uint32_t)-1)
    {
        --DependentManagerA[uiIndex].second;
        if (DependentManagerA[uiIndex].second == 0)
            DependentManagerA.RemoveFast(uiIndex);
    }
    return DependentManagerA.IsEmpty();
}
}   // namespace f4m_1400c49f0

// @f4 0x1400c4ab0
// ExtraRaceData::ExtraRaceData   extradataobjects.cpp:5567
namespace f4m_1400c4ab0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraRaceData : BSExtraData { W<void*> m18; ExtraRaceData(); virtual ~ExtraRaceData(); };
ExtraRaceData::ExtraRaceData() : BSExtraData(0xb1), m18(0) {}
}   // namespace f4m_1400c4ab0

// @f4 0x1400c4ae0
// ExtraRaceData::~ExtraRaceData   extradataobjects.cpp:5572
namespace f4m_1400c4ae0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1400c4ae0_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1400c4ae0_36 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c53ab0[];
extern unsigned char DAT_142c4bdf0[];

void ExtraRaceData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53ab0);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface1400c4ae0_36*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface1400c4ae0_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400c4ae0

// @f4 0x1400c4b50
// ExtraMagicCaster::ExtraMagicCaster   extradataobjects.cpp:5578
namespace f4m_1400c4b50 {
uint64_t MagicCaster_ctor(uint64_t);

extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53ad0[];
extern unsigned char DAT_142c53af8[];

uint64_t ExtraMagicCaster_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x31;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>((arg1 + 0x18) - 0x8) = static_cast<uint16_t>(0);
    MagicCaster_ctor((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53ad0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c53af8);
    return arg1;
}
}   // namespace f4m_1400c4b50

// @f4 0x1400c4bb0
// ExtraMagicCaster::~ExtraMagicCaster   extradataobjects.cpp:5580
namespace f4m_1400c4bb0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
};
extern void* DAT_142c53ad0[];
extern void* DAT_142c53af8[];
void MagicCaster_dtor(void* apThis);
extern void* DAT_142c4bdf0[];

void ExtraMagicCaster_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c53ad0;
	apThis->pVtable18 = DAT_142c53af8;
	MagicCaster_dtor(&apThis->pVtable18);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400c4bb0

// @f4 0x1400c4bf0
// ExtraBendableSplineParams::ExtraBendableSplineParams   extradataobjects.cpp:5585
namespace f4m_1400c4bf0 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

class BSExtraData
{
public:
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}

    virtual void* DeleteThis(uint32_t flags);

    BSExtraData* next;  // 08
    uint16_t flags;     // 10
    uint8_t type;       // 12
};

class ExtraBendableSplineParams : public BSExtraData
{
public:
    ExtraBendableSplineParams();

    virtual void* DeleteThis(uint32_t flags);

    struct Params
    {
        Params() : unk18(0), thickness(10.0f) {}

        uint32_t unk18;   // 18
        float thickness;  // 1C
    } params;

    NiPoint3 offset;  // 20
    bool unk2C;       // 2C
};

ExtraBendableSplineParams::ExtraBendableSplineParams()  // src: RTTI
    : BSExtraData(0xb4), offset(NiPoint3_ZERO), unk2C(false)
{
}
}   // namespace f4m_1400c4bf0

// @f4 0x1400c4ca0
// ExtraBendableSplineParams::ParamData_Untilv13::ParamData_Untilv13   extradataobjects.cpp:5592
namespace f4m_1400c4ca0 {
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	float f8;
	float fc;
	float f10;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* ExtraBendableSplineParams_ParamData_Untilv13_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0x41200000;
	apThis->f8 = NiPoint3_ZERO;
	apThis->fc = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->f10 = v0;
	return apThis;
}
}   // namespace f4m_1400c4ca0

// @f4 0x1400c4ce0
// ExtraBendableSplineParams::ParamData_Untilv24::ParamData_Untilv24   extradataobjects.cpp:5599
namespace f4m_1400c4ce0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a direction in 3D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The point (0, 0, 0).  src: reasoned (.data)
extern NiPoint3 NiPoint3_ZERO;

namespace ExtraBendableSplineParams {
// The spline settings saved before version 24.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ParamData_Untilv24 {
public:
    ParamData_Untilv24();

    uint32_t thickness;
    float slack;
    NiPoint3 halfExtents;
    uint32_t unknown14;
    uint32_t unknown18;
    bool detached;
};

// src: modding community (Buffout 4 PDB)
ParamData_Untilv24::ParamData_Untilv24() : thickness(0), slack(10.0f), halfExtents(NiPoint3_ZERO), unknown14(0), unknown18(0), detached(false)
{
}
}
}   // namespace f4m_1400c4ce0

// @f4 0x1400c4d30
// ExtraBendableSplineParams::ParamData::ParamData   extradataobjects.cpp:5605
namespace f4m_1400c4d30 {
extern "C" {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: reasoned name from the default field values.
void* InitializeDefaultParameters(void* parameters)
{
    unsigned char* fields = static_cast<unsigned char*>(parameters);
    *reinterpret_cast<uint32_t*>(fields) = 0;
    *reinterpret_cast<float*>(fields + 4) = 10.0f;
    *reinterpret_cast<float*>(fields + 8) = NiPoint3_ZERO;
    *reinterpret_cast<float*>(fields + 0xc) = DAT_145c08da4;
    *reinterpret_cast<float*>(fields + 0x10) = DAT_145c08da8;
    fields[0x14] = 0;
    return parameters;
}
}   // namespace f4m_1400c4d30

// @f4 0x1400c4d80
// ExtraBendableSplineParams::LoadGame   extradataobjects.cpp:5631
namespace f4m_1400c4d80 {
extern NiPoint3 NiPoint3_ZERO;    // the default spline half extents (a global NiPoint3)

// src: PC_PDB_2019 (class key); only what this function needs
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion() const;                                             // slot 1

    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);       // 0x140d06e20
};

class BGSLoadFormData {
public:
    void* pUnknown;
};

// src: PC_PDB_2019 (class key and bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

// src: RTTI; only what this function needs
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;           // 0x08
    unsigned short usFlags;       // 0x10
    unsigned char ucType;         // 0x12
};

// src: RTTI
class ExtraBendableSplineParams : public BSExtraData {
public:
    // src: PC_PDB_2019 (class key; field names reasoned from the layout)
    struct ParamData {
        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        bool bDetached;           // 0x14
    };

    // The layout saved before version 25.  src: PC_PDB_2019 (class key; inline here, kept copy 0x1400c4ce0)
    struct ParamData_Untilv24 {
        ParamData_Untilv24() : fThickness(0.0f), fDPI(10.0f), kHalfExtents(NiPoint3_ZERO), fUnused14(0.0f), fUnused18(0.0f), bDetached(false) {}

        float fThickness;         // 0x00
        float fDPI;               // 0x04
        NiPoint3 kHalfExtents;    // 0x08
        float fUnused14;          // 0x14
        float fUnused18;          // 0x18
        bool bDetached;           // 0x1c
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ParamData Data;               // 0x18
};

// src: PC_PDB_2019 0x1400c4d80
void ExtraBendableSplineParams::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 25) {
        apLoadGameBuffer->LoadDataEndian(&Data, sizeof(ParamData), 1);
    } else if (apLoadGameBuffer->GetVersion() < 13) {
        apLoadGameBuffer->LoadDataEndian(&Data, offsetof(ParamData, bDetached), 1);
        Data.bDetached = false;
    } else {
        ParamData_Untilv24 oldData;
        apLoadGameBuffer->LoadDataEndian(&oldData, sizeof(ParamData_Untilv24), 1);
        memcpy_s(&Data, offsetof(ParamData, bDetached), &oldData, offsetof(ParamData, bDetached));
        Data.bDetached = oldData.bDetached;
    }
}
}   // namespace f4m_1400c4d80

// @f4 0x1400c4e80
// ExtraBendableSplineParams::SaveGame   extradataobjects.cpp:5655
namespace f4m_1400c4e80 {
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* stream, void* data, uint32_t size,
                             uint32_t count, uint32_t flags);

// src: reasoned name from the 24-byte field passed to the stream helper.
void SerializePayload(void* object, void* stream)
{
    BGSSaveGameBuffer_SaveDataEndian(stream, static_cast<uint8_t*>(object) + 0x18, 24, 1, 0);
}
}   // namespace f4m_1400c4e80

// @f4 0x1400c5120
// ExtraKeywords::RemoveOverride   extradataobjects.cpp:5712
namespace f4m_1400c5120 {
// src: PC_PDB_2019 0x1400c5120

class BGSKeyword;

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

struct LockRef {
    BSReadWriteLock* p;
};

extern "C" {
    int KeywordComparator_f(BGSKeyword const*, void const*);
}

struct KeywordOverride {
    BGSKeyword const* keyword;
    bool enabled;
};

struct KeywordOverrides {
    void* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

class ExtraKeywords {
    char base[24];
    KeywordOverrides Overrides;
    BSReadWriteLock KeywordLock;
public:
    void RemoveOverride(BGSKeyword const& arKeyword);
};

void ExtraKeywords::RemoveOverride(BGSKeyword const& arKeyword)
{
    LockRef lock = { &KeywordLock };
    lock.p->LockForWrite();
    unsigned int size = Overrides.size;
    int result = -1;
    bool found = false;
    if (size == 0) {
        result = 0;
    } else {
        int lower = 0;
        int upper = (int)size - 1;
        while (lower <= upper && result == -1) {
            unsigned int middle = ((upper - lower) >> 1) + lower;
            KeywordOverride const* item = (KeywordOverride const*)Overrides.data + middle;
            int comparison = KeywordComparator_f(&arKeyword, item);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                result = middle;
                found = true;
            }
        }
        if (result == -1)
            result = lower;
    }
    unsigned int index = found ? (unsigned int)result : (unsigned int)-1;
    if (index != (unsigned int)-1) {
        if (Overrides.size == 1) {
            if (Overrides.data)
                Overrides.size = 0;
        } else {
            unsigned int count = Overrides.size - index - 1;
            BSTArrayBase* array = (BSTArrayBase*)&Overrides.size;
            array->MoveItems(Overrides.data, index, index + 1, count, 0x10);
            --Overrides.size;
        }
    }
    if (lock.p)
        lock.p->UnlockWrite();
}
}   // namespace f4m_1400c5120

// @f4 0x1400c5500
// ExtraKeywords::Copy   extradataobjects.cpp:5827
namespace f4m_1400c5500 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1400c5500
{
    explicit BSAutoWriteLock_1400c5500(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForWrite(); }
    ~BSAutoWriteLock_1400c5500() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Data_1400c5500
{
    char data[8];
};

void BSTArray_CopyTo(Data_1400c5500* dest, Data_1400c5500* source) throw();

struct Owner_1400c5500
{
    char pad00[0x18];
    Data_1400c5500 data;            // 0x18
    char pad20[0x30 - 0x20];
    BSReadWriteLock lock;           // 0x30

    void ExtraKeywords_Copy(Owner_1400c5500* other);
};

void Owner_1400c5500::ExtraKeywords_Copy(Owner_1400c5500* other)
{
    BSAutoWriteLock_1400c5500 guard(&lock);
    BSTArray_CopyTo(&other->data, &data);
}
}   // namespace f4m_1400c5500

// @f4 0x1400c5b50
// ExtraKeywords::CompareImpl   extradataobjects.cpp:5836
namespace f4m_1400c5b50 {
struct DataLock;
void BSReadWriteLock_LockForRead(DataLock* lock) throw();
void BSReadWriteLock_UnlockRead(DataLock* lock) throw();

// The lock that guards the extra data's contents.
struct DataLock {
    uint64_t state;
};

// Holds a lock for as long as it lives.
struct LockGuard {
    LockGuard(DataLock* lock) throw() : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    DataLock* lock;
};

// One keyword with a flag.
struct KeywordEntry {
    bool operator==(const KeywordEntry& other) const throw() { return keyword == other.keyword && flag == other.flag; }

    void* keyword;
    uint8_t flag;
};

struct KeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    const KeywordEntry& operator[](uint32_t index) const throw() { return static_cast<KeywordEntry*>(data)[index]; }

    bool operator==(const KeywordArray& other) const throw()
    {
        bool equal = false;
        if (other.size == size) {
            equal = true;
            for (uint32_t i = 0; i < size && equal; ++i) {
                equal = (*this)[i] == other[i];
            }
        }
        return equal;
    }
};

// src: RTTI
class ExtraKeywords {
public:
    bool ExtraKeywords_CompareImpl(const ExtraKeywords* other) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    KeywordArray keywords;
    DataLock lock;
};

// Whether the two sets of keywords differ.
bool ExtraKeywords::ExtraKeywords_CompareImpl(const ExtraKeywords* other) throw()
{
    LockGuard guard(&lock);
    return !(keywords == other->keywords);
}
}   // namespace f4m_1400c5b50

// @f4 0x1400c5bf0
// ExtraInstanceData::ExtraInstanceData   extradataobjects.cpp:5856
namespace f4m_1400c5bf0 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInstanceData : BSExtraData { void* m18; W<void*> m20; ExtraInstanceData(); virtual ~ExtraInstanceData(); };
ExtraInstanceData::ExtraInstanceData() : BSExtraData(0xba), m18(0), m20(0) {}
}   // namespace f4m_1400c5bf0

// @f4 0x1400c5c20
// ExtraInstanceData::ExtraInstanceData   extradataobjects.cpp:5864
namespace f4m_1400c5c20 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c53c10[];

uint64_t ExtraInstanceData_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0xba;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53c10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace f4m_1400c5c20

// @f4 0x1400c5c60
// ExtraInstanceData::Copy   extradataobjects.cpp:5868
namespace f4m_1400c5c60 {
// src: reasoned name
void AssignReferenceCountedMember(void* destination, const void* source)
{
    uint64_t* dest = static_cast<uint64_t*>(destination);
    const uint64_t* src = static_cast<const uint64_t*>(source);

    dest[3] = src[3];
    uint64_t incoming = src[4];
    uint64_t outgoing = dest[4];

    if (incoming != outgoing) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(incoming + 8));

        dest[4] = incoming;

        if (outgoing && _InterlockedDecrement(reinterpret_cast<long*>(outgoing + 8)) == 0) {
            typedef void (*DeletingDestructor)(void*, unsigned int);
            void* object = reinterpret_cast<void*>(outgoing);
            DeletingDestructor* vtable = *static_cast<DeletingDestructor**>(object);
            vtable[0](object, 1);
        }
    }
}
}   // namespace f4m_1400c5c60

// @f4 0x1400c5cb0
// ExtraMaterialSwap::CompareImpl   extradataobjects.cpp:5847
namespace f4m_1400c5cb0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();
private:
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSGodRays;

class ExtraCellGodRays : public BSExtraData
{
public:
    bool ExtraMaterialSwap_CompareImpl(const BSExtraData& other) const;
private:
    BGSGodRays* godRays;
};

bool ExtraCellGodRays::ExtraMaterialSwap_CompareImpl(const BSExtraData& other) const
{
    return static_cast<const ExtraCellGodRays&>(other).godRays != godRays;
}
}   // namespace f4m_1400c5cb0

// @f4 0x1400c5cd0
// ExtraPowerArmor::ExtraPowerArmor   extradataobjects.cpp:5253
namespace f4m_1400c5cd0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_hNull) {}

    uint32_t handle;
};

// The power armor frame a reference belongs to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraPowerArmor : public BSExtraData {
public:
    ExtraPowerArmor();
    ~ExtraPowerArmor();

    ObjectRefHandle frame;
    int32_t index;
    void* data;
    bool loaded;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ExtraPowerArmor::ExtraPowerArmor() : BSExtraData(0xbb), index(-1), data(0), loaded(false), enabled(true)
{
}
}   // namespace f4m_1400c5cd0

// @f4 0x1400c5dc0
// ExtraPowerArmor::LoadGame   extradataobjects.cpp:5269
namespace f4m_1400c5dc0 {
struct Actor;
struct SavedFormState
{
    uint32_t formId;
};

struct SaveReader
{
    virtual void Close();
    virtual uint8_t GetVersion();

    const void* data;
    uint64_t unknown10;
    uint64_t unknown18;
    uint32_t formatFlags;
    uint32_t position;
    SavedFormState formState;
};

struct ReferenceState
{
    void* virtualFunctions;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t referenceHandle;
    uint64_t unknown20;
    uint8_t mode;
    bool loaded;
};

Actor* BGSLoadFormData_GetActor(SavedFormState* state);
bool BGSLoadGameBuffer_LoadFormID_2(SaveReader* reader, uint32_t* handle);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t length, uint32_t count);
void PowerArmor_LoadGame(Actor* actor);

void ExtraPowerArmor_LoadGame(ReferenceState* state, SaveReader* reader)
{
    Actor* actor = BGSLoadFormData_GetActor(&reader->formState);
    BGSLoadGameBuffer_LoadFormID_2(reader, &state->referenceHandle);
    BGSLoadGameBuffer_LoadDataEndian(reader, &state->mode, 1, 1);
    if (reader->GetVersion() >= 0x10 && reader->GetVersion() < 0x3d)
    {
        uint8_t legacyMode;
        BGSLoadGameBuffer_LoadDataEndian(reader, &legacyMode, 1, 1);
    }
    state->loaded = true;
    if (actor && state->mode == 2)
    {
        PowerArmor_LoadGame(actor);
    }
}
}   // namespace f4m_1400c5dc0

// @f4 0x1400c5e70
// ExtraPowerArmor::FinishLoadGame   extradataobjects.cpp:5295
namespace f4m_1400c5e70 {
// Does nothing (an empty override or callback).
void ExtraPowerArmor_FinishLoadGame()
{
}
}   // namespace f4m_1400c5e70

// @f4 0x1400c5e80
// ExtraPowerArmorPreload::ExtraPowerArmorPreload   extradataobjects.cpp:5301
namespace f4m_1400c5e80 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPowerArmorPreload : BSExtraData { void* m18; W<unsigned char> m20; ExtraPowerArmorPreload(); virtual ~ExtraPowerArmorPreload(); };
ExtraPowerArmorPreload::ExtraPowerArmorPreload() : BSExtraData(0xcd), m18(0), m20(0) {}
}   // namespace f4m_1400c5e80

// @f4 0x1400c5eb0
// ExtraPowerArmorPreload::~ExtraPowerArmorPreload   extradataobjects.cpp:5306
namespace f4m_1400c5eb0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface1400c5eb0_4f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1400c5eb0_36 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c53c50[];
extern unsigned char DAT_142c4bdf0[];

void ExtraPowerArmorPreload_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53c50);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface1400c5eb0_36*>(value231)->Invoke(1);
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value561 == 0)) {
        const uint32_t atomicValue651 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value561)->value));
        if (!(atomicValue651 != 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value561);
            reinterpret_cast<DispatchInterface1400c5eb0_4f*>(value561)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4bdf0);
}
}   // namespace f4m_1400c5eb0

// @f4 0x1400c5f20
// ExtraInputEnableLayer::ExtraInputEnableLayer   extradataobjects.cpp:5874
namespace f4m_1400c5f20 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraInputEnableLayer : BSExtraData { W<void*> m18; ExtraInputEnableLayer(); virtual ~ExtraInputEnableLayer(); };
ExtraInputEnableLayer::ExtraInputEnableLayer() : BSExtraData(0xbd), m18(0) {}
}   // namespace f4m_1400c5f20

// @f4 0x1400c5f50
// ExtraInputEnableLayer::SaveGame   extradataobjects.cpp:5881
namespace f4m_1400c5f50 {
// src: PC_PDB_2019 0x1400c5f50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and static names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (members, QLayerID, the static uiInvalidLayerIDC; its value from the game's code)
class BSInputEnableLayer
{
public:
    static const unsigned int uiInvalidLayerIDC = 0xFFFFFFFF;

    unsigned int QLayerID() const { return uiLayerID; }

private:
    unsigned int uiLayerID;
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (member, operator!, operator->)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    bool operator!() const { return pPtr == 0; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x20)
class ExtraInputEnableLayer : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;
};

// Saves the invalid id when the extra data holds no layer, else the layer's id (the game lays the empty case out
// first). The metadata argument is unused by this write and the game's code shows no value for it: written 0.
void ExtraInputEnableLayer::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uilayerID = !pLayer ? BSInputEnableLayer::uiInvalidLayerIDC : pLayer->QLayerID();
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 0);
}
}   // namespace f4m_1400c5f50

// @f4 0x1400c5fb0
// ExtraInputEnableLayer::LoadGame   extradataobjects.cpp:5889
namespace f4m_1400c5fb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_1458d0780;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BGSLoadGameBuffer_LoadDataEndian(void* source, int* out, int unused, int size);
void BSInputEnableManager_GetLayerFromIDAlways(void* manager, int id, void** slot);
int BSInputEnableLayer_DecRef(void* block);

struct Holder_1400c5fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void ExtraInputEnableLayer_LoadGame(Holder_1400c5fb0* holder, void* source)
{
    int id = -1;
    BGSLoadGameBuffer_LoadDataEndian(source, &id, 4, 4);

    if (id != -1) {
        BSInputEnableManager_GetLayerFromIDAlways(DAT_1458d0780, id, &holder->unk18);
        return;
    }

    void* block = holder->unk18;
    if (block) {
        holder->unk18 = 0;
        if (!BSInputEnableLayer_DecRef(block)) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
        }
    }
}
}   // namespace f4m_1400c5fb0

// @f4 0x1400c6060
// ExtraInputEnableLayer::CompareImpl   extradataobjects.cpp:5903
namespace f4m_1400c6060 {
// name: vtable ExtraInputEnableLayer slot 1 (BSExtraData compare)

struct TESFormComponent {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* form;
};

// src: reasoned name (compares the form IDs of two components; true when either is missing or they differ)
bool ExtraInputEnableLayer_IsNotEqual(TESFormComponent* lhs, TESFormComponent* rhs)
{
    void* lhsForm = lhs->form;
    if (lhsForm) {
        void* rhsForm = rhs->form;
        if (rhsForm) {
            if (*(uint32_t*)lhsForm == *(uint32_t*)rhsForm)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400c6060

// @f4 0x1400c6090
// ExtraDirectAtTarget::ExtraDirectAtTarget   extradataobjects.cpp:5909
namespace f4m_1400c6090 {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraDirectAtTarget : BSExtraData { W<unsigned int> m18; ExtraDirectAtTarget(); virtual ~ExtraDirectAtTarget(); };
ExtraDirectAtTarget::ExtraDirectAtTarget() : BSExtraData(0xc3), m18(0) {}
}   // namespace f4m_1400c6090

// @f4 0x1400c6130
// ExtraDirectAtTarget::LoadGame   extradataobjects.cpp:5923
namespace f4m_1400c6130 {
struct Obj {
    char m_pad_0[0x18];
    char m_arr[1];
};

extern "C" void BGSLoadGameBuffer_LoadFormID_2(unsigned __int64, void*);
void ExtraDirectAtTarget_LoadGame(Obj* self, unsigned __int64 a) { BGSLoadGameBuffer_LoadFormID_2(a, self->m_arr); }
}   // namespace f4m_1400c6130

// @f4 0x1400c6150
// ExtraProjectedDecalData::CompareImpl   extradataobjects.cpp:5932
namespace f4m_1400c6150 {
// src: PC_PDB_2019 0x1400c6150
class BSExtraData
{
public:
	virtual ~BSExtraData();
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	BSExtraData* pNext;
	unsigned short usFlags;
	unsigned char cEtype;
};

class ExtraProjectedDecalData : public BSExtraData
{
public:
	struct ProjectedDecalData
	{
		void* pDecal;

	};
	virtual bool CompareImpl(const BSExtraData& arCompare) const;
	ProjectedDecalData Data;
};

bool ExtraProjectedDecalData::CompareImpl(const BSExtraData& arCompare) const
{
	return memcmp(&Data, &static_cast<const ExtraProjectedDecalData&>(arCompare).Data, sizeof(Data)) != 0;
}
}   // namespace f4m_1400c6150

// @f4 0x1400c61a0
// ExtraSoundOutputOverride::CompareImpl   extradataobjects.cpp:5953
namespace f4m_1400c61a0 {
struct Value
{
    char reserved1[24];
    uint64_t component1;
};

bool ExtraSoundOutputOverride_CompareImpl(const Value& left, const Value& right)
{
    return left.component1 != right.component1;
}
}   // namespace f4m_1400c61a0

// @f4 0x1400c61c0
// ExtraRadioReceiver::SaveGame   extradataobjects.cpp:5964
namespace f4m_1400c61c0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t size);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* buffer, uint32_t value, uint32_t unused);

// The byte buffer being written.  src: reasoned name
struct Writer
{
    uint8_t m_auGap00[8];
    uint8_t* m_pData;      // 0x08
    uint32_t m_uCapacity;  // 0x10
    uint32_t m_uSize;      // 0x14
};

// The object referenced by the payload.  src: reasoned name
struct PayloadReference
{
    uint8_t m_auGap00[0x14];
    uint32_t m_uField14;  // 0x14
};

// The value source.  src: reasoned name
struct Payload
{
    uint8_t m_auGap00[0x18];
    PayloadReference* m_pField18;  // 0x18
    float m_fField20;              // 0x20
    float m_fField24;              // 0x24
    uint8_t m_bField28;            // 0x28
};

// Appends one value to the buffer.  src: reasoned name
template <class T>
static inline void WriteValue(Writer* writer, T value)
{
    uint32_t offset = writer->m_uSize;
    uint32_t next = offset + sizeof(T);

    if (next > writer->m_uCapacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, next);

    *(T*)(writer->m_pData + writer->m_uSize) = value;
    writer->m_uSize = next;
}

// src: reasoned name — serialises the payload.
void ExtraRadioReceiver_SaveGame(Payload* self, Writer* writer)
{
    WriteValue(writer, self->m_fField20);
    WriteValue(writer, self->m_fField24);
    WriteValue(writer, self->m_bField28);

    uint32_t value = self->m_pField18 ? self->m_pField18->m_uField14 : 0;
    BGSSaveGameBuffer_SaveFormID(writer, value, 0);
}
}   // namespace f4m_1400c61c0

// @f4 0x1400c6290
// ExtraRadioReceiver::LoadGame   extradataobjects.cpp:5974
namespace f4m_1400c6290 {
class BGSSoundOutput : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Read buffer: data pointer at +0x08, read offset at +0x24.
struct SaveLoadBuffer
{
    void BGSLoadGameBuffer_LoadDataEndian(void* destination, uint32_t size, uint32_t elementSize);
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);
};

struct SoundOutputState
{
    void* unk00;
    void* unk08;
    void* unk10;
    BGSSoundOutput* output;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;

    void ExtraRadioReceiver_LoadGame(SaveLoadBuffer* buffer);
};

// Reads two dwords and a byte, then the output form id, resolved to a BGSSoundOutput.
void SoundOutputState::ExtraRadioReceiver_LoadGame(SaveLoadBuffer* buffer)
{
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk20, 4, 4);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk24, 4, 4);
    buffer->BGSLoadGameBuffer_LoadDataEndian(&unk28, 1, 1);
    uint32_t formID = 0;
    buffer->BGSLoadGameBuffer_LoadFormID(formID);
    output = dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace f4m_1400c6290

// @f4 0x1400c6490
// ExtraRadioRepeater::LoadGame   extradataobjects.cpp:6004
namespace f4m_1400c6490 {
struct SaveReader;

struct SavedReferenceState
{
    const void* vtable;
    uint64_t state08;
    uint64_t state10;
    uint32_t referenceHandle;
    uint32_t referenceState1C;
    uint32_t referenceState20;
    uint8_t referenceFlags;
};

bool BGSLoadGameBuffer_LoadFormID_2(SaveReader* reader, uint32_t* handle);
void BGSLoadGameBuffer_LoadDataEndian(SaveReader* reader, void* destination, uint32_t size, uint32_t capacity);

template <class Value>
inline void ReadSavedValue(SaveReader* reader, Value& value)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &value, sizeof(value), sizeof(value));
}

void ExtraRadioRepeater_LoadGame(SavedReferenceState* state, SaveReader* reader)
{
    BGSLoadGameBuffer_LoadFormID_2(reader, &state->referenceHandle);
    ReadSavedValue(reader, state->referenceState1C);
    ReadSavedValue(reader, state->referenceState20);
    ReadSavedValue(reader, state->referenceFlags);
}
}   // namespace f4m_1400c6490

// @f4 0x1400c6500
// ExtraRadioRepeater::FinishLoadGame   extradataobjects.cpp:6026
namespace f4m_1400c6500 {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    TESObjectREFR *m_pObject;
};

extern "C" void __fastcall BSPointerHandleManagerInterface_GetSmartPointer_2(void *a_handle, BSPointerHandleSmartPointer *a_out);
extern "C" void __fastcall RadioManager_RegisterRadioTransmitter(TESObjectREFR *a_ref, int a_unknown, TESObjectREFR *a_source);

struct BSHandleRefObject // src: PDB 1.10.155
{
    void *__vftable;
    volatile long m_uiRefCount;
};

struct ExtraRadioRepeater // src: PDB 1.10.155
{
    char pad[0x18];
    BSPointerHandle TransmitterToRepeat;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    void *__vftable;
    unsigned int m_uiRefCount;
    char pad[0x10];
    BSHandleRefObject BSHandleRefObject;
};

void __fastcall ExtraRadioRepeater_FinishLoadGame(ExtraRadioRepeater *a_this, TESObjectREFR *arRef) // src: PDB 1.10.155 ExtraRadioRepeater::FinishLoadGame
{
    BSPointerHandleSmartPointer spsourceRef;
    spsourceRef.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&a_this->TransmitterToRepeat, &spsourceRef);
    TESObjectREFR *sourceRef = spsourceRef.m_pObject;
    if (sourceRef != nullptr)
    {
        RadioManager_RegisterRadioTransmitter(arRef, 0, sourceRef);
        BSHandleRefObject *pHandleRef = &sourceRef->BSHandleRefObject;
        long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
        if ((newRefCount & 0x3FF) == 0)
        {
            ((void (__fastcall *)(BSHandleRefObject *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
        }
    }
}
}   // namespace f4m_1400c6500

// @f4 0x1400c65b0
// ExtraAnimSounds::SaveGame   extradataobjects.cpp:6037
namespace f4m_1400c65b0 {
extern "C" {
void BGSSaveGameBuffer_SaveVariableSizedValue(void* output, uint32_t count);
void BSTScatterTableBase_ForEachImpl(void* range, void*** outputRef);
}

// src: reasoned name
void CollectRangeEntries(void* self, void* output)
{
    uint8_t* range = static_cast<uint8_t*>(self) + 0x20;
    BGSSaveGameBuffer_SaveVariableSizedValue(output, *reinterpret_cast<uint32_t*>(range + 4)
                       - *reinterpret_cast<uint32_t*>(range + 8));
    void** outputRef = &output;
    BSTScatterTableBase_ForEachImpl(range, &outputRef);
}
}   // namespace f4m_1400c65b0

// @f4 0x1400c6600
// ExtraAnimSounds::LoadGame   extradataobjects.cpp:6048
namespace f4m_1400c6600 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (constructors and destructor as placeholders: the function has no handler)
class BSFixedString
{
public:
    void BSFixedString_ctor_2();                               // BSFixedString::BSFixedString()
    void BSFixedString_ctor_3(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)
    void BSFixedString_dtor();                               // BSFixedString::~BSFixedString()

    const char* m_data;         // 00
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    void BGSLoadGameBuffer_LoadStringA(BSFixedString& arString);     // loads a string
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;         // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; released explicitly here)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(T* apPointer)
    {
        T* pold = m_pointer;
        if (pold != apPointer) {
            if (apPointer)
                _InterlockedIncrement(&apPointer->m_refCount);
            m_pointer = apPointer;
            if (pold && _InterlockedDecrement(&pold->m_refCount) == 0)
                delete pold;
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        T* ppointer = m_pointer;
        if (ppointer && _InterlockedDecrement(&ppointer->m_refCount) == 0)
            delete ppointer;
    }

    T* operator->() const { return m_pointer; }

    T* m_pointer;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy)
    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& arKey, const Value& arValue)
    {
        apEntry->key.BSFixedString_ctor_3(arKey);
        apEntry->value.m_pointer = arValue.m_pointer;
        if (arValue.m_pointer)
            _InterlockedIncrement(&arValue.m_pointer->m_refCount);
        apEntry->next = apNext;
    }

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key.m_data == arKey.m_data) {
                iter->value = arValue.m_pointer;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            ConstructEntry(free, entry->next, arKey, arValue);
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            ConstructEntry(entry, this->m_sentinel, arKey, arValue);
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

// src: PC_PDB_2019
class ExtraAnimSounds : public BSExtraData
{
public:
    // src: PC_PDB_2019
    class SoundData
    {
    public:
        // The inline constructor, on allocated memory.  src: reasoned name
        SoundData* Construct()
        {
            m_refCount = 0;
            sSound.BSFixedString_ctor_2();
            fValue = 0;
            return this;
        }

        ~SoundData() { sSound.BSFixedString_dtor(); }

        static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

        volatile long m_refCount;   // 00
        BSFixedString sSound;       // 08
        uint32_t fValue;            // 10
    };

    typedef BSTSmartPointer<SoundData, BSTSmartPointerIntrusiveRefCount> SoundDataPointer;
    typedef BSTScatterTableTraits<BSFixedString, SoundDataPointer, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, SoundDataPointer,
                                                                                    BSTScatterTableDefaultKVStorage> >,
                                  8>
        SoundTraits;
    typedef BSTScatterTable<SoundTraits> SoundTable;

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BSTSmartPointer<SoundData>, BSTDefaultScatterTable>)
    struct SoundMap
    {
        uint8_t pad00[0x08];
        SoundTable m_table;         // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    SoundMap SoundsMap;             // 18
};

// src: PC_PDB_2019 0x1400c6600
void ExtraAnimSounds::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        BSFixedString soundKey;
        soundKey.BSFixedString_ctor_2();
        SoundDataPointer spdata;
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(soundKey);
        void* pmemory = GetMemoryManager().Allocate(sizeof(SoundData), 0, false);
        spdata = pmemory ? static_cast<SoundData*>(pmemory)->Construct() : 0;
        apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA(spdata->sSound);
        apLoadGameBuffer->LoadDataEndian(&spdata->fValue, sizeof(spdata->fValue), sizeof(spdata->fValue));
        SoundsMap.m_table.SetAt(soundKey, spdata);
        spdata.Release();
        soundKey.BSFixedString_dtor();
    }
}
}   // namespace f4m_1400c6600

// @f4 0x1400c67e0
// ExtraAnimSounds::CompareImpl   extradataobjects.cpp:6061
namespace f4m_1400c67e0 {
// src: PC_PDB_2019 0x1400c67e0

class BSExtraData {
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
    BSExtraData* pNext;        // 0x08
    uint16_t usFlags;          // 0x10
    uint8_t cEtype;            // 0x12
};

// One bucket of the sound map's scatter table: the key, its value and the link to the next bucket of the chain.
// A bucket is free while the link is null.
struct AnimSoundEntry {
    void* pKey;                 // 0x00
    void* pValue;               // 0x08
    AnimSoundEntry* pNext;      // 0x10
};

// The sound map: a scatter table of sound entries, indexed by (capacity - 1) & crc.
struct AnimSoundMap {
    uint64_t unk00;             // 0x00
    uint32_t unk08;             // 0x08
    uint32_t uiCapacity;        // 0x0c  total buckets
    uint32_t uiFreeCount;       // 0x10  free buckets
    uint32_t unk14;             // 0x14
    void* pSentinel;            // 0x18  end of every bucket chain
    void* unk20;                // 0x20
    AnimSoundEntry* pArray;     // 0x28

    uint32_t GetSize() const { return uiCapacity - uiFreeCount; }

    // Walks the buckets in order, over the free ones.
    class iterator {
    public:
        iterator() : pCurrent(0), pEnd(0) {}
        iterator(AnimSoundEntry* apCurrent, AnimSoundEntry* apEnd) : pCurrent(apCurrent), pEnd(apEnd) {}
        AnimSoundEntry* operator->() const { return pCurrent; }
        AnimSoundEntry& operator*() const { return *pCurrent; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
        AnimSoundEntry* pCurrent;
        AnimSoundEntry* pEnd;
    };

    // The first bucket that holds a sound, or the end of the table when every bucket is free. The array is tested
    // again here so that a table without a block walks nowhere rather than reading through a stale end.
    iterator begin() const
    {
        AnimSoundEntry* p = 0;
        AnimSoundEntry* e = 0;
        if (pArray) {
            e = pArray + uiCapacity;
            p = pArray;
            while (pArray && p < e && !p->pNext)
                ++p;
        }
        return iterator(p, e);
    }

    // One past the last bucket.
    iterator end() const
    {
        AnimSoundEntry* e = pArray ? pArray + uiCapacity : 0;
        return iterator(e, e);
    }
};

class ExtraAnimSounds : public BSExtraData {
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
public:
    AnimSoundMap SoundsMap;     // 0x18
};

// Looks one of this side's sounds up on the other side and records whether the two differ.
extern int lambda_59bfd909_op_call(void* apContext, const AnimSoundEntry* apEntry, const void* apValue);

struct AnimSoundCompareContext {
    bool* pbDifferent;                  // 0x00
    const ExtraAnimSounds** ppCompare;  // 0x08
};

// True when the two components hold different sounds: a different number of them, or any sound whose data differs.
bool ExtraAnimSounds::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraAnimSounds* pcomp = (const ExtraAnimSounds*)&arCompare;
    bool bdifferent = SoundsMap.GetSize() != pcomp->SoundsMap.GetSize();
    if (!bdifferent) {
        AnimSoundCompareContext context = { &bdifferent, &pcomp };
        AnimSoundMap::iterator it = SoundsMap.begin();
        AnimSoundMap::iterator end = SoundsMap.end();
        int bsame = 1;
        while (it != end && bsame == 1) {
            bsame = lambda_59bfd909_op_call(&context, &*it, &it->pValue);
            ++it;
        }
    }
    return bdifferent;
}
}   // namespace f4m_1400c67e0

// @f4 0x1400c68e0
// ExtraRefWeaponSounds::ExtraRefWeaponSounds   extradataobjects.cpp:6082
namespace f4m_1400c68e0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// A playing sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class BGSSoundKeywordMapping;

// The weapon sounds a reference plays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraRefWeaponSounds : public BSExtraData {
public:
    ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping);
    ~ExtraRefWeaponSounds();

    BGSSoundKeywordMapping* mapping;
    BSSoundHandle sound;
    BSSoundHandle tailSound;
};

// src: modding community (Buffout 4 PDB)
ExtraRefWeaponSounds::ExtraRefWeaponSounds(BGSSoundKeywordMapping& mapping) : BSExtraData(0xd2), mapping(&mapping)
{
}
}   // namespace f4m_1400c68e0

// @f4 0x1400c6920
// ExtraRefWeaponSounds::~ExtraRefWeaponSounds   extradataobjects.cpp:6086
namespace f4m_1400c6920 {
// Object whose vtable is installed here (src: RTTI BSExtraData).
struct BSExtraData {
    const void* const* vtable;
};

// vtable of BSExtraData (src: RTTI .?AVBSExtraData@@)
extern const void* const DAT_142c4bdf0[];

// src: RTTI (constructor of BSExtraData with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSExtraData_1400c6920(BSExtraData* object)
{
    object->vtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400c6920

// @f4 0x1400c6940
// ExtraActorValueStorage::SaveGame   extradataobjects.cpp:6108
namespace f4m_1400c6940 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void ActorValueStorage_SaveGame(void*);

void ExtraActorValueStorage_SaveGame(Object* apArg1)
{
    ActorValueStorage_SaveGame(&apArg1->m18);
}
}   // namespace f4m_1400c6940

// @f4 0x1400c6950
// ExtraActorValueStorage::LoadGame   extradataobjects.cpp:6115
namespace f4m_1400c6950 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void ActorValueStorage_LoadGame(void*);

void ExtraActorValueStorage_LoadGame(Object* apArg1)
{
    ActorValueStorage_LoadGame(&apArg1->m18);
}
}   // namespace f4m_1400c6950

// @f4 0x1400c6960
// ExtraActorValueStorage::Revert   extradataobjects.cpp:6131
namespace f4m_1400c6960 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void ActorValueStorage_Revert(void*);

void ExtraActorValueStorage_Revert(Object* apArg1)
{
    ActorValueStorage_Revert(&apArg1->m18);
}
}   // namespace f4m_1400c6960

// @f4 0x1400c6970
// ExtraActorValueStorage::CompareImpl   extradataobjects.cpp:6123
namespace f4m_1400c6970 {
// src: reasoned name

void* ActorValueStorage_Compare(void*, void*);

void* ExtraActorValueStorage_CompareImpl(char* rcx, char* rdx)
{
    return ActorValueStorage_Compare(rcx + 24, rdx + 24);
}
}   // namespace f4m_1400c6970

// @f4 0x1400c6990
// BreakableFXManager::InitSDM   extradataobjects.cpp:6481
namespace f4m_1400c6990 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESForm;

// src: reasoned (the data handler: the forms the breakable effects are built from at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<TESForm*> kForms;   // 0x9f8
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

namespace BreakableFXManager
{
    // Registers the breakable effects of each form.
    struct FormVisitor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (!apForm)
                return BSContainer::Continue;
            return lambda_41d616da_op_call(apForm);
        }

        BSContainer::ForEachResult lambda_41d616da_op_call(TESForm* apForm) throw();   // registers one form
    };

    void InitSDM();
}

// Builds the breakable effect data from the loaded forms.
// src: PC_PDB_2019 0x1400c6990
void BreakableFXManager::InitSDM()
{
    ScopedMemoryContext kContext(0x5c);
    FormVisitor kVisitor;
    DAT_1458cf080->kForms.ForEach(kVisitor);
}
}   // namespace f4m_1400c6990

// @f4 0x1400c6a30
// BreakableFXManager::KillSDM   extradataobjects.cpp:6546
namespace f4m_1400c6a30 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: PC_PDB_2019 0x141b0f450
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);

public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);
};

// src: PC_PDB_2019 0x1401cc960
class BSMagicShaderParticles {
public:
    void Remove();
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::GetSingleton()->Deallocate(memory, false);
    }
};

// src: reasoned from the active effects array element layout
struct ActiveBreakableEffect {
    BSMagicShaderParticles* particles;
    void* source;
    void* target;
    float startTime;
    float stopTime;
    float expireTime;
    unsigned flags;
};

// src: reasoned from the heap allocator and element count
struct ActiveBreakableEffects : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern ActiveBreakableEffects BreakableFXManager_ActiveBreakableFXA;

// src: PC_PDB_2019 0x1400dab80
class BGSMaterialType;
template <class T, unsigned Capacity>
class BSTSmallArray;

typedef BSTSmallArray<BSMagicShaderParticles*, 5> CachedParticles;

// src: reasoned from the key, value, and chain link
struct MaterialParticleEntry {
    const BGSMaterialType* material;
    CachedParticles* particles;
    MaterialParticleEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(const BGSMaterialType* const& material, CachedParticles* const& particles);

// src: reasoned from the material-to-particle scatter table
struct MaterialParticleCache {
    unsigned allocatorFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned freeOffset;
    MaterialParticleEntry* sentinel;
    unsigned allocatorSize;
    MaterialParticleEntry* entries;

    void Clear()
    {
        if (entries) {
            MaterialParticleEntry* entry = entries;
            unsigned remaining = capacity;
            if (remaining != 0) {
                do {
                    --remaining;
                    if (entry->next) {
                        BSTScatterTableKernel_NoOpFunctor(entry->material, entry->particles);
                        entry->next = nullptr;
                    }
                    ++entry;
                } while (remaining);
                freeCount = capacity;
                freeOffset = capacity;
            } else {
                freeCount = capacity;
                freeOffset = capacity;
            }
        } else {
            capacity = 0;
            freeCount = 0;
            freeOffset = 0;
        }
    }
};

// src: reasoned from visiting the cached particle arrays before clearing the table
struct DestroyCachedParticles {
    void operator()(const BGSMaterialType* const& material, CachedParticles* const& particles) const;
};

void BSTScatterTableBase_ForEachImpl_2(MaterialParticleCache* cache, const DestroyCachedParticles& destroy);
extern MaterialParticleCache DAT_1436d2ee8;

// src: PC_PDB_2019 0x1400c6a30
namespace BreakableFXManager {
    void KillSDM()
    {
        ActiveBreakableEffect* data = static_cast<ActiveBreakableEffect*>(BreakableFXManager_ActiveBreakableFXA.data);
        unsigned count = BreakableFXManager_ActiveBreakableFXA.size;
        ActiveBreakableEffect* first = count == 0 ? nullptr : data;
        ActiveBreakableEffect* last = count == 0 ? nullptr : data + count;
        for (ActiveBreakableEffect* effect = first; effect != last; ++effect) {
            effect->particles->Remove();
            delete effect->particles;
        }
        BreakableFXManager_ActiveBreakableFXA.Clear();

        DestroyCachedParticles destroy;
        BSTScatterTableBase_ForEachImpl_2(&DAT_1436d2ee8, destroy);
        DAT_1436d2ee8.Clear();
    }
}
}   // namespace f4m_1400c6a30

// @f4 0x1400c6ba0
// BreakableFXManager::Update   extradataobjects.cpp:6582
namespace f4m_1400c6ba0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BSMagicShaderParticles {
public:
  void Stop();
  void Remove();
};
struct BreakableEffect {
  BSMagicShaderParticles *particles;
  unsigned __int64 key;
  unsigned __int64 removeTime, stopTime;
  bool stopped;
};
struct EffectIterator {
  BreakableEffect *current;
  explicit EffectIterator(unsigned index);
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  ~EffectIterator() {}
  EffectIterator &operator=(const EffectIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const {
    return current != rhs.current;
  }
};
extern long BreakableFXManager_ActiveFXLock;
struct EffectArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BreakableEffect *data() const {
    return static_cast<BreakableEffect *>(allocator.data);
  }
};
extern EffectArray BreakableFXManager_ActiveBreakableFXA;
extern unsigned __int64 DAT_145b5b6d8;
extern unsigned DAT_1436d2eec;
struct EffectBucket {
  unsigned __int64 key;
  void *effects;
  EffectBucket *next;
};
extern EffectBucket *DAT_1436d2ef8, *DAT_1436d2f08;
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern unsigned BSTArray_Add_4(void *, BSMagicShaderParticles *const &);
inline EffectIterator::EffectIterator(unsigned index) {
  current = !BreakableFXManager_ActiveBreakableFXA.count.size ? 0 : BreakableFXManager_ActiveBreakableFXA.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct UpdateEffect {
  VisitAction operator()(BreakableEffect &effect, bool &remove) const;
};
inline bool FindEffects(const unsigned __int64 &key, void *&result) {
  unsigned hash;
  BSCRC32_GenerateCRC(hash, key, 0);
  EffectBucket *found = 0;
  if (DAT_1436d2f08) {
    EffectBucket *entry = DAT_1436d2f08 + ((DAT_1436d2eec - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != DAT_1436d2ef8);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
inline VisitAction UpdateEffect::operator()(BreakableEffect &effect,
                                            bool &remove) const {
  if (effect.removeTime <= DAT_145b5b6d8) {
    if (effect.particles) {
      effect.particles->Stop();
      effect.particles->Remove();
    }
    void *effects;
    if (FindEffects(effect.key, effects) && effects)
      BSTArray_Add_4(effects, effect.particles);
    remove = true;
  } else {
    if (!effect.stopped && effect.stopTime <= DAT_145b5b6d8) {
      effect.stopped = true;
      if (effect.particles)
        effect.particles->Stop();
    }
    remove = false;
  }
  return ContinueVisit;
}
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400c6ba0
void Update() {
  if (!BreakableFXManager_ActiveBreakableFXA.count.size)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&BreakableFXManager_ActiveFXLock, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  UpdateEffect visit;
  VisitAction action = ContinueVisit;
  EffectIterator it(0);
  while (it != EffectIterator(BreakableFXManager_ActiveBreakableFXA.count.size) &&
         action == ContinueVisit) {
    BreakableEffect &effect = *it.current;
    bool remove;
    action = visit(effect, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(it.current - BreakableFXManager_ActiveBreakableFXA.data());
      unsigned remaining = BreakableFXManager_ActiveBreakableFXA.count.size - index - 1;
      unsigned moved = remaining < 1 ? remaining : 1;
      BreakableFXManager_ActiveBreakableFXA.count.MoveItems(BreakableFXManager_ActiveBreakableFXA.data(), index,
                                    BreakableFXManager_ActiveBreakableFXA.count.size - moved, moved,
                                    sizeof(effect));
      --BreakableFXManager_ActiveBreakableFXA.count.size;
      it = EffectIterator(index);
    } else {
      ++it.current;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&BreakableFXManager_ActiveFXLock, 0);
}
} // namespace BreakableFXManager
}   // namespace f4m_1400c6ba0

// @f4 0x1400c6f80
// ExtraObjectBreakable::ContainsBreakableData   extradataobjects.cpp:6150
namespace f4m_1400c6f80 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46(void*);
};

extern char DestructionNodeNameSC_f;

bool ExtraObjectBreakable_ContainsBreakableData(I* self)
{
    return self->f46(&DestructionNodeNameSC_f) != nullptr;
}
}   // namespace f4m_1400c6f80

// @f4 0x1400c6fd0
// ExtraObjectBreakable::DamageBodyHealth   extradataobjects.cpp:6219
namespace f4m_1400c6fd0 {
class bhkNPCollisionObject;

struct CollisionObject;
struct CollisionVtbl
{
    void* pad[25];
    bhkNPCollisionObject* (*asNP)(CollisionObject*);
};

struct CollisionObject
{
    CollisionVtbl* vtbl;
};

struct NiAVObject;
struct SceneVtbl
{
    void* pad[46];
    NiAVObject* (*find)(NiAVObject*, const BSFixedString&);
};

struct NiNode
{
    void* pad0[2];
    BSFixedString m_kName;
};

struct NiAVObject
{
    SceneVtbl* vtbl;
    char pad08[0x20];
    NiNode* m_pkParent;
    char pad30[0xd0];
    CollisionObject* m_spCollisionObject;
};

struct TESObjectREFR;
struct RefVtbl
{
    void* pad[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
};

struct TESObjectREFR
{
    RefVtbl* vtbl;
};

class ExtraObjectBreakable
{
    char pad0[0x18];
    float* BodyHealthA_data;
    char pad20[0x08];
    uint32_t BodyHealthA_size;

    void BreakOffBody(bhkNPCollisionObject& body) const;

public:
    bool DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d);
};

struct DamageVisitor
{
    const NiAVObject* arBody3d;
    uint32_t* uicolObjIdx;
    ExtraObjectBreakable* owner;
    float* afDamageAmount;
    bool* bbreak;
};

struct SupportVisitor
{
    ExtraObjectBreakable* owner;
};

extern BSFixedString DestructionNodeNameSC_f;
extern BSFixedString supportNodeName_f;
extern unsigned DAT_1458d0768;
extern void DamageBodyHealth_22_destroy_supportNodeName();

extern "C" void BSFixedString_ctor(BSFixedString*, const char*);
extern "C" void BSVisit_TraverseScenegraphNPCollision(NiAVObject*, DamageVisitor*);
extern "C" void BSVisit_TraverseScenegraphNPCollision_2(NiAVObject*, SupportVisitor*);
extern "C" int atexit(void (*fn)());

// src: PC_PDB_2019 0x1400c6fd0
bool ExtraObjectBreakable::DamageBodyHealth(float afDamageAmount, const TESObjectREFR& arRefr, NiAVObject& arBody3d)
{
    CollisionObject* object = arBody3d.m_spCollisionObject;
    bhkNPCollisionObject* collision;
    if (object)
        collision = object->vtbl->asNP(object);
    else
        collision = nullptr;

    bool bbreak = false;
    NiAVObject* root = arRefr.vtbl->get3D(&arRefr);
    NiAVObject* destruction = root->vtbl->find(root, DestructionNodeNameSC_f);

    if (collision && destruction)
    {
        uint32_t uicolObjIdx = 0;
        DamageVisitor visitor;
        visitor.uicolObjIdx = &uicolObjIdx;
        visitor.afDamageAmount = &afDamageAmount;
        visitor.arBody3d = &arBody3d;
        visitor.bbreak = &bbreak;
        visitor.owner = this;
        BSVisit_TraverseScenegraphNPCollision(destruction, &visitor);

        if (bbreak)
        {
            BreakOffBody(*collision);

            if (!(DAT_1458d0768 & 1))
            {
                DAT_1458d0768 |= 1;
                BSFixedString_ctor(&supportNodeName_f, "DestructionSupportNode");
                atexit(DamageBodyHealth_22_destroy_supportNodeName);
            }

            NiNode* parent = arBody3d.m_pkParent;
            if (parent && parent->m_kName.pData == supportNodeName_f.pData && BodyHealthA_size != 0)
            {
                BodyHealthA_data[0] = 0.0f;
                SupportVisitor supportVisitor;
                supportVisitor.owner = this;
                BSVisit_TraverseScenegraphNPCollision_2(destruction, &supportVisitor);
            }
        }
    }
    return bbreak;
}
}   // namespace f4m_1400c6fd0

// @f4 0x1400c7130
// ExtraObjectBreakable::SaveGame   extradataobjects.cpp:6800
namespace f4m_1400c7130 {
struct SaveBuffer;
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t size);

// A growable byte buffer for save data.
struct SaveBuffer {
    void WriteFloat(float value) {
        uint32_t newSize = size + 4;
        if (newSize > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        }
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

    uint64_t unk00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer* buffer, uint32_t count);

struct FloatArray {
    float* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

struct FloatRecord {
    void ExtraObjectBreakable_SaveGame(SaveBuffer* buffer);

    uint8_t unk00[0x18];
    FloatArray values;
};

// Saves the record's float values with their count.
void FloatRecord::ExtraObjectBreakable_SaveGame(SaveBuffer* buffer) {
    const FloatArray* array = &values;
    uint32_t count = array ? values.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    for (uint32_t i = 0; i < count; ++i) {
        buffer->WriteFloat(array->data[i]);
    }
}
}   // namespace f4m_1400c7130

// @f4 0x1400c71e0
// ExtraObjectBreakable::LoadGame   extradataobjects.cpp:6807
namespace f4m_1400c71e0 {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400c71e0 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A BSTArray<float> on the heap allocator.  src: f4decomp_symbols.json (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    float& operator[](uint32_t auiIndex) { return static_cast<float*>(data)[auiIndex]; }
};

// The health of each part of a breakable object.  src: PC_PDB_2019 ExtraObjectBreakable
class ExtraObjectBreakable : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    FloatArray BodyHealthA;
};

// Reads the health of each body part from a save game.  src: PC_PDB_2019 0x1400c71e0
void ExtraObjectBreakable::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BodyHealthA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&BodyHealthA[i], 4, 4);
    }
}
}   // namespace f4m_1400c71e0

// @f4 0x1400c7260
// ExtraObjectBreakable::FinishLoadGame   extradataobjects.cpp:6848
namespace f4m_1400c7260 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
    virtual void* f129();
    virtual void* f130();
    virtual void* f131();
    virtual void* f132();
    virtual void* f133();
    virtual void* f134();
    virtual void* f135();
    virtual void* f136();
    virtual void* f137();
    virtual void* f138();
    virtual void* f139();
    virtual void* f140();
};
extern void ExtraObjectBreakable_AttachBodiesBasedOnHealth(void*, void*);

void ExtraObjectBreakable_FinishLoadGame(void* self, I* p)
{
    void* q = p->f140();
    if (q)
        ExtraObjectBreakable_AttachBodiesBasedOnHealth(self, q);
}
}   // namespace f4m_1400c7260

// @f4 0x1400c72a0
// ExtraObjectBreakable::Revert   extradataobjects.cpp:6814
namespace f4m_1400c72a0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


class NiNode;
class BSFixedString;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual void ObjectMethod4();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
};
class TESObjectREFR {
public:
  virtual void RefMethod0();
  virtual void RefMethod1();
  virtual void RefMethod2();
  virtual void RefMethod3();
  virtual void RefMethod4();
  virtual void RefMethod5();
  virtual void RefMethod6();
  virtual void RefMethod7();
  virtual void RefMethod8();
  virtual void RefMethod9();
  virtual void RefMethod10();
  virtual void RefMethod11();
  virtual void RefMethod12();
  virtual void RefMethod13();
  virtual void RefMethod14();
  virtual void RefMethod15();
  virtual void RefMethod16();
  virtual void RefMethod17();
  virtual void RefMethod18();
  virtual void RefMethod19();
  virtual void RefMethod20();
  virtual void RefMethod21();
  virtual void RefMethod22();
  virtual void RefMethod23();
  virtual void RefMethod24();
  virtual void RefMethod25();
  virtual void RefMethod26();
  virtual void RefMethod27();
  virtual void RefMethod28();
  virtual void RefMethod29();
  virtual void RefMethod30();
  virtual void RefMethod31();
  virtual void RefMethod32();
  virtual void RefMethod33();
  virtual void RefMethod34();
  virtual void RefMethod35();
  virtual void RefMethod36();
  virtual void RefMethod37();
  virtual void RefMethod38();
  virtual void RefMethod39();
  virtual void RefMethod40();
  virtual void RefMethod41();
  virtual void RefMethod42();
  virtual void RefMethod43();
  virtual void RefMethod44();
  virtual void RefMethod45();
  virtual void RefMethod46();
  virtual void RefMethod47();
  virtual void RefMethod48();
  virtual void RefMethod49();
  virtual void RefMethod50();
  virtual void RefMethod51();
  virtual void RefMethod52();
  virtual void RefMethod53();
  virtual void RefMethod54();
  virtual void RefMethod55();
  virtual void RefMethod56();
  virtual void RefMethod57();
  virtual void RefMethod58();
  virtual void RefMethod59();
  virtual void RefMethod60();
  virtual void RefMethod61();
  virtual void RefMethod62();
  virtual void RefMethod63();
  virtual void RefMethod64();
  virtual void RefMethod65();
  virtual void RefMethod66();
  virtual void RefMethod67();
  virtual void RefMethod68();
  virtual void RefMethod69();
  virtual void RefMethod70();
  virtual void RefMethod71();
  virtual void RefMethod72();
  virtual void RefMethod73();
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const throw();
};
extern BSFixedString DestructionNodeNameSC_f;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
struct CollectBodies {
  hknpBSWorld *&world;
  hkLocalArray<hknpBodyId> &bodies;
  CollectBodies(hknpBSWorld *&w, hkLocalArray<hknpBodyId> &b)
      : world(w), bodies(b) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_3(NiAVObject *, const CollectBodies &) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class BSExtraData {
public:
  virtual ~BSExtraData();
  BSExtraData *next;
  unsigned short flags;
  unsigned char type;
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class ExtraObjectBreakable : public BSExtraData {
public:
  HealthArray BodyHealthA;
  void Revert(TESObjectREFR &arRefr) throw();
};

// src: PC_PDB_2019 0x1400c72a0
void ExtraObjectBreakable::Revert(TESObjectREFR &arRefr) throw() {
  BodyHealthA.clear();
  NiAVObject *p3d = arRefr.Get3D();
  if (p3d) {
    NiAVObject *root = p3d->GetObjectByName(DestructionNodeNameSC_f);
    hkLocalArray<hknpBodyId> bodyA(BodyHealthA.size);
    hknpBSWorld *pphysicsWorld = 0;
    BSVisit_TraverseScenegraphNPCollision_3(root, CollectBodies(pphysicsWorld, bodyA));
    if (bodyA.getSize() && pphysicsWorld) {
      WorldLock lock(pphysicsWorld);
      hknpBSWorld_detachBodies(pphysicsWorld, bodyA.begin(), bodyA.getSize(), 2);
    }
  }
}
}   // namespace f4m_1400c72a0

// @f4 0x1400c74b0
// ExtraObjectBreakable::CompareImpl   extradataobjects.cpp:6791
namespace f4m_1400c74b0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template<class Left, class Right>
struct ArrayEqualFunctor {
    bool operator()(const Left& left, const Right& right) const {
        return left == right;
    }
};

template<class T, class Compare, class LeftAllocator, class RightAllocator>
bool CompareArrays(const BSTArray<T, LeftAllocator>& left, const BSTArray<T, RightAllocator>& right, const Compare& compare) {
    if (left.size != right.size)
        return false;
    bool equal = true;
    for (int i = 0; i < static_cast<int>(left.size) && equal; ++i) {
        equal = compare(static_cast<const T*>(left.data)[i], static_cast<const T*>(right.data)[i]);
    }
    return equal;
}

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const = 0;
};

class ExtraObjectBreakable : public BSExtraData {
    BSTArray<float, BSTArrayHeapAllocator> BodyHealthA;
    virtual bool CompareImpl(const BSExtraData& arCompare) const;
};

// src: PC_PDB_2019 0x1400c74b0
bool ExtraObjectBreakable::CompareImpl(const BSExtraData& arCompare) const {
    const ExtraObjectBreakable& other = static_cast<const ExtraObjectBreakable&>(arCompare);
    ArrayEqualFunctor<float, float> compare;
    return CompareArrays(other.BodyHealthA, BodyHealthA, compare);
}
}   // namespace f4m_1400c74b0

// @f4 0x1400c74d0
// ExtraObjectBreakable::AttachBodiesBasedOnHealth   extradataobjects.cpp:6332
namespace f4m_1400c74d0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


class NiNode;
class BSFixedString;
class NiAVObject {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual NiAVObject *GetObjectByName(const BSFixedString &) throw();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void UpdateWorldData(void *) throw();
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - sizeof(NiAVObject)];
  struct Child {
    NiAVObject *ptr;
    operator NiAVObject *() const { return ptr; }
  } *children;
  unsigned short capacity, childCount;
  const Child &GetChildAt(unsigned index) const { return children[index]; }
};
extern BSFixedString DestructionNodeNameSC_f;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBSWorld;
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *target;
  hknpBodyId GetBodyId() const throw();
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const {
    return current != rhs.current;
  }
};
class CollisionArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit CollisionArray(unsigned reserve) throw() {
    BSTArrayBase_ctor(this);
    ScrapFunctor functor = {DAT_142c49db8, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(bhkNPCollisionObject *));
  }
  ~CollisionArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  bool empty() const { return size == 0; }
  ArrayIterator<bhkNPCollisionObject *> begin() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data);
  }
  ArrayIterator<bhkNPCollisionObject *> end() const {
    return empty() ? 0 : static_cast<bhkNPCollisionObject **>(data) + size;
  }
};
struct CollectCollision {
  CollisionArray &objects;
  explicit CollectCollision(CollisionArray &objects) : objects(objects) {}
};
struct CollectAttached {
  bhkNPCollisionObject *&root;
  hkLocalArray<hknpBodyId> &bodies;
  CollectAttached(bhkNPCollisionObject *&r, hkLocalArray<hknpBodyId> &b)
      : root(r), bodies(b) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_4(NiAVObject *, const CollectCollision &) throw();
extern void BSVisit_TraverseScenegraphNPCollision_5(NiAVObject *, const CollectCollision &) throw();
extern void BSVisit_TraverseScenegraphNPCollision_6(NiAVObject *, const CollectAttached &) throw();
enum VisitResult { Continue, Stop };
struct UpdateWorldVisitor {
  VisitResult operator()(NiAVObject *object) const {
    object->UpdateWorldData(0);
    return Continue;
  }
};
extern VisitResult BSVisit_TraverseScenegraphAVObjects(NiAVObject *,
                                 const UpdateWorldVisitor &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern void bhkUtilFunctions_AttachBodies(hknpBSWorld &, hknpBodyId,
                          const hkLocalArray<hknpBodyId> &) throw();

static inline VisitResult VisitScene(NiAVObject *object,
                                     const UpdateWorldVisitor &visitor) {
  VisitResult result = Continue;
  if (object) {
    result = visitor(object);
    if (result == Stop)
      return Stop;
    NiNode *node = object->IsNode();
    if (node) {
      unsigned count = node->childCount;
      for (unsigned i = 0; i < count && result != Stop; ++i)
        result = static_cast<VisitResult>(
            BSVisit_TraverseScenegraphAVObjects(node->GetChildAt(i), visitor));
    }
  }
  return result;
}
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class HealthArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  ArrayIterator<const float> begin() const {
    return empty() ? 0 : static_cast<const float *>(data);
  }
  ArrayIterator<const float> end() const {
    return empty() ? 0 : static_cast<const float *>(data) + size;
  }
};
class ExtraObjectBreakable {
  char extraData[24];
  HealthArray BodyHealthA;
  bool AttachBodiesBasedOnHealth(NiAVObject &ar3d) const throw();
  void BreakOffBody(bhkNPCollisionObject &) const throw();
};

// src: PC_PDB_2019 0x1400c74d0
bool ExtraObjectBreakable::AttachBodiesBasedOnHealth(NiAVObject &ar3d) const
    throw() {
  NiAVObject *root = ar3d.GetObjectByName(DestructionNodeNameSC_f);
  bool valid;
  CollisionArray colObjA(BodyHealthA.size);
  BSVisit_TraverseScenegraphNPCollision_4(root, CollectCollision(colObjA));
  valid = colObjA.size == BodyHealthA.size;
  CollisionArray rootBodyA(20);
  BSVisit_TraverseScenegraphNPCollision_5(root, CollectCollision(rootBodyA));
  for (bhkNPCollisionObject *prootBody : rootBodyA) {
    hkLocalArray<hknpBodyId> attachedBodyA(BodyHealthA.size);
    BSVisit_TraverseScenegraphNPCollision_6(prootBody->target, CollectAttached(prootBody, attachedBodyA));
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(prootBody);
    WorldLock lock(world);
    if (attachedBodyA.getSize() && world) {
      hknpBodyId firstBodyId = prootBody->GetBodyId();
      attachedBodyA.pushBack(firstBodyId);
      hknpBSWorld_detachBodies(world, attachedBodyA.begin(), attachedBodyA.getSize(), 2);
      attachedBodyA.popBack();
      bhkUtilFunctions_AttachBodies(*world, firstBodyId, attachedBodyA);
    }
  }
  if (valid) {
    unsigned index = 0;
    for (const float &health : BodyHealthA) {
      if (health <= 0.0f)
        BreakOffBody(
            *static_cast<bhkNPCollisionObject **>(colObjA.data)[index]);
      ++index;
    }
  }
  VisitScene(root, UpdateWorldVisitor());
  return valid;
}
}   // namespace f4m_1400c74d0

// @f4 0x1400c7970
// ExtraObjectBreakable::Initialize   extradataobjects.cpp:6299
namespace f4m_1400c7970 {
extern "C" {
extern uint8_t DestructionNodeNameSC_f;
void BSVisit_TraverseScenegraphNPCollision_7(void* source, void** context);
void ExtraObjectBreakable_AttachBodiesBasedOnHealth(void* self, void* owner);
}

// src: reasoned name
bool ValidateAndProcessEntries(void* self, void* owner)
{
    typedef void* (*GetEntrySource)(void*, const void*);
    GetEntrySource* slots = *static_cast<GetEntrySource**>(owner);
    bool valid = true;
    void* source = slots[46](owner, &DestructionNodeNameSC_f);

    void* context[2] = { self, &valid };
    BSVisit_TraverseScenegraphNPCollision_7(source, context);

    if (valid && *reinterpret_cast<const uint32_t*>(
                     static_cast<const uint8_t*>(self) + 0x28) != 0) {
        valid = true;
        ExtraObjectBreakable_AttachBodiesBasedOnHealth(self, owner);
        return valid;
    }

    return false;
}
}   // namespace f4m_1400c7970

// @f4 0x1400c80a0
// ExtraObjectSavedDynamicIdles::StoreSavedIdles   extradataobjects.cpp:6903
namespace f4m_1400c80a0 {
struct Object;

struct Member18_Object
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member30_Object k30;
};

void BSFixedString_op_assign(void*);
void BSTObjectArena_CopyTo(unsigned __int64, void*);

void ExtraObjectSavedDynamicIdles_StoreSavedIdles(Object* apThis, void*, unsigned __int64 auiArg2)
{
	BSFixedString_op_assign(&apThis->k30);
	BSTObjectArena_CopyTo(auiArg2, &apThis->k18);
}
}   // namespace f4m_1400c80a0

// @f4 0x1400c80e0
// ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedUnrecoverableSubgraphs   extradataobjects.cpp:6911
namespace f4m_1400c80e0 {
struct Object;

struct Member18_Object
{
	char data[0x98];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Memberb0_Object kb0;
};

void BSTObjectArena_CopyTo_2(unsigned __int64, void*);

void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedUnrecoverableSubgraphs(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BSTObjectArena_CopyTo_2(auiArg1, &apThis->k18);
	BSTObjectArena_CopyTo_2(auiArg2, &apThis->kb0);
}
}   // namespace f4m_1400c80e0

// @f4 0x1400c8120
// ExtraObjectSavedUnrecoverableSubgraphs::StoreSavedActiveButReleasedSubgraphHandles   extradataobjects.cpp:6920
namespace f4m_1400c8120 {
struct Obj {
    char m_pad_0[0x98];
    char m_arr[1];
};

extern "C" void BSTObjectArena_CopyTo_3(unsigned __int64, void*);
void ExtraObjectSavedUnrecoverableSubgraphs_StoreSavedActiveButReleasedSubgraphHandles(Obj* self, unsigned __int64 a) { BSTObjectArena_CopyTo_3(a, self->m_arr); }
}   // namespace f4m_1400c8120

// @f4 0x1400c8140
// ExtraIgnoredAttractKeywords::SaveGame   extradataobjects.cpp:6929
namespace f4m_1400c8140 {
class TESForm;
class BGSKeyword;

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveVariableSizedValue(unsigned int auiValue);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) const { return ((T*)this->data)[index]; }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    char pad08[0x10];
};

class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<const BGSKeyword*, BSTArrayHeapAllocator> IgnoredKeywordsA;    // 0x18
};

// src: PC_PDB_2019 0x1400c8140
void ExtraIgnoredAttractKeywords::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    uint32_t count = &IgnoredKeywordsA ? IgnoredKeywordsA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID((const TESForm*)IgnoredKeywordsA[i], 0);
}
}   // namespace f4m_1400c8140

// @f4 0x1400c81c0
// ExtraIgnoredAttractKeywords::LoadGame   extradataobjects.cpp:6936
namespace f4m_1400c81c0 {
// src: PC_PDB_2019 0x1400c81c0
// ExtraIgnoredAttractKeywords::LoadGame (Shared/ExtraData/ExtraDataObjects.cpp): reads the keyword count, then each
// keyword form ID.

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { T* pData = (T*)this->data; return pData[auiIndex]; }
};

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSExtraData* pNext;     // 08
    char unk10[0x08];       // 10
};

// src: PC_PDB_2019 (ExtraIgnoredAttractKeywords)
class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<const BGSKeyword*> IgnoredKeywords;   // 18
};

void ExtraIgnoredAttractKeywords::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoredKeywords.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        const BGSKeyword*& rpKeyword = IgnoredKeywords[i];
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    }
}
}   // namespace f4m_1400c81c0

// @f4 0x1400c8270
// ExtraInteriorLODWorldspace::LoadFrom   extradataobjects.cpp:6944
namespace f4m_1400c8270 {
struct ByteStream_1400c8270 {
    uint8_t unk00[0x10];
    const uint8_t* cursor;
};

struct Record_1400c8270 {
    uint8_t unk00[0x18];
    uint64_t packed;
    uint8_t first[4];
    uint8_t second[4];
    uint8_t third[4];
};

static inline void ReadFour_1400c8270(ByteStream_1400c8270* stream, uint8_t* dest)
{
    dest[0] = *stream->cursor++;
    dest[1] = *stream->cursor++;
    dest[2] = *stream->cursor++;
    dest[3] = *stream->cursor++;
}

void ExtraInteriorLODWorldspace_LoadFrom(Record_1400c8270* record, ByteStream_1400c8270* stream)
{
    uint32_t value = 0;
    ReadFour_1400c8270(stream, (uint8_t*)&value);
    ReadFour_1400c8270(stream, record->first);
    ReadFour_1400c8270(stream, record->second);
    ReadFour_1400c8270(stream, record->third);
    record->packed = value;
}
}   // namespace f4m_1400c8270

// @f4 0x1400c83c0
// ExtraAnimGraphPreload::ExtraAnimGraphPreload   extradataobjects.cpp:6971
namespace f4m_1400c83c0 {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct Object4;

struct ExtraAnimGraphPreload
{
    void* m0;
    void* m8;
    unsigned short m10;
    unsigned char m12;
    uint8_t pad13[0x5];
    void* m18;
    uint8_t pad20[0x10];
    unsigned char m30;
    uint8_t pad31[0x17];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    int mb0;
    uint8_t padb4[0x4];
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    int me8;
    uint8_t padec[0x4];
    unsigned int mf0;
    uint8_t padf4[0x14];
    unsigned char m108;
    uint8_t pad109[0x7];
    unsigned int m110;
    uint8_t pad114[0x14];
    unsigned char m128;
    uint8_t pad129[0x7];
    unsigned int m130;
    uint8_t pad134[0x14];
    unsigned char m148;
    uint8_t pad149[0x7];
    int m150;
    unsigned short m154;
    unsigned char m156;
    uint8_t pad157[0x1];
    void* pRace;
    int m160;
    unsigned char m164;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object3
{
    int m0;
};

struct Object4
{
    unsigned int m0;
};

struct Arena
{
    void* head;
    void* self;
    void* a;
    void* b;
    void* c;
    void* d;
    int e;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4bdf0;
extern unsigned char DAT_142c53cd0;
extern unsigned char DAT_142c53cf8;
extern unsigned char DAT_142c4a948;
extern unsigned char DAT_142c496c8;
void* SimpleAnimationGraphManagerHolder_ctor(void*, void*);
void* BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(Object3*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);

void* ExtraAnimGraphPreload_ctor(ExtraAnimGraphPreload* apThis, void* apRace)
{
    StackObj20 tmp;
    apThis->m12 = 0xce;
    apThis->m0 = &DAT_142c4bdf0;
    apThis->m8 = 0;
    apThis->m10 = 0;
    SimpleAnimationGraphManagerHolder_ctor(&apThis->m18, apRace);
    apThis->m0 = &DAT_142c53cd0;
    apThis->m18 = &DAT_142c53cf8;
    BSTArrayHeapAllocator_ctor(&apThis->m30);
    Object2* sub = (Object2*)&apThis->m30;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = &DAT_142c4a948;
    Object3* sub2 = (Object3*)&sub->m10;
    sub2->m0 = 0;
    tmp.m8 = sub;
    unsigned char result4 = BSTArrayBase_InitialReserve(sub2, &tmp, 0 + 7, 0 + 0x20);
    tmp.m0 = &DAT_142c496c8;
    if (result4 != 0)
    {
        void* value7 = sub->m0;
        Object4* cur = (Object4*)value7;
        unsigned __int64 cur2 = (unsigned int)(0 + 7);
        do
        {
            if (cur != 0)
            {
                cur->m0 = 0x80000000;
                BSTArrayBase_ctor((uint8_t*)cur + 0x18);
            }
            cur = (Object4*)((uint8_t*)cur + 0x20);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        sub2->m0 = 7;
    }
    Arena* arena = (Arena*)&apThis->m48;
    arena->head = 0;
    arena->self = &arena->head;
    arena->a = 0;
    arena->b = 0;
    arena->c = 0;
    arena->d = 0;
    arena->e = 0;
    Arena* arena2 = (Arena*)&apThis->m80;
    arena2->head = 0;
    arena2->self = &arena2->head;
    arena2->a = 0;
    arena2->b = 0;
    arena2->c = 0;
    arena2->d = 0;
    arena2->e = 0;
    Arena* arena3 = (Arena*)&apThis->mb8;
    arena3->head = 0;
    arena3->self = &arena3->head;
    arena3->a = 0;
    arena3->b = 0;
    arena3->c = 0;
    arena3->d = 0;
    arena3->e = 0;
    apThis->mf0 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m108);
    apThis->m110 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m128);
    apThis->m130 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m148);
    (&apThis->m150)[0] = 0;
    apThis->pRace = apRace;
    apThis->m154 = 0;
    apThis->m156 = 0;
    apThis->m160 = 0;
    (&apThis->m164)[0] = 0;
    return apThis;
}
}   // namespace f4m_1400c83c0

// @f4 0x1400c8590
// ExtraAnimGraphPreload::~ExtraAnimGraphPreload   extradataobjects.cpp:6976
namespace f4m_1400c8590 {
extern const unsigned char DAT_142c4bdf0[];
extern const unsigned char DAT_142c53cd0[];
extern const unsigned char DAT_142c53cf8[];

struct SimpleAnimationGraphManagerHolder;

extern "C" void ExtraAnimGraphPreload_ReleaseInitialSubgraphs(void* preload);
extern "C" void ExtraAnimGraphPreload_ReleaseFurnitureSubgraph(void* preload);
extern "C" void BSTArray_dtor_2(void* array);
extern "C" void BSTObjectArena_dtor(void* arena);
extern "C" void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder* holder);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

struct BSExtraDataVtbl;

// Shared extra-data record header.  src: PDB 1.10.155
struct BSExtraData
{
    BSExtraDataVtbl* __vftable;   // 00
    BSExtraData* pNext;           // 08
    unsigned __int16 usFlags;     // 10
    unsigned __int8 cEtype;       // 12
};

// Interface subobject of the animation graph holder.  src: PDB 1.10.155
struct IAnimationGraphManagerHolderVtbl;

struct IAnimationGraphManagerHolder
{
    IAnimationGraphManagerHolderVtbl* __vftable;  // 00
};

// Holds the animation graph manager of an object.  src: PDB 1.10.155
struct SimpleAnimationGraphManagerHolder
{
    IAnimationGraphManagerHolderVtbl* __vftable;  // 00
    void* spAnimationGraphManager;                // 08
    void* spLoadingTask;                          // 10
};

// A subgraph id, an engine handle for one animation subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// BSTSmallArray<SubgraphIdentifier, 2>: two subgraph ids stored inline before the array spills to the heap.
struct SubgraphIdArray
{
    unsigned int uiAllocSize : 31;             // 00
    unsigned int uiUsingInternalBuffer : 1;    // 00:31
    union
    {
        void* pExternal;                       // 08
        SubgraphIdentifier Internal[2];
    } Buffer;
    BSTArrayBase base;                         // 18
};

// BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct SubGraphHandleArray
{
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad;         // 0C
    BSTArrayBase base;          // 10
};

// Page list of one object arena.  src: PDB 1.10.155
struct BSTObjectArena
{
    struct Page* pHead;        // 00
    struct Page** ppTail;      // 08
    struct Page* pCurr;        // 10
    struct Page* pAvail;       // 18
    char* pCurrAddPos;         // 20
    char* pCurrHeadPos;        // 28
    unsigned int Size;         // 30
};

struct TESRace;

// Preloads the animation graphs an extra-data record needs.  src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder
{
    SubGraphHandleArray SubGraphHandleA;      // 30
    BSTObjectArena DefaultIdleManagerRootsA;  // 48
    BSTObjectArena WeaponIdleManagerRootsA;   // 80
    BSTObjectArena FurnitureIdleManagerRootsA; // B8
    SubgraphIdArray DefaultSubGraphID;        // F0
    SubgraphIdArray WeaponSubGraphID;         // 110
    SubgraphIdArray FurnitureSubGraphID;      // 130
    unsigned int hFurniture;                  // 150
    bool bInitialGraphsSet;                   // 154
    bool bFurnitureGraphSet;                  // 155
    bool bUse;                                // 156
    TESRace* pRace;                           // 158
    unsigned int hActor;                      // 160
    bool bTaskCompleted;                      // 164

    // ExtraAnimGraphPreload::~ExtraAnimGraphPreload  src: PDB 1.10.155
    void ExtraAnimGraphPreload_dtor();
};

void ExtraAnimGraphPreload::ExtraAnimGraphPreload_dtor()
{
    BSExtraData::__vftable = (BSExtraDataVtbl*)DAT_142c53cd0;
    SimpleAnimationGraphManagerHolder::__vftable = (IAnimationGraphManagerHolderVtbl*)DAT_142c53cf8;

    if (!bInitialGraphsSet)
        ExtraAnimGraphPreload_ReleaseInitialSubgraphs(this);
    if (!bFurnitureGraphSet)
        ExtraAnimGraphPreload_ReleaseFurnitureSubgraph(this);

    SubgraphIdArray* pArray = &FurnitureSubGraphID;
    void* pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    pArray = &WeaponSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    pArray = &DefaultSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    BSTObjectArena_dtor(&FurnitureIdleManagerRootsA);
    BSTObjectArena_dtor(&WeaponIdleManagerRootsA);
    BSTObjectArena_dtor(&DefaultIdleManagerRootsA);
    BSTArray_dtor_2(&SubGraphHandleA);
    SimpleAnimationGraphManagerHolder_dtor(this);
    BSExtraData::__vftable = (BSExtraDataVtbl*)DAT_142c4bdf0;
}
}   // namespace f4m_1400c8590

// @f4 0x1400c86d0
// ExtraAnimGraphPreload::GetGraphVariableCacheSize   extradataobjects.cpp:7000
namespace f4m_1400c86d0 {
extern "C" int DAT_143792a30;

// src: reasoned - reads a global dword
int ExtraAnimGraphPreload_GetGraphVariableCacheSize()
{
    return DAT_143792a30;
}
}   // namespace f4m_1400c86d0

// @f4 0x1400c8970
// ExtraAnimGraphPreload::IsFinishedLoading   extradataobjects.cpp:7074
namespace f4m_1400c8970 {
// src: PC_PDB_2019 0x1400c8970

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_7 = 7
};

struct BSExtraData
{
    virtual ~BSExtraData();
    void* next;
    uint16_t type;
    char pad[6];
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* p) throw()
    {
        if (p && _InterlockedDecrement(&p->m_refCount) == 0)
        {
            delete p;
        }
    }
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager() throw();
    long m_refCount;
};

template <class T, class RefCounter = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : m_ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        RefCounter::Release(m_ptr);
    }

    T* m_ptr;
};

class SimpleAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual void vt1();
    virtual void vt2();
    virtual void vt3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw();

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw()
    {
        return GetAnimationGraphManagerImpl(aOut);
    }

    void* m_pad08;
    void* m_pad10;
};

struct SubgraphHandle
{
    uint64_t handle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)Allocator::data)[i]; }
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    char data[0x20];
};

template <class T, class HandleT>
class BSPointerHandle
{
public:
    uint32_t handle;
    bool operator!=(const BSPointerHandle& rhs) const { return handle != rhs.handle; }
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
};

namespace AnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(
        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aMgr,
        const BSTSmallArray<SubgraphHandle, 2>& aHandles,
        const IO_TASK_PRIORITY& aPriority = IO_TASK_PRIORITY_7) throw();
}

extern "C" const BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_hNull;

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading() throw();

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;
    char m_pad48[0x150 - 0x48];
    BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    void* pRace;
    BSPointerHandle<struct Actor, BSUntypedPointerHandle<21, 5> > hActor;
    bool bTaskCompleted;
};

bool ExtraAnimGraphPreload::IsFinishedLoading() throw()
{
    bool bFinished = false;
    if (bTaskCompleted)
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr))
        {
            if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[0]))
            {
                if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[2]))
                {
                    bFinished = true;
                    if (hFurniture != BSUntypedPointerHandle_hNull)
                    {
                        bFinished = AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[5]) != 0;
                    }
                }
                else
                {
                    bFinished = false;
                }
            }
            else
            {
                bFinished = false;
            }
        }
    }
    return bFinished;
}
}   // namespace f4m_1400c8970

// @f4 0x1400c8ba0
// ExtraAnimGraphPreload::ConstructAnimationGraph   extradataobjects.cpp:6992
namespace f4m_1400c8ba0 {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct ExtraAnimGraphPreload
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0() throw();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
unsigned char Actor_DoesFly(void*);
Object3* BShkbAnimationGraph_ctor(void*, void*, bool);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

unsigned char ExtraAnimGraphPreload_ConstructAnimationGraph(ExtraAnimGraphPreload* apThis, Object2* aspAnimGraph)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apThis->m148, &tmp);
    if (tmp != 0)
    {
        void* value4 = tmp;
        if (DAT_1438cce00 != 2)
        {
            void* value2 = tmp;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value4 = value2;
        }
        void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0x3d0, 0x10, 1);
        Object3* value8 = 0;
        if (result3 != 0)
        {
            unsigned char result4;
            result4 = Actor_DoesFly(value4);
            Object3* result5 = (Object3*)(BShkbAnimationGraph_ctor(result3, value4, (0 == result4)));
            value8 = result5;
        }
        Object5* value15 = (Object5*)value4;
        if ((void*)value8 != (void*)aspAnimGraph->m0)
        {
            void* __restrict value10 = value4;
            Object4* value11 = aspAnimGraph->m0;
            if (value8 != 0)
            {
                void* value9 = aspAnimGraph->m0;
                _InterlockedIncrement((long*)&value8->m8);
                value10 = tmp;
                value11 = (Object4*)value9;
            }
            void* value14 = value10;
            aspAnimGraph->m0 = (Object4*)value8;
            if (value11)
            {
                long result6 = _InterlockedExchangeAdd((long*)&value11->m8, -1);
                if ((result6 - 1) == 0)
                {
                    value11->vf0(1);
                }
                value14 = tmp;
            }
            value15 = (Object5*)value14;
        }
        bool value17 = (aspAnimGraph->m0 != 0);
        Object6* sub = (Object6*)&value15->m20;
        long result8 = _InterlockedDecrement((long*)&sub->m8);
        if ((0x3ff & (result8)) == 0)
        {
            sub->vf1();
        }
        return value17;
    }
    return 0;
}
}   // namespace f4m_1400c8ba0

// @f4 0x1400c8fb0
// ExtraAnimGraphPreload::ReleaseInitialSubgraphs   extradataobjects.cpp:7093
namespace f4m_1400c8fb0 {
class Ref_1400c8fb0
{
public:
    virtual void* DeletingDtor(uint32_t flags);
    volatile long refCount;
};

class Source_1400c8fb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Get(Ref_1400c8fb0** out);
};

struct Target_1400c8fb0
{
    char pad00[0x18];
    Source_1400c8fb0 source;    // 0x18
    char pad20[0x30 - 0x18 - sizeof(void*)];
    char* dest;                 // 0x30
    char pad38[0x164 - 0x38];
    bool enabled;               // 0x164
};

void AnimationSystemUtils_ReleaseSubGraph(Ref_1400c8fb0** ref, void* dest) throw();

void ExtraAnimGraphPreload_ReleaseInitialSubgraphs(Target_1400c8fb0* self)
{
    if (self->enabled)
    {
        Ref_1400c8fb0* ref = 0;
        if (self->source.Get(&ref))
        {
            AnimationSystemUtils_ReleaseSubGraph(&ref, self->dest);
            AnimationSystemUtils_ReleaseSubGraph(&ref, self->dest + 0x40);
        }
        Ref_1400c8fb0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeletingDtor(1);
    }
}
}   // namespace f4m_1400c8fb0

// @f4 0x1400c9030
// ExtraAnimGraphPreload::ReleaseFurnitureSubgraph   extradataobjects.cpp:7108
namespace f4m_1400c9030 {
// src: PDB 1.10.155
struct AnimGraphManagerPtr;

// src: PDB 1.10.155
struct BSAnimationGraphManager {
    virtual void DeletingDestructor(int flags) = 0;
    volatile long refCount; // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr {
    BSAnimationGraphManager* pPtr; // +0
};

// src: PDB 1.10.155
struct SubgraphHandle {
    unsigned char data[0x20];
};

// src: PDB 1.10.155
struct SubGraphHandleArray {
    SubgraphHandle* pBuffer; // +0
};

// IAnimationGraphManagerHolder vtable order.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder {
    virtual void Destroy() = 0;                                              // +0x00
    virtual bool NotifyAnimationGraphImpl(const void* name) = 0;             // +0x08
    virtual void EventSuccessfullyProcessed() = 0;                           // +0x10
    virtual void ModifyInitialAnimationStateImpl(bool value) = 0;            // +0x18
    virtual bool GetAnimationGraphManagerImpl(AnimGraphManagerPtr* out) = 0;  // +0x20
};

// src: PDB 1.10.155
struct SimpleAnimationGraphManagerHolder : IAnimationGraphManagerHolder {
    AnimGraphManagerPtr spAnimationGraphManager; // +0x08
    void* spLoadingTask;                          // +0x10
};

// AnimationSystemUtils::ReleaseSubGraph  src: PDB 1.10.155
extern void AnimationSystemUtils_ReleaseSubGraph(AnimGraphManagerPtr* anim, SubgraphHandle* subgraphs);

// src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder {
    SubGraphHandleArray SubGraphHandleA; // +0x30
    char pad[0x12C];                     // +0x38
    bool bTaskCompleted;                 // +0x164

    // ReleaseFurnitureSubgraph  src: PDB 1.10.155
    void ExtraAnimGraphPreload_ReleaseFurnitureSubgraph();
};

void ExtraAnimGraphPreload::ExtraAnimGraphPreload_ReleaseFurnitureSubgraph()
{
    if (bTaskCompleted)
    {
        AnimGraphManagerPtr spanimGraphMgr;
        spanimGraphMgr.pPtr = nullptr;

        if (GetAnimationGraphManagerImpl(&spanimGraphMgr))
            AnimationSystemUtils_ReleaseSubGraph(&spanimGraphMgr, &SubGraphHandleA.pBuffer[5]);

        BSAnimationGraphManager* manager = spanimGraphMgr.pPtr;
        if (manager != nullptr)
        {
            if (_InterlockedDecrement(&manager->refCount) == 0)
                manager->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_1400c9030

// @f4 0x1400c90a0
// ExtraEssentialProtected::SaveGame   extradataobjects.cpp:7153
namespace f4m_1400c90a0 {
void BGSSaveGameBuffer_SaveDataEndian(void*, void*, uint32_t, uint32_t, uint32_t);

void ExtraEssentialProtected_SaveGame(char* self, void* arg)
{
    BGSSaveGameBuffer_SaveDataEndian(arg, self + 0x18, 1, 1, 0);
    BGSSaveGameBuffer_SaveDataEndian(arg, self + 0x19, 1, 1, 0);
}
}   // namespace f4m_1400c90a0

// @f4 0x1400c9100
// ExtraEssentialProtected::LoadGame   extradataobjects.cpp:7143
namespace f4m_1400c9100 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void ExtraEssentialProtected_LoadGame(char* self, void* arg)
{
    BGSLoadGameBuffer_LoadDataEndian(arg, self + 0x18, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(arg, self + 0x19, 1, 1);
}
}   // namespace f4m_1400c9100

// @f4 0x1400c9150
// ExtraInvestedGold::SaveGame   extradataobjects.cpp:7317
namespace f4m_1400c9150 {
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct S {
    char pad[8];
    char* data;
    uint32_t cap;
    uint32_t pos;
};

void ExtraInvestedGold_SaveGame(uint32_t* src, S* arr)
{
    uint32_t pos = arr->pos;
    uint32_t v = src[6];
    uint32_t n = pos + 4;
    if (n > arr->cap)
        BGSSaveGameBuffer_ExpandBuffer(arr, n);
    uint32_t p = arr->pos;
    char* data = arr->data;
    *(uint32_t*)(p + data) = v;
    arr->pos = n;
}
}   // namespace f4m_1400c9150

// @f4 0x1400c91a0
// ExtraInvestedGold::LoadGame   extradataobjects.cpp:7310
namespace f4m_1400c91a0 {
void BGSLoadGameBuffer_LoadDataEndian(void* a1, void* a2, uint32_t a3, uint32_t a4);

void ExtraInvestedGold_LoadGame(char* a1, void* a2)
{
    BGSLoadGameBuffer_LoadDataEndian(a2, a1 + 0x18, 4, 4);
}
}   // namespace f4m_1400c91a0

// @f4 0x1400c9410
// ExtraVoiceType::SaveGame   extradataobjects.cpp:7365
namespace f4m_1400c9410 {
struct ContainerObject_1400c9410 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* data;
};

void BGSSaveGameBuffer_SaveFormID(void* data, int count, int index);

void ExtraVoiceType_SaveGame(ContainerObject_1400c9410* container, void* data) {
    BGSSaveGameBuffer_SaveFormID(data, *(int*)((uint8_t*)container->data + 0x14), 0);
}
}   // namespace f4m_1400c9410

// @f4 0x1400c9430
// ExtraVoiceType::LoadGame   extradataobjects.cpp:7373
namespace f4m_1400c9430 {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d2f18[];
extern unsigned char DAT_1436cb140[];

uint64_t ExtraVoiceType_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = TESForm_GetFormByNumericID(value3);
    const uint64_t callResult3 = RTDynamicCast(callResult2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d2f18), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult3;
    return callResult3;
}
}   // namespace f4m_1400c9430

// @f4 0x1400c9530
// <lambda_2cd2a25332eccd97814741f604708dc9>::operator()   aiprocess.h:1380
namespace f4m_1400c9530 {
void BSTArray_Add_5(void*);

int lambda_2cd2a253_op_call(void** self)
{
    BSTArray_Add_5(*self);
    return true;
}
}   // namespace f4m_1400c9530

// @f4 0x1400c9560
// <lambda_ce265b39baa6d285024547896569479d>::operator()   aiprocess.h:1395
namespace f4m_1400c9560 {
void BSTArray_Add_6(void*);

int lambda_ce265b39_op_call(void** self)
{
    BSTArray_Add_6(*self);
    return true;
}
}   // namespace f4m_1400c9560

// @f4 0x1400c9610
// <lambda_ffaf301cd5d0dbf6f8836984ce871b42>::operator()   extradataobjects.cpp:654
namespace f4m_1400c9610 {
// src: PC_PDB_2019 0x1400c9610

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_3(const void* handle, void** out);
extern "C" bool Actor_IsFollowing(const void* self, const void* other);

struct Handle { void* opaque; };
struct RefHeader { void** vtable; std::atomic<long> refCount; };
struct Actor { char pad[0x20]; RefHeader hdr; };
struct NiPointer { Actor* ptr; };
struct Closure { Actor* target; };

int lambda_ffaf301c_op_call(Closure* self, Handle& iter, bool& abRemove)
{
        Handle* piter = &iter;

    unsigned int remove = 0;
    NiPointer spactor;
    spactor.ptr = (Actor*)remove;
    BSPointerHandleManagerInterface_GetSmartPointer_3(&iter, (void**)&spactor);
    Actor* a = spactor.ptr;
    if (a == nullptr || !Actor_IsFollowing(a, self->target))
        remove = 1;
    *((unsigned char*)&abRemove) = (unsigned char)remove;
    if (a != nullptr)
    {
        RefHeader* hdr = &a->hdr;
        long prev = hdr->refCount.fetch_sub(1) - 1;
        if ((prev & 0x3ff) == 0) { void** vt=hdr->vtable; ((void(*)(RefHeader*))vt[1])(hdr); }
    }
    return 1;
}
}   // namespace f4m_1400c9610

// @f4 0x1400c9800
// GetActivateDataFromList   extradataobjects.cpp:2100
namespace f4m_1400c9800 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400c9800
REF_ACTIVATE_DATA* GetActivateDataFromList_1400c9800(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace f4m_1400c9800

// @f4 0x1400c9900
// <lambda_4842ca247b187856c2181cd44d8d30bd>::operator()   extradataobjects.cpp:5209
namespace f4m_1400c9900 {
struct RefCounted_1400c9900
{
    void** vtable;             
    long count;                
    uint32_t unk0c;            
    uint32_t unk10;            
};

struct Context_1400c9900
{
    void** source;             
    bool* flag;                
};

uint32_t* TESObjectREFR_GetHandle(void* container, uint32_t* key);

int lambda_4842ca24_op_call(Context_1400c9900* context, RefCounted_1400c9900** refPtr)
{
    RefCounted_1400c9900* ref = *refPtr;
    if (ref != 0)
    {
        void** source = context->source;
        uint32_t expected = ref->unk10;
        uint32_t key;
        uint32_t* found = TESObjectREFR_GetHandle(*source, &key);
        if (expected == *found)
            goto checked;
    }
    *context->flag = false;

checked:
    RefCounted_1400c9900* released = *refPtr;
    int result = (*context->flag != 0);
    if (released != 0)
    {
        if (_InterlockedDecrement(&released->count) == 0)
            ((void (*)(RefCounted_1400c9900*, int))released->vtable[0])(released, 1);
    }
    return result;
}
}   // namespace f4m_1400c9900

// @f4 0x1400c9980
// `anonymous namespace'::KeywordComparatorTuple   extradataobjects.cpp:5665
namespace f4m_1400c9980 {
// src: reasoned (a form: id at 0x14)
struct Form_1400c9980
{
    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

// Orders forms by descending form id (0 when either is missing).
int32_t KeywordComparatorTuple_f(Form_1400c9980* const* a, Form_1400c9980* const* b)
{
    int32_t result = 0;
    if (*b && *a)
    {
        uint32_t x = (*b)->formID;
        uint32_t y = (*a)->formID;
        if (x > y)
            return -1;
        if (x < y)
            result = 1;
    }
    return result;
}
}   // namespace f4m_1400c9980

// @f4 0x1400c99c0
// `anonymous namespace'::KeywordComparator   extradataobjects.cpp:5683
namespace f4m_1400c99c0 {
struct Item_1400c99c0
{
    char pad[0x14];
    uint32_t key;       // 0x14
};

int KeywordComparator_f(Item_1400c99c0* lhs, Item_1400c99c0** rhs)
{
    int result = 0;
    if (*rhs && lhs)
    {
        uint32_t a = (*rhs)->key;
        uint32_t b = lhs->key;
        if (a > b)
            return -1;
        if (a < b)
            result = 1;
    }
    return result;
}
}   // namespace f4m_1400c99c0

// @f4 0x1400c9a00
// <lambda_16ee2c427cd40dc5fd65c8f5d03528f0>::<lambda_16ee2c427cd40dc5fd65c8f5d03528f0>   extradataobjects.cpp:6042
namespace f4m_1400c9a00 {
void* lambda_16ee2c42_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400c9a00

// @f4 0x1400c9a10
// <lambda_16ee2c427cd40dc5fd65c8f5d03528f0>::operator()   extradataobjects.cpp:6042
namespace f4m_1400c9a10 {
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class and its virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

class TESObjectREFR;
class Actor;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (member, the size, 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the intrusive reference-count policy: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr);
};

// src: PDB 1.10.155 (class template, member at its offset, the size, 0x8)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace ExtraAnimSounds
{
    // src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x18)
    class SoundData : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };
}

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (member, the constructors, members at their offsets, the size, 0x3)
struct BGSNumericIDIndex
{
    BGSNumericIDIndex();
    uint8_t cData1;
    uint8_t cData2;
    uint8_t cData3;
};

// src: PDB 1.10.155 (member, the constructors, member at its offset, the size, 0x4)
class BGSChangeFlags
{
public:
    BGSChangeFlags(int aiFlags);
    BGSChangeFlags();

    int iFlags;
};

// src: PDB 1.10.155 (member, the constructor, member at its offset, the size, 0x1)
struct BGSSaveLoadFormInfo
{
    BGSSaveLoadFormInfo();

    unsigned char cData;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (the change flags at 3)
struct BGSSaveLoadFormHeader
{
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

// src: PDB 1.10.155 (base, the virtual destructor, SaveString and its parameters, the SaveSimpleData template,
// ExpandBuffer and its parameter, members at their offsets, the size, 0x18); SaveSimpleData grows the buffer
// when needed, as the game's own copies of it do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual class TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda capture)
class lambda_16ee2c427cd40dc5fd65c8f5d03528f0
{
public:
    BGSSaveFormBuffer*& apSaveGameBuffer;

    BSContainer::ForEachResult operator()(const BSFixedString& soundKey,
                                          const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const;
};

// src: PDB 1.10.155 0x1400c9a10
BSContainer::ForEachResult lambda_16ee2c427cd40dc5fd65c8f5d03528f0::operator()(
    const BSFixedString& soundKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const
{
    apSaveGameBuffer->SaveString(soundKey.QString(), 0);
    apSaveGameBuffer->SaveString(spdata->NodeName.QString(), 0);
    apSaveGameBuffer->SaveData(&spdata->DescriptorID, sizeof(spdata->DescriptorID), 0);
    return BSContainer::Continue;
}
}   // namespace f4m_1400c9a10

// @f4 0x1400c9c30
// <lambda_6cca8e7bc96ed0effbcdd5c54bc04afe>::operator()   extradataobjects.cpp:6246
namespace f4m_1400c9c30 {
struct EffectSource;

struct Effect
{
    void* vtable;
    uint64_t flags;
    EffectSource* source;
};

struct EffectWeights
{
    void* owner;
    void* allocator;
    uint64_t flags;
    float* values;
    uint64_t capacity;
    uint32_t count;
};

inline void ClampWeight(float& weight, float minimum, float maximum)
{
    if (weight > maximum)
        weight = maximum;
    else if (!(weight >= minimum))
        weight = minimum;
}

struct WeightVisitor
{
    EffectSource* source;
    uint32_t* index;
    EffectWeights* weights;
    const float* decrement;
    bool* depleted;

    uint32_t lambda_6cca8e7b_op_call(const Effect* effect);
};

uint32_t WeightVisitor::lambda_6cca8e7b_op_call(const Effect* effect)
{
    bool found = false;
    if (effect->source == source)
    {
        EffectWeights* array = weights;
        const uint32_t position = *index;
        if (position < array->count && array->values[position] > 0.0f)
        {
            array->values[position] -= *decrement;
            *depleted = weights->values[*index] <= 0.0f;
            float& weight = weights->values[*index];
            const float upper = weights->values[*index];
            ClampWeight(weight, 0.0f, upper);
        }
        found = true;
    }
    else
    {
        ++*index;
    }
    return found ? 1u : 0u;
}
}   // namespace f4m_1400c9c30

// @f4 0x1400c9cf0
// <lambda_fc3a8d3df2501cd0ab0f488bccf7a5db>::<lambda_fc3a8d3df2501cd0ab0f488bccf7a5db>   extradataobjects.cpp:6287
namespace f4m_1400c9cf0 {
void* lambda_fc3a8d3d_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400c9cf0

// @f4 0x1400c9d00
// <lambda_fc3a8d3df2501cd0ab0f488bccf7a5db>::operator()   extradataobjects.cpp:6284
namespace f4m_1400c9d00 {
extern "C" void ExtraObjectBreakable_BreakOffBody(void* p);
int lambda_fc3a8d3d_op_call(void** a) { ExtraObjectBreakable_BreakOffBody(*a); return 1; }
}   // namespace f4m_1400c9d00

// @f4 0x1400c9d40
// <lambda_75d339864069ebfcdeb61a1815593436>::operator()   extradataobjects.cpp:6306
namespace f4m_1400c9d40 {
struct WeightSource;

// BSTArray<float>: the shared heap block followed by the element count.
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase
{
    float* items() const { return static_cast<float*>(data); }

    // Grows the array by one slot and stores the value in it.
    void PushBack(const float& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(float));
        if (index != (uint32_t)-1)
            new (&items()[index]) float(value);
    }
};

// Collector of weights.
struct WeightCollector
{
    uint8_t unk00[0x18];
    FloatArray weights;  // 0x18
};

// State shared with the per-item callback.
struct WeightVisit
{
    WeightCollector* collector;
    bool* valid;  // 0x08
};

extern const float DAT_1436d2ea0;

float bhkNPCollisionObject_GetMassFromSystemData(WeightSource* source);

// Records the item's scaled weight, or marks the collection invalid for a non-positive weight;
// returns true when the walk should stop.
bool lambda_75d33986_op_call(WeightVisit* visit, WeightSource* source)
{
    float weight = bhkNPCollisionObject_GetMassFromSystemData(source);
    if (weight > 0.0f)
        visit->collector->weights.PushBack(weight * DAT_1436d2ea0);
    else
        *visit->valid = false;
    return *visit->valid == false;
}
}   // namespace f4m_1400c9d40

// @f4 0x1400c9df0
// <lambda_c0aa17bd2272c43a0deb7a1744e699ab>::operator()   extradataobjects.cpp:6339
namespace f4m_1400c9df0 {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

int32_t lambda_c0aa17bd_op_call(ScrapPointerArray** self, void* item)
{
    if (item) {
        ScrapPointerArray* a = *self;
        uint32_t capacity = a->allocator.capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&a->allocator);
        uint32_t index = a->base.AddUninitialized(functor, capacity, 8);
        if (index != (uint32_t)-1) {
            void** slot = static_cast<void**>(a->allocator.data) + index;
            if (slot)
                *slot = item;
        }
    }
    return 0;
}
}   // namespace f4m_1400c9df0

// @f4 0x1400c9e80
// <lambda_164968e42866d2e63fa94c4e5f731f57>::operator()   extradataobjects.cpp:6350
namespace f4m_1400c9e80 {
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

struct TESForm;

struct FormCollector {
    uint32_t lambda_164968e4_op_call(TESForm* form);

    BSScrapArray<TESForm*>* forms;
};

// Collects the form and continues.
uint32_t FormCollector::lambda_164968e4_op_call(TESForm* form) {
    forms->push_back(form);
    return 2;
}
}   // namespace f4m_1400c9e80

// @f4 0x1400c9f20
// <lambda_4aba0cd22b25d79c7fed5fcadbc93814>::operator()   extradataobjects.cpp:6363
namespace f4m_1400c9f20 {
struct IntArray {
    int* data;
    int size;
    unsigned capacity;
};

struct Holder {
    void** current;
    IntArray* array;
};

extern char hkContainerHeapAllocator_s_alloc;
int* bhkNPCollisionObject_GetBodyId(void* key, void* out);
void hkArrayUtil_reserveMore(void* table, IntArray* array, int elemSize);

int lambda_4aba0cd2_op_call(Holder* self, void* key) {
    if (key != *self->current) {
        void* scratch;
        int* value = bhkNPCollisionObject_GetBodyId(key, &scratch);
        IntArray* array = self->array;
        if (array->size == (array->capacity & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);
        int* slot = &array->data[array->size];
        if (slot)
            *slot = *value;
        array->size++;
    }
    return 0;
}
}   // namespace f4m_1400c9f20

// @f4 0x1400c9fa0
// <lambda_d2bf2f598ffecde3304de1a04841b5f1>::operator()   extradataobjects.cpp:6403
namespace f4m_1400c9fa0 {
int lambda_d2bf2f59_op_call(void* a, void* p) {
    void** vt = *(void***)p;
    void* self = p;
    ((void(*)(void*, int))vt[52])(self, 0);
    return 0;
}
}   // namespace f4m_1400c9fa0

// @f4 0x1400c9fc0
// <lambda_d2bf2f598ffecde3304de1a04841b5f1>::<helper_func_cdecl>   extradataobjects.cpp:6406
namespace f4m_1400c9fc0 {
int lambda_d2bf2f59(void* p) {
    void** vt = *(void***)p;
    ((void(*)(void*, int))vt[52])(p, 0);
    return 0;
}
}   // namespace f4m_1400c9fc0

// @f4 0x1400ca4e0
// <lambda_3072b2c4318fcb5ec0124d5e803e5f91>::operator()   extradataobjects.cpp:6549
namespace f4m_1400ca4e0 {
struct CallbackContext;
struct PhysicsAttachment;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSMagicShaderParticles_Remove(PhysicsAttachment* attachment);
void BSMagicShaderParticles_dtor(PhysicsAttachment* attachment);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

uint32_t lambda_3072b2c4_op_call(CallbackContext* context, PhysicsAttachment** entry)
{
    BSMagicShaderParticles_Remove(*entry);
    PhysicsAttachment* attachment = *entry;
    if (attachment)
    {
        BSMagicShaderParticles_dtor(attachment);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, attachment, false);
    }
    return 1;
}
}   // namespace f4m_1400ca4e0

// @f4 0x1400ca540
// <lambda_3072b2c4318fcb5ec0124d5e803e5f91>::<helper_func_cdecl>   extradataobjects.cpp:6553
namespace f4m_1400ca540 {
extern "C" {
void BSMagicShaderParticles_Remove(void* object);
void BSMagicShaderParticles_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

// src: reasoned name from object cleanup and manager release
int ReleaseManagedObject(void** slot)
{
    BSMagicShaderParticles_Remove(*slot);

    void* object = *slot;
    if (object) {
        BSMagicShaderParticles_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return 1;
}
}   // namespace f4m_1400ca540

// @f4 0x1400ca5b0
// <lambda_843c60b0812a9ca0a45449253c30cf7f>::operator()   extradataobjects.cpp:6559
namespace f4m_1400ca5b0 {
struct ArrayOwner;
struct EntryArray;
struct FixedString;
struct CleanupContext {};

const FixedString* BGSMaterialType_GetModelForBreakableFX(const ArrayOwner* owner);
uint32_t BSFixedString_QLength(const FixedString* name);
uint32_t BSTArray_ForEach_2(EntryArray* entries, CleanupContext* context);
EntryArray* BSTSmallArray_scalar_deleting_destructor(EntryArray* entries, uint32_t deleteFlags);

struct ArrayCleanupVisitor
{
    uint32_t lambda_843c60b0_op_call(const ArrayOwner* owner, EntryArray* entries);
};

uint32_t ArrayCleanupVisitor::lambda_843c60b0_op_call(const ArrayOwner* owner, EntryArray* entries)
{
    if (owner && entries && BSFixedString_QLength(BGSMaterialType_GetModelForBreakableFX(owner)))
    {
        CleanupContext context;
        BSTArray_ForEach_2(entries, &context);
        BSTSmallArray_scalar_deleting_destructor(entries, 1);
    }
    return 1;
}
}   // namespace f4m_1400ca5b0

// @f4 0x1400ca610
// <lambda_843c60b0812a9ca0a45449253c30cf7f>::<helper_func_cdecl>   extradataobjects.cpp:6575
namespace f4m_1400ca610 {
extern void* BGSMaterialType_GetModelForBreakableFX(void*);
extern int BSFixedString_QLength(void*);
extern void BSTArray_ForEach_2(void*, void*);
extern void BSTSmallArray_scalar_deleting_destructor(void*, int);

int lambda_843c60b0(void* p1, void* p2)
{
    if (p1 && p2) {
        int v = BSFixedString_QLength(BGSMaterialType_GetModelForBreakableFX(p1));
        if (v) {
            uint64_t out;
            BSTArray_ForEach_2(p2, &out);
            BSTSmallArray_scalar_deleting_destructor(p2, 1);
        }
    }
    return 1;
}
}   // namespace f4m_1400ca610

// @f4 0x1400ca670
// <lambda_8c4f383ccd74d8b233d08e43f99a2b82>::operator()   extradataobjects.cpp:6565
namespace f4m_1400ca670 {
struct MemoryManager;
struct ObjectVisitor;
struct ManagedAttachment;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSMagicShaderParticles_Remove(ManagedAttachment* attachment);
void BSMagicShaderParticles_dtor(ManagedAttachment* attachment);

int lambda_8c4f383c_op_call(ObjectVisitor* visitor, ManagedAttachment* attachment)
{
    if (attachment)
    {
        BSMagicShaderParticles_Remove(attachment);
        BSMagicShaderParticles_dtor(attachment);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, attachment, false);
    }
    return 1;
}
}   // namespace f4m_1400ca670

// @f4 0x1400ca6d0
// <lambda_8c4f383ccd74d8b233d08e43f99a2b82>::<helper_func_cdecl>   extradataobjects.cpp:6565
namespace f4m_1400ca6d0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct ListedItem;

void BSMagicShaderParticles_Remove(ListedItem* item);
void BSMagicShaderParticles_dtor(ListedItem* item);

// Per-item callback: tears the item down and frees it; always continues (1).
uint32_t lambda_8c4f383c(ListedItem* item)
{
    if (item)
    {
        BSMagicShaderParticles_Remove(item);
        BSMagicShaderParticles_dtor(item);
        GameHeapFree(item);
    }
    return 1;
}
}   // namespace f4m_1400ca6d0

// @f4 0x1400ca740
// <lambda_c0e18d650e9299a92d952a4f81e3354a>::operator()   extradataobjects.cpp:6586
namespace f4m_1400ca740 {
// One 0x18-byte entry of the table's bucket chains.  src: reasoned name
struct HashEntry
{
    unsigned long long key;    // 0x00
    unsigned long long value;  // 0x08
    HashEntry* next;           // 0x10
};

// The object this timer ticks.  src: reasoned name
struct TickedObject
{
    void* m_job;                       // 0x00
    unsigned long long m_key;          // 0x08
    unsigned long long m_field10;      // 0x10
    unsigned long long m_field18;      // 0x18
    bool m_field20;                    // 0x20
};

extern "C" unsigned long long DAT_145b5b6d8;
extern "C" HashEntry* DAT_1436d2f08;
extern "C" unsigned int DAT_1436d2eec;
extern "C" HashEntry* DAT_1436d2ef8;

extern "C" void BSMagicShaderParticles_Stop(void* job);
extern "C" void BSMagicShaderParticles_Remove(void* job);
extern "C" void BSCRC32_GenerateCRC(unsigned int* hash, unsigned long long key, unsigned int seed);
extern "C" void BSTArray_Add_4(void* value, TickedObject* self);

// Finds the entry with the key inside the bucket the hash selects.
static inline bool FindEntry(HashEntry* data, unsigned int bucketCount, HashEntry* chainEnd,
                             const unsigned long long* key, unsigned int hash, HashEntry** out)
{
    HashEntry* result = 0;
    if (data != 0)
    {
        HashEntry* entry = &data[(bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0)
        {
            unsigned long long lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != chainEnd);
        }
    }
    bool found = result != 0;
    if (found)
        *out = result;
    return found;
}

// Ticks one entry of the update list, running its job and dispatch when its
// time has come.
int lambda_c0e18d65_op_call(void* unused, TickedObject* self, bool* out)
{
    if (self->m_field10 <= DAT_145b5b6d8)
    {
        *out = true;
        if (self->m_job)
        {
            BSMagicShaderParticles_Stop(self->m_job);
            BSMagicShaderParticles_Remove(self->m_job);
        }

        unsigned int hash;
        BSCRC32_GenerateCRC(&hash, self->m_key, 0);

        HashEntry* entry;
        if (FindEntry(DAT_1436d2f08, DAT_1436d2eec, DAT_1436d2ef8, &self->m_key, hash, &entry)
            && entry->value != 0)
            BSTArray_Add_4((void*)entry->value, self);
    }
    else
    {
        if (!self->m_field20 && self->m_field18 <= DAT_145b5b6d8)
        {
            self->m_field20 = true;
            if (self->m_job)
                BSMagicShaderParticles_Stop(self->m_job);
        }
    }
    return 1;
}
}   // namespace f4m_1400ca740

// @f4 0x1400ca860
// BreakableFXManager::RequestParticleFX   extradataobjects.cpp:6622
namespace f4m_1400ca860 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class NiNode;
class BGSMaterialType {
public:
  static BGSMaterialType *GetMaterialFromID(unsigned);
};
class BSMagicShaderParticles {
public:
  void Apply(NiNode *, unsigned);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace BreakableFXManager {
struct ActiveFX {
  BSMagicShaderParticles *pBreakableParticles;
  const BGSMaterialType *pMaterialType;
  unsigned __int64 ullExpireTime, ullStopTime;
  bool bStopped;
};
} // namespace BreakableFXManager
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

typedef BSTSmallArray<BSMagicShaderParticles *, 5> ParticlePool;
struct EffectBucket {
  const BGSMaterialType *key;
  ParticlePool *effects;
  EffectBucket *next;
};
extern unsigned DAT_1436d2eec;
extern EffectBucket *DAT_1436d2ef8, *DAT_1436d2f08;
inline bool FindEffects(const BGSMaterialType *const &key,
                        ParticlePool *&result) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
  EffectBucket *found = 0;
  if (DAT_1436d2f08) {
    EffectBucket *entry = DAT_1436d2f08 + ((DAT_1436d2eec - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != DAT_1436d2ef8);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(const BreakableFXManager::ActiveFX &effect) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(effect));
    new (static_cast<BreakableFXManager::ActiveFX *>(data) + index)
        BreakableFXManager::ActiveFX(effect);
  }
};
extern long BreakableFXManager_ActiveFXLock;
extern EffectArray BreakableFXManager_ActiveBreakableFXA;
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_1436d2eb8, DAT_1436d2ed0;
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400ca860
void RequestParticleFX(unsigned auiMaterialType, NiNode &arNode) {
  const BGSMaterialType *material =
      BGSMaterialType::GetMaterialFromID(auiMaterialType);
  if (!material)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&BreakableFXManager_ActiveFXLock, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  ParticlePool *pool;
  if (FindEffects(material, pool) && pool) {
    unsigned count = pool->size;
    if (count && pool->data()[count - 1]) {
      BreakableFXManager::ActiveFX effect;
      effect.pBreakableParticles = pool->back();
      effect.pMaterialType = material;
      effect.ullExpireTime = DAT_145b5b6d8 + static_cast<unsigned __int64>(
                                                 DAT_1436d2eb8 * 1000.0f);
      effect.ullStopTime = DAT_145b5b6d8 + static_cast<unsigned __int64>(
                                               DAT_1436d2ed0 * 1000.0f);
      effect.bStopped = false;
      BreakableFXManager_ActiveBreakableFXA.Append(effect);
      effect.pBreakableParticles->Apply(&arNode, 0);
      --pool->size;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&BreakableFXManager_ActiveFXLock, 0);
}
} // namespace BreakableFXManager
}   // namespace f4m_1400ca860

// @f4 0x1400caaf0
// <lambda_eee3c07a0652645613a697406e8d2da1>::operator()   extradataobjects.cpp:6673
namespace f4m_1400caaf0 {
struct Key
{
    explicit Key(uint32_t id) : value(id) {}

    bool operator==(const Key& other) const { return value == other.value; }

    uint32_t value;
};

struct KeySource
{
    Key bhkNPCollisionObject_GetBodyId() const;
};

struct KeyArray;
struct ArrayAllocator;

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, KeyArray* array, uint32_t elementSize);

struct KeyArray
{
    Key* entries;
    int32_t count;
    int32_t capacityAndFlags;

    int32_t Find(const Key& key) const
    {
        for (int32_t index = 0; index < count; ++index)
        {
            if (entries[index] == key)
            {
                return index;
            }
        }
        return -1;
    }

    void Append(ArrayAllocator& allocator, const Key& key)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(&allocator, this, sizeof(Key));
        }

        new (&entries[count]) Key(key);
        ++count;
    }
};

struct KeyCollector
{
    const KeyArray* filter;
    KeyArray* matches;
};

int32_t lambda_eee3c07a_op_call(KeyCollector* collector, const KeySource* source)
{
    const Key key = source->bhkNPCollisionObject_GetBodyId();
    if (collector->filter->Find(key) != -1)
    {
        collector->matches->Append(hkContainerHeapAllocator_s_alloc, key);
    }
    return 0;
}
}   // namespace f4m_1400caaf0

// @f4 0x1400cabc0
// <lambda_e8289b397cb850cb7474f93b69ba9c5c>::operator()   extradataobjects.cpp:6824
namespace f4m_1400cabc0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hkMemoryAllocator;

struct bhkNPCollisionObject;

struct CollisionWorldArray
{
    void* data;
    int count;
    int capacityAndFlags;
    char pad14[4];
};

struct CollisionWorldHolder
{
    CollisionWorldArray* array;
};

struct Lambda1400cabc0
{
    CollisionWorldHolder* worldHolder;
    CollisionWorldArray* bodyIds;

    int operator()(bhkNPCollisionObject* apColObj);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern "C" void* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* obj);
extern "C" hknpBodyId* bhkNPCollisionObject_GetBodyId(const bhkNPCollisionObject* obj, hknpBodyId* result);
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);

// src: PC_PDB_2019 0x1400cabc0
int Lambda1400cabc0::operator()(bhkNPCollisionObject* apColObj)
{
    if (apColObj)
    {
        CollisionWorldHolder* holder = worldHolder;
        if (*(void**)holder == nullptr)
        {
            void* world = bhkNPCollisionObject_AccessWorld(apColObj);
            CollisionWorldHolder* target = worldHolder;
            *(void**)target = world;
        }

        hknpBodyId bodyId;
        hknpBodyId* id = bhkNPCollisionObject_GetBodyId(apColObj, &bodyId);

        CollisionWorldArray* array = bodyIds;
        int capacity = array->capacityAndFlags & 0x3fffffff;
        if (array->count == capacity)
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 4);
        }

        uint32_t* dest = (uint32_t*)array->data + array->count;
        if (dest)
        {
            *dest = id->value;
        }
        ++array->count;
    }
    return 0;
}
}   // namespace f4m_1400cabc0

// @f4 0x1400cac70
// <lambda_a9e2bb6b8b232f5976f7f62cec0fc0fd>::operator()   extradataobjects.cpp:7338
namespace f4m_1400cac70 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);
void InteractionUtils_CollectQualifyingSubgraphsForRace(uint64_t, uint32_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t lambda_a9e2bb6b_op_call(uint64_t *argument1,int64_t *argument2)

{
  char value1;
  
  if ((argument2 != (int64_t *)0x0) && (*(char *)((int64_t)argument2 + 0x1a) == '\x11')) {
    InteractionUtils_CollectQualifyingSubgraphsForRace((uint64_t)(argument2),(uint32_t)(2),(uint8_t)(0),(uint64_t)(0),(uint64_t)(*argument1),(uint64_t)(argument1[1]));
    value1 = (char)((*reinterpret_cast<const StoredCallback1*>((*argument2 + 0xe8)))((uint64_t)(argument2), (uint64_t)(0)));
    if (value1 != '\0') {
      InteractionUtils_CollectQualifyingSubgraphsForRace((uint64_t)(argument2),(uint32_t)(2),(uint8_t)(1),(uint64_t)(0),(uint64_t)(*argument1),(uint64_t)(argument1[1]));
    }
  }
  return 1;
}
}   // namespace f4m_1400cac70

// @f4 0x1400cad10
// <lambda_04931961f4a7cb79e38f6010a9e1b8dd>::operator()   extradataobjects.cpp:7352
namespace f4m_1400cad10 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern unsigned __int64 DAT_1458d0770;
void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_04931961_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	AnimationClipDataSingleton_QueueSubgraphAndOffsetData(DAT_1458d0770, auiArg1, apThis->p0->u18);
	return 1;
}
}   // namespace f4m_1400cad10

// @f4 0x1400cad50
// <lambda_2e1606e4687fd2c63c27a0e80928066d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400cad50 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2e1606e4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cad50

// @f4 0x1400cadd0
// <lambda_2724cb20f07940d6f7e5710f82d55389>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400cadd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_2724cb20_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cadd0

// @f4 0x1400cae50
// <lambda_f4992f9b1597fffc7025e320946cde86>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400cae50 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f4992f9b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400cae50

// @f4 0x1400caf00
// <lambda_ee788166254cda863ba74d4d543a5658>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400caf00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ee788166_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400caf00

// @f4 0x1400caf50
// <lambda_ee788166254cda863ba74d4d543a5658>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400caf50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ee788166(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400caf50

// @f4 0x1400cafd0
// <lambda_160836403affedbf88893c011faff041>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400cafd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_16083640_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400cafd0

// @f4 0x1400caff0
// <lambda_160836403affedbf88893c011faff041>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400caff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_16083640(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400caff0

// @f4 0x1400cb060
// <lambda_e8b425305d539600a9783620d3656b0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400cb060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e8b42530_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400cb060

// @f4 0x1400cb130
// <lambda_cd13122514fb04e28524a59bea7fa7ff>::operator()   aiprocess.h:1441
namespace f4m_1400cb130 {
class TESForm;
class FormEntryArray;

struct FormEntry1400cb130 {
    TESForm* form;
};

struct FormTypeCollector1400cb130 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add_5(FormEntryArray* output, const FormEntry1400cb130* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400cb130(FormTypeCollector1400cb130* collector, const FormEntry1400cb130& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add_5(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400cb130

// @f4 0x1400cb170
// <lambda_f4677c042adfa3b00f9a63d7784aa122>::operator()   aiprocess.h:1453
namespace f4m_1400cb170 {
// Callback: runs BSTArray_Add_6 on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void BSTArray_Add_6();
};

struct CallbackContext
{
	uint32_t lambda_f4677c04_op_call();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::lambda_f4677c04_op_call()
{
	(*target)->BSTArray_Add_6();
	return 1;
}
}   // namespace f4m_1400cb170

// @f4 0x1400cb1b0
// <lambda_d00f275100f65bcf5064a7d30370d042>::operator()   aiprocess.h:1441
namespace f4m_1400cb1b0 {
struct Form_1400cb1b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1400cb1b0
{
    void* unk00;
};

void BSTArray_Add_6(void* collector, Form_1400cb1b0** form);

struct Functor_1400cb1b0
{
    const uint8_t* formType;
    Collector_1400cb1b0** collector;

    uint32_t operator()(Form_1400cb1b0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_6((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_d00f2751_op_call(Functor_1400cb1b0* self, Form_1400cb1b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1400cb1b0

// @f4 0x1400cb3b0
// BSTArray<ExtraPowerLinks::Element,BSTArrayHeapAllocator>::Add<unsigned int,int>   bstarray.inl:641
namespace f4m_1400cb3b0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	unsigned int u4;
};



unsigned int BSTArray_Add_7(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u4 = (unsigned int)auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1400cb3b0

// @f4 0x1400cb420
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::Add<unsigned int,Actor *,float>   bstarray.inl:653
namespace f4m_1400cb420 {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third);

private:
    // src: PC_PDB_2019
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second, A3 third);
};

class Actor;

// src: PC_PDB_2019
struct MarkerUsedData {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

// src: PC_PDB_2019 0x1400cb420
template <>
template <>
uint32_t BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::Add<unsigned int, Actor*, float>(unsigned int first, Actor* second, float third)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(MarkerUsedData));
    if (index != 0xFFFFFFFF) {
        ConstructItems<unsigned int, Actor*, float>(index, 1, first, second, third);
    }
    return index;
}
}   // namespace f4m_1400cb420

// @f4 0x1400cb4b0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::Add<BGSKeyword *,TESObjectREFR *>   bstarray.inl:641
namespace f4m_1400cb4b0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct PairElement_1400cb4b0
{
    void* first;
    void* second;
};

struct PairArray_1400cb4b0 : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t BSTArray_Add_8(void* first, void* second);
};

uint32_t PairArray_1400cb4b0::BSTArray_Add_8(void* first, void* second)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(PairElement_1400cb4b0));
    if (index != 0xffffffff)
    {
        PairElement_1400cb4b0* element = &((PairElement_1400cb4b0*)GetData())[index];
        if (element)
        {
            element->first = first;
            element->second = second;
        }
    }
    return index;
}
}   // namespace f4m_1400cb4b0

// @f4 0x1400cb6b0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,int>   bstarray.inl:641
namespace f4m_1400cb6b0 {
// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t Add(Handle key, int value);
};

uint32_t Container::Add(Handle key, int value)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, key, value);
    }
    return index;
}
}   // namespace f4m_1400cb6b0

// @f4 0x1400cb720
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>   bstarray.inl:641
namespace f4m_1400cb720 {
// twin propagate: copied from matched 0x1400cb6b0 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t BSTArray_Add_11(Handle key, int value);
};

uint32_t Container::BSTArray_Add_11(Handle key, int value)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, key, value);
    }
    return index;
}
}   // namespace f4m_1400cb720

// @f4 0x1400cb790
// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   bstarray.inl:629
namespace f4m_1400cb790 {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

struct ScrapHeap;
struct TESObjectREFR;

// BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    KeywordFormArray* allocator;
};

// BSHandleRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}
    uint32_t m_uiRefCount;  // +8

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void* vftable;
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;   // +0x20
    char pad30[0x20];
    IKeywordFormBase keywordForm;        // +0x50
};

// BSPointerHandleSmartPointer  // src: PDB 1.10.155
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...>>  // src: PDB 1.10.155
uint32_t BSTArray_Add_12(KeywordFormArray* this_, const BSPointerHandleSmartPointer& aP0)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c49db8;
    arFunctor.allocator = this_;
    uint32_t capacity = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), capacity, 8);

    if (index != 0xFFFFFFFFu)
    {
        TESObjectREFR* pObject = aP0.m_pObject;
        if (pObject != nullptr)
            pObject->handleRefObject.IncRefCount();
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = (pObject != nullptr) ? &pObject->keywordForm : nullptr;
        if (pObject != nullptr)
            pObject->handleRefObject.DecRefCount();
    }
    if (aP0.m_pObject != nullptr)
        aP0.m_pObject->handleRefObject.DecRefCount();
    return index;
}
}   // namespace f4m_1400cb790

// @f4 0x1400cb950
// ArrayPartitionRecursive<ExtraLinkedRef::LinkedRef,ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:49
namespace f4m_1400cb950 {
class BGSKeyword;
class TESObjectREFR;
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
        bool operator>(const LinkedRef& pivot) const {
            return ref == pivot.ref ? keyword > pivot.keyword : ref > pivot.ref;
        }
    };
};
template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value > pivot; }
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heapStorage;
        unsigned char localStorage[Bytes];
    };
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) {
        return static_cast<T*>(local ? localStorage : heapStorage)[index];
    }
};

extern void BSTArrayInternal_SwapElements(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1400cb950
unsigned ArrayPartitionRecursive(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>& arArray,
                                 const ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef ExtraLinkedRef::LinkedRef Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  Item temporary;
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot))
      --last;
    while (left < last && !arFunctor(arArray[left], pivot))
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary,
                sizeof(temporary));
  return last;
}
}   // namespace f4m_1400cb950

// @f4 0x1400cbb40
// ArrayQuickSortRecursive<ExtraLinkedRef::LinkedRef,ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:75
namespace f4m_1400cbb40 {
// ArrayQuickSortRecursive_2: sorts the items from index low to index high (inclusive) with a quicksort; ArrayPartitionRecursive_2
// partitions the range and returns the pivot's index. The array and the comparison are private stand-ins.

class Comparison;

struct SortedArray
{
    uint32_t ArrayPartitionRecursive_2(Comparison* comparison, uint32_t low, uint32_t high);
    void ArrayQuickSortRecursive_2(Comparison* comparison, uint32_t low, uint32_t high);

    uint8_t unknown000[0x18];
    uint32_t size;
};

void SortedArray::ArrayQuickSortRecursive_2(Comparison* comparison, uint32_t low, uint32_t high)
{
    if (low < high)
    {
        uint32_t pivot = ArrayPartitionRecursive_2(comparison, low, high);
        if (pivot != 0)
            ArrayQuickSortRecursive_2(comparison, low, pivot - 1);
        if (pivot < size - 1)
            ArrayQuickSortRecursive_2(comparison, pivot + 1, high);
    }
}
}   // namespace f4m_1400cbb40

// @f4 0x1400cbdc0
// CompareArrays<BSTTuple<BGSKeyword const *,bool>,ArrayEqualFunctor<BSTTuple<BGSKeyword const *,bool>,BSTTuple<BGSKeyword const *,bool> >,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:495
namespace f4m_1400cbdc0 {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cbdc0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, ArrayEqualFunctor<KeywordItem, KeywordItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&, const ArrayEqualFunctor<KeywordItem, KeywordItem>&);
}   // namespace f4m_1400cbdc0

// @f4 0x1400cbe30
// CompareArrays<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:511
namespace f4m_1400cbe30 {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cbe30
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&);
}   // namespace f4m_1400cbe30

// @f4 0x1400cbea0
// CompareArrays<ExtraLinkedRef::LinkedRef,ArrayEqualFunctor<ExtraLinkedRef::LinkedRef,ExtraLinkedRef::LinkedRef>,BSTSmallArrayHeapAllocator<16>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:495
namespace f4m_1400cbea0 {
class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template<class Left, class Right>
struct ArrayEqualFunctor {
    bool operator()(const Left& left, const Right& right) const {
        return left == right;
    }
};

template<class T, class Compare, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbea0
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray, const Compare& arFunctor)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&, const ArrayEqualFunctor<Link, Link>&);
}   // namespace f4m_1400cbea0

// @f4 0x1400cbf20
// CompareArrays<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:511
namespace f4m_1400cbf20 {
class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template<class T, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbf20
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&);
}   // namespace f4m_1400cbf20

// @f4 0x1400cbfa0
// CompareArrays<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointer   bstarrayalg.inl:495
namespace f4m_1400cbfa0 {
// src: reasoned name
bool AreUInt32ArraysEqual(const BSTArrayHeapAllocator* left,
                          const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        bool equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            equal = static_cast<const uint32_t*>(left->data)[index] ==
                    static_cast<const uint32_t*>(right->data)[index];
        }
        return equal;
    }
    return false;
}
}   // namespace f4m_1400cbfa0

// @f4 0x1400cc000
// CompareArrays<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:511
namespace f4m_1400cc000 {
// src: reasoned name
bool EqualUInt32Arrays(const BSTArrayHeapAllocator* left, const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        equal = true;
        for (uint32_t i = 0; i < count && equal; ++i) {
            equal = static_cast<const uint32_t*>(left->data)[i] ==
                    static_cast<const uint32_t*>(right->data)[i];
        }
    }

    return equal;
}
}   // namespace f4m_1400cc000

// @f4 0x1400cc060
// CompareArrays<BGSObjectInstance,ArrayEqualFunctor<BGSObjectInstance,BGSObjectInstance>,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:495
namespace f4m_1400cc060 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc060
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&, const ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>&);
}   // namespace f4m_1400cc060

// @f4 0x1400cc0d0
// CompareArrays<BGSObjectInstance,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:511
namespace f4m_1400cc0d0 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc0d0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&);
}   // namespace f4m_1400cc0d0

// @f4 0x1400cc140
// CompareArrays<ExtraAttachedArrows3D::DataItem,ArrayEqualFunctor<ExtraAttachedArrows3D::DataItem,ExtraAttachedArrows3D::DataItem>,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:495
namespace f4m_1400cc140 {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc140
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, ArrayEqualFunctor<ArrowItem, ArrowItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&, const ArrayEqualFunctor<ArrowItem, ArrowItem>&);
}   // namespace f4m_1400cc140

// @f4 0x1400cc1b0
// CompareArrays<ExtraAttachedArrows3D::DataItem,BSTArrayHeapAllocator,BSTArrayHeapAllocator>   bstarrayalg.inl:511
namespace f4m_1400cc1b0 {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc1b0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&);
}   // namespace f4m_1400cc1b0

// @f4 0x1400cc580
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_c0e18d650e9299a92d952a4f81e3354a> >   bstarray.h:614
namespace f4m_1400cc580 {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BreakableFXManager {
    // One playing effect. Only its size (0x28) is used here; the field meanings are not confirmed.
    struct ActiveFX {
        void* fx;
        void* owner;
        void* node;
        void* effect;
        void* sound;
    };
}

// Stand-in for the lambda type of the original call site (it has no name in source).
struct ActiveFXRemoveTest;
// The lambda's operator(): sets abDelete for an entry to remove, returns Stop to end the walk.
BSContainer::ForEachResult lambda_c0e18d65_op_call(const ActiveFXRemoveTest* functor, BreakableFXManager::ActiveFX* item, bool& abDelete);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };


    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

struct ActiveFXRemoveTest {
};

// src: PC_PDB_2019 0x1400cc580
template <>
template <>
void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::ConditionalRemove<ActiveFXRemoveTest>(const ActiveFXRemoveTest& aFunctor, bool abRemoveFast)
{
    iterator it(this, 0);
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (it != iterator(this, size) && result == BSContainer::Continue) {
        bool bshouldDelete = false;
        result = lambda_c0e18d65_op_call(&aFunctor, it.ptr, bshouldDelete);
        if (bshouldDelete) {
            uint32_t index;
            if (abRemoveFast) {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveFast(index, 1);
                it = iterator(this, index);
            } else {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveAt(index, 1);
                it = iterator(this, index);
            }
        } else {
            it.ptr++;
        }
    }
}
}   // namespace f4m_1400cc580

// @f4 0x1400cd480
// BSTObjectArena<SubgraphHandle,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTSmallArrayHeapAllocator<8> >   bstobjectarena.h:259
namespace f4m_1400cd480 {
// src: PC_PDB_2019 (SubgraphHandle: one 64-bit handle)
struct SubgraphHandle
{
    // Q14: a user copy assignment (same effect as the implicit one); the implicit one gives the index
    // zero-extension after the buffer select instead of before it.
    SubgraphHandle& operator=(const SubgraphHandle& arRHS)
    {
        uiHandle = arRHS.uiHandle;
        return *this;
    }

    uint64_t uiHandle;
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x1400cd480
template <>
template <>
bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400cd480

// @f4 0x1400cd6e0
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTSmallArrayHeapAllocator<112> >   bstobjectarena.h:259
namespace f4m_1400cd6e0 {
// src: PC_PDB_2019 (SubGraphData, 0x70 bytes; operator= is out of line, 0x1400314b0)
struct SubGraphData
{
    SubGraphData& operator=(const SubGraphData& arRHS);

    uint64_t uiData[14];
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x1400cd6e0
template <>
template <>
bool BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<112> >(BSTArray<SubGraphData, BSTSmallArrayHeapAllocator<112> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400cd6e0

// @f4 0x1400cd930
// BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTArrayHeapAllocator>   bstobjectarena.h:259
namespace f4m_1400cd930 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);
    const char* pData;
};

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->capacity;
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x1400cd930
template <>
template <>
bool BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1400cd930

// @f4 0x1400cdb50
// Find<DismemberedLimb *,<lambda_284f4b21271a111bb66585e4879fe406>,BSTArrayHeapAllocator,enum BGSBodyPartDefs::LIMB_ENUM>   bstarrayalg.h:197
namespace f4m_1400cdb50 {
struct Elem { char pad[0x24]; uint8_t f24; };
uint32_t Find_f(char* self, uint32_t* value, uint32_t start)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = start; i < size; ++i) {
        if (idx != 0xffffffff) break;
        Elem* e = (Elem*)((void**)(*(void**)self))[i];
        if (e && e->f24 == *value) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdb50

// @f4 0x1400cdcc0
// Find<ExtraGuardedRefData::GuardInfo,bool (__cdecl*)(ExtraGuardedRefData::GuardInfo const &,unsigned int const &),BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_1400cdcc0 {
typedef bool (*ArrayElementPredicate)(const void* element, const void* key);

// src: reasoned name; finds the first matching 24-byte element at or after the starting index.
uint32_t FindArrayElementIndex(const BSTArrayHeapAllocator* allocator, const void* key,
                               uint32_t startIndex, const ArrayElementPredicate* predicate)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(allocator + 1)->size;
    uint32_t match = UINT32_MAX;

    for (uint32_t index = startIndex; index < count && match == UINT32_MAX; ++index) {
        const unsigned char* elements = static_cast<const unsigned char*>(allocator->data);
        if ((*predicate)(elements + static_cast<size_t>(index) * 24, key)) {
            match = index;
        }
    }

    return match;
}
}   // namespace f4m_1400cdcc0

// @f4 0x1400cdd30
// Find<ExtraGuardedRefData::GuardInfo,ArrayEqualFunctor<ExtraGuardedRefData::GuardInfo,ExtraGuardedRefData::GuardInfo>,BSTArrayHeapAllocator,ExtraGuardedRefData::GuardInfo>   bstarrayalg.h:197
namespace f4m_1400cdd30 {
struct E3 { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t Find_4(char* self, E3* value, uint32_t start)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = start; i < size; ++i) {
        if (idx != 0xffffffff) break;
        E3* e = &((E3*)(*(void**)self))[i];
        if (e->a == value->a && e->b == value->b && e->c == value->c) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdd30

// @f4 0x1400cdd90
// Find<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator,ExtraGuardedRefData::GuardInfo>   bstarrayalg.h:220
namespace f4m_1400cdd90 {
struct E3 { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t Find_5(char* self, E3* value)
{
    uint32_t size = *(uint32_t*)(self + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (idx != 0xffffffff) break;
        E3* e = &((E3*)(*(void**)self))[i];
        if (e->a == value->a && e->b == value->b && e->c == value->c) idx = i;
    }
    return idx;
}
}   // namespace f4m_1400cdd90

// @f4 0x1400cdfd0
// FindFirstGreaterEqualSorted<BGSRefAliasInstanceData,int __cdecl(BGSRefAliasInstanceData const &,BGSRefAliasInstanceData const &),BSTArrayHeapAllocator,BGSRefAliasInstanceData>   bstarrayalg.inl:262
namespace f4m_1400cdfd0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x1400cdfd0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1400cdfd0

// @f4 0x1400ce070
// FindFirstGreaterEqualSorted<BGSRefAliasInstanceData,int __cdecl(BGSRefAliasInstanceData const &,BGSRefAliasInstanceData const &),BSTArrayHeapAllocator,BGSRefAliasInstanceData>   bstarrayalg.inl:210
namespace f4m_1400ce070 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x1400ce070
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1400ce070(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1400ce070<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1400ce070

// @f4 0x1400ce110
// BSTArray<SubgraphIdentifier,BSScrapArrayAllocator>::ForEach<<lambda_04931961f4a7cb79e38f6010a9e1b8dd> >   bstarray.h:700
namespace f4m_1400ce110 {
extern "C" void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void* manager, void** item, void* value);

extern "C" void* DAT_1458d0770;

class ItemList
{
public:
    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

class Value
{
public:
    uint8_t unknown000[0x18];
    void* unknown018;
};

uint32_t BSTArray_ForEach_3(ItemList* list, Value* const& value)
{
    void** begin = list->count == 0 ? 0 : list->items;
    void** end = list->count == 0 ? 0 : list->items + list->count;
    for (void** item = begin; item != end; ++item)
    {
        AnimationClipDataSingleton_QueueSubgraphAndOffsetData(DAT_1458d0770, item, value->unknown018);
    }
    return 1;
}
}   // namespace f4m_1400ce110

// @f4 0x1400ce190
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::ForEach<<lambda_3072b2c4318fcb5ec0124d5e803e5f91> >   bstarray.h:700
namespace f4m_1400ce190 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void Deallocate(void* apObject, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSMagicShaderParticles
{
public:
    void Remove();
    ~BSMagicShaderParticles();
};

struct Element
{
    BSMagicShaderParticles* p; // +0x00
    char pad008[0x20];         // total 0x28
};

struct ElementArray
{
    Element* data;     // +0x00
    void* pad008;
    uint32_t count;    // +0x10

    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }
};

int BSTArray_ForEach_4(ElementArray* self)
{
    Element* it = self->begin();
    Element* end = self->end();
    while (it != end) {
        BSMagicShaderParticles* p = it->p;
        p->Remove();
        BSMagicShaderParticles* doomed = it->p;
        if (doomed) {
            doomed->~BSMagicShaderParticles();
            MemoryManager::GetSingleton().Deallocate(doomed, false);
        }
        ++it;
    }
    return 1;
}
}   // namespace f4m_1400ce190

// @f4 0x1400ce230
// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_4842ca247b187856c2181cd44d8d30bd> >   bstarray.h:700
namespace f4m_1400ce230 {
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// src: PC_PDB_2019 0x140411410 (TESObjectREFR::GetHandle)
RefrHandle* TESObjectREFR_GetHandle(TESObjectREFR* reference, RefrHandle* result) throw(); // Q14: The handle query does not throw.

// src: RTTI
class RefrInteraction
{
public:
    virtual ~RefrInteraction() throw();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }
    void Destroy() { delete this; }

    // src: reasoned accessor for the interaction target handle.
    RefrHandle GetTarget() const { return targetHandle; }

    // src: reasoned from the actor and target reference handles.
    long refCount;
    RefrHandle actorHandle;
    RefrHandle targetHandle;
};

// src: PC_PDB_2019 smart pointer specialization for RefrInteraction.
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCountPolicy> class BSTSmartPointer;

template<>
class BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            other.pPtr->IncRefCount();
    }

    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRefCount() == 0)
            pPtr->Destroy();
    }

    bool operator!() const { return pPtr == nullptr; }
    RefrInteraction* operator->() const { return pPtr; }

    RefrInteraction* pPtr;
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPtr;
typedef BSTArray<InteractionPtr, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 enum name, with values inferred from traversal.
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 iterator type name.
template<class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* element = nullptr) : element(element) {}

    bool operator!=(const T* finish) const { return element != finish; }
    T& operator*() const { return *element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

typedef BSTArrayIterator<InteractionPtr> InteractionIterator;

// src: reasoned names for the array's first and past-the-end iterators.
inline InteractionIterator begin(InteractionArray& interactions)
{
    InteractionPtr* first;
    if (!interactions.size)
        first = nullptr;
    else
        first = static_cast<InteractionPtr*>(interactions.data);
    return InteractionIterator(first);
}

inline const InteractionPtr* end(InteractionArray& interactions)
{
    if (!interactions.size)
        return nullptr;
    return static_cast<InteractionPtr*>(interactions.data) + interactions.size;
}

// src: reasoned comparison of encoded reference handles.
inline bool operator!=(const RefrHandle& left, const RefrHandle& right)
{
    return left.iBits != right.iBits;
}

// src: PC_PDB_2019 closure name, with captures inferred from the target check.
struct lambda_4842ca247b187856c2181cd44d8d30bd
{
    TESObjectREFR*& target;
    bool& allTargetsMatch;

    BSContainer::ForEachResult operator()(RefrInteraction* interaction) const
    {
        RefrHandle handle;
        if (!interaction || interaction->GetTarget() != *TESObjectREFR_GetHandle(target, &handle))
            allTargetsMatch = false;
        return allTargetsMatch ? BSContainer::Continue : BSContainer::Stop;
    }
};

// src: reasoned name for the retained interaction in one callback.
class RetainedInteraction
{
public:
    RetainedInteraction(RefrInteraction*& entry, const InteractionPtr& source) : entry(entry)
    {
        entry = source.pPtr;
        if (source.pPtr)
            source.pPtr->IncRefCount();
    }

    ~RetainedInteraction()
    {
        if (entry && entry->DecRefCount() == 0)
            entry->Destroy();
    }

private:
    RefrInteraction*& entry;
};

// src: PC_PDB_2019 0x1400ce230
BSContainer::ForEachResult BSTArray_ForEach(
    InteractionArray* interactions, const lambda_4842ca247b187856c2181cd44d8d30bd& functor)
{
    RefrInteraction* interaction;
    // Q14: Retain the iterator temporary through the traversal.
    InteractionIterator&& current = begin(*interactions);
    const InteractionPtr* const finish = end(*interactions);
    if (current != finish)
    {
        BSContainer::ForEachResult result;
        do
        {
            {
                RetainedInteraction retained(interaction, *current);
                result = functor(interaction);
            }
            if (result != BSContainer::Continue)
                break;
            ++current;
        } while (current != finish);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1400ce230

// @f4 0x1400ce340
// BSTArray<BSMagicShaderParticles *,BSTSmallArrayHeapAllocator<40> >::ForEach<<lambda_8c4f383ccd74d8b233d08e43f99a2b82> >   bstarray.h:700
namespace f4m_1400ce340 {
extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSMagicShaderParticles_Remove(void*);
void BSMagicShaderParticles_dtor(void*);
}

struct Functor {};

class Array
{
public:
    int BSTArray_ForEach_2(const Functor& functor);

    uint32_t flags;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x20];
    uint32_t count;
};

int Array::BSTArray_ForEach_2(const Functor& functor)
{
    (void)functor;

    uint8_t* begin;
    if (count == 0)
        begin = 0;
    else if ((flags & 0x80000000u) != 0)
        begin = (uint8_t*)this + 8;
    else
        begin = (uint8_t*)data;

    uint8_t* end = 0;
    if (count != 0)
    {
        uint8_t* base;
        if ((flags & 0x80000000u) != 0)
            base = (uint8_t*)this + 8;
        else
            base = (uint8_t*)data;
        end = base + (uint64_t)count * 8;
    }

    if (begin != end)
    {
        uint8_t* current = begin;
        do
        {
            void* particle = *(void**)current;
            if (particle != 0)
            {
                BSMagicShaderParticles_Remove(particle);
                BSMagicShaderParticles_dtor(particle);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, particle, false);
            }
            current += 8;
        } while (current != end);
    }
    return 1;
}
}   // namespace f4m_1400ce340

// @f4 0x1400ce400
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::AliasInstanceDataTranslator>   bstarray.h:676
namespace f4m_1400ce400 {
struct Record;

struct RecordEntry
{
    uint64_t key;
    Record* record;
    uint64_t attributes;
};

struct RecordArray
{
    RecordEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const RecordEntry* Begin() const
    {
        const RecordEntry* entry = 0;
        if (count)
            entry = entries;
        return entry;
    }

    const RecordEntry* End() const
    {
        const RecordEntry* end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

enum VisitResult
{
    ContinueVisit = 1
};

class RecordVisitor
{
public:
    virtual ~RecordVisitor();
    virtual VisitResult Visit(Record* record);
};

struct RecordVisitContext
{
    RecordVisitor* visitor;
};

VisitResult BSTArray_ForEach_5(const RecordArray* records, const RecordVisitContext& context)
{
    const RecordEntry* entry = records->Begin();
    const RecordEntry* end = records->End();

    if (entry != end)
    {
        VisitResult result;
        do
        {
            if (entry->record)
            {
                VisitResult callbackResult = context.visitor->Visit(entry->record);
                result = callbackResult;
                if (callbackResult != ContinueVisit)
                    return callbackResult;
            }
            else
            {
                result = ContinueVisit;
            }
            ++entry;
        }
        while (entry != end);
        return result;
    }

    return ContinueVisit;
}
}   // namespace f4m_1400ce400

// @f4 0x1400ce490
// BSTArray<ExtraAttachedArrows3D::DataItem,BSTArrayHeapAllocator>::ForEach<DataItemTraversalFunctor>   bstarray.h:676
namespace f4m_1400ce490 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A scene graph object.  src: RTTI
class NiAVObject;

// The arrows stuck in a reference.  src: RTTI
class ExtraAttachedArrows3D {
public:
    // One arrow.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct DataItem {
        // ExtraAttachedArrows3D::DataItem::FinishLoadGame  // src: modding community (Buffout 4 PDB)
        void ExtraAttachedArrows3D_DataItem_FinishLoadGame(NiAVObject* root);

        uint8_t storage[0x18];
    };
};

// Finishes loading each arrow, attached to the reference's 3D.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct DataItemTraversalFunctor {
    BSContainer::ForEachResult operator()(ExtraAttachedArrows3D::DataItem& item)
    {
        item.ExtraAttachedArrows3D_DataItem_FinishLoadGame(root);
        return BSContainer::kContinue;
    }

    NiAVObject* root;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::ForEach<DataItemTraversalFunctor>(DataItemTraversalFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (ExtraAttachedArrows3D::DataItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400ce490

// @f4 0x1400ce4f0
// TESDataHandler::ForEachFormOfType<<lambda_41d616da5f1e99a5fc907ff0b36b7749> >   tesdatahandler.h:413
namespace f4m_1400ce4f0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_41d616da_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_41d616da_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1400ce4f0

// @f4 0x1400ce560
// TESDataHandler::ForEachFormOfType<<lambda_a9e2bb6b8b232f5976f7f62cec0fc0fd> >   tesdatahandler.h:413
namespace f4m_1400ce560 {
// TESDataHandler::ForEachFormOfType<lambda> (0x1400ce560): collects the qualifying animation subgraphs of every race.

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESRace;
class IKeywordFormBase;
struct SubgraphIdentifier;

template <class T>
class BSScrapArray
{
public:
    char cData[0x20];
};

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role {};
}

namespace InteractionUtils
{
    bool CollectQualifyingSubgraphsForRace(const TESRace& arRace, BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFemale,
                                           const IKeywordFormBase* apKeywords, const BSScrapArray<const IKeywordFormBase*>& arKeywords,
                                           BSScrapArray<SubgraphIdentifier>& arSubgraphs);
}

class TESDataHandler
{
public:
    char cPad00[0x68];
    BSTArray<TESForm*> FormArrayA[159];   // 68
};

// The lambda: collects the qualifying subgraphs of each race (and of its female, for playable races).
struct CollectRaceSubgraphsLambda
{
    const BSScrapArray<const IKeywordFormBase*>& rKeywords;
    BSScrapArray<SubgraphIdentifier>& rSubgraphs;

    __forceinline bool operator()(TESForm* apForm) const
    {
        if (apForm->cFormType == 0x11)
        {
            const TESRace& rRace = *reinterpret_cast<const TESRace*>(apForm);
            InteractionUtils::CollectQualifyingSubgraphsForRace(rRace, BGSAnimationSubGraphDataSingleton::Role(2), false, 0, rKeywords, rSubgraphs);
            if (apForm->GetPlayable(0))
                InteractionUtils::CollectQualifyingSubgraphsForRace(rRace, BGSAnimationSubGraphDataSingleton::Role(2), true, 0, rKeywords, rSubgraphs);
        }
        return true;
    }
};

// src: PC_PDB_2019 0x1400ce560 (TESDataHandler::ForEachFormOfType<lambda>)
void TESDataHandler_ForEachFormOfType_2(TESDataHandler* apThis, ENUM_FORM_ID aeType, const CollectRaceSubgraphsLambda& arFunc)
{
    apThis->FormArrayA[aeType].ForEach(arFunc);
}
}   // namespace f4m_1400ce560

// @f4 0x1400ce630
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1505
namespace f4m_1400ce630 {
struct BGSSaveGameBuffer;

// src: PDB 1.10.155 - BGSSaveGameBuffer::SaveString
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* aBuffer, const char* aString, bool a_bHash);
// src: PDB 1.10.155 - BGSSaveGameBuffer::ExpandBuffer
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* aBuffer, unsigned int aSize);
// src: PDB 1.10.155 - BSFixedString::QString
const char* BSFixedString_QString(const BSFixedString* aString);

// src: PDB 1.10.155 - BGSSaveGameBuffer: the growable buffer a save writes its records into.
struct BGSSaveGameBuffer
{
	void** __vftable;              // 00
	char* pBuffer;                 // 08
	unsigned int iBufferSize;      // 10
	unsigned int iBufferPosition;  // 14

	void SaveString(const char* aString)
	{
		BGSSaveGameBuffer_SaveString(this, aString, false);
	}

	template <class T>
	void Write(T aValue)
	{
		unsigned int uiPosition = iBufferPosition + sizeof(T);
		if (uiPosition > iBufferSize)
			BGSSaveGameBuffer_ExpandBuffer(this, uiPosition);
		*reinterpret_cast<T*>(&pBuffer[iBufferPosition]) = aValue;
		iBufferPosition = uiPosition;
	}
};

// src: PDB 1.10.155 - ExtraAnimSounds::SoundData: the sound one node name maps to.
struct SoundData
{
	unsigned int refCount;      // 00
	unsigned int pad04;         // 04
	BSFixedString NodeName;     // 08
	unsigned int DescriptorID;  // 10
};

// src: PDB 1.10.155 - BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData>, ...>
struct ScatterEntry
{
	BSFixedString Key;      // 00
	SoundData* pValue;      // 08
	ScatterEntry* pNext;    // 10
};

// The value reaches Write through a forwarder so that its own load stays where the
// buffer reads put it.  // Q14: declared shaping
template <class T>
static void WriteValue(BGSSaveGameBuffer* aBuffer, const volatile T& aValue)
{
	aBuffer->Write(aValue);
}

// src: PDB 1.10.155 - the functor ExtraAnimSounds::SaveGame hands to ForEach.
class SaveSoundDataFunctor
{
public:
	BGSSaveGameBuffer** apSaveGameBuffer;   // 00

	void operator()(const ScatterEntry& aEntry) const
	{
		(*apSaveGameBuffer)->SaveString(BSFixedString_QString(&aEntry.Key));
		(*apSaveGameBuffer)->SaveString(BSFixedString_QString(&aEntry.pValue->NodeName));
		WriteValue(*apSaveGameBuffer, aEntry.pValue->DescriptorID);
	}
};

// src: PDB 1.10.155 - BSTScatterTableKernel<...>: slot count, free-slot bookkeeping and terminator.
class ScatterTableKernel
{
public:
	unsigned char gap0;         // 00
	unsigned int uiSize;        // 04
	unsigned int uiFree;        // 08
	unsigned int uiLastFree;    // 0C
	ScatterEntry* pTerminator;  // 10
};

// src: PDB 1.10.155 - BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData>, ...> >
class SoundDataTable : public ScatterTableKernel
{
public:
	// src: PC_PDB_2019 0x1400ce630 - ForEachImpl
	void BSTScatterTableBase_ForEachImpl(const SaveSoundDataFunctor& aFunctor) const;

	unsigned char gap18[8];   // 18  the table's allocator base
	ScatterEntry* pTable;     // 20
};

// A reading position over the slot array: the slot reached and the end of the array.
struct ScatterCursor
{
	ScatterEntry* entry;   // 00
	ScatterEntry* stop;    // 08

	ScatterCursor() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(ScatterEntry* current, ScatterEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterCursor tableBegin(const SoundDataTable* table)
{
	ScatterEntry* entries = table->pTable;
	ScatterCursor it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterCursor tableEnd(const SoundDataTable* table)
{
	ScatterEntry* entries = table->pTable;
	ScatterCursor it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// src: PC_PDB_2019 0x1400ce630 - BSTScatterTableBase<...>::ForEachImpl<<lambda_16ee2c427cd40dc5fd65c8f5d03528f0> >
void SoundDataTable::BSTScatterTableBase_ForEachImpl(const SaveSoundDataFunctor& aFunctor) const
{
	ScatterCursor current = tableBegin(this);
	ScatterCursor last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		aFunctor(*current.entry);
		do
		{
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace f4m_1400ce630

// @f4 0x1400ce750
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1505
namespace f4m_1400ce750 {
int lambda_59bfd909_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_3(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_59bfd909_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1400ce750

// @f4 0x1400ceae0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *   bstscattertable.h:342
namespace f4m_1400ceae0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1400ceae0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_4(HashTableHeader_1400ceae0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1400ceae0

// @f4 0x1400ceb50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:342
namespace f4m_1400ceb50 {
struct LookupNode
{
    uint64_t key;
    void* value;
    LookupNode* next;
};

struct LookupTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    LookupNode* endNode;
};

void BSTSmartPointer_op_assign(void* context, void** value);

bool BSTScatterTableKernel_GetAt_5(LookupTable* table, LookupNode* buckets, uint32_t hash, uint64_t* key, void* context)
{
    LookupNode* found = NULL;

    if (buckets != NULL)
    {
        uint32_t index = (table->bucketCount - 1) & hash;
        LookupNode* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            LookupNode* current = node;
            do
            {
                if (current->key == searchKey)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endNode);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        BSTSmartPointer_op_assign(context, &found->value);
    return matched;
}
}   // namespace f4m_1400ceb50

// @f4 0x1400cf140
// IsInArray<TESForm *,ArrayEqualFunctor<TESForm *,TESForm *>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:305
namespace f4m_1400cf140 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(TESFormPtrArray& array, TESForm*& key, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400cf140

// @f4 0x1400cf1a0
// IsInArray<TESForm *,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:310
namespace f4m_1400cf1a0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400cf1a0

// @f4 0x1400cf5b0
// QuickSort<BSTTuple<BGSKeyword const *,bool>,int __cdecl(BSTTuple<BGSKeyword const *,bool> const &,BSTTuple<BGSKeyword const *,bool> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1400cf5b0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1400cf5b0

// @f4 0x1400cf630
// QuickSort<ExtraLinkedRef::LinkedRef,ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:99
namespace f4m_1400cf630 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_2(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_3(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_2(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_2(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_2(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1400cf630

// @f4 0x1400cf6b0
// QuickSort<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >   bstarrayalg.inl:107
namespace f4m_1400cf6b0 {
template <unsigned N> class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray
{
public:
	uint8_t storage[0x18];
	uint32_t uiSize;  // 18
};

template <class T> struct ArrayQuickSortFunctor { uint8_t unused; };

class ExtraLinkedRef
{
public:
	struct LinkedRef { uint64_t raw[2]; };
};

template <class T, class F, class A> unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);
template <class T, class F, class A> void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class A> void QuickSort(BSTArray<T, A>& arArray);

// src: PC_PDB_2019 0x1400cf6b0
template <>
void QuickSort<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >& arArray)
{
	typedef ExtraLinkedRef::LinkedRef T;
	typedef BSTSmallArrayHeapAllocator<16> A;
	ArrayQuickSortFunctor<T> kFunctor = {};
	const unsigned uiSize = arArray.uiSize;
	if (uiSize > 1) {
		const unsigned uiHigh = uiSize - 1;
		if (uiHigh > 0) {
			const unsigned uiPivot = ArrayPartitionRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiHigh);
			if (uiPivot > 0)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiPivot - 1);
			if (uiPivot < arArray.uiSize - 1)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, uiPivot + 1, uiHigh);
		}
	}
}
}   // namespace f4m_1400cf6b0

// @f4 0x1400cf8e0
// ReplaceTagsWithText<`anonymous namespace'::BaseNameParserFunc>   globalfunc.h:166
namespace f4m_1400cf8e0 {
class ScrapHeap {
public:
  void *ScrapHeap_Allocate(uint64_t aSize, uint64_t aAlignment);
  void ScrapHeap_Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

extern const char DAT_142c4e300[];
extern const char DAT_142c4c178[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool BSStringT_Set(const char *apString, uint64_t auiMaxLen);
  BSString &BSStringT_op_add(const char *apString);
  uint64_t BSStringT_QLength() const;
  __forceinline const char *c_str() const { return pString ? pString : ""; }
  __forceinline unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  __forceinline void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};
extern int FormatBSString(BSString *, const char *, ...);

namespace {
struct BaseNameParserFunc {
  BSString cBaseName;
  __forceinline const char *operator()(const char *apTag) {
    if (apTag && cBaseName.length() && !_stricmp(apTag, "BaseName"))
      return cBaseName.c_str();
    return 0;
  }
};
} // namespace

// src: PC_PDB_2019 0x1400cf8e0
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.BSStringT_Set("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq) {
        *eq = 0;
        ++eq;
      }
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, DAT_142c4e300);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      if (text) {
        *open = 0;
        aInOutText.BSStringT_op_add(cursor);
        unsigned pos = 0;
        if (capitalize)
          pos = (unsigned)aInOutText.BSStringT_QLength();
        aInOutText.BSStringT_op_add((const char *)text);
        if (capitalize && *text && !isupper(*text))
          aInOutText.SetAt(pos, (char)toupper(*text));
        cursor = close + 1;
        open = strchr(cursor, '<');
        continue;
      }
      *close = '>';
      if (dot)
        dot[-1] = '.';
      if (eq)
        eq[-1] = '=';
    }
    *open = 0;
    aInOutText.BSStringT_op_add(cursor);
    aInOutText.BSStringT_op_add(DAT_142c4c178);
    cursor = open + 1;
    open = strchr(cursor, '<');
  }
  aInOutText.BSStringT_op_add(cursor);
  GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(copy);
}

template void ReplaceTagsWithText<BaseNameParserFunc>(BSString &, BaseNameParserFunc &);
}   // namespace f4m_1400cf8e0

// @f4 0x1400cfc50
// ReplaceTagsWithText<`anonymous namespace'::TextPairParserFunc>   globalfunc.h:166
namespace f4m_1400cfc50 {
// ReplaceTagsWithText<TextPairParserFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      TextPairParserFunc and its operator(), the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TextPairParserFunc
{
public:
    // TextPairParserFunc::operator() (src: PDB 1.10.155), local to the game's ExtraDataObjects.cpp
    const char* TextPairParserFunc_op_call(const char* apTag, const char* apSubTag, const char* apLabel);
};

void ReplaceTagsWithText_2(BSString& aInOutText, TextPairParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.TextPairParserFunc_op_call(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_1400cfc50

// @f4 0x1400d0080
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *   bstscattertable.h:438
namespace f4m_1400d0080 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0080

// @f4 0x1400d01f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:438
namespace f4m_1400d01f0 {
struct FixedStr_1400d01f0;
extern "C" void BSFixedString_ctor_3(FixedStr_1400d01f0* dst, const FixedStr_1400d01f0* src);

struct FixedStr_1400d01f0 {
    void* pData;
    __forceinline FixedStr_1400d01f0(const FixedStr_1400d01f0& o) { BSFixedString_ctor_3(this, &o); }
};

struct RefObj_1400d01f0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr_1400d01f0 {
    RefObj_1400d01f0* ptr;

    __forceinline SmartPtr_1400d01f0& operator=(const SmartPtr_1400d01f0& other) {
        RefObj_1400d01f0* old = ptr;
        RefObj_1400d01f0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->member08);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_1400d01f0(const SmartPtr_1400d01f0& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1400d01f0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1400d01f0* dst, ScatterEntry_1400d01f0* next, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);

struct ScatterEntry_1400d01f0 {
    FixedStr_1400d01f0 key;
    SmartPtr_1400d01f0 value;
    ScatterEntry_1400d01f0* next;

    __forceinline ScatterEntry_1400d01f0(ScatterEntry_1400d01f0* nextEntry, const FixedStr_1400d01f0& newKey, const SmartPtr_1400d01f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1400d01f0;
extern ScatterEntry_1400d01f0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1400d01f0* table, ScatterEntry_1400d01f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1400d01f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400d01f0* sentinel;
    bool SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value);
};

// src: PC_PDB_2019 0x1400d01f0
bool ScatterTable_1400d01f0::SetAt(ScatterEntry_1400d01f0* entries, uint32_t hash, const FixedStr_1400d01f0* key, const SmartPtr_1400d01f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400d01f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400d01f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400d01f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400d01f0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1400d01f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400d01f0), entry, sizeof(ScatterEntry_1400d01f0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d01f0

// @f4 0x1400d03c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,   bstscattertable.h:1058
namespace f4m_1400d03c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1400d03c0

// @f4 0x1400d0450
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1058
namespace f4m_1400d0450 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1400d0450

// @f4 0x1400d04e0
// SortedFind<BSTTuple<BGSKeyword const *,bool>,int __cdecl(BGSKeyword const *,BSTTuple<BGSKeyword const *,bool> const &),BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.inl:372
namespace f4m_1400d04e0 {
struct Element_1400d04e0
{
    char bytes[0x10];
};
typedef int (*Compare_1400d04e0)(void* key, Element_1400d04e0* element);
struct SortedArray_1400d04e0
{
    Element_1400d04e0* data;    // 0x00
    char pad08[0x8];
    uint32_t size;              // 0x10
    uint32_t SortedFind_f(void** key, Compare_1400d04e0 compare);
};

uint32_t SortedArray_1400d04e0::SortedFind_f(void** key, Compare_1400d04e0 compare)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint32_t mid = lo + ((hi - lo) >> 1);
                int c = compare(*key, &data[mid]);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace f4m_1400d04e0

// @f4 0x1400d0590
// SortedInsert<BSTTuple<BGSKeyword const *,bool>,int __cdecl(BSTTuple<BGSKeyword const *,bool> const &,BSTTuple<BGSKeyword const *,bool> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1400d0590 {
struct SortedArray16;
struct SortEntry16;
typedef int (*CompareEntry16)(const SortEntry16* value, const SortEntry16* existing);

int FindFirstGreaterEqualSorted_2(const SortedArray16* array, const SortEntry16* value, CompareEntry16 compare);
bool BSTArray_Insert(SortedArray16* array, unsigned int position, const SortEntry16* value);

int SortedInsert_f(SortedArray16* array, const SortEntry16* value, CompareEntry16 compare)
{
    const int position = FindFirstGreaterEqualSorted_2(array, value, compare);
    if (position != -1) {
        BSTArray_Insert(array, position, value);
    }
    return position;
}
}   // namespace f4m_1400d0590

// @f4 0x1400d05d0
// SortedInsert<BGSRefAliasInstanceData,int __cdecl(BGSRefAliasInstanceData const &,BGSRefAliasInstanceData const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1400d05d0 {
struct SortedArray24;
struct SortEntry24;
typedef int (*CompareEntry24)(const SortEntry24* value, const SortEntry24* existing);

int FindFirstGreaterEqualSorted_3(const SortedArray24* array, const SortEntry24* value, CompareEntry24 compare);
bool BSTArray_Insert_2(SortedArray24* array, unsigned int position, const SortEntry24* value);

int SortedInsert_2(SortedArray24* array, const SortEntry24* value, CompareEntry24 compare)
{
    const int position = FindFirstGreaterEqualSorted_3(array, value, compare);
    if (position != -1) {
        BSTArray_Insert_2(array, position, value);
    }
    return position;
}
}   // namespace f4m_1400d05d0

// @f4 0x1400d0610
// BSVisit::TraverseScenegraphAVObjects<<lambda_d2bf2f598ffecde3304de1a04841b5f1> >   bsnodevisitation.h:431
namespace f4m_1400d0610 {
struct Node_1400d0610;

class Object_1400d0610 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1400d0610* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(int flag);
};

struct Node_1400d0610 {
    uint8_t field00[0x128];
    Object_1400d0610** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

int BSVisit_TraverseScenegraphAVObjects(Object_1400d0610* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk1a0(0);
        Node_1400d0610* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1400d0610* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0610

// @f4 0x1400d06c0
// BSVisit::TraverseScenegraphNPCollision<<lambda_164968e42866d2e63fa94c4e5f731f57> >   bsnodevisitation.h:241
namespace f4m_1400d06c0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_164968e4_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_164968e4_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d06c0

// @f4 0x1400d07a0
// BSVisit::TraverseScenegraphNPCollision<<lambda_4aba0cd22b25d79c7fed5fcadbc93814> >   bsnodevisitation.h:241
namespace f4m_1400d07a0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4aba0cd2_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_6(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4aba0cd2_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_6(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d07a0

// @f4 0x1400d0880
// BSVisit::TraverseScenegraphNPCollision<<lambda_6cca8e7bc96ed0effbcdd5c54bc04afe> >   bsnodevisitation.h:241
namespace f4m_1400d0880 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_6cca8e7b_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_6cca8e7b_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0880

// @f4 0x1400d0960
// BSVisit::TraverseScenegraphNPCollision<<lambda_75d339864069ebfcdeb61a1815593436> >   bsnodevisitation.h:241
namespace f4m_1400d0960 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_75d33986_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_7(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_75d33986_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_7(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0960

// @f4 0x1400d0a40
// BSVisit::TraverseScenegraphNPCollision<<lambda_c0aa17bd2272c43a0deb7a1744e699ab> >   bsnodevisitation.h:241
namespace f4m_1400d0a40 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_c0aa17bd_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_c0aa17bd_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0a40

// @f4 0x1400d0b20
// BSVisit::TraverseScenegraphNPCollision<<lambda_e8289b397cb850cb7474f93b69ba9c5c> >   bsnodevisitation.h:241
namespace f4m_1400d0b20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e8289b39_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_3(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e8289b39_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_3(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0b20

// @f4 0x1400d0c00
// BSVisit::TraverseScenegraphNPCollision<<lambda_eee3c07a0652645613a697406e8d2da1> >   bsnodevisitation.h:241
namespace f4m_1400d0c00 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_eee3c07a_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_8(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_eee3c07a_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_8(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d0c00

// @f4 0x1400d0ce0
// BSVisit::TraverseScenegraphNPCollision<<lambda_fc3a8d3df2501cd0ab0f488bccf7a5db> >   bsnodevisitation.h:241
namespace f4m_1400d0ce0 {
struct CollisionObject;
struct CollisionVisitor;
struct SceneObject;
struct SceneNode;

struct CollisionVisitContext
{
    CollisionVisitor* visitor;

    void Visit(CollisionObject* collision) const;
};

struct SceneChild
{
    SceneObject* object;

    SceneObject* Get() const { return object; }
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    const void* (*PhysicsObject)(CollisionObject*);
};

struct CollisionObject
{
    const CollisionDispatch* dispatch;
};

struct SceneDispatch
{
    void (*objectCallbacks[4])();
    SceneNode* (*AsNode)(SceneObject*);
};

struct SceneObject
{
    const SceneDispatch* dispatch;

    CollisionObject* Collision()
    {
        return *reinterpret_cast<CollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct SceneNode
{
    SceneChild* Children()
    {
        return *reinterpret_cast<SceneChild**>(reinterpret_cast<uint8_t*>(this) + 0x128);
    }

    uint16_t ChildCount()
    {
        return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132);
    }
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void ExtraObjectBreakable_BreakOffBody(CollisionVisitor* visitor, CollisionObject* collision);

inline void CollisionVisitContext::Visit(CollisionObject* collision) const
{
    ExtraObjectBreakable_BreakOffBody(visitor, collision);
}

VisitResult BSVisit_TraverseScenegraphNPCollision_2(SceneObject* object, const CollisionVisitContext& context)
{
    VisitResult result = ContinueVisit;
    if (object)
    {
        CollisionObject* collision = object->Collision();
        if (collision && collision->dispatch->PhysicsObject(collision))
        {
            context.Visit(collision);
            result = StopVisit;
        }

        SceneNode* node = object->dispatch->AsNode(object);
        if (node)
        {
            const uint32_t count = node->ChildCount();
            for (uint32_t index = 0; index < count && result != StopVisit; ++index)
                result = BSVisit_TraverseScenegraphNPCollision_2(node->Children()[index].Get(), context);
        }
    }
    return result;
}
}   // namespace f4m_1400d0ce0

// @f4 0x1400d1180
// BSTArray<CellGrassData *,BSTArrayHeapAllocator>::BSTArray<CellGrassData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1180 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1180

// @f4 0x1400d1290
// BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>::BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1290 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1290

// @f4 0x1400d1390
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsi   bstarray.inl:43
namespace f4m_1400d1390 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1390

// @f4 0x1400d1430
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1430 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1430

// @f4 0x1400d1450
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1450 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1450

// @f4 0x1400d1580
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1580 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1580

// @f4 0x1400d15a0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_1400d15a0 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x14];
    uint8_t unknown018;
};

Object* BSTArray_ctor_15(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown018);
    return object;
}
}   // namespace f4m_1400d15a0

// @f4 0x1400d15d0
// BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >::BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:43
namespace f4m_1400d15d0 {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* BSTArray_ctor_16(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d15d0

// @f4 0x1400d1600
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::BSTArray<MarkerUsedData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400d1600 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400d1600

// @f4 0x1400d1d30
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<ExtraAnimSou   bstscattertable.h:1611
namespace f4m_1400d1d30 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1400d1d30

// @f4 0x1400d1d90
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPointer<Ext   bstscattertable.h:70
namespace f4m_1400d1d90 {
extern "C" void BSFixedString_ctor_3(void* destination, const void* source);

// src: reasoned name; initializes three fields and retains the shared reference.
void* InitializeWithSharedReference(void** destination, void* context,
                                    const void* source, long* const* reference)
{
    BSFixedString_ctor_3(destination, source);
    destination[1] = *reference;
    long* count = *reference;
    if (count)
        _InterlockedIncrement(count);
    destination[2] = context;
    return destination;
}
}   // namespace f4m_1400d1d90

// @f4 0x1400d1e90
// BSTSmallArray<ExtraLinkedRef::LinkedRef,1>::BSTSmallArray<ExtraLinkedRef::LinkedRef,1>   bstsmallarray.inl:129
namespace f4m_1400d1e90 {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_ctor_2(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1e90

// @f4 0x1400d1ec0
// BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild,1>::BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild,1>   bstsmallarray.inl:129
namespace f4m_1400d1ec0 {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_ctor_3(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1ec0

// @f4 0x1400d23e0
// BSPathingSpline::BSPathingSpline   bspathingspline.h:161
namespace f4m_1400d23e0 {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // origin point (0, 0, 0)

// Five points followed by a distance that starts out as the largest float.
struct PointSetWithDistance
{
    NiPoint3 points[5];
    float distance;
};

// Constructor: resets every point to the origin and the distance to FLT_MAX.
PointSetWithDistance* BSPathingSpline_ctor(PointSetWithDistance* self)
{
    for (int i = 0; i < 5; ++i)
        self->points[i] = NiPoint3_ZERO;
    self->distance = 3.402823466e+38F;
    return self;
}
}   // namespace f4m_1400d23e0

// @f4 0x1400d24b0
// BSPathingSplineKey::BSPathingSplineKey   bspathingspline.h:50
namespace f4m_1400d24b0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* BSPathingSplineKey_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg2->u0;
	apThis->u10 = apArg2->u4;
	apThis->u14 = apArg2->u8;
	return apThis;
}
}   // namespace f4m_1400d24b0

// @f4 0x1400d24e0
// BSSpline::BSSpline   bsspline.h:118
namespace f4m_1400d24e0 {
// src: PDB 1.10.155
enum SPLINE_TYPE {
    SPLINE_TYPE_BEZIER = 0,
    SPLINE_TYPE_HERMITE = 1,
    SPLINE_TYPE_CATMULLROM = 2,
    SPLINE_TYPE_BSPLINE = 3,
    SPLINE_TYPE_COUNT = 4
};

// src: D3DX9 math library: the game's matrix type.
struct D3DXMATRIX {
    float m[4][4];
};

// src: PDB 1.10.155  BSTArray<T, Allocator> is the heap block and the element count.
template <class T, class Allocator>
struct __declspec(align(8)) BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
};

// src: PC_PDB_2019 0x1400d24e0
class BSSpline {
public:
    BSSpline(SPLINE_TYPE splineType);

    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;
    SPLINE_TYPE eSplineType;
    D3DXMATRIX fBasisMatrix;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern __declspec(align(16)) D3DXMATRIX MatBezier_f;  // MatBezier
extern __declspec(align(16)) D3DXMATRIX MatHermite_f;  // MatHermite
extern __declspec(align(16)) D3DXMATRIX MatCatMullRom_f;  // MatCatMullRom
extern __declspec(align(16)) D3DXMATRIX MatBSpline_f;  // MatBSpline

BSSpline::BSSpline(SPLINE_TYPE splineType)
{
    BSTArrayHeapAllocator_ctor(&ControlPoints.allocator);
    BSTArrayBase_ctor(&ControlPoints.elements);
    eSplineType = splineType;
    switch (splineType) {
    case SPLINE_TYPE_BEZIER:
        memcpy(&fBasisMatrix, &MatBezier_f, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_HERMITE:
        memcpy(&fBasisMatrix, &MatHermite_f, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_CATMULLROM:
        memcpy(&fBasisMatrix, &MatCatMullRom_f, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_BSPLINE:
        memcpy(&fBasisMatrix, &MatBSpline_f, sizeof(D3DXMATRIX));
        break;
    default:
        memcpy(&fBasisMatrix, &MatCatMullRom_f, sizeof(D3DXMATRIX));
        break;
    }
}
}   // namespace f4m_1400d24e0

// @f4 0x1400d2640
// `anonymous namespace'::BaseNameParserFunc::BaseNameParserFunc   extradataobjects.cpp:4518
namespace f4m_1400d2640 {
extern "C" void BSStringT_Set(BSTArrayHeapAllocator* allocator, const char* text, uint32_t flags);

// src: reasoned name from the zero initialization and nonempty string check.
BSTArrayHeapAllocator* InitializeAllocatorFromString(BSTArrayHeapAllocator* allocator, const char* text)
{
    allocator->data = 0;
    allocator->capacity = 0;
    if (text && *text)
        BSStringT_Set(allocator, text, 0);
    return allocator;
}
}   // namespace f4m_1400d2640

// @f4 0x1400d2870
// ExtraAnimSounds::SoundData::SoundData   extradataobjects.h:3846
namespace f4m_1400d2870 {
void BSFixedString_ctor_2(void*);

struct S { uint32_t f0; char pad[4]; char arr[8]; uint32_t f10; };

void* ExtraAnimSounds_SoundData_ctor(S* self)
{
    self->f0 = 0;
    BSFixedString_ctor_2((char*)self + 8);
    self->f10 = 0;
    return self;
}
}   // namespace f4m_1400d2870

// @f4 0x1400d28d0
// BSScrapArray<bhkNPCollisionObject *>::~BSScrapArray<bhkNPCollisionObject *>
namespace f4m_1400d28d0 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<bhkNPCollisionObject*, BSScrapArrayAllocator>
struct BhkNPCollisionObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BhkNPCollisionObjectPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1400d28d0

// @f4 0x1400d2900
// BSScrapArray<IKeywordFormBase const *>::~BSScrapArray<IKeywordFormBase const *>
namespace f4m_1400d2900 {
struct IKeywordFormBase;  // IKeywordFormBase
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IKeywordFormBase*, BSScrapArrayAllocator>
struct IKeywordFormBasePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IKeywordFormBasePtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1400d2900

// @f4 0x1400d2930
// BSScrapArray<SubgraphIdentifier>::~BSScrapArray<SubgraphIdentifier>
namespace f4m_1400d2930 {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void SubgraphIdentifierArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1400d2930

// @f4 0x1400d2960
// BSScrapArray<BSStaticStringT<260> >::~BSScrapArray<BSStaticStringT<260> >
namespace f4m_1400d2960 {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSScrapArray_dtor_4(int64_t argument1)
{
  int64_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (int64_t *)(*(int64_t *)(argument1 + 8) + 0x108);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*value1 != 0) {
          *value1 = 0;
        }
        value1 = value1 + 0x23;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1400d2960

// @f4 0x1400d29c0
// BSScrapArray<bool>::~BSScrapArray<bool>
namespace f4m_1400d29c0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_5();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BoolArrayScrap::BSScrapArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1400d29c0

// @f4 0x1400d29f0
// BSSimpleList<SayOnceTopicInfos *>::~BSSimpleList<SayOnceTopicInfos *>   bssimplelist.inl:40
namespace f4m_1400d29f0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_7(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_7(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400d29f0

// @f4 0x1400d2a90
// BSTArray<CellGrassData *,BSTArrayHeapAllocator>::~BSTArray<CellGrassData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2a90 {
struct CellGrassData;  // CellGrassData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CellGrassDataPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2a90

// @f4 0x1400d2b10
// BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>::~BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2b10 {
struct DismemberedLimb;  // DismemberedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DismemberedLimbPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2b10

// @f4 0x1400d2bb0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,uns   bstarray.inl:155
namespace f4m_1400d2bb0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2bb0

// @f4 0x1400d2bf0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::~BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2bf0 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BreakableFXManager_ActiveFXArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2bf0

// @f4 0x1400d2c30
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::~BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2c30 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRefAliasInstanceDataArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2c30

// @f4 0x1400d2cb0
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::~BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2cb0 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraGuardedRefData_GuardInfoArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2cb0

// @f4 0x1400d2cf0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::~BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_1400d2cf0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_11(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_1400d2cf0

// @f4 0x1400d2d30
// BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >::~BSTArray<ExtraLinkedRefChildren::LinkedRefChild,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_1400d2d30 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void BSTArray_dtor_12(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    return BSTArrayBase_dtor(&self->count);
}
}   // namespace f4m_1400d2d30

// @f4 0x1400d2d70
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::~BSTArray<MarkerUsedData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400d2d70 {
struct MarkerUsedData;  // MarkerUsedData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MarkerUsedDataArray::BSTArray_dtor_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400d2d70

// @f4 0x1400d35c0
// BSTSmallArray<BSMagicShaderParticles *,5>::~BSTSmallArray<BSMagicShaderParticles *,5>
namespace f4m_1400d35c0 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d35c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d35c0 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1400d35c0 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_1400d35c0::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1400d35c0

// @f4 0x1400d3600
// BSTSmallArray<ExtraLinkedRef::LinkedRef,1>::~BSTSmallArray<ExtraLinkedRef::LinkedRef,1>
namespace f4m_1400d3600 {
// BSTSmallArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d3600 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d3600 {
    void BSTSmallArray_dtor_2();

    SmallArrayAllocator_1400d3600 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d3600::BSTSmallArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1400d3600

// @f4 0x1400d3640
// BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild,1>::~BSTSmallArray<ExtraLinkedRefChildren::LinkedRefChild,1>
namespace f4m_1400d3640 {
// BSTSmallArray_dtor_3: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d3640 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d3640 {
    void BSTSmallArray_dtor_3();

    SmallArrayAllocator_1400d3640 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d3640::BSTSmallArray_dtor_3()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1400d3640

// @f4 0x1400d36c0
// BSTSmallArray<SubgraphIdentifier,2>::~BSTSmallArray<SubgraphIdentifier,2>
namespace f4m_1400d36c0 {
// BSTSmallArray_dtor_5: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d36c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1400d36c0 {
    void BSTSmallArray_dtor_5();

    SmallArrayAllocator_1400d36c0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d36c0::BSTSmallArray_dtor_5()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1400d36c0

// @f4 0x1400d39c0
// BSSpline::~BSSpline   bsspline.h:146
namespace f4m_1400d39c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSSpline_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1400d39c0

// @f4 0x1400d3a00
// `anonymous namespace'::BaseNameParserFunc::~BaseNameParserFunc
namespace f4m_1400d3a00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BaseNameParserFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1400d3a00

// @f4 0x1400d3a80
// DismemberedLimb::~DismemberedLimb
namespace f4m_1400d3a80 {
extern void BSFixedString_dtor(void*);
extern void BSTArray_dtor_20(void*);

struct S { char pad[0x18]; char field; };

void DismemberedLimb_dtor(S* self)
{
    BSFixedString_dtor((char*)self + 0x18);
    BSTArray_dtor_20(self);
}
}   // namespace f4m_1400d3a80

// @f4 0x1400d3ae0
// ExtraCellGrassData::~ExtraCellGrassData
namespace f4m_1400d3ae0 {
// addr: 0x1400d3ae0
// src: RTTI


extern void* DAT_142c4bdf0[];
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct RefCounted_1400d3ae0
{
    virtual void Release(int flags);

    uint8_t unk08[0x28];
    long refCount;
};

template <class T>
struct SmartPtr_1400d3ae0
{
    ~SmartPtr_1400d3ae0()
    {
        T* p = ptr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->Release(1);
        }
    }

    T* ptr;
};

template <class T>
struct Array_1400d3ae0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~Array_1400d3ae0()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BSExtraData_1400d3ae0
{
    void* vftable;
    BSExtraData_1400d3ae0* pNext;
    uint16_t flags;
    uint8_t type;

    ~BSExtraData_1400d3ae0()
    {
        vftable = DAT_142c4bdf0;
    }
};

struct Extra_1400d3ae0 : BSExtraData_1400d3ae0
{
    Array_1400d3ae0<void*> items;
    SmartPtr_1400d3ae0<RefCounted_1400d3ae0> task;

    void ExtraCellGrassData_dtor();
};

void Extra_1400d3ae0::ExtraCellGrassData_dtor()
{
    task.~SmartPtr_1400d3ae0<RefCounted_1400d3ae0>();
    items.~Array_1400d3ae0<void*>();
    BSExtraData_1400d3ae0::~BSExtraData_1400d3ae0();
}
}   // namespace f4m_1400d3ae0

// @f4 0x1400d3bb0
// ExtraFriendHits::~ExtraFriendHits
namespace f4m_1400d3bb0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3bb0_Array_1400d3bb0 {
    ~FUN_1400d3bb0_Array_1400d3bb0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3bb0_ExtraData_1400d3bb0 : public BSExtraData {
public:
    FUN_1400d3bb0_Array_1400d3bb0 array;
};

void ExtraFriendHits_dtor(FUN_1400d3bb0_ExtraData_1400d3bb0* data)
{
    data->array.~FUN_1400d3bb0_Array_1400d3bb0();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3bb0

// @f4 0x1400d3c00
// ExtraFurnitureEntryData::~ExtraFurnitureEntryData
namespace f4m_1400d3c00 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { char pad[0x30]; long refs; };
void ExtraFurnitureEntryData_dtor(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = *(void***)p;
            ((void (*)(R*, int))vt[0])(p, 1);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3c00

// @f4 0x1400d3c50
// ExtraGroupConstraint::~ExtraGroupConstraint
namespace f4m_1400d3c50 {
extern "C" void BSFixedString_dtor(void* a);
class BSExtraData { public: virtual void f() {} char pad[8]; };
void ExtraGroupConstraint_dtor(char* self)
{
    BSFixedString_dtor(self + 0x28);
    BSFixedString_dtor(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3c50

// @f4 0x1400d3c90
// ExtraInputEnableLayer::~ExtraInputEnableLayer
namespace f4m_1400d3c90 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c4bdf0[];
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void ExtraInputEnableLayer_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	unsigned int r0 = BSInputEnableLayer_DecRef(v0);
	if (!(unsigned int)r0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	apThis->pVtable = DAT_142c4bdf0;
	return;
	}
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_1400d3c90

// @f4 0x1400d3d10
// ExtraInstanceData::~ExtraInstanceData
namespace f4m_1400d3d10 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void ExtraInstanceData_dtor(char* self)
{
    R* p = *(R**)(self + 0x20);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = *(void***)p;
            ((void (*)(R*, int))vt[0])(p, 1);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3d10

// @f4 0x1400d3d50
// ExtraInteraction::~ExtraInteraction
namespace f4m_1400d3d50 {
extern "C" void BSTArray_dtor_17(void* a);
class BSExtraData { public: virtual void f() {} char pad[8]; };
void ExtraInteraction_dtor(char* self)
{
    BSTArray_dtor_17(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3d50

// @f4 0x1400d3e20
// ExtraLocationRefType::~ExtraLocationRefType
namespace f4m_1400d3e20 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3e20_Array_1400d3e20 {
    ~FUN_1400d3e20_Array_1400d3e20()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3e20_ExtraData_1400d3e20 : public BSExtraData {
public:
    FUN_1400d3e20_Array_1400d3e20 array;
};

void ExtraLocationRefType_dtor(FUN_1400d3e20_ExtraData_1400d3e20* data)
{
    data->array.~FUN_1400d3e20_Array_1400d3e20();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3e20

// @f4 0x1400d3eb0
// ExtraOcclusionShape::~ExtraOcclusionShape
namespace f4m_1400d3eb0 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void ExtraOcclusionShape_dtor(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3eb0

// @f4 0x1400d3f10
// ExtraPortal::~ExtraPortal
namespace f4m_1400d3f10 {
class BSExtraData { public: virtual void f() {} char pad[8]; };
struct R { void* vt; long refs; };
void ExtraPortal_dtor(char* self)
{
    R* p = *(R**)(self + 0x18);
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d3f10

// @f4 0x1400d3f50
// ExtraPromotedRef::~ExtraPromotedRef
namespace f4m_1400d3f50 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d3f50_Array_1400d3f50 {
    ~FUN_1400d3f50_Array_1400d3f50()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d3f50_ExtraData_1400d3f50 : public BSExtraData {
public:
    FUN_1400d3f50_Array_1400d3f50 array;
};

void ExtraPromotedRef_dtor(FUN_1400d3f50_ExtraData_1400d3f50* data)
{
    data->array.~FUN_1400d3f50_Array_1400d3f50();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d3f50

// @f4 0x1400d3fd0
// ExtraReservedMarkers::~ExtraReservedMarkers
namespace f4m_1400d3fd0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1400d3fd0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1400d3fd0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class ExtraWithArray_1400d3fd0 : public BSExtraData
{
public:
    void ExtraReservedMarkers_dtor();

    char pad10[8];
    BSTArray_1400d3fd0<void*> items;    // 0x18
};

void ExtraWithArray_1400d3fd0::ExtraReservedMarkers_dtor()
{
    this->ExtraWithArray_1400d3fd0::~ExtraWithArray_1400d3fd0();
}
}   // namespace f4m_1400d3fd0

// @f4 0x1400d4020
// ExtraRoomRefData::~ExtraRoomRefData   extradataobjects.h:2360
namespace f4m_1400d4020 {
extern "C" void ExtraRoomRefData_Clear(void* a);
class ExtraRoomRefData { public: virtual void f() {} char pad[8]; };
class BSExtraData { public: virtual void g() {} char pad[8]; };
void ExtraRoomRefData_dtor(char* self)
{
    ((ExtraRoomRefData*)self)->ExtraRoomRefData::ExtraRoomRefData();
    ExtraRoomRefData_Clear(self);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace f4m_1400d4020

// @f4 0x1400d4080
// ExtraUsedMarkers::~ExtraUsedMarkers
namespace f4m_1400d4080 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct FUN_1400d4080_Array_1400d4080 {
    ~FUN_1400d4080_Array_1400d4080()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class FUN_1400d4080_ExtraData_1400d4080 : public BSExtraData {
public:
    FUN_1400d4080_Array_1400d4080 array;
};

void ExtraUsedMarkers_dtor(FUN_1400d4080_ExtraData_1400d4080* data)
{
    data->array.~FUN_1400d4080_Array_1400d4080();
    data->BSExtraData::~BSExtraData();
}
}   // namespace f4m_1400d4080

// @f4 0x1400d40d0
// REFR_LIGHT::~REFR_LIGHT
namespace f4m_1400d40d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; REFR_LIGHT_dtor releases them last to first.
struct PointerSetd40d0
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08

	void REFR_LIGHT_dtor();
};

void PointerSetd40d0::REFR_LIGHT_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1400d40d0

// @f4 0x1400d4120
// BShkbAnimationGraph::operator new   bshkbanimationgraph.h:114
namespace f4m_1400d4120 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BShkbAnimationGraph_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1400d4120

// @f4 0x1400d41d0
// BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400d41d0 {
struct RefObject {
    void** vtable;
    int field_08;
};

struct RefHolder {
    RefObject* object;
};

// Assigns a reference-counted pointer, releasing the previous target.
RefHolder* BSTSmartPointer_op_assign_2(RefHolder* holder, RefObject* value) {
    RefObject* old = holder->object;
    if (value != old) {
        if (value) {
            _InterlockedIncrement(reinterpret_cast<long*>(&value->field_08));
        }
        holder->object = value;
        if (old) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&old->field_08)) == 0) {
                reinterpret_cast<void (*)(RefObject*, int)>(old->vtable[0])(old, 1);
            }
        }
    }
    return holder;
}
}   // namespace f4m_1400d41d0

// @f4 0x1400d4210
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400d4210 {
extern "C" {
uint32_t BSInputEnableLayer_DecRef(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from the reference count update and zero-count cleanup.
void** AssignIntrusiveReference(void** reference, void* replacement)
{
    void* previous = *reference;
    if (replacement != previous) {
        if (replacement) {
            _InterlockedIncrement(reinterpret_cast<long*>(
                static_cast<unsigned char*>(replacement) + 4));
        }

        *reference = replacement;
        if (previous && BSInputEnableLayer_DecRef(previous) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }

    return reference;
}
}   // namespace f4m_1400d4210

// @f4 0x1400d4280
// BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400d4280 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_3(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400d4280

// @f4 0x1400d4330
// BSTSmartPointer<BShkbHkxDB::QueuedHandles,BSTSmartPointerGamebryoRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400d4330 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign_5(RefPointerSlot* self, RefObject* next)
{
    RefObject* previous = self->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1400d4330

// @f4 0x1400d4370
// BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1400d4370 {
struct SharedPayload
{
    void* data;
};

struct SharedAllocation
{
    long references;
    SharedPayload payload;
};

struct SharedPointer
{
    SharedAllocation* allocation;

    SharedPointer& BSTSmartPointer_op_assign(const SharedPointer& source);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(SharedPayload* payload);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

SharedPointer& SharedPointer::BSTSmartPointer_op_assign(const SharedPointer& source)
{
    SharedAllocation* incoming = source.allocation;
    SharedAllocation* previous = allocation;
    if (incoming != previous)
    {
        if (incoming)
        {
            _InterlockedIncrement(&incoming->references);
        }
        allocation = incoming;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSFixedString_dtor(&previous->payload);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
    return *this;
}
}   // namespace f4m_1400d4370

// @f4 0x1400d43f0
// BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400d43f0 {
extern "C" {
void BSFixedString_dtor(void* payload);
void MemoryManager_UpdateInitState(void* allocator, uint32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, uint32_t flags);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from reference counting and allocator calls
long** AssignRefCountedBlock(long** slot, long* replacement)
{
    long* previous = *slot;
    if (replacement != previous) {
        if (replacement)
            _InterlockedIncrement(replacement);

        *slot = replacement;

        if (previous && _InterlockedDecrement(previous) == 0) {
            BSFixedString_dtor(previous + 2);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, previous, 0);
        }
    }
    return slot;
}
}   // namespace f4m_1400d43f0

// @f4 0x1400d50c0
// ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>::operator()   bstarrayalg.inl:29
namespace f4m_1400d50c0 {
// A 128-bit key: the primary field at 8 and the secondary at 0.
struct CompareKey
{
    uint64_t field0;
    uint64_t field8;
};

// Unsigned lexicographic comparison of two keys, primary field first.
inline bool IsGreater(const CompareKey* a, const CompareKey* b)
{
    return a->field8 == b->field8 ? a->field0 > b->field0 : a->field8 > b->field8;
}

// Stateless comparator object.
struct KeyComparator
{
    int ArrayQuickSortFunctor_op_call(const CompareKey* a, const CompareKey* b);
};

// src: reasoned name; three-way comparison built from the greater-than test.
int KeyComparator::ArrayQuickSortFunctor_op_call(const CompareKey* a, const CompareKey* b)
{
    int result = 0;
    if (IsGreater(a, b))
        return 1;
    if (IsGreater(b, a))
        result = -1;
    return result;
}
}   // namespace f4m_1400d50c0

// @f4 0x1400d5160
// `anonymous namespace'::BaseNameParserFunc::operator()   extradataobjects.cpp:4529
namespace f4m_1400d5160 {
// src: reasoned name (from the "BaseName" key). Answers a "BaseName" lookup with the string's text when it is not
// empty; any other key, or an empty string, gives null.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

extern const char DAT_142c4bb83[];   // ""

// src: reasoned name (BSStringT-style string: data pointer, 16-bit length with 0xffff = not cached)
struct BaseNameString1400d5160
{
    uint32_t length() const { return size == 0xffff ? (uint32_t)strlen(data) : size; }
    const char* c_str() const { return data ? data : DAT_142c4bb83; }

    const char* GetBaseName(const char* key) const;

    char* data;       // 00
    uint16_t size;    // 08
};

const char* BaseNameString1400d5160::GetBaseName(const char* key) const
{
    if (key && length() && !_stricmp(key, "BaseName"))
        return c_str();
    return 0;
}
}   // namespace f4m_1400d5160

// @f4 0x1400d51d0
// DataItemTraversalFunctor::operator()   extradataobjects.cpp:4257
namespace f4m_1400d51d0 {
extern "C" void ExtraAttachedArrows3D_DataItem_FinishLoadGame(void* a, void* b);
int DataItemTraversalFunctor_op_call(void** self, void* p) { ExtraAttachedArrows3D_DataItem_FinishLoadGame(p, *self); return 1; }
}   // namespace f4m_1400d51d0

// @f4 0x1400d5370
// BSSimpleList<SayOnceTopicInfos *>::`scalar deleting destructor'
namespace f4m_1400d5370 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_dtor_7(void* object);

void* BSSimpleList_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSSimpleList_dtor_7(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5370

// @f4 0x1400d5580
// BSTSmallArray<BSMagicShaderParticles *,5>::`scalar deleting destructor'
namespace f4m_1400d5580 {
class ContainedObjectHolder {
public:
    uint32_t stateFlags;   // +0x00, bit 0x80000000 = object is inline
    void*    object;       // +0x08
    uint8_t  unknown_10[0x20];
    BSTArrayBase array;    // +0x30

    ContainedObjectHolder* BSTSmallArray_scalar_deleting_destructor(unsigned int a2);
};

extern int  DAT_1438cce00;
extern char DAT_1438cc980;

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(ContainedObjectHolder* holder);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void MemoryManager_UpdateInitState(char* registry, int* state);
extern void MemoryManager_Deallocate(char* registry, ContainedObjectHolder* holder, void* arg3);

ContainedObjectHolder* ContainedObjectHolder::BSTSmallArray_scalar_deleting_destructor(unsigned int a2)
{
    void* obj;
    if ((stateFlags & 0x80000000u) != 0) {
        obj = &object;
    } else {
        obj = object;
    }
    if (obj != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        array.size = 0;
    }
    BSTArrayBase_dtor(&array);
    if ((a2 & 1u) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, nullptr);
    }
    return this;
}
}   // namespace f4m_1400d5580

// @f4 0x1400d56e0
// BGSAnimationSequencer::`scalar deleting destructor'
namespace f4m_1400d56e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAnimationSequencer_dtor(void* object);

void* BGSAnimationSequencer_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSAnimationSequencer_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d56e0

// @f4 0x1400d5740
// BGSRefAliasInstanceData::`scalar deleting destructor'
namespace f4m_1400d5740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSRefAliasInstanceData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d5740

// @f4 0x1400d5790
// BSMagicShaderParticles::`scalar deleting destructor'
namespace f4m_1400d5790 {
// BSMagicShaderParticles_scalar_deleting_destructor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class PooledObject
{
public:
    virtual PooledObject* BSMagicShaderParticles_scalar_deleting_destructor(unsigned int a_flags);

    void BSMagicShaderParticles_dtor();
};

PooledObject* PooledObject::BSMagicShaderParticles_scalar_deleting_destructor(unsigned int a_flags)
{
    BSMagicShaderParticles_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400d5790

// @f4 0x1400d57f0
// DismemberedLimb::`scalar deleting destructor'
namespace f4m_1400d57f0 {
struct Object_1400d57f0
{
    void* vtable;
    uint8_t unk08[0x10];
    void* member;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFixedString_dtor(void** member);
void BSTArray_dtor_20(Object_1400d57f0* object);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
Object_1400d57f0* DismemberedLimb_scalar_deleting_destructor(Object_1400d57f0* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->member);
    BSTArray_dtor_20(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, (int*)&DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d57f0

// @f4 0x1400d5860
// ExtraAcousticParent::`scalar deleting destructor'
namespace f4m_1400d5860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraAcousticParent_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d5860

// @f4 0x1400d58b0
// ExtraAction::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d58b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAction_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d58b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5900
// ExtraActivateLoopSound::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5900 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraActivateLoopSound_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5900
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5950
// ExtraActivateRef::`scalar deleting destructor'
namespace f4m_1400d5950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53530[];
extern unsigned char DAT_1438cc980[];
void* BSSimpleList_dtor_4(void*);
void* FreeActivateList_f(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraActivateRef_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53530;
    FreeActivateList_f(&apArg1->m20, apArg2);
    BSSimpleList_dtor_4(&apArg1->m20);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d5950

// @f4 0x1400d59e0
// ExtraActivateRefChildren::`scalar deleting destructor'
namespace f4m_1400d59e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53550[];
extern unsigned char DAT_1438cc980[];
void* BSSimpleList_dtor_4(void*);
void* FreeActivateList_f(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraActivateRefChildren_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53550;
    FreeActivateList_f(&apArg1->m18, apArg2);
    BSSimpleList_dtor_4(&apArg1->m18);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d59e0

// @f4 0x1400d5a70
// ExtraAliasInstanceArray::`scalar deleting destructor'
namespace f4m_1400d5a70 {
class ExtraAliasInstanceArray {
public:
    void* ExtraAliasInstanceArray_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAliasInstanceArray_dtor(void* object);

void* ExtraAliasInstanceArray::ExtraAliasInstanceArray_scalar_deleting_destructor(unsigned int flags)
{
    ExtraAliasInstanceArray_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5a70

// @f4 0x1400d5ad0
// ExtraAnimGraphManager::`scalar deleting destructor'
namespace f4m_1400d5ad0 {
class ExtraAnimGraphManager {
public:
    void* ExtraAnimGraphManager_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimGraphManager_dtor(void* object);

void* ExtraAnimGraphManager::ExtraAnimGraphManager_scalar_deleting_destructor(unsigned int flags)
{
    ExtraAnimGraphManager_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5ad0

// @f4 0x1400d5b30
// ExtraAnimGraphPreload::`scalar deleting destructor'
namespace f4m_1400d5b30 {
class ExtraAnimGraphPreload {
public:
    void* ExtraAnimGraphPreload_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimGraphPreload_dtor(void* object);

void* ExtraAnimGraphPreload::ExtraAnimGraphPreload_scalar_deleting_destructor(unsigned int flags)
{
    ExtraAnimGraphPreload_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5b30

// @f4 0x1400d5b90
// ExtraAnimationSequencer::`scalar deleting destructor'
namespace f4m_1400d5b90 {
class ExtraAnimationSequencer {
public:
    void* ExtraAnimationSequencer_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimationSequencer_dtor(void* object);

void* ExtraAnimationSequencer::ExtraAnimationSequencer_scalar_deleting_destructor(unsigned int flags)
{
    ExtraAnimationSequencer_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5b90

// @f4 0x1400d5bf0
// ExtraAshPileRef::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5bf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAshPileRef_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5bf0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c40
// ExtraBendableSplineParams::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5c40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraBendableSplineParams_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5c40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c90
// ExtraBiped::`scalar deleting destructor'
namespace f4m_1400d5c90 {
class ExtraBiped {
public:
    void* ExtraBiped_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraBiped_dtor(void* object);

void* ExtraBiped::ExtraBiped_scalar_deleting_destructor(unsigned int flags)
{
    ExtraBiped_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5c90

// @f4 0x1400d5cf0
// ExtraCanTalkToPlayer::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5cf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCanTalkToPlayer_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5cf0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d40
// ExtraCannotWear::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5d40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCannotWear_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5d40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d90
// ExtraCellGrassData::`scalar deleting destructor'
namespace f4m_1400d5d90 {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The BSExtraData vtable restored by the destructor.  src: RTTI
extern "C" char DAT_142c4bdf0[];

// The array helpers the destructor calls.  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* pArray);
extern "C" void BSTArrayHeapAllocator_dtor(void* pArray);

// A reference-counted object with its count at +0x30.  src: reasoned name
struct GrassRef
{
    virtual void DeleteThis(uint32_t uiFlags);
    uint8_t m_auGap08[0x28];
    volatile long m_iRefCount;   // +0x30
};

// ExtraCellGrassData: a grass reference plus a pointer array.  src: RTTI
struct ExtraCellGrassData
{
    void*                 m_pVtable;     // +0x00
    uint8_t               m_auGap08[0x10];
    BSTArrayHeapAllocator m_allocator;   // +0x18
    uint32_t              m_uiSize;      // +0x28
    uint32_t              m_uiPad2c;
    GrassRef*             m_pGrass;      // +0x30
};

// src: reasoned name — destroys the grass data and frees it when requested.
void* ExtraCellGrassData_scalar_deleting_destructor(ExtraCellGrassData* self, unsigned int flags)
{
    GrassRef* pGrass = self->m_pGrass;
    if (pGrass != NULL)
    {
        long count = _InterlockedDecrement(&pGrass->m_iRefCount);
        if (count == 0)
            pGrass->DeleteThis(1);
    }

    if (self->m_allocator.data != NULL)
    {
        self->m_allocator.Deallocate();
        self->m_uiSize = 0;
    }

    BSTArrayBase_dtor(&self->m_uiSize);
    BSTArrayHeapAllocator_dtor(&self->m_allocator);

    *(void**)self = DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_1400d5d90

// @f4 0x1400d5e40
// ExtraCreatureMovementSound::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5e40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCreatureMovementSound_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5e40
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5e90
// ExtraDecalGroup::`scalar deleting destructor'
namespace f4m_1400d5e90 {
class ExtraDecalGroup {
public:
    void* ExtraDecalGroup_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDecalGroup_dtor(void* object);

void* ExtraDecalGroup::ExtraDecalGroup_scalar_deleting_destructor(unsigned int flags)
{
    ExtraDecalGroup_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5e90

// @f4 0x1400d5ef0
// ExtraDirectAtTarget::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5ef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDirectAtTarget_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5ef0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5f40
// ExtraDismemberedLimbs::`scalar deleting destructor'
namespace f4m_1400d5f40 {
class ExtraDismemberedLimbs {
public:
    void* ExtraDismemberedLimbs_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDismemberedLimbs_dtor(void* object);

void* ExtraDismemberedLimbs::ExtraDismemberedLimbs_scalar_deleting_destructor(unsigned int flags)
{
    ExtraDismemberedLimbs_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5f40

// @f4 0x1400d5fa0
// ExtraDistantData::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d5fa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDistantData_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d5fa0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5ff0
// ExtraDroppedItemList::`scalar deleting destructor'
namespace f4m_1400d5ff0 {
class ExtraDroppedItemList {
public:
    void* ExtraDroppedItemList_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDroppedItemList_dtor(void* object);

void* ExtraDroppedItemList::ExtraDroppedItemList_scalar_deleting_destructor(unsigned int flags)
{
    ExtraDroppedItemList_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d5ff0

// @f4 0x1400d6050
// ExtraEditorRef3DData::`scalar deleting destructor'
namespace f4m_1400d6050 {
class ExtraEditorRef3DData {
public:
    void* ExtraEditorRef3DData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraEditorRef3DData_dtor(void* object);

void* ExtraEditorRef3DData::ExtraEditorRef3DData_scalar_deleting_destructor(unsigned int flags)
{
    ExtraEditorRef3DData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6050

// @f4 0x1400d60b0
// ExtraEditorRefMoveData::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d60b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEditorRefMoveData_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d60b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6100
// ExtraEmittanceSource::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6100 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEmittanceSource_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6100
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6150
// ExtraEnableStateChildren::`scalar deleting destructor'
namespace f4m_1400d6150 {
class ExtraEnableStateChildren {
public:
    void* ExtraEnableStateChildren_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraEnableStateChildren_dtor(void* object);

void* ExtraEnableStateChildren::ExtraEnableStateChildren_scalar_deleting_destructor(unsigned int flags)
{
    ExtraEnableStateChildren_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6150

// @f4 0x1400d61b0
// ExtraEnableStateParent::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d61b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEnableStateParent_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d61b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6200
// ExtraEncounterZone::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6200 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEncounterZone_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6200
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6250
// ExtraFactionChanges::`scalar deleting destructor'
namespace f4m_1400d6250 {
extern const void* const DAT_142c53870[];
extern const void* const DAT_142c4bdf0[];

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ExtraDataArray_1400d6250 : BSTArrayHeapAllocator {
    BSTArrayBase items;             

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraFactionChanges_1400d6250 {
    const void* const* vtable;       
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    ExtraDataArray_1400d6250 changes;
};

void* ExtraFactionChanges_scalar_deleting_destructor(ExtraFactionChanges_1400d6250* object, uint32_t flags)
{
    object->vtable = DAT_142c53870;
    object->changes.Destroy();
    object->vtable = DAT_142c4bdf0;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_1400d6250

// @f4 0x1400d62f0
// ExtraFollowerSwimBreadcrumb::`scalar deleting destructor'
namespace f4m_1400d62f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExtraFollowerSwimBreadcrumb_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d62f0

// @f4 0x1400d6340
// ExtraFollowerSwimBreadcrumbs::`scalar deleting destructor'
namespace f4m_1400d6340 {
class ExtraFollowerSwimBreadcrumbs {
public:
    void* ExtraFollowerSwimBreadcrumbs_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraFollowerSwimBreadcrumbs_dtor(void* object);

void* ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs_scalar_deleting_destructor(unsigned int flags)
{
    ExtraFollowerSwimBreadcrumbs_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6340

// @f4 0x1400d63a0
// ExtraFriendHits::`scalar deleting destructor'
namespace f4m_1400d63a0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayOwner {
    void* vtable;
    void* field_08;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraFriendHits_scalar_deleting_destructor(ArrayOwner* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, extra, 0);
    }
    return extra;
}
}   // namespace f4m_1400d63a0

// @f4 0x1400d6430
// ExtraFurnitureEntryData::`scalar deleting destructor'
namespace f4m_1400d6430 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraFurnitureEntryData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m30) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d6430

// @f4 0x1400d64b0
// ExtraGhost::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d64b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraGhost_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d64b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6500
// ExtraGroupConstraint::`scalar deleting destructor'
namespace f4m_1400d6500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ExtraGroupConstraint_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m20);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d6500

// @f4 0x1400d6570
// ExtraGuardedRefData::`scalar deleting destructor'
namespace f4m_1400d6570 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* const DAT_142c538d0[];
extern const void* const DAT_142c4bdf0[];

struct ItemArray_1400d6570 : BSTArrayHeapAllocator {
    BSTArrayBase items;                      

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraGuardedRefData_1400d6570 {
    const void* const* vtable;               
    uint64_t unk08;                          
    uint64_t unk10;                          
    ItemArray_1400d6570 items;               
};

void* ExtraGuardedRefData_scalar_deleting_destructor(ExtraGuardedRefData_1400d6570* object, uint32_t flags)
{
    object->vtable = DAT_142c538d0;
    object->items.Destroy();
    object->vtable = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1400d6570

// @f4 0x1400d6610
// ExtraIgnoredBySandbox::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraIgnoredBySandbox_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6610
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6660
// ExtraInputEnableLayer::`scalar deleting destructor'
namespace f4m_1400d6660 {
class ExtraInputEnableLayer {
public:
    void* ExtraInputEnableLayer_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraInputEnableLayer_dtor(void* object);

void* ExtraInputEnableLayer::ExtraInputEnableLayer_scalar_deleting_destructor(unsigned int flags)
{
    ExtraInputEnableLayer_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6660

// @f4 0x1400d66c0
// ExtraInstanceData::`scalar deleting destructor'
namespace f4m_1400d66c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraInstanceData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d66c0

// @f4 0x1400d6740
// ExtraInteraction::`scalar deleting destructor'
namespace f4m_1400d6740 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
void BSTArray_dtor_17(void* apThis);
extern void* DAT_142c4bdf0[];

Object* ExtraInteraction_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSTArray_dtor_17(&apThis->k18);
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d6740

// @f4 0x1400d67b0
// ExtraItemDropper::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d67b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraItemDropper_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d67b0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6800
// ExtraLastFinishedSequence::`scalar deleting destructor'
namespace f4m_1400d6800 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53590[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* ExtraLastFinishedSequence_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53590;
    BSFixedString_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d6800

// @f4 0x1400d6870
// ExtraLevCreaModifier::`scalar deleting destructor'
namespace f4m_1400d6870 {
class BSExtraData
{
public:
    virtual ~BSExtraData() {}
    virtual bool Differs(const BSExtraData* other) const;
};

class ExtraLevCreaModifier : public BSExtraData
{
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ExtraLevCreaModifier* ExtraLevCreaModifier_scalar_deleting_destructor(ExtraLevCreaModifier* extra, uint32_t deleteFlags)
{
    extra->ExtraLevCreaModifier::~ExtraLevCreaModifier();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400d6870

// @f4 0x1400d68c0
// ExtraLeveledCreature::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d68c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLeveledCreature_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d68c0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6910
// ExtraLeveledItemBase::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6910 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLeveledItemBase_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6910
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6960
// ExtraLight::`scalar deleting destructor'
namespace f4m_1400d6960 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53170[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraLight_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c53170;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        Object3* value3 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d6960

// @f4 0x1400d6a00
// ExtraLinkedRef::`scalar deleting destructor'
namespace f4m_1400d6a00 {
extern "C" {
extern const void* const DAT_142c4bdf0[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* alloc);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
}

struct Arr_1400d6a00 {
    uint32_t cap;
    uint32_t pad04;
    void* data;
    uint64_t pad10;
    uint32_t size;

    __forceinline ~Arr_1400d6a00() {
        void* p = (cap & 0x80000000u) ? &data : data;
        if (p) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

struct Extra_1400d6a00 {
    const void* vftable;
    uint8_t pad08[0x10];
    Arr_1400d6a00 arr;

    // Destroys ExtraData array and optionally frees this object.
    // src: PC_PDB_2019 0x1400d6a00
    void* ScalarDtor_1400d6a00(uint32_t flags);
};

void* Extra_1400d6a00::ScalarDtor_1400d6a00(uint32_t flags) {
    arr.~Arr_1400d6a00();
    vftable = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6a00

// @f4 0x1400d6b40
// ExtraLocationRefType::`scalar deleting destructor'
namespace f4m_1400d6b40 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayOwner {
    void* vtable;
    void* field_08;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraLocationRefType_scalar_deleting_destructor(ArrayOwner* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, extra, 0);
    }
    return extra;
}
}   // namespace f4m_1400d6b40

// @f4 0x1400d6bd0
// ExtraLockList::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6bd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLockList_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6bd0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6c20
// ExtraMagicCaster::`scalar deleting destructor'
namespace f4m_1400d6c20 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// ExtraMagicCaster (src: RTTI)
struct ExtraMagicCaster {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMagicCaster;
};

// src: RTTI vtable ??_7BSExtraData@@6B@
extern const void* const DAT_142c4bdf0[];
// src: RTTI vtable ??_7ExtraMagicCaster@@6B@
extern const void* const DAT_142c53ad0[];
// src: RTTI vtable ??_7ExtraMagicCaster@@6BMagicCaster@@@
extern const void* const DAT_142c53af8[];
void MagicCaster_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the ExtraMagicCaster vtable)
ExtraMagicCaster* ExtraMagicCaster_ScalarDeletingDestructor(ExtraMagicCaster* object, uint32_t flags)
{
    object->vtable = DAT_142c53ad0;
    object->vtableMagicCaster = DAT_142c53af8;
    MagicCaster_dtor(&object->vtableMagicCaster);
    object->vtable = DAT_142c4bdf0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400d6c20

// @f4 0x1400d6ca0
// ExtraMapMarker::`scalar deleting destructor'
namespace f4m_1400d6ca0 {
class ExtraMapMarker {
public:
    void* ExtraMapMarker_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraMapMarker_dtor(void* object);

void* ExtraMapMarker::ExtraMapMarker_scalar_deleting_destructor(unsigned int flags)
{
    ExtraMapMarker_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d6ca0

// @f4 0x1400d6d00
// ExtraMasterFileCell::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6d00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMasterFileCell_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6d00
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6d50
// ExtraMasterLocation::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6d50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMasterLocation_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6d50
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6da0
// ExtraMultiBound::`scalar deleting destructor'
namespace f4m_1400d6da0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53650[];
extern void* DAT_142c4bdf0[];

Object* ExtraMultiBound_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c53650;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d6da0

// @f4 0x1400d6e20
// ExtraMultiBoundData::`scalar deleting destructor'
namespace f4m_1400d6e20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bdf0[];
extern unsigned char DAT_142c53610[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* ExtraMultiBoundData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142c53610;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    apArg1->m0 = DAT_142c4bdf0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400d6e20

// @f4 0x1400d6ed0
// ExtraMultiBoundRef::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d6ed0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMultiBoundRef_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d6ed0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6f20
// ExtraOcclusionShape::`scalar deleting destructor'
namespace f4m_1400d6f20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c4bdf0[];

Object* ExtraOcclusionShape_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d6f20

// @f4 0x1400d6f90
// ExtraPackage::`scalar deleting destructor'
namespace f4m_1400d6f90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraPackage_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d6f90

// @f4 0x1400d6fe0
// ExtraPackageStartLocation::`scalar deleting destructor'
namespace f4m_1400d6fe0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraPackageStartLocation_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400d6fe0

// @f4 0x1400d7030
// ExtraPatrolRefInUseData::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPatrolRefInUseData_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7030
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7080
// ExtraPersistentCell::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7080 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPersistentCell_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7080
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d70d0
// ExtraPlayerCrimeList::`scalar deleting destructor'
namespace f4m_1400d70d0 {
class ExtraPlayerCrimeList {
public:
    void* ExtraPlayerCrimeList_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPlayerCrimeList_dtor(void* object);

void* ExtraPlayerCrimeList::ExtraPlayerCrimeList_scalar_deleting_destructor(unsigned int flags)
{
    ExtraPlayerCrimeList_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d70d0

// @f4 0x1400d7130
// ExtraPortal::`scalar deleting destructor'
namespace f4m_1400d7130 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c4bdf0[];

Object* ExtraPortal_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d7130

// @f4 0x1400d71a0
// ExtraPowerArmor::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d71a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPowerArmor_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d71a0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d71f0
// ExtraPowerArmorPreload::`scalar deleting destructor'
namespace f4m_1400d71f0 {
class ExtraPowerArmorPreload {
public:
    void* ExtraPowerArmorPreload_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPowerArmorPreload_dtor(void* object);

void* ExtraPowerArmorPreload::ExtraPowerArmorPreload_scalar_deleting_destructor(unsigned int flags)
{
    ExtraPowerArmorPreload_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d71f0

// @f4 0x1400d7250
// ExtraPromotedRef::`scalar deleting destructor'
namespace f4m_1400d7250 {
// vftable of BSExtraData.  src: RTTI
extern const void* const DAT_142c4bdf0[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
// BSTArrayBase and BSTArrayHeapAllocator destructors.
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Stand-in for ExtraPromotedRef: BSExtraData, then a BSTArray of promoting references.
struct ExtraPromotedRef1400d7250 {
    const void* const* vftable;       // 00
    void* next;                       // 08
    char pad10[8];
    BSTArrayHeapAllocator allocator;  // 18
    BSTArrayBase base;                // 28

    ExtraPromotedRef1400d7250* ExtraPromotedRef_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - ExtraPromotedRef, virtual function slot 0: scalar deleting destructor.
ExtraPromotedRef1400d7250* ExtraPromotedRef1400d7250::ExtraPromotedRef_scalar_deleting_destructor(uint32_t flags)
{
    if (allocator.data != NULL)
    {
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
    vftable = DAT_142c4bdf0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7250

// @f4 0x1400d72e0
// ExtraRaceData::`scalar deleting destructor'
namespace f4m_1400d72e0 {
class ExtraRaceData {
public:
    void* ExtraRaceData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRaceData_dtor(void* object);

void* ExtraRaceData::ExtraRaceData_scalar_deleting_destructor(unsigned int flags)
{
    ExtraRaceData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d72e0

// @f4 0x1400d7340
// ExtraRagDollData::`scalar deleting destructor'
namespace f4m_1400d7340 {
class ExtraRagDollData {
public:
    void* ExtraRagDollData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRagDollData_dtor(void* object);

void* ExtraRagDollData::ExtraRagDollData_scalar_deleting_destructor(unsigned int flags)
{
    ExtraRagDollData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7340

// @f4 0x1400d73a0
// ExtraRandomTeleportMarker::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d73a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRandomTeleportMarker_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d73a0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d73f0
// ExtraRefWeaponSounds::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d73f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefWeaponSounds_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d73f0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7440
// ExtraRefrPath::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7440 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefrPath_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7440
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7490
// ExtraRefractionProperty::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7490 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefractionProperty_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7490
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d74e0
// ExtraReservedMarkers::`scalar deleting destructor'
namespace f4m_1400d74e0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bdf0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayOwner {
    void* vtable;
    void* field_08;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraReservedMarkers_scalar_deleting_destructor(ArrayOwner* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &DAT_142c4bdf0;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, extra, 0);
    }
    return extra;
}
}   // namespace f4m_1400d74e0

// @f4 0x1400d7570
// ExtraRoom::`scalar deleting destructor'
namespace f4m_1400d7570 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* p18;
};
extern void* DAT_142c53690[];
extern void* DAT_142c4bdf0[];

Object* ExtraRoom_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c53690;
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = DAT_142c4bdf0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400d7570

// @f4 0x1400d75f0
// ExtraRoomRefData::`scalar deleting destructor'
namespace f4m_1400d75f0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c538b0[];
    extern char DAT_142c4bdf0[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void ExtraRoomRefData_Clear(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct ExtraRoomRefData_scalar_deleting_destructor {
    void* vptr;

    ExtraRoomRefData_scalar_deleting_destructor(int flag);
};

ExtraRoomRefData_scalar_deleting_destructor::ExtraRoomRefData_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142c538b0;
    ExtraRoomRefData_Clear(this);
    vptr = DAT_142c4bdf0;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1400d75f0

// @f4 0x1400d7660
// ExtraRunOncePacks::`scalar deleting destructor'
namespace f4m_1400d7660 {
class ExtraRunOncePacks {
public:
    void* ExtraRunOncePacks_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRunOncePacks_dtor(void* object);

void* ExtraRunOncePacks::ExtraRunOncePacks_scalar_deleting_destructor(unsigned int flags)
{
    ExtraRunOncePacks_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7660

// @f4 0x1400d76c0
// ExtraSavedAnimation::`scalar deleting destructor'
namespace f4m_1400d76c0 {
class ExtraSavedAnimation {
public:
    void* ExtraSavedAnimation_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSavedAnimation_dtor(void* object);

void* ExtraSavedAnimation::ExtraSavedAnimation_scalar_deleting_destructor(unsigned int flags)
{
    ExtraSavedAnimation_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d76c0

// @f4 0x1400d7720
// ExtraSavedHavokData::`scalar deleting destructor'
namespace f4m_1400d7720 {
class ExtraSavedHavokData {
public:
    void* ExtraSavedHavokData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSavedHavokData_dtor(void* object);

void* ExtraSavedHavokData::ExtraSavedHavokData_scalar_deleting_destructor(unsigned int flags)
{
    ExtraSavedHavokData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7720

// @f4 0x1400d7780
// ExtraSayToTopicInfo::`scalar deleting destructor'
namespace f4m_1400d7780 {
class ExtraSayToTopicInfo {
public:
    void* ExtraSayToTopicInfo_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSayToTopicInfo_dtor(void* object);

void* ExtraSayToTopicInfo::ExtraSayToTopicInfo_scalar_deleting_destructor(unsigned int flags)
{
    ExtraSayToTopicInfo_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7780

// @f4 0x1400d77e0
// ExtraSayTopicInfoOnceADay::`scalar deleting destructor'
namespace f4m_1400d77e0 {
class ExtraSayTopicInfoOnceADay {
public:
    void* ExtraSayTopicInfoOnceADay_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSayTopicInfoOnceADay_dtor(void* object);

void* ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay_scalar_deleting_destructor(unsigned int flags)
{
    ExtraSayTopicInfoOnceADay_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d77e0

// @f4 0x1400d7840
// ExtraScriptedAnimDependence::`scalar deleting destructor'
namespace f4m_1400d7840 {
// ExtraScriptedAnimDependence deleting destructor: clears and destroys the array, runs the BSExtraData base
// destructor and, when bit 0 of the flags is set, frees the object to the game heap.  src: RTTI (vtable names)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTArrayBase_dtor(BSTArrayBase* a_base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator) throw();

struct DependenceArray
{
	void Clear()
	{
		if (allocator.data) {
			allocator.Deallocate();
			base.size = 0;
		}
	}

	void Destroy()
	{
		Clear();
		BSTArrayBase_dtor(&base);
		BSTArrayHeapAllocator_dtor(&allocator);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

class BSExtraData  // src: RTTI
{
public:
	virtual ~BSExtraData() {}

	BSExtraData* next;  // 08
	uint64_t unk10;     // 10
};

// Modelled without its BSExtraData base (same layout) so that the base destructor runs as an explicit call after the
// array cleanup, as in the game's code.
class ExtraScriptedAnimDependence  // src: RTTI
{
public:
	virtual ~ExtraScriptedAnimDependence()
	{
		dependents.Destroy();
	}

	ExtraScriptedAnimDependence* ExtraScriptedAnimDependence_scalar_deleting_destructor(uint32_t a_flags);

	BSExtraData* next;                // 08
	uint64_t unk10;                   // 10
	DependenceArray dependents;       // 18
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::ExtraScriptedAnimDependence_scalar_deleting_destructor(uint32_t a_flags)
{
	this->ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence();
	reinterpret_cast<BSExtraData*>(this)->BSExtraData::~BSExtraData();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_1400d7840

// @f4 0x1400d78e0
// ExtraSeed::`scalar deleting destructor'
namespace f4m_1400d78e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
};

class ExtraSeed : public BSExtraData
{
};

ExtraSeed* ExtraSeed_scalar_deleting_destructor(ExtraSeed* extra, uint32_t deleteFlags)
{
    extra->BSExtraData::~BSExtraData();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, extra, false);
    }
    return extra;
}
}   // namespace f4m_1400d78e0

// @f4 0x1400d7930
// ExtraShouldWear::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraShouldWear_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7930
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7980
// ExtraSoul::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSoul_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7980
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d79d0
// ExtraSound::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d79d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSound_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d79d0
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a20
// ExtraSpawnContainer::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSpawnContainer_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7a20
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a70
// ExtraStartingWorldOrCell::`scalar deleting destructor'
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace f4m_1400d7a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraStartingWorldOrCell_scalar_deleting_destructor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7a70
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7ac0
// ExtraUsedMarkers::`scalar deleting destructor'
namespace f4m_1400d7ac0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct S : BSExtraData {
    char pad[0x10];
    Arr arr;
};

void* ExtraUsedMarkers_scalar_deleting_destructor(S* self, uint32_t flags)
{
    if (self->arr.data) {
        BSTArrayHeapAllocator_Deallocate(&self->arr);
        self->arr.size = 0;
    }
    BSTArrayBase_dtor(&self->arr.size);
    BSTArrayHeapAllocator_dtor(&self->arr);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400d7ac0

// @f4 0x1400d7b50
// ExtraWaterData::`scalar deleting destructor'
namespace f4m_1400d7b50 {
class ExtraWaterData {
public:
    void* ExtraWaterData_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraWaterData_dtor(void* object);

void* ExtraWaterData::ExtraWaterData_scalar_deleting_destructor(unsigned int flags)
{
    ExtraWaterData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400d7b50

// @f4 0x1400d7bb0
// PatrolRefData::`scalar deleting destructor'
namespace f4m_1400d7bb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void PatrolRefData_dtor(void* object);

void* PatrolRefData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    PatrolRefData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7bb0

// @f4 0x1400d7c10
// RagDollData::`scalar deleting destructor'
namespace f4m_1400d7c10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void RagDollData_dtor(void* object);

void* RagDollData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    RagDollData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400d7c10

// @f4 0x1400d7db0
// BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400d7db0 {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_14(DismemberedLimb* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t DismemberedLimbPtrArray::BSTArray_Add_14(DismemberedLimb* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(DismemberedLimb*));
    if (index != (uint32_t)-1) {
        new (&static_cast<DismemberedLimb**>(data)[index]) DismemberedLimb*(item);
    }
    return index;
}
}   // namespace f4m_1400d7db0

// @f4 0x1400d7fe0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1400d7fe0 {
struct Entry {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

struct Functor {
    void* vt;
    void* alloc;
};

extern uint8_t DAT_142c4a948[];
uint32_t BSTArrayBase_AddUninitialized(void* base, Functor* f, uint32_t capacity, uint32_t itemSize);

class EntryArray {
public:
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint32_t BSTArray_Add_17(const Entry* src);
};

uint32_t EntryArray::BSTArray_Add_17(const Entry* src)
{
    Functor functor;
    ((void**)&functor)[0] = (void*)DAT_142c4a948;
    functor.alloc = this;
    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)this + 0x10, &functor, capacity, 0x28);
    Entry* dest = (Entry*)((uint8_t*)data + (uint64_t)index * 0x28);
    if (dest) {
        *dest = *src;
    }
    return index;
}
}   // namespace f4m_1400d7fe0

// @f4 0x1400d8060
// BSTArray<ExtraPowerLinks::Element,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400d8060 {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_18(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::BSTArray_Add_18(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_1400d8060

// @f4 0x1400d8140
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1400d8140 {
// BSTArray_Add_20: makes room for one more element at the end of a heap array of 24-byte elements and returns its
// index (-1 when the array cannot grow). The array uses include/ BSTArray.h; the element is a private stand-in.

struct Element
{
    uint8_t unknown00[0x18];
};

template <class T>
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_20();

    // Adds room for elements through this array's own allocator.
    uint32_t AddUninitialized(uint32_t capacity, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, itemSize);
    }
};

template <class T>
uint32_t HeapArray<T>::BSTArray_Add_20()
{
    return AddUninitialized(capacity, sizeof(T));
}

template uint32_t HeapArray<Element>::BSTArray_Add_20();
}   // namespace f4m_1400d8140

// @f4 0x1400d8290
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1400d8290 {
class Array_1400d8290 : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_Add_2(const uint32_t* item);

    BSTArrayBase base;
};

uint32_t Array_1400d8290::BSTArray_Add_2(const uint32_t* item)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(uint32_t));
    new ((uint32_t*)data + index) uint32_t(*item);
    return index;
}
}   // namespace f4m_1400d8290

// @f4 0x1400d8430
// BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400d8430 {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DismemberedLimbPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DismemberedLimb*));
}
}   // namespace f4m_1400d8430

// @f4 0x1400d8530
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400d8530 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400d8530

// @f4 0x1400d85f0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400d85f0 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BreakableFXManager_ActiveFXArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace f4m_1400d85f0

// @f4 0x1400d8670
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400d8670 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraGuardedRefData_GuardInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace f4m_1400d8670

// @f4 0x1400d86b0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_1400d86b0 {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ExtraLinkedRef_LinkedRefArraySmall16::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace f4m_1400d86b0

// @f4 0x1400d86f0
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400d86f0 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MarkerUsedDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace f4m_1400d86f0

// @f4 0x1400d88e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1400d88e0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1400d88e0

// @f4 0x1400d8c10
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400d8c10 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c10

// @f4 0x1400d8c40
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400d8c40 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BreakableFXManager_ActiveFXArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c40

// @f4 0x1400d8c70
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400d8c70 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRefAliasInstanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8c70

// @f4 0x1400d8ca0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::Clear   bstarray.inl:1188
namespace f4m_1400d8ca0 {
// BSTArray_Clear_4: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400d8ca0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_1400d8ca0 {
    void BSTArray_Clear_4(bool a_freeMemory);

    SmallArrayAllocator_1400d8ca0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_1400d8ca0::BSTArray_Clear_4(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400d8ca0

// @f4 0x1400d8ce0
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400d8ce0 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MarkerUsedDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400d8ce0

// @f4 0x1400d9150
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400d9150 {
struct PointerTripleEntry {
  PointerTripleEntry() : first(0), second(0), third(0) {}
  void *first;
  void *second;
  void *third;
};

// src: reasoned construction of a range of empty three-pointer entries.
void ConstructPointerTripleRange(PointerTripleEntry *const *storage,
                                  uint32_t first, uint32_t count) {
  PointerTripleEntry *entry = *storage + first;
  if (count) {
    uint64_t remaining = count;
    do {
      new (entry) PointerTripleEntry();
      ++entry;
    } while (--remaining);
  }
}
}   // namespace f4m_1400d9150

// @f4 0x1400d9190
// BSTArray<ExtraPowerLinks::Element,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400d9190 {
// BSTArray_ConstructDefaultItems_2: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void BSTArray_ConstructDefaultItems_2(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::BSTArray_ConstructDefaultItems_2(uint32_t start, uint32_t count)
{
    ObjectPointer* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace f4m_1400d9190

// @f4 0x1400d91c0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400d91c0 {
// src: reasoned name
void ClearArrayElements16(void* storage, uint32_t first, uint32_t count)
{
    if (*static_cast<uint32_t*>(storage) & 0x80000000u) {
        storage = static_cast<unsigned char*>(storage) + 8;
    } else {
        storage = *reinterpret_cast<void**>(
            static_cast<unsigned char*>(storage) + 8);
    }

    uint64_t* element = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uintptr_t>(storage) + static_cast<uintptr_t>(first) * 16);
    if (count != 0) {
        size_t remaining = count;
        do {
            if (element) {
                element[0] = 0;
                element[1] = 0;
            }
            element += 2;
        } while (--remaining);
    }
}
}   // namespace f4m_1400d91c0

// @f4 0x1400d9390
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:209
namespace f4m_1400d9390 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1400d9390

// @f4 0x1400d95b0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400d95b0 {
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1400d95b0

// @f4 0x1400d95c0
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400d95c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1400d95c0

// @f4 0x1400d95d0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::DestructItems   bstarray.inl:1452
namespace f4m_1400d95d0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1400d95d0

// @f4 0x1400d95e0
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400d95e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1400d95e0

// @f4 0x1400d97d0
// MagicCaster::FinishCastImpl   magiccaster.h:93
namespace f4m_1400d97d0 {
class MagicCaster;

// src: RTTI slot 8. FinishCastImpl is inferred from the corresponding casting hooks.
extern "C" void MagicCaster_FinishCastImpl(MagicCaster*)
{
}
}   // namespace f4m_1400d97d0

// @f4 0x1400d97e0
// BSFadeNode::ForceFadeOut   bsfadenode.h:271
namespace f4m_1400d97e0 {
// An engine object whose flag word is stored at offset 0x108.  The two bits
// touched here are the only state this function changes.
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;

    void setFlags();
};

// Flip the two flags: clear bit 15, set bit 38.
void FlagHolder::setFlags() {
    flags &= ~(1ULL << 15);
    flags |= (1ULL << 38);
}
}   // namespace f4m_1400d97e0

// @f4 0x1400d9800
// IAnimationGraphManagerHolder::GetAnimationGraphManager   ianimationgraphmanagerholder.h:43
namespace f4m_1400d9800 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void IAnimationGraphManagerHolder_GetAnimationGraphManager(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1400d9800

// @f4 0x1400d9810
// BSTArray<DismemberedLimb *,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1400d9810 {
// BSTArray_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400d9810 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt(uint32_t a_index);
};

uint64_t* Object_1400d9810::BSTArray_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400d9810

// @f4 0x1400d9830
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1400d9830 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTArray_GetAt_3(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_1400d9830

// @f4 0x1400d9840
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1400d9840 {
struct FUN_1400d9840_Entry
{
    uint8_t data[0xc];
};

// Reasoned: element i (12-byte entries at 0x00).
struct FUN_1400d9840_Array
{
    FUN_1400d9840_Entry* BSTArray_GetAt_4(uint32_t index);
    FUN_1400d9840_Entry* data;
};

FUN_1400d9840_Entry* FUN_1400d9840_Array::BSTArray_GetAt_4(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_1400d9840

// @f4 0x1400d9860
// BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTDefaultScatterTable<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *> > >::Get   bsthashmap.h:211
namespace f4m_1400d9860 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1400d9860

// @f4 0x1400d9990
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundDa   bsthashmap.h:211
namespace f4m_1400d9990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1400d9990

// @f4 0x1400d9b20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:301
namespace f4m_1400d9b20 {
// A node of the bucket chain: the key, the value and the next node.
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

// The hash table that owns the bucket array.
struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* end;
    void* unk18;
    HashEntry* buckets;
};

HashEntry* BSTScatterTableKernel_GetAt_10(HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = nullptr;
    if (buckets != nullptr) {
        size_t index = (size_t)(table->bucketCount - 1) & hash;
        HashEntry* item = &buckets[index];
        if (item != nullptr && item->next != nullptr) {
            uint64_t wanted = *key;
            do {
                if (item->key == wanted) {
                    result = item;
                    break;
                }
                item = item->next;
            } while (item != nullptr && item != table->end);
        }
    }
    return result;
}
}   // namespace f4m_1400d9b20

// @f4 0x1400d9b80
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,   bstscattertable.h:1133
namespace f4m_1400d9b80 {
struct InternedString;
struct CacheValue;

void BSCRC32_GenerateCRC(uint32_t* hash, const InternedString* key, uint32_t seed);

struct CacheEntry
{
    const InternedString* key;
    CacheValue* value;
    CacheEntry* next;
};

struct StringCache
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    CacheEntry* Find(const InternedString* const& key, uint32_t hash) const
    {
        CacheEntry* result = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            CacheEntry* entry = entries + index;
            if (entry && entry->next)
            {
                const InternedString* requested = key;
                do
                {
                    if (entry->key == requested)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }
};

bool BSTScatterTableBase_GetAtImpl(const StringCache* cache, const InternedString* const& key, CacheValue*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    CacheEntry* entry = cache->Find(key, hash);
    bool found = entry != 0 ? true : false;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1400d9b80

// @f4 0x1400d9d40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1133
namespace f4m_1400d9d40 {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* dst, const void* src);

struct ScatterEntry {  // src: reasoned
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableBase_GetAtImpl_2(const uint64_t& key, void* outValue) const;  // src: reasoned
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_2(const uint64_t& key, void* outValue) const {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    const ScatterEntry* found = nullptr;
    if (entries) {
        const ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        BSTSmartPointer_op_assign(outValue, &found->value);
    }
    return result;
}
}   // namespace f4m_1400d9d40

// @f4 0x1400d9de0
// MagicCaster::GetCasterStatsObject   magiccaster.h:121
namespace f4m_1400d9de0 {
// Returns zero.
int MagicCaster_GetCasterStatsObject()
{
    return 0;
}
}   // namespace f4m_1400d9de0

// @f4 0x1400d9df0
// ExtraAttachedArrows3D::DataItem::GetClockTicksElapsed   extradataobjects.h:3070
namespace f4m_1400d9df0 {
// src: reasoned — elapsed system ticks since the timer's stored starting tick.
uint64_t ElapsedSystemTicks(const void* timer)
{
    return GetTickCount64() - *reinterpret_cast<const uint64_t*>(
        static_cast<const uint8_t*>(timer) + 8);
}
}   // namespace f4m_1400d9df0

// @f4 0x1400d9f10
// BGSStoryTeller::GetIsQuestStarted   bgsstoryteller.h:93
namespace f4m_1400d9f10 {
// True when the pointer is in any of the object's three pointer arrays (+0x58 first, then +0x40, then +0x70).
// Real name unknown.

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t GetItemIndex(T* item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((T**)data)[i] == item)
                index = i;
        }
        return index;
    }
};

struct Item;

struct ThreeArrayOwner
{
    bool BGSStoryTeller_GetIsQuestStarted(Item* item);

    char unk00[0x40];
    PointerArray<Item> first;    // 40
    PointerArray<Item> second;   // 58
    PointerArray<Item> third;    // 70
};

bool ThreeArrayOwner::BGSStoryTeller_GetIsQuestStarted(Item* item)
{
    return second.GetItemIndex(item) != (uint32_t)-1 || first.GetItemIndex(item) != (uint32_t)-1 || third.GetItemIndex(item) != (uint32_t)-1;
}
}   // namespace f4m_1400d9f10

// @f4 0x1400d9fc0
// BSSimpleList<TESObjectREFR *>::GetItem   bssimplelist.inl:80
namespace f4m_1400d9fc0 {
void* BSSimpleList_GetItem(void* value)
{
    return value;
}
}   // namespace f4m_1400d9fc0

// @f4 0x1400d9fd0
// ActorState::GetLifeState   actorstate.h:50
namespace f4m_1400d9fd0 {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int ActorState_GetLifeState(const Flags* apThis)
{
	return (apThis->uiFlags >> 17) & 0xf;
}
}   // namespace f4m_1400d9fd0

// @f4 0x1400d9fe0
// MagicCaster::GetMagicNode   magiccaster.h:129
namespace f4m_1400d9fe0 {
// Returns zero.
int MagicCaster_GetMagicNode()
{
    return 0;
}
}   // namespace f4m_1400d9fe0

// @f4 0x1400da050
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:236
namespace f4m_1400da050 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1400da050

// @f4 0x1400da140
// BGSRefAlias::HasKeyword   bgsrefalias.h:236
namespace f4m_1400da140 {
class BGSKeyword;
class TBO_InstanceData;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};
class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* keyword) const;
};

template <class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V> struct BSTScatterTableTraits {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class K, class V> class BSTScatterTableKernel : BSTScatterTableTraits<K,V>, BSTScatterTableDefaultHashPolicy<K> {
protected:
    typedef BSTScatterTableEntry<K,V> Entry;
    uint32_t uiSize, uiFree, uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned hash, const K& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class K, class V> class BSTDefaultScatterTable : BSTScatterTableKernel<K,V> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const
    {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern BSTDefaultScatterTable<const BGSRefAlias*, BGSKeywordForm*> DAT_143714258;

// src: PC_PDB_2019 0x1400da140
bool BGSRefAlias::HasKeyword(const BGSKeyword* keyword) const
{
    BGSKeywordForm* keywords = 0;
    DAT_143714258.GetAt(this, keywords);
    if (keywords)
        return keywords->HasKeyword(keyword, 0);
    return false;
}
}   // namespace f4m_1400da140

// @f4 0x1400da770
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1400da770 {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_2(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace f4m_1400da770

// @f4 0x1400da840
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1400da840 {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* data,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: reasoned name
uint32_t InsertUninitialized24(BSTArrayHeapAllocator* heap, uint32_t index)
{
    const uint32_t capacity = heap->capacity;
    void* const data = heap->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(heap);
    return BSTArrayBase_InsertUninitialized(reinterpret_cast<BSTArrayBase*>(heap + 1),
                         allocator, data, capacity, index, 0x18);
}
}   // namespace f4m_1400da840

// @f4 0x1400da910
// BSFadeNode::IsVisible   bsfadenode.h:162
namespace f4m_1400da910 {
struct Actor
{
    uint8_t unk000[0x108];
    uint64_t flags108;
    uint8_t unk110[0x1A0 - 0x110];
    float unk1A0;
};

extern bool BSFadeNode_bFadeEnabled;

// True unless flag bit 15 is clear, the global switch is on and the value at +0x1A0 is not positive.
bool BSFadeNode_IsVisible(Actor* actor)
{
    bool flagged = (actor->flags108 >> 15) & 1;
    if (flagged)
        return true;
    if (BSFadeNode_bFadeEnabled && actor->unk1A0 <= 0.0f)
        return false;
    return true;
}
}   // namespace f4m_1400da910

// @f4 0x1400da940
// BSSimpleList<REF_ACTIVATE_DATA *>::ItemsInList   bssimplelist.inl:218
namespace f4m_1400da940 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1400da940

// @f4 0x1400da960
// BSSimpleList<TESObjectREFR *>::ItemsInList   bssimplelist.inl:218
namespace f4m_1400da960 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_ItemsInList_2(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1400da960

// @f4 0x1400da9e0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400da9e0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400da9e0

// @f4 0x1400daa40
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400daa40 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BreakableFXManager_ActiveFXArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace f4m_1400daa40

// @f4 0x1400daa70
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400daa70 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRefAliasInstanceDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSRefAliasInstanceData) */);
}
}   // namespace f4m_1400daa70

// @f4 0x1400daaa0
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400daaa0 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraGuardedRefData_GuardInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace f4m_1400daaa0

// @f4 0x1400daad0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::MoveItems   bstarray.inl:1478
namespace f4m_1400daad0 {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRef_LinkedRefArraySmall16::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace f4m_1400daad0

// @f4 0x1400dab10
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400dab10 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void MarkerUsedDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace f4m_1400dab10

// @f4 0x1400dace0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1400dace0 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int BSTArray_QAllocSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1400dace0

// @f4 0x1400db470
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400db470 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400db470
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400db7e0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1400db7e0 {
void BSTArray_Remove_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400db7e0

// @f4 0x1400db840
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1400db840 {
struct Buf {
    void* data;
    uint8_t unknown8[8];
    int count;
};

void BSTArrayBase_MoveItems(int* count, void* data, int start, int end, int remaining, int elemSize);

// Erases len elements starting at start, compacting the buffer or clearing it when fully consumed.
void BSTArray_Remove_5(Buf* buf, int start, int len)
{
    if (len == buf->count) {
        if (buf->data)
            buf->count = 0;
        return;
    }
    BSTArrayBase_MoveItems(&buf->count, buf->data, start, start + len, buf->count - start - len, 0x18);
    buf->count -= len;
}
}   // namespace f4m_1400db840

// @f4 0x1400db8a0
// BSTArray<ExtraFollower::FollowerInfo,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1400db8a0 {
void BSTArray_Remove_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400db8a0

// @f4 0x1400db900
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::Remove   bstarray.inl:1040
namespace f4m_1400db900 {
// src: reasoned name; removes a range of 16-byte elements from an array with inline storage.
void RemoveInlineArrayRange(void* array, uint32_t index, uint32_t count)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(storage + 0x18);

    if (count == base->size) {
        void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
            ? static_cast<void*>(storage + 8)
            : *reinterpret_cast<void**>(storage + 8);
        if (items)
            base->size = 0;
        return;
    }

    uint32_t remaining = base->size - index - count;
    void* items = (*reinterpret_cast<uint32_t*>(storage) & 0x80000000u)
        ? static_cast<void*>(storage + 8)
        : *reinterpret_cast<void**>(storage + 8);
    base->MoveItems(items, index, index + count, remaining, 16);
    base->size -= count;
}
}   // namespace f4m_1400db900

// @f4 0x1400db980
// BSSimpleList<SayOnceTopicInfos *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1400db980 {
struct ListNode
{
    void* value;
    ListNode* next;
};

struct OwnedList
{
    ListNode* tail;
    ListNode* head;
};

void BSSimpleList_scalar_deleting_destructor(ListNode* node, uint32_t deleting);

void BSSimpleList_RemoveAll_3(OwnedList* list, void (*destroy)(ListNode*, void*), void* context)
{
    if (list->head)
    {
        do
        {
            ListNode* next = list->head->next;
            list->head->next = 0;
            if (destroy)
                destroy(list->head, context);
            else if (list->head)
                BSSimpleList_scalar_deleting_destructor(list->head, 1);
            list->head = next;
        } while (list->head);
    }
    list->tail = 0;
}
}   // namespace f4m_1400db980

// @f4 0x1400dba80
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1400dba80 {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* BSTArray_RemoveAt(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace f4m_1400dba80

// @f4 0x1400dbb40
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1400dbb40 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt_2(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt_2(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_1400dbb40

// @f4 0x1400dbc00
// BSTArray<ExtraFollower::FollowerInfo,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1400dbc00 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt_3(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt_3(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dbc00

// @f4 0x1400dbca0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::RemoveAt   bstarray.inl:1076
namespace f4m_1400dbca0 {
struct LinkedRef_1400dbca0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator_1400dbca0
{
    explicit BSTArrayIterator_1400dbca0(LinkedRef_1400dbca0* p) : ptr(p) {}
    BSTArrayIterator_1400dbca0(const BSTArrayIterator_1400dbca0& other) : ptr(other.ptr) {}
    LinkedRef_1400dbca0* ptr;
};

struct SmallArray_1400dbca0
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRef_1400dbca0* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRef_1400dbca0* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRef_1400dbca0*)&heapData;
        return heapData;
    }
    BSTArrayIterator_1400dbca0 BSTArray_RemoveAt_4(BSTArrayIterator_1400dbca0 aWhere);
};

void BSTArray_Remove_7(SmallArray_1400dbca0* self, uint32_t index, uint32_t count);

BSTArrayIterator_1400dbca0 SmallArray_1400dbca0::BSTArray_RemoveAt_4(BSTArrayIterator_1400dbca0 aWhere)
{
    BSTArrayIterator_1400dbca0 where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_Remove_7(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator_1400dbca0(0);
    return BSTArrayIterator_1400dbca0(Data() + index);
}
}   // namespace f4m_1400dbca0

// @f4 0x1400dbd30
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400dbd30 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
    size -= count;
}
}   // namespace f4m_1400dbd30

// @f4 0x1400dbec0
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1400dbec0 {
typedef std::aligned_storage<40, 8>::type ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry* position;

    explicit EntryIterator(ArrayEntry* position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_RemoveFast_4(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_RemoveFast_4(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    const uint32_t following = count - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&count, entries, index, count - replacementCount, replacementCount, sizeof(*entries));
    if (!--count)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace f4m_1400dbec0

// @f4 0x1400dbf70
// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400dbf70 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_5(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BreakableFXManager_ActiveFXArray::BSTArray_RemoveFast_5(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
    size -= count;
}
}   // namespace f4m_1400dbf70

// @f4 0x1400dbfd0
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1400dbfd0 {
struct Elem {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Iter {
    Elem* ptr;
    Iter(Elem* p) : ptr(p) {}
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Elem* begin() const { return empty() ? 0 : (Elem*)data; }
    Iter erase(const Iter& it);
};

Iter ElemArray::erase(const Iter& it)
{
    uint32_t index = (uint32_t)(it.ptr - (Elem*)data);
    uint32_t count = 1;
    uint32_t tail = size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    for (Elem* p = (Elem*)data + index, *e = p + count; p != e; ++p) {
        p->~Elem();
    }
    MoveItems(data, index, size - moveCount, moveCount, sizeof(Elem));
    size -= count;
    return Iter(empty() ? 0 : (Elem*)data + index);
}
}   // namespace f4m_1400dbfd0

// @f4 0x1400dc090
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400dc090 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_6(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSRefAliasInstanceDataArray::BSTArray_RemoveFast_6(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSRefAliasInstanceData) */);
    size -= count;
}
}   // namespace f4m_1400dc090

// @f4 0x1400dc0f0
// BSTArray<ExtraFollower::FollowerInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1400dc0f0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_7(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_7(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400dc0f0

// @f4 0x1400dc180
// BSTArray<ExtraGuardedRefData::GuardInfo,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400dc180 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_8(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void ExtraGuardedRefData_GuardInfoArray::BSTArray_RemoveFast_8(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
    size -= count;
}
}   // namespace f4m_1400dc180

// @f4 0x1400dc1e0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::RemoveFast   bstarray.inl:1121
namespace f4m_1400dc1e0 {
class TESObjectREFR;
class BGSKeyword;
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
    };
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>> LinkArray;
typedef BSTArrayIterator<ExtraLinkedRef::LinkedRef> LinkIterator;

template<>
// src: PC_PDB_2019 0x1400dc1e0
LinkIterator LinkArray::RemoveFast(LinkIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(ExtraLinkedRef::LinkedRef));
    --size;
    return LinkIterator(*this, index);
}
}   // namespace f4m_1400dc1e0

// @f4 0x1400dc2a0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::RemoveFast   bstarray.inl:1146
namespace f4m_1400dc2a0 {
// A 16-byte element.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that keeps one element inside itself and moves to the heap when it grows past it.
// src: modding community (BSTSmallArrayHeapAllocator layout)
struct SmallArrayStorage {
    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItem[2];
    } storage;
};

// Small array of the elements.
struct ItemSmallArray : SmallArrayStorage, BSTArrayBase {
    void BSTArray_RemoveFast_9(uint32_t index, uint32_t count);
};

// Removes count elements at an index without keeping the order: the gap is filled with elements from the end.
void ItemSmallArray::BSTArray_RemoveFast_9(uint32_t index, uint32_t count)
{
    uint32_t after = size - index - count;
    uint32_t moved = after < count ? after : count;
    uint32_t source = size - moved;
    MoveItems(GetData(), index, source, moved, sizeof(Item));
    size -= count;
}
}   // namespace f4m_1400dc2a0

// @f4 0x1400dc300
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400dc300 {
void BSTArray_RemoveFast_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_1400dc300

// @f4 0x1400dc3c0
// BSSimpleList<ExtraFollowerSwimBreadcrumb *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1400dc3c0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RemoveAll_4(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void BSSimpleList_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RemoveAll_4(node, 0, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1400dc3c0

// @f4 0x1400dc450
// BSSimpleList<SayOnceTopicInfos *>::RemoveHead   bssimplelist.inl:190
namespace f4m_1400dc450 {
// BSSimpleList_RemoveHead_2: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (BSSimpleList_dtor_7) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_dtor_7(ListNode* node);   // the node's destructor

struct SimpleList
{
    void BSSimpleList_RemoveHead_2(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::BSSimpleList_RemoveHead_2(NodeDeleter deleter, void* context)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (deleter)
        {
            deleter(second, context);
        }
        else
        {
            BSSimpleList_dtor_7(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace f4m_1400dc450

// @f4 0x1400dc7e0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1400dc7e0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400dc7e0

// @f4 0x1400dc8a0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1400dc8a0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Array::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_1400dc8a0

// @f4 0x1400dca90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:370
namespace f4m_1400dca90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1400dca90

// @f4 0x1400dcbe0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BSTSmallArray<BSMagicShaderParticles *,5> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,   bstscattertable.h:1077
namespace f4m_1400dcbe0 {
struct HashMap_1400dcbe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1400dcbe0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1400dcbe0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1400dcbe0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1400dcbe0

// @f4 0x1400dcc70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1077
namespace f4m_1400dcc70 {
struct HashMap_1400dcc70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1400dcc70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1400dcc70* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1400dcc70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1400dcc70

// @f4 0x1400dce00
// BSPathingSpline::SetKeys   bspathingspline.h:176
namespace f4m_1400dce00 {
struct Arg2;
struct Arg1;

struct Memberc_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0xc];
	Memberc_Arg2 kc;
};

struct Memberc_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc];
	Memberc_Arg1 kc;
};

void BSPathingSpline_SetKeys(unsigned __int64, Arg1*, void*, Arg2*, void*, unsigned char);

void BSPathingSpline_SetKeys_2(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, unsigned char auiArg3)
{
	BSPathingSpline_SetKeys(auiArg0, apArg1, &apArg1->kc, apArg2, &apArg2->kc, (unsigned char)auiArg3);
}
}   // namespace f4m_1400dce00

// @f4 0x1400dce30
// BSPathingSpline::SetKeys   bspathingspline.h:188
namespace f4m_1400dce30 {
struct CurveVector {
    float x, y, z;
    float PlanarLengthSquared() const { return x * x + y * y; }

    CurveVector() {}
    CurveVector(float a, float b, float c) : x(a), y(b), z(c) {}
    CurveVector(const CurveVector& other) : x(other.x), y(other.y), z(other.z) {}

    CurveVector& operator=(const CurveVector& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    CurveVector& operator+=(const CurveVector& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    CurveVector& operator-=(const CurveVector& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    CurveVector operator*(float scale) const {
        return CurveVector(scale * x, scale * y, scale * z);
    }
};

struct HermiteSegment {
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
};

void BSPathingSpline_SetKeys(HermiteSegment& segment, const CurveVector& start, const CurveVector& startTangent,
                   const CurveVector& end, const CurveVector& endTangent, bool disableProjection)
{
    segment.cubic = start * 2.0f;
    segment.cubic += end * -2.0f;
    segment.cubic += startTangent * 1.0f;
    segment.cubic += endTangent * 1.0f;
    segment.quadratic = start * -3.0f;
    segment.quadratic += end * 3.0f;
    segment.quadratic += startTangent * -2.0f;
    segment.quadratic += endTangent * -1.0f;
    segment.linear = startTangent;
    segment.origin = start;
    segment.displacement = end;
    segment.displacement -= start;

    if (disableProjection) {
        segment.inversePlanarLengthSquared = FLT_MAX;
        return;
    }
    const float lengthSquared = segment.displacement.PlanarLengthSquared();
    if (lengthSquared > 0.001f)
        segment.inversePlanarLengthSquared = 1.0f / lengthSquared;
    else
        segment.inversePlanarLengthSquared = FLT_MAX;
}
}   // namespace f4m_1400dce30

// @f4 0x1400dd530
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1400dd530 {
class TESQuest;
class BGSRefAlias;
class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

struct BGSRefAliasInstanceData
{
    ~BGSRefAliasInstanceData() {}

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

void BSTArray_ConstructDefaultItems_6(void* apArray, unsigned int auiStart, unsigned int auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear()
    {
        if (data != 0)
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    bool SetSize(unsigned int aiNewSize);
};

// src: PC_PDB_2019 0x1400dd530
template <>
bool BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bSuccess = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == size)
    {
        bSuccess = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bSuccess = Allocate(aiNewSize, sizeof(BGSRefAliasInstanceData));
            else
                bSuccess = Reallocate(aiNewSize, size, 0, 0, sizeof(BGSRefAliasInstanceData));

            if (bSuccess)
                BSTArray_ConstructDefaultItems_6(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_6(this, size, aiNewSize - size);
        }
    }

    if (bSuccess)
        size = aiNewSize;

    return bSuccess;
}
}   // namespace f4m_1400dd530

// @f4 0x1400dd5d0
// BSTArray<ExtraPowerLinks::Element,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1400dd5d0 {
struct Array_1400dd5d0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_1400dd5d0(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_1400dd5d0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_1400dd5d0(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_1400dd5d0(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_1400dd5d0

// @f4 0x1400dd6c0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::SetSize   bstarray.inl:380
namespace f4m_1400dd6c0 {
extern "C" {
bool __fastcall BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize, uint32_t localBytes);
bool __fastcall BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize, uint32_t localBytes);
void __fastcall BSTArray_ConstructDefaultItems_7(void* arr, uint32_t start, uint32_t count);
}

struct Arr_1400dd6c0 {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        uint8_t localBuf[0x10];
        void* heapData;
    };
    uint32_t uiSize;

    void* GetData() { return local ? static_cast<void*>(localBuf) : heapData; }


    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1400dd6c0
bool Arr_1400dd6c0::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (GetData()) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTSmallArrayHeapAllocatorCore_Allocate(this, auiNewSize, 0x10, 0x10);
            } else {
                bResult = BSTSmallArrayHeapAllocatorCore_Reallocate(this, auiNewSize, uiSize, 0, 0, 0x10, 0x10);
            }
            if (bResult) {
                BSTArray_ConstructDefaultItems_7(this, uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            BSTArray_ConstructDefaultItems_7(this, uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1400dd6c0

// @f4 0x1400ddb90
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::Swap   bstarray.inl:1300
namespace f4m_1400ddb90 {
struct Element_1400ddb90
{
    uint64_t a;
    uint64_t b;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint64_t size);

struct SmallArray_1400ddb90
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    union
    {
        Element_1400ddb90* external;
        Element_1400ddb90 internal;
    };                                  // 0x08

    Element_1400ddb90* GetData() { return isLocal ? &internal : external; }

    void BSTArray_Swap_2(uint32_t first, uint32_t second);
};

void SmallArray_1400ddb90::BSTArray_Swap_2(uint32_t first, uint32_t second)
{
    Element_1400ddb90 temp;
    BSTArrayInternal_SwapElements(GetData() + first, GetData() + second, &temp, sizeof(Element_1400ddb90));
}
}   // namespace f4m_1400ddb90

// @f4 0x1400ddc00
// BSTArrayInternal::SwapItems<ExtraLinkedRef::LinkedRef,16>::Swap   bstarray.inl:1231
namespace f4m_1400ddc00 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap_2(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace f4m_1400ddc00

// @f4 0x1400ddd70
// hkArrayBase<hknpBodyId>::_pushBack   hkarray.inl:274
namespace f4m_1400ddd70 {
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int32_t elementSize);

// src: reasoned name
void AppendHavokArrayDword(void* array, void* allocator, const uint32_t* value)
{
    unsigned char* storage = static_cast<unsigned char*>(array);
    int32_t& size = *reinterpret_cast<int32_t*>(storage + 8);
    const int32_t capacity = *reinterpret_cast<const int32_t*>(storage + 12) & 0x3fffffff;

    if (size == capacity)
        hkArrayUtil_reserveMore(allocator, array, sizeof(*value));

    uint32_t* destination = *reinterpret_cast<uint32_t**>(storage) + size;
    if (destination)
        *destination = *value;

    ++size;
}
}   // namespace f4m_1400ddd70

// @f4 0x1400de610
// hknpWorld::getMotion   hknpworld.inl:228
namespace f4m_1400de610 {
// addr: 0x1400de610
// src: reasoned name -- read-locked motion lookup by motion id

struct Motion_1400de610 {
    char pad[0x80];
};

struct MotionId_1400de610 {
    int32_t value;
};

struct ThreadSafetyCheck_1400de610 {
    char pad[1];
};

extern "C" {
void hknpThreadSafetyCheck_acquireReadAccess(ThreadSafetyCheck_1400de610* check) throw();
void hknpThreadSafetyCheck_releaseReadAccess(ThreadSafetyCheck_1400de610* check) throw();
}

struct ReadAccessGuard_1400de610 {
    ThreadSafetyCheck_1400de610& check;

    ReadAccessGuard_1400de610(ThreadSafetyCheck_1400de610& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard_1400de610()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard_1400de610& operator=(const ReadAccessGuard_1400de610&);
};

struct World_1400de610 {
    char pad000[0xe0];
    Motion_1400de610* motions;
    char pad0e8[0x690 - 0xe8];
    mutable ThreadSafetyCheck_1400de610 safetyCheck;

    const Motion_1400de610& hknpWorld_getMotion(MotionId_1400de610 id) const;
};

const Motion_1400de610& World_1400de610::hknpWorld_getMotion(MotionId_1400de610 id) const
{
    ReadAccessGuard_1400de610 guard(safetyCheck);
    return motions[id.value];
}
}   // namespace f4m_1400de610

// @f4 0x1400de700
// hkArray<hknpBodyId,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1400de700 {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ValueArray
{
    uint32_t* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, ValueArray* array, uint32_t elementSize);

void hkArray_pushBack(ValueArray* array, const uint32_t& value)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(value));

    new (array->entries + array->size) uint32_t(value);
    ++array->size;
}
}   // namespace f4m_1400de700

// @f4 0x1429a6120
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a6130 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429a6130

// @f4 0x1429a6150
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a6160 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a6160

// @f4 0x1429a6160
// `dynamic initializer for 'ExtraLargeRefOwnerCells::Lock''   extradataobjects.cpp:4002
namespace f4m_1429a6170 {
extern uint32_t DAT_1458d06fc;

void init_Lock()
{
    DAT_1458d06fc = 0;
}
}   // namespace f4m_1429a6170

// @f4 0x1429a6170
// `dynamic initializer for 'ExtraPromotedRef::Lock''   extradataobjects.cpp:3962
namespace f4m_1429a6180 {
extern uint32_t DAT_1458d06f4;

void init_Lock_2()
{
    DAT_1458d06f4 = 0;
}
}   // namespace f4m_1429a6180

// @f4 0x1429a61a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a61b0 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a61b0

// @f4 0x1429a61b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a61c0 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a61c0

// @f4 0x1429a61c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a61d0 {
void destroy_MaxKeyValue_5();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_5()
{
    return atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a61d0

// @f4 0x1429a61d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a61e0 {
void destroy_MaxKeyValue_6();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_6()
{
    return atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a61e0

// @f4 0x1429a61e0
// BreakableFXManager::`dynamic initializer for 'ActiveBreakableFXA''   extradataobjects.cpp:6463
namespace f4m_1429a61f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BreakableFXManager_ActiveBreakableFXA[];
extern unsigned char DAT_1458d0728[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BreakableFXManager_destroy_ActiveBreakableFXA();

void BreakableFXManager_init_ActiveBreakableFXA()
{
    BSTArrayHeapAllocator_ctor(BreakableFXManager_ActiveBreakableFXA);
    BSTArrayBase_ctor(DAT_1458d0728);
    atexit_f(BreakableFXManager_destroy_ActiveBreakableFXA);
}
}   // namespace f4m_1429a61f0

// @f4 0x1429a6210
// BreakableFXManager::`dynamic initializer for 'ActiveFXLock''   extradataobjects.cpp:6428
namespace f4m_1429a6220 {
void BreakableFXManager_destroy_ActiveFXLock();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int BreakableFXManager_init_ActiveFXLock()
{
    return atexit_f(BreakableFXManager_destroy_ActiveFXLock);
}
}   // namespace f4m_1429a6220

// @f4 0x1429a62a0
// ExtraObjectBreakableNS::`dynamic initializer for 'DestructionNodeNameSC''   extradataobjects.cpp:6142
namespace f4m_1429a62b0 {
struct BSFixedString;
extern BSFixedString DestructionNodeNameSC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void ExtraObjectBreakableNS_destroy_DestructionNodeNameSC();
int atexit_f(void (*function)());

// Builds the global "DestructionNode" string and schedules its release.  src: STRING "DestructionNode"
int ExtraObjectBreakableNS_init_DestructionNodeNameSC()
{
    BSFixedString_ctor(&DestructionNodeNameSC_f, "DestructionNode");
    return atexit_f(ExtraObjectBreakableNS_destroy_DestructionNodeNameSC);
}
}   // namespace f4m_1429a62b0

// @f4 0x1429a62e0
// BreakableFXManager::`dynamic initializer for 'LoadedBreakableFXMap''   extradataobjects.cpp:6477
namespace f4m_1429a62f0 {
extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// Registers the table's teardown routine.  src: traced callee
extern "C" void atexit_f(void* routine);
extern "C" char BreakableFXManager_destroy_LoadedBreakableFXMap[];

// The shared table counters and its bucket array.  src: reasoned name
extern "C" uint32_t DAT_1436d2eec;
extern "C" uint32_t DAT_1436d2ef0;
extern "C" uint32_t DAT_1436d2ef4;
extern "C" void* DAT_1436d2f08;

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct Bucket {
    uint32_t key;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t value;    // +0x08
    Bucket* next;      // +0x10
};

// Initialises the shared hash table: picks the bucket count, publishes it and
// clears every bucket's chain link.  src: reasoned name
void BreakableFXManager_init_LoadedBreakableFXMap()
{
    // Grow the bucket count to 0x100, stopping early when the shift budget
    // runs out.  src: reasoned name
    uint32_t count = 1;
    uint32_t remaining = 0x1f;
    for (;;) {
        uint32_t stopped = remaining--;
        if (stopped == 0)
            break;
        count += count;
        if (count < 0x100)
            continue;
        break;
    }

    DAT_1436d2eec = count;
    DAT_1436d2ef0 = count;
    DAT_1436d2ef4 = count;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    Bucket* buckets = static_cast<Bucket*>(
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(count * sizeof(Bucket), 0, false));
    DAT_1436d2f08 = buckets;

    if (buckets != NULL) {
        uint32_t left = DAT_1436d2eec;
        if (left != 0) {
            Bucket* bucket = buckets;
            do {
                bucket->next = NULL;
                ++bucket;
            } while (--left);
        }
    }

    atexit_f(BreakableFXManager_destroy_LoadedBreakableFXMap);
}
}   // namespace f4m_1429a62f0

// @f4 0x1429a6400
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a6410 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a6410

// @f4 0x1429a6a60
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a6a70 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a6a70

// @f4 0x1429a7670
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a7680 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d0744;
extern "C" float DAT_1458d0748;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d0744 = v;
    DAT_1458d0748 = v;
}
}   // namespace f4m_1429a7680

// @f4 0x1429a76a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a76b0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d0734;
extern "C" float DAT_1458d0738;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d0734 = v;
    DAT_1458d0738 = v;
}
}   // namespace f4m_1429a76b0

// @f4 0x142b54490
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b544a0 {
class BSHandleRefObject142b544a0 {
public:
    virtual ~BSHandleRefObject142b544a0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b544a0 {
    BSHandleRefObject142b544a0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b544a0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b544a0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b544a0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b544a0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b544a0

// @f4 0x142b54510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b54520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b54520

// @f4 0x142b54520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b54530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b54530

// @f4 0x142b54530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b54540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b54540

// @f4 0x142b54540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b54550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b54550

// @f4 0x142b54550
// BreakableFXManager::`dynamic atexit destructor for 'ActiveBreakableFXA''
namespace f4m_142b54560 {
// Global array storage and its element count.
extern "C" {
extern BSTArrayHeapAllocator BreakableFXManager_ActiveBreakableFXA;
extern uint32_t DAT_1458d0728;
void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t, uint32_t count);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
}

// Tears down the global array and frees its block.
void BreakableFXManager_destroy_ActiveBreakableFXA()
{
    if (BreakableFXManager_ActiveBreakableFXA.data)
    {
        BSTArray_DestructItems(&BreakableFXManager_ActiveBreakableFXA, 0, DAT_1458d0728);
        BreakableFXManager_ActiveBreakableFXA.Deallocate();
        DAT_1458d0728 = 0;
    }
    BSTArrayBase_dtor(&DAT_1458d0728);
    BSTArrayHeapAllocator_dtor(&BreakableFXManager_ActiveBreakableFXA);
}
}   // namespace f4m_142b54560

// @f4 0x142b545b0
// BreakableFXManager::`dynamic atexit destructor for 'ActiveFXLock''
namespace f4m_142b545c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BreakableFXManager_destroy_ActiveFXLock_2()
{
}
}   // namespace f4m_142b545c0

// @f4 0x142b545c0
// ExtraObjectBreakableNS::`dynamic atexit destructor for 'DestructionNodeNameSC''
namespace f4m_142b545d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DestructionNodeNameSC_f;
void BSFixedString_dtor(void *object);

void ExtraObjectBreakableNS_destroy_DestructionNodeNameSC() { BSFixedString_dtor(&DestructionNodeNameSC_f); }
}   // namespace f4m_142b545d0

// @f4 0x142b545d0
// BreakableFXManager::`dynamic atexit destructor for 'LoadedBreakableFXMap''
namespace f4m_142b545e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d2ee8;
void BSTScatterTableBase_dtor(void *object);

void BreakableFXManager_destroy_LoadedBreakableFXMap_2() { BSTScatterTableBase_dtor(&DAT_1436d2ee8); }
}   // namespace f4m_142b545e0

// @f4 0x142b545e0
// ``anonymous namespace'::TextPairParserFunc::operator()'::`5'::`dynamic atexit destructor for 'TokenTag''
namespace f4m_142b545f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d0750;
void BSFixedString_dtor(void *object);

void operator_5_destroy_TokenTag() { BSFixedString_dtor(&DAT_1458d0750); }
}   // namespace f4m_142b545f0

// @f4 0x142b55170
// `ExtraObjectBreakable::DamageBodyHealth'::`22'::`dynamic atexit destructor for 'supportNodeName''
namespace f4m_142b55180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char supportNodeName_f;
void BSFixedString_dtor(void *object);

void DamageBodyHealth_22_destroy_supportNodeName_2() { BSFixedString_dtor(&supportNodeName_f); }
}   // namespace f4m_142b55180
