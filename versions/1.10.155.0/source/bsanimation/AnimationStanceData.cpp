#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416adce0
// AnimationStanceDataUtils::InitSDM   animationstancedata.cpp:32
namespace f4m_1416adcf0 {
extern "C" unsigned int DAT_145b03118;
extern "C" void* registerAnimationStanceData_NiPoint3_f;
extern "C" void* registerAnimationStanceData_AnimationBoneTransform_f;
extern "C" char DAT_145b03100;
extern "C" char DAT_145b03108;
extern "C" char DAT_142dc0bc0;
extern "C" char DAT_142dc0be0;
extern "C" char DAT_142dc0c20;
extern "C" char DAT_142dc0c40;
extern "C" char InitSDM_2_destroy_registerAnimationStanceData_NiPoint3;
extern "C" char InitSDM_2_destroy_registerAnimationStanceData_AnimationBoneTransform;
extern "C" void atexit_f(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash(void* table);

// src: PC_PDB_2019 0x1416adcf0
void AnimationStanceDataUtils_InitSDM()
{
    unsigned int guard = DAT_145b03118;
    if ((guard & 1) == 0)
    {
        DAT_145b03118 = guard | 1;
        void* factory = &DAT_142dc0bc0;
        registerAnimationStanceData_NiPoint3_f = factory;
        {
            void* factoryObj = &registerAnimationStanceData_NiPoint3_f;
            void* table;
            {
                void* mgr = BSTSingletonImplicit_QInstance();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)&DAT_145b03100, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!BSTScatterTableKernel_SetAt(table, *(void**)((char*)table + 0xd8), crcVal, &DAT_145b03100, valueSlot, &functor))
                BSTScatterTableBase_Rehash(table);
        }
        void* vt2 = &DAT_142dc0be0;
        registerAnimationStanceData_NiPoint3_f = vt2;
        atexit_f((void (*)())&InitSDM_2_destroy_registerAnimationStanceData_NiPoint3);
    }

    unsigned int guard2 = DAT_145b03118;
    if ((guard2 & 2) == 0)
    {
        DAT_145b03118 = guard2 | 2;
        void* factory = &DAT_142dc0c20;
        registerAnimationStanceData_AnimationBoneTransform_f = factory;
        {
            void* factoryObj = &registerAnimationStanceData_AnimationBoneTransform_f;
            void* table;
            {
                void* mgr = BSTSingletonImplicit_QInstance();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            BSCRC32_GenerateCRC(&crc, *(unsigned __int64*)&DAT_145b03108, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!BSTScatterTableKernel_SetAt(table, *(void**)((char*)table + 0xd8), crcVal, &DAT_145b03108, valueSlot, &functor))
                BSTScatterTableBase_Rehash(table);
        }
        void* vt2 = &DAT_142dc0c40;
        registerAnimationStanceData_AnimationBoneTransform_f = vt2;
        atexit_f((void (*)())&InitSDM_2_destroy_registerAnimationStanceData_AnimationBoneTransform);
    }
}
}   // namespace f4m_1416adcf0

// @f4 0x1416ae0c0
// AnimationStanceDataUtils::ConvertTransformData   animationstancedata.cpp:56
namespace f4m_1416ae0d0 {
extern "C" void AnimationStanceDataUtils_ConvertTransformData(void* self, void* out);

struct Vec3_1416ae0d0 {
    float x;
    float y;
    float z;
};

extern "C" void AnimationStanceDataUtils_ConvertTransformData_2(void* self, Vec3_1416ae0d0* out)
{
    uint8_t buffer[0x20];
    AnimationStanceDataUtils_ConvertTransformData(self, buffer);
    float x = *reinterpret_cast<float*>(buffer + 0x10);
    float y = *reinterpret_cast<float*>(buffer + 0x14);
    float z = *reinterpret_cast<float*>(buffer + 0x18);
    out->x = x;
    out->y = y;
    out->z = z;
}
}   // namespace f4m_1416ae0d0

// @f4 0x1416ae340
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::Add<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >   bstarray.inl:641
namespace f4m_1416ae350 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_142c4a948[];

struct EffectData_1416ae350 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c;
    uint8_t unk1d;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    void* unk30;
};

struct ArrayOwner_1416ae350 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct Functor_1416ae350 {
    void** vtbl;
    BSTArrayHeapAllocator* allocator;
};

void BSTArray_ConstructItems(ArrayOwner_1416ae350* owner, uint32_t index, uint32_t flag, uint32_t id, const EffectData_1416ae350& data);
void MemoryManager_UpdateInitState(void* allocator, void* state);

uint32_t BSTArray_Add(ArrayOwner_1416ae350* owner, uint32_t id, const EffectData_1416ae350* source)
{
    Functor_1416ae350 functor;
    functor.vtbl = DAT_142c4a948;
    functor.allocator = &owner->allocator;

    uint32_t index = owner->elements.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        owner->allocator.capacity,
        0x40);

    if (index != -1) {
        EffectData_1416ae350 data;
        data.unk00 = source->unk00;
        data.unk04 = source->unk04;
        data.unk08 = source->unk08;
        data.unk0c = source->unk0c;
        data.unk10 = source->unk10;
        data.unk14 = source->unk14;
        data.unk18 = source->unk18;
        data.unk1c = source->unk1c;
        data.unk1d = source->unk1d;
        data.unk20 = source->unk20;
        data.unk24 = source->unk24;
        data.unk28 = source->unk28;
        data.unk2c = source->unk2c;
        data.unk30 = source->unk30;
        BSTArray_ConstructItems(owner, index, 1, id, data);
    }

    void* block = source->unk30;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
    return index;
}
}   // namespace f4m_1416ae350

// @f4 0x1416ae490
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,BSTArrayHeapAllocator>::Add<unsigned int,AnimationStanceFireLocationData<NiPoint3> >   bstarray.inl:641
namespace f4m_1416ae4a0 {
struct Object2;
struct StackObj40;
struct StackObj30;

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item, uint32_t startIndex) const;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_ConstructItems_2(void*, int, int, int, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

uint32_t BSTArray_Add_2(BSTPointerArray* apArg1, uint32_t apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(apArg1);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = apArg1;
    uint32_t result = apArg1->AddUninitialized(allocator, apArg1->capacity, 0x30);
    if (result != -1)
    {
        unsigned char c = apArg3->mc;
        float v0 = apArg3->m0;
        float v4 = apArg3->m4;
        unsigned char d = apArg3->md;
        (&tmp2.m0)[0] = v0;
        float v8 = apArg3->m8;
        (&tmp2.m4)[0] = v4;
        tmp2.mc = c;
        tmp2.md = d;
        (&tmp2.m8)[0] = v8;
        float v14 = apArg3->m14;
        (&tmp2.m14)[0] = v14;
        float v10 = apArg3->m10;
        (&tmp2.m10)[0] = v10;
        void* p20 = apArg3->m20;
        tmp2.m20 = p20;
        float v18 = apArg3->m18;
        float v1c = apArg3->m1c;
        void* arg = &tmp2;
        (&tmp2.m18)[0] = v18;
        (&tmp2.m1c)[0] = v1c;
        BSTArray_ConstructItems_2(apArg1, result, 1, apArg2, arg);
    }
    void* value = apArg3->m20;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    return result;
}
}   // namespace f4m_1416ae4a0

// @f4 0x1416ae5b0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::Add<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >   bstarray.inl:641
namespace f4m_1416ae5c0 {
// src: PC_PDB_2019 0x1416ae5c0

// Rotation quaternion (16 bytes, implicit copy).  src: PC_PDB_2019 (NiQuaternion: w, x, y, z)
class NiQuaternion {
public:
    float w, x, y, z;
};

// Translation with the engine's user-written member-wise copy constructor (12 bytes).
// Stand-in for NiPoint3, whose kit header does not declare its copy constructor yet.  src: PC_PDB_2019 (NiPoint3)
class BonePoint3 {
public:
    BonePoint3() {}
    BonePoint3(const BonePoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    float x, y, z;
};

// One bone's rotation and position (28 bytes).  src: PC_PDB_2019 (AnimationBoneTransform)
struct AnimationBoneTransform {
    NiQuaternion kRotate;
    BonePoint3 kTranslate;
};

// The stance's tracked node transforms (84 bytes).  src: PC_PDB_2019 (AnimationStanceNodeLocationData<T>)
template <class T>
class AnimationStanceNodeLocationData {
public:
    T NodeLocationArray[3];
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (bone index, stance locations) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x1416ae5c0
template <>
template <>
unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::Add<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(unsigned int aP0, AnimationStanceNodeLocationData<AnimationBoneTransform> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1416ae5c0

// @f4 0x1416ae720
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::Add<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >   bstarray.inl:641
namespace f4m_1416ae730 {
// src: PC_PDB_2019 0x1416ae730

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;
    float y;
    float z;
};

template <class T>
class AnimationStanceNodeLocationData
{
public:
    NiPoint3 NodeLocationArray[3];
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    __forceinline void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> AnimationStanceNodeLocationArray;

template unsigned int AnimationStanceNodeLocationArray::Add<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >(
    unsigned int aP0, AnimationStanceNodeLocationData<NiPoint3> aP1);
}   // namespace f4m_1416ae730

// @f4 0x1416ae820
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::ConstructItems<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >   bstarray.inl:1366
namespace f4m_1416ae830 {
// src: PC_PDB_2019 0x1416ae830

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void Deallocate(void* aMemory, bool aAligned);

    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct NiQuaternion {
    NiQuaternion(const NiQuaternion& aOther)
        : m_fW(aOther.m_fW), m_fX(aOther.m_fX), m_fY(aOther.m_fY), m_fZ(aOther.m_fZ) {}

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint3 {
    NiPoint3(const NiPoint3& aOther)
        : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;
    float y;
    float z;
};

struct AnimationBoneTransform {
    NiQuaternion Rotation;
    NiPoint3 Translation;
};

template <class T>
struct BSTPointDefaultOps {
};

template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2 {
    BSTPoint2(const BSTPoint2& aOther) : x(aOther.x), y(aOther.y) {}

    T x;
    T y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        MemoryManager::GetSingleton().Deallocate(grid, false);
    }

    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
};

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1);
};

template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1) {
    T* items = static_cast<T*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++items) {
        new (items) T(aP0, aP1);
    }
}

template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::ConstructItems<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >(
    unsigned int aiStartIndex,
    unsigned int aiCount,
    unsigned int aP0,
    AnimationStanceFireLocationData<AnimationBoneTransform> aP1);
}   // namespace f4m_1416ae830

// @f4 0x1416aead0
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,BSTArrayHeapAllocator>::ConstructItems<unsigned int,AnimationStanceFireLocationData<NiPoint3> >   bstarray.inl:1366
namespace f4m_1416aeae0 {
extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void*, unsigned*);
extern void MemoryManager_Deallocate(void*, void*, bool);

struct StanceGridPoint {
    float x, y, z;
};

struct StancePair {
    float x, y;
    StancePair(const StancePair& p) : x(p.x), y(p.y) {}
};
struct StanceGridSize {
    signed char x, y;
    StanceGridSize(const StanceGridSize& s) : x(s.x), y(s.y) {}
};
struct StanceGrid {
    StanceGridPoint position;
    StanceGridSize size;
    StancePair first, second;
    StanceGridPoint* samples;
    ~StanceGrid() {
        void* allocation = samples;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
    }
};

struct IndexedStanceGrid {
    unsigned key;
    StanceGrid value;
    IndexedStanceGrid(unsigned key, const StanceGrid& entry) : key(key), value(entry) {}
};

// src: animation stance grid initialization and stream reader
void ConstructStanceGrids(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   unsigned key, StanceGrid entry) {
    IndexedStanceGrid* next = static_cast<IndexedStanceGrid*>(storage->data) + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) IndexedStanceGrid(key, entry);
}
}   // namespace f4m_1416aeae0

// @f4 0x1416aecf0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::ConstructItems<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >   bstarray.inl:1366
namespace f4m_1416aed00 {
struct StanceRotation {
    float w, x, y, z;
};

struct StancePosition {
    float x, y, z;

    StancePosition(const StancePosition& p) : x(p.x), y(p.y), z(p.z) {}
};

struct StanceTransform {
    StanceRotation rotation;
    StancePosition position;
};

struct AnimationBoneTransform {
    StanceTransform transforms[3];
};

struct IndexedBoneTransform {
    unsigned key;
    AnimationBoneTransform transform;

    IndexedBoneTransform(unsigned key, const AnimationBoneTransform& value)
        : key(key), transform(value) {}
};

// src: reasoned from the animation stance array append
void ConstructStanceBoneTransforms(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                                  unsigned key, AnimationBoneTransform value)
{
    IndexedBoneTransform* next = static_cast<IndexedBoneTransform*>(storage->data) + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) IndexedBoneTransform(key, value);
}
}   // namespace f4m_1416aed00

// @f4 0x1416af080
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::ConstructItems<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >   bstarray.inl:1366
namespace f4m_1416af090 {
struct EntryValue
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;

    EntryValue(const EntryValue& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk1C(other.unk1C), unk20(other.unk20)
    {
    }
};

struct Entry
{
    uint32_t key;
    EntryValue value;

    Entry(uint32_t entryKey, const EntryValue& entryValue) : key(entryKey), value(entryValue) {}
};

struct EntryArray
{
    Entry* data;

    void BSTArray_ConstructItems_3(uint32_t start, uint32_t count, uint32_t key, const EntryValue& value);
};

// Constructs count entries from start on, each holding the same key and value.
void EntryArray::BSTArray_ConstructItems_3(uint32_t start, uint32_t count, uint32_t key, const EntryValue& value)
{
    Entry* entry = data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (entry) Entry(key, value);
        ++entry;
    }
}
}   // namespace f4m_1416af090

// @f4 0x1416af280
// IsInArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,TupleUtils::FirstObjectComparisonFunctor<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform>    bstarrayalg.h:305
namespace f4m_1416af290 {
struct Container_1416af290 {
    uint8_t* data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" bool IsInArray_f(Container_1416af290* self, uint32_t* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = self->data;
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*key == value) {
                idx = i;
            }
            ++i;
            offset += 0x40;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1416af290

// @f4 0x1416af2e0
// IsInArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,TupleUtils::FirstObjectComparisonFunctor<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,BSTArrayHeapAllocator,unsi   bstarrayalg.h:305
namespace f4m_1416af2f0 {
struct Cls_1416af2f0 {
    void* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool IsInArray_2(Cls_1416af2f0* self, const uint32_t* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uintptr_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = static_cast<uint8_t*>(self->data);
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*key == value) {
                idx = i;
            }
            ++i;
            offset += 0x30;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1416af2f0

// @f4 0x1416af340
// NiBinaryStreamLoad<char>   nibinaryloadsave.h:36
namespace f4m_1416af350 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_f(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_1416af350

// @f4 0x1416af360
// NiBinaryStreamLoad<AnimationBoneTransform>   nibinaryloadsave.h:36
namespace f4m_1416af370 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// class key unknown (no RTTI)
class AnimationBoneTransform {
public:
    uint8_t bytes[0x1C];
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<AnimationBoneTransform>(NiBinaryStream& stream, AnimationBoneTransform* values, uint32_t count)
{
    stream.Read(values, count * sizeof(AnimationBoneTransform));
}
}   // namespace f4m_1416af370

// @f4 0x1416af380
// NiBinaryStreamLoad<NiPoint3>   nibinaryloadsave.h:36
namespace f4m_1416af390 {
class Stream_1416af390 {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual uint64_t Read(void* buffer, uint64_t size);   // 0x28

    uint64_t position;   // 0x08
    void NiBinaryStreamLoad_2(void* buffer, uint32_t count);
};

void Stream_1416af390::NiBinaryStreamLoad_2(void* buffer, uint32_t count)
{
    position += Read(buffer, (uint64_t)count * 12);
}
}   // namespace f4m_1416af390

// @f4 0x1416af3b0
// NiStreamLoadBinary<char>   nibinarystream.h:151
namespace f4m_1416af3c0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void NiStreamLoadBinary_f(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void Stream::NiStreamLoadBinary_f(void* buffer)
{
    position += Read(buffer, 1);
}
}   // namespace f4m_1416af3c0

// @f4 0x1416af3d0
// NiStreamLoadBinary<AnimationBoneTransform>   nibinarystream.h:151
namespace f4m_1416af3e0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void NiStreamLoadBinary_2(void* buffer);
};

// Reads 28 bytes and moves on by what was read.
void Stream::NiStreamLoadBinary_2(void* buffer)
{
    position += Read(buffer, 28);
}
}   // namespace f4m_1416af3e0

// @f4 0x1416af3f0
// NiStreamLoadBinary<NiPoint3>   nibinarystream.h:151
namespace f4m_1416af400 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;

    void NiStreamLoadBinary_3(void* buffer);
};

// Reads 12 bytes and moves on by what was read.
void Stream::NiStreamLoadBinary_3(void* buffer)
{
    position += Read(buffer, 12);
}
}   // namespace f4m_1416af400

// @f4 0x1416af410
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:438
namespace f4m_1416af420 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1416af420
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1416af420* m_next;     // 10

	ScatterEntry_1416af420(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1416af420* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1416af420* a_entry, ScatterEntry_1416af420* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1416af420
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1416af420* m_eolPtr;   // 10

	ScatterEntry_1416af420* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1416af420* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1416af420* Find(ScatterEntry_1416af420* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1416af420* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1416af420* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1416af420::BSTScatterTableKernel_SetAt(ScatterEntry_1416af420* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1416af420* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1416af420(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1416af420* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1416af420* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1416af420* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1416af420* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1416af420), entry, sizeof(ScatterEntry_1416af420));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416af420

// @f4 0x1416af580
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:1058
namespace f4m_1416af590 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_1416af590
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1416af590(EntryOwner_1416af590* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1416af590

// @f4 0x1416af620
// AnimationStanceData<AnimationBoneTransform>::AnimationStanceData<AnimationBoneTransform>   animationstancedata.cpp:335
namespace f4m_1416af630 {
struct AnimationBoneTransform;

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct TransformArray
{
    ArrayStorage storage;
    ArrayCount count;

    TransformArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

class StanceReference
{
public:
    StanceReference() throw() : references(0) {}


private:
    uint32_t references;
};

template <class Transform>
class AnimationStanceData : public StanceReference
{
public:
    __forceinline AnimationStanceData() throw() {}
    virtual ~AnimationStanceData();

    AnimationStanceData* AnimationStanceData_ctor();

private:
    TransformArray sourceTransforms;
    TransformArray targetTransforms;
};

template <>
AnimationStanceData<AnimationBoneTransform>*
AnimationStanceData<AnimationBoneTransform>::AnimationStanceData_ctor()
{
    this->AnimationStanceData::AnimationStanceData();
    return this;
}
}   // namespace f4m_1416af630

// @f4 0x1416af670
// AnimationStanceData<NiPoint3>::AnimationStanceData<NiPoint3>   animationstancedata.cpp:335
namespace f4m_1416af680 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *allocator);
extern void BSTArrayBase_ctor(BSTArrayBase *array);

struct AnimationStanceStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  AnimationStanceStorage() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};

class NiPoint3 {};

class AnimationStanceDataBase {
public:
  AnimationStanceDataBase() : value(0) {}
  uint32_t value;
};

template <class T> class AnimationStanceData : public AnimationStanceDataBase {
public:
  AnimationStanceData();
  virtual ~AnimationStanceData();
  AnimationStanceStorage first;
  AnimationStanceStorage second;
};

// src: RTTI
template <> AnimationStanceData<NiPoint3>::AnimationStanceData() {}
}   // namespace f4m_1416af680

// @f4 0x1416af870
// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCrea   bstcreatefactory.h:124
namespace f4m_1416af880 {
class BSFixedString;

extern const void* const DAT_142dc0c20;
extern const void* const DAT_142dc0c40;
void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creatorMap, const BSFixedString& name, void* creator);

// src: reasoned name (vtables AutoRegisterFactory / AutoRegisterCreator for AnimationStanceData<AnimationBoneTransform>)
const void** ConstructAnimationBoneTransformStanceCreator(const void** creator, const BSFixedString& name)
{
    *creator = &DAT_142dc0c20;
    const void** registered = creator;
    char* manager = static_cast<char*>(BSTSingletonImplicit_QInstance());
    BSTScatterTableBase_SetAtImpl(manager + 8, name, &registered);
    *creator = &DAT_142dc0c40;
    return creator;
}
}   // namespace f4m_1416af880

// @f4 0x1416af8c0
// AutoRegisterCreator<AnimationStanceData<NiPoint3>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::AutoRegisterCreator<AnimationStanceData<NiPoint3>,BSTCreateFactoryManager<BSFixedStri   bstcreatefactory.h:124
namespace f4m_1416af8d0 {
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;
class NiPoint3;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IAnimationStanceData>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >(key)
{
}
}   // namespace f4m_1416af8d0

// @f4 0x1416af910
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::AutoRegisterFactory<BSTDerivedC   bstfactory.h:205
namespace f4m_1416af920 {
struct AnimationBoneTransform;
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1416af920

// @f4 0x1416af960
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::AutoRegisterFactory<BSTDerivedCreator<Animati   bstfactory.h:205
namespace f4m_1416af970 {
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;
class NiPoint3;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1416af970

// @f4 0x1416af9b0
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform>    bstarray.inl:43
namespace f4m_1416af9c0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416af9c0

// @f4 0x1416af9d0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform>    bstarray.inl:43
namespace f4m_1416af9e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416af9e0

// @f4 0x1416afaa0
// BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IAnimationStanceData> const *>::BSTScatterTableDefaultKVStorage<BSFixedString,IBSTCreator<IAnimationStanceData> const *>   bstscattertable.h:1611
namespace f4m_1416afab0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1416afab0

// @f4 0x1416afad0
// BSTScatterTableEntry<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTa   bstscattertable.h:70
namespace f4m_1416afae0 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1416afae0

// @f4 0x1416afd30
// AnimationStanceData<AnimationBoneTransform>::~AnimationStanceData<AnimationBoneTransform>   animationstancedata.cpp:341
namespace f4m_1416afd40 {
struct Object;

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSTArrayHeapAllocator k10;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	Member38_Object k38;
};

extern void* DAT_142dc0b38[];
extern void* DAT_142dc0a78[];
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void AnimationStanceData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142dc0b38;
	BSTArray_Clear(&apThis->k28, 1);
	BSTArrayBase_dtor(&apThis->k38);
	BSTArrayHeapAllocator_dtor(&apThis->k28);
	if (apThis->k10.data)
	{
	apThis->k10.Deallocate();
	apThis->u20 = 0;
	}
	BSTArrayBase_dtor(&apThis->u20);
	BSTArrayHeapAllocator_dtor(&apThis->k10);
	apThis->pVtable = DAT_142dc0a78;
}
}   // namespace f4m_1416afd40

// @f4 0x1416afdb0
// AnimationStanceData<NiPoint3>::~AnimationStanceData<NiPoint3>   animationstancedata.cpp:341
namespace f4m_1416afdc0 {
uint64_t BSTArray_Clear_2(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

extern unsigned char DAT_142dc0ae8[];
extern unsigned char DAT_142dc0a78[];

uint64_t AnimationStanceData_dtor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc0ae8);
    BSTArray_Clear_2((arg1 + 0x28), 1);
    BSTArrayBase_dtor(arg1 + 0x38);
    BSTArrayHeapAllocator_dtor(arg1 + 0x28);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value521 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x20);
    BSTArrayHeapAllocator_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc0a78);
    return reinterpret_cast<uintptr_t>(DAT_142dc0a78);
}
}   // namespace f4m_1416afdc0

// @f4 0x1416afe30
// AnimationStanceFireLocationData<AnimationBoneTransform>::~AnimationStanceFireLocationData<AnimationBoneTransform>   animationstancedata.cpp:189
namespace f4m_1416afe40 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1416afe40 {
    uint8_t unk00[0x30];
    void* ptr30;
};

extern "C" void AnimationStanceFireLocationData_dtor(Cls_1416afe40* self)
{
    void* p = self->ptr30;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
}
}   // namespace f4m_1416afe40

// @f4 0x1416afe70
// AnimationStanceFireLocationData<NiPoint3>::~AnimationStanceFireLocationData<NiPoint3>   animationstancedata.cpp:189
namespace f4m_1416afe80 {
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void AnimationStanceFireLocationData_dtor_2(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1416afe80

// @f4 0x1416afec0
// AnimationStanceNodeLocationData<NiPoint3>::~AnimationStanceNodeLocationData<NiPoint3>   animationstancedata.cpp:122
namespace f4m_1416afed0 {
// Does nothing (an empty override or callback).
void AnimationStanceNodeLocationData_dtor()
{
}
}   // namespace f4m_1416afed0

// @f4 0x1416afed0
// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::~AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCre
namespace f4m_1416afee0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416afee0(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416afee0

// @f4 0x1416afee0
// AutoRegisterCreator<AnimationStanceData<NiPoint3>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::~AutoRegisterCreator<AnimationStanceData<NiPoint3>,BSTCreateFactoryManager<BSFixedStr
namespace f4m_1416afef0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416afef0(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416afef0

// @f4 0x1416afef0
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::~AutoRegisterFactory<BSTDerived
namespace f4m_1416aff00 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416aff00(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416aff00

// @f4 0x1416aff00
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::~AutoRegisterFactory<BSTDerivedCreator<Animat
namespace f4m_1416aff10 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const DAT_142dc0b80[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData_1416aff10(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = DAT_142dc0b80;
}
}   // namespace f4m_1416aff10

// @f4 0x1416aff10
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform>   bstarray.inl:155
namespace f4m_1416aff20 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1416aff20

// @f4 0x1416aff40
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform>   bstarray.inl:155
namespace f4m_1416aff50 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1416aff50

// @f4 0x1416afff0
// BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >::~BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >
namespace f4m_1416b0000 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1416b0000 {
    char unk00[0x38];
    void* memory;  // 38
};

// src: reasoned (MemoryManager::Deallocate on the heap singleton, constructed on first use); frees the +0x38 buffer. Name unknown.
void BSTTuple_dtor(const Object_1416b0000* object)
{
    void* memory = object->memory;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(memory, false);
}
}   // namespace f4m_1416b0000

// @f4 0x1416b0160
// AnimationStanceData<AnimationBoneTransform>::`scalar deleting destructor'
namespace f4m_1416b0170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationStanceData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AnimationStanceData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416b0170

// @f4 0x1416b01c0
// AnimationStanceData<NiPoint3>::`scalar deleting destructor'
namespace f4m_1416b01d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AnimationStanceData_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceData_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    AnimationStanceData_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_1416b01d0

// @f4 0x1416b0220
// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'
namespace f4m_1416b0230 {
extern const unsigned char DAT_142dc0b80[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);

// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'  // src: PDB 1.10.155
void* AutoRegisterCreator_scalar_deleting_destructor(void* thisPtr, int flags)
{
    *(void**)thisPtr = (void*)DAT_142dc0b80;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1416b0230

// @f4 0x1416b0270
// AutoRegisterCreator<AnimationStanceData<NiPoint3>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'
namespace f4m_1416b0280 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* AutoRegisterCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b0280

// @f4 0x1416b02c0
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'
namespace f4m_1416b02d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class IAnimationStanceData;

// src: RTTI (IBSTCreator<IAnimationStanceData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<IAnimationStanceData>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416b02d0

// @f4 0x1416b0310
// AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'
namespace f4m_1416b0320 {
class IAnimationStanceData;

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { MemoryManager_Deallocate(&MemoryManager::GetSingleton(), block, false); }

    void* AutoRegisterFactory_scalar_deleting_destructor_2(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of the AutoRegisterFactory that creates AnimationStanceData<NiPoint3>,
// written out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<IAnimationStanceData>::AutoRegisterFactory_scalar_deleting_destructor_2(uint32_t flags)
{
    this->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1416b0320

// @f4 0x1416b0360
// BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>::`scalar deleting destructor'
namespace f4m_1416b0370 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_AnimationBoneTransform_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b0370

// @f4 0x1416b03b0
// BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>::`scalar deleting destructor'
namespace f4m_1416b03c0 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b03c0

// @f4 0x1416b0400
// BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >::`scalar deleting destructor'
namespace f4m_1416b0410 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct ReleasedObject_1416b0410
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
    void* secondaryBlock;            
};

ReleasedObject_1416b0410* BSTTuple_scalar_deleting_destructor(ReleasedObject_1416b0410* object, int flags)
{
    void* secondaryBlock = object->secondaryBlock;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, secondaryBlock, false);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1416b0410

// @f4 0x1416b0490
// BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >::`scalar deleting destructor'
namespace f4m_1416b04a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTTuple_scalar_deleting_destructor_2(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_1416b04a0

// @f4 0x1416b04e0
// IBSTCreator<IAnimationStanceData>::`scalar deleting destructor'
namespace f4m_1416b04f0 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<IAnimationStanceData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAnimationStanceData>* IBSTCreator_IAnimationStanceData_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1416b04f0

// @f4 0x1416b0530
// IAnimationStanceData::`scalar deleting destructor'
namespace f4m_1416b0540 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationStanceData, vtable slot 0 is its scalar deleting destructor)
class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData() {}

	void* IAnimationStanceData_scalar_deleting_destructor(unsigned int flags);
};

void* IAnimationStanceData::IAnimationStanceData_scalar_deleting_destructor(unsigned int flags)
{
	this->IAnimationStanceData::~IAnimationStanceData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1416b0540

// @f4 0x1416b0580
// AnimationStanceData<AnimationBoneTransform>::AddFireLocationData   animationstancedata.cpp:365
namespace f4m_1416b0590 {
struct AnimationBoneTransform;
struct AnimationBoneTransformData;

template <class T>
class BSTPointDefaultOps
{
};

template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T>
class AnimationStanceFireLocationData
{
public:
    AnimationStanceFireLocationData() : pGrid(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData&);
    void Init(
        const AnimationBoneTransformData&,
        const BSTPoint2<char, BSTPointDefaultOps<char> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&);

    uint64_t transform00;
    uint64_t transform08;
    uint64_t transform10;
    uint64_t transform18;
    uint64_t transform20;
    uint64_t transform28;
    void* pGrid;
};

template <class T>
class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(this->data); }
    template <class K, class V>
    unsigned int Add(K k, V v);

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        unsigned int uiIdx = 0xFFFFFFFFu;
        for (unsigned int i = 0; i < size; ++i)
        {
            if (uiIdx != 0xFFFFFFFFu)
            {
                break;
            }
            if (arKey == Data()[i].first)
            {
                uiIdx = i;
            }
        }
        return uiIdx;
    }
};

class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData();
    uint64_t refCount;
};

template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
    virtual unsigned int AddFireLocationData(
        unsigned int auiFireLocationKey,
        const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0590
template <>
unsigned int AnimationStanceData<AnimationBoneTransform>::AddFireLocationData(
    unsigned int auiFireLocationKey,
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    unsigned int uiIndex = 0xFFFFFFFFu;
    if (FireLocationDataArray.Find(auiFireLocationKey) == 0xFFFFFFFFu)
    {
        uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        FireLocationDataArray.Data()[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    }
    return uiIndex;
}
}   // namespace f4m_1416b0590

// @f4 0x1416b0640
// AnimationStanceData<AnimationBoneTransform>::AddFireLocationData   animationstancedata.cpp:382
namespace f4m_1416b0650 {
struct Item
{
    uint8_t unknown000[0x1c];
};

struct Entry
{
    uint8_t unknown000[0x25];
    int8_t unknown025;
    uint8_t unknown026[0x12];
    Item* unknown038;
};

struct Object
{
    uint8_t unknown000[0x28];
    Entry* entries;
};

void AnimationStanceDataUtils_ConvertTransformData(void* target, Item* item);

void AnimationStanceData_AddFireLocationData(Object* object, uint32_t index, const int8_t* coord, void* target)
{
    AnimationStanceDataUtils_ConvertTransformData(target, &object->entries[index].unknown038[(uint32_t)(coord[0] * object->entries[index].unknown025 + coord[1])]);
}
}   // namespace f4m_1416b0650

// @f4 0x1416b0670
// AnimationStanceData<NiPoint3>::AddFireLocationData   animationstancedata.cpp:365
namespace f4m_1416b0680 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T>
class BSTPoint2Base {
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps {
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T> {
};

struct AnimationBoneTransformData;

template <class T>
class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() : uiUnknown20(0) {}
    // The class is not trivial (the array destructor calls an element destructor); its copy is member-wise.
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arOther)
        : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08), uiUnknown10(arOther.uiUnknown10),
          uiUnknown18(arOther.uiUnknown18), uiUnknown20(arOther.uiUnknown20) {}
    void Init(const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20;
};

class NiPoint3;

template <class T> class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Key, class Value>
    uint32_t Add(Key aKey, Value aValue);
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    uint64_t uiUnknown08; // meaning unknown
};

template <class T>
class AnimationStanceData : public IAnimationStanceData {
public:
    virtual void AddNodeLocationData(uint32_t auiNodeLocationKey, const AnimationBoneTransformData* const apTransformData);
    virtual void AddFireLocationData(uint32_t auiFireLocationKey, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const AnimationBoneTransformData& arFireLocationTransformData);
    virtual uint32_t AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0680
template <>
uint32_t AnimationStanceData<NiPoint3>::AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arr = FireLocationDataArray;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arr.size && idx == 0xFFFFFFFF; ++i) {
        if (auiFireLocationKey == arr[i].first)
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        return 0xFFFFFFFF;

    uint32_t uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<NiPoint3>());
    FireLocationDataArray[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    return uiIndex;
}
}   // namespace f4m_1416b0680

// @f4 0x1416b0730
// AnimationStanceData<NiPoint3>::AddFireLocationData   animationstancedata.cpp:382
namespace f4m_1416b0740 {
void AnimationStanceDataUtils_ConvertTransformData(__int64, __int64, __int64, int);

float AnimationStanceData_AddFireLocationData_2(__int64 a0, uint32_t a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[4]; } lframe;
    uint32_t v1003;
    __int64 v1004;
    uint32_t v1006;
    __int64 v1007;
    uint32_t v1008;
    __int64 v1009;
    __int64 v1010;
    uint32_t v1011;
    uint32_t v1012;
    uint32_t v1013;
    __int64 v1014;
    float v1029;
    float v1030;
    float v1031;
    v1003 = (uint32_t)(a1);
    v1006 = (uint32_t)(*(signed char*)((char*)((__int64)(a2))));
    v1007 = (__int64)v1003 * 6;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 0x28));
    v1008 = (uint32_t)(*(signed char*)((char*)(v1004) + (v1007)*8 + 0x15));
    v1011 = (uint32_t)(v1008 * v1006);
    v1012 = (uint32_t)(*(signed char*)((char*)((__int64)(a2)) + 1));
    v1013 = (uint32_t)(v1011 + v1012);
    v1014 = (__int64)v1013 + ((__int64)v1013 << 1);
    v1009 = (__int64)(*(__int64*)((char*)(v1004) + (v1007)*8 + 0x28));
    v1010 = (__int64)(__int64)&lframe;
    AnimationStanceDataUtils_ConvertTransformData((__int64)(a3), (__int64)(v1010), (__int64)(a2), (int)(a3));
    v1029 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1030 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1009) + (v1014)*4) = (float)(v1029);
    v1031 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1009) + (v1014)*4 + 4) = (float)(v1030);
    *(float*)((char*)(v1009) + (v1014)*4 + 8) = (float)(v1031);
    return v1031;
}
}   // namespace f4m_1416b0740

// @f4 0x1416b07d0
// AnimationStanceFireLocationData<NiPoint3>::AddFireLocationData   animationstancedata.cpp:222
namespace f4m_1416b07e0 {
void AnimationStanceDataUtils_ConvertTransformData(__int64, __int64, __int64, int);

float AnimationStanceFireLocationData_AddFireLocationData(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[4]; } lframe;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    float v1025;
    float v1026;
    float v1027;
    v1004 = (unsigned int)(*(signed char*)((char*)((__int64)(a1))));
    v1003 = (unsigned int)(*(signed char*)((char*)((__int64)(a0)) + 13));
    v1006 = (unsigned int)(v1003 * v1004);
    v1007 = (unsigned int)(*(signed char*)((char*)((__int64)(a1)) + 1));
    v1010 = (unsigned int)(v1006 + v1007);
    v1011 = (__int64)v1010 + ((__int64)v1010 << 1);
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1008 = (__int64)(__int64)&lframe;
    v1009 = (__int64)(__int64)(a2);
    AnimationStanceDataUtils_ConvertTransformData((__int64)(v1009), (__int64)(v1008), (__int64)((__int64)(a2)), (int)((int)(v1010)));
    v1025 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1026 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1005) + (v1011)*4) = (float)(v1025);
    v1027 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1005) + (v1011)*4 + 8) = (float)(v1027);
    *(float*)((char*)(v1005) + (v1011)*4 + 4) = (float)(v1026);
    return v1027;
}
}   // namespace f4m_1416b07e0

// @f4 0x1416b0830
// AnimationStanceData<AnimationBoneTransform>::AddNodeLocationData   animationstancedata.cpp:349
namespace f4m_1416b0840 {
struct AnimationBoneTransform;
struct AnimationBoneTransformData;

template <class T>
class AnimationStanceNodeLocationData {
public:
    uint8_t state[84];
};

template <class Key, class Value>
struct BSTTuple {
    Key key;
    Value value;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator {
public:
    uint32_t Add(uint32_t key, const T& value);
};

uint32_t BSTArray_Add_3(void* array, uint32_t key, void* location);
void AnimationStanceNodeLocationData_Init(void* location, const AnimationBoneTransformData* data);

template <class T>
class AnimationStanceData {
public:
    // src: PC_PDB_2019 0x1416b0840
    virtual void AddNodeLocationData(uint32_t key, const AnimationBoneTransformData* const data);
private:
    uint64_t unused;
    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

template <class T>
void AnimationStanceData<T>::AddNodeLocationData(uint32_t auiStanceKey, const AnimationBoneTransformData* const aTransformDataArray)
{
    uint32_t index;
    {
        AnimationStanceNodeLocationData<T> location;
        index = BSTArray_Add_3(&NodeLocationDataArray, auiStanceKey, &location);
    }
    unsigned char* base = reinterpret_cast<unsigned char*>(NodeLocationDataArray.data) + 4;
    AnimationStanceNodeLocationData_Init(base + (size_t)index * 0x58, aTransformDataArray);
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace f4m_1416b0840

// @f4 0x1416b0880
// AnimationStanceData<NiPoint3>::AddNodeLocationData   animationstancedata.cpp:349
namespace f4m_1416b0890 {
extern uint32_t BSTArray_Add_4(uint64_t, uint64_t, uint64_t);
extern void AnimationStanceNodeLocationData_Init_2(uint64_t, uint64_t);

void AnimationStanceData_AddNodeLocationData(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  {
    uint8_t buffer38 [48];
    value1 = BSTArray_Add_4((uint64_t)((int64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(buffer38));
  }
  AnimationStanceNodeLocationData_Init_2((uint64_t)(*(int64_t *)(argument1 + 0x10) + 4 + (uint64_t)value1 * 0x28), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1416b0890

// @f4 0x1416b08d0
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416b08e0 {
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>) */);
}
}   // namespace f4m_1416b08e0

// @f4 0x1416b0910
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<NiPoint3> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416b0920 {
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>) */);
}
}   // namespace f4m_1416b0920

// @f4 0x1416b0950
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416b0960 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>) */);
}
}   // namespace f4m_1416b0960

// @f4 0x1416b0990
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416b09a0 {
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>) */);
}
}   // namespace f4m_1416b09a0

// @f4 0x1416b09e0
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416b09f0 {
struct MemoryManager;
struct AllocationEntry {
    uint64_t key;
    uint64_t metadata[6];
    void* allocation;
};
struct AllocationArray {
    AllocationEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    extern MemoryManager DAT_1438cc980;
    extern int32_t DAT_1438cce00;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
    void BSTArrayHeapAllocator_Deallocate(AllocationArray*);
}

void BSTArray_Clear(AllocationArray* array, bool releaseStorage)
{
    AllocationEntry* entry = array->entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                void* allocation = entry->allocation;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1416b09f0

// @f4 0x1416b0a90
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416b0aa0 {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1416b0aa0

// @f4 0x1416b0ad0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:209
namespace f4m_1416b0ae0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1416b0ae0

// @f4 0x1416b0bb0
// BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>::Create   bstcreatefactory.h:110
namespace f4m_1416b0bc0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern const void* DAT_142dc0ae8[];

class NiPoint3;
class IAnimationStanceData;

struct StanceArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T>
class AnimationStanceData
{
public:
    const void* const* vtable;
    uint32_t refCount;
    StanceArray first;
    StanceArray second;
};

template <class T, class Base>
struct BSTDerivedCreator
{
    virtual void* DeleteThis(uint32_t flags);
    virtual T* Create();
};

// src: RTTI
template <>
AnimationStanceData<NiPoint3>* BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(AnimationStanceData<NiPoint3>), 0, false);
    if (memory)
    {
        AnimationStanceData<NiPoint3>* data = static_cast<AnimationStanceData<NiPoint3>*>(memory);
        data->refCount = 0;
        data->vtable = DAT_142dc0ae8;
        data->first.Construct();
        data->second.Construct();
        return data;
    }
    return 0;
}
}   // namespace f4m_1416b0bc0

// @f4 0x1416b0c40
// BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>,IAnimationStanceData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
namespace f4m_1416b0c50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
};
#endif

void BSTDerivedCreator_Destroy(void*, IAnimationStanceData* product)
{
    delete product;
}
}   // namespace f4m_1416b0c50
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c60
// BSTDerivedCreator<AnimationStanceData<NiPoint3>,IAnimationStanceData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
namespace f4m_1416b0c70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, IAnimationStanceData* product)
{
    delete product;
}
}   // namespace f4m_1416b0c70
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c80
// BSTArray<BSTTuple<unsigned int,AnimationStanceFireLocationData<AnimationBoneTransform> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416b0c90 {
struct AnimationBoneTransform {
    float rotation[4];
    float translation[3];
};

template <class T> struct BSTPoint2 {
    T x, y;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

template <class T> class AnimationStanceFireLocationData {
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, grid, false);
    }
};

template <class A, class B> struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416b0c90
void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_1416b0c90

// @f4 0x1416b0d00
// AnimationStanceFireLocationData<AnimationBoneTransform>::GenerateData   animationstancedata.cpp:234
namespace f4m_1416b0d10 {
class MemoryManager;
class NiAVObject;
class NiPoint3;
struct AnimationBoneTransform;
extern void AnimationStanceDataUtils_TransformData(const AnimationBoneTransform& arInput, const NiAVObject* apSkeleton,
                         const NiPoint3& arOffset, NiPoint3& arOutput);
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

class NiPoint3 {
public:
    float x, y, z;
    static void* operator new[](size_t bytes) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
    }
};
struct AnimationBoneTransform {
    float rotation[4];
    NiPoint3 translation;
};

template<class T> struct BSTPointDefaultOps {};
template<class T, class Ops = BSTPointDefaultOps<T> > struct BSTPoint2 {
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& point) {
        x = point.x;
        y = point.y;
        return *this;
    }
};
template<class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart, GridSize;
    T* pFireLocationGridArray;

    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
                      AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const;
};

template<>
// src: PC_PDB_2019 0x1416b0d10
void AnimationStanceFireLocationData<AnimationBoneTransform>::GenerateData(
    const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
    AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const
{
    AnimationStanceDataUtils_TransformData(FireLocation, apSkeleton, arFireLocationOffset, arFireLocationData.FireLocation);
    arFireLocationData.GridExtents = GridExtents;
    arFireLocationData.GridStart = GridStart;
    arFireLocationData.GridSize = GridSize;
    unsigned count = GridExtents.x * GridExtents.y;
    arFireLocationData.pFireLocationGridArray = count ? new NiPoint3[count] : 0;
    for (unsigned i = 0; i < count; ++i)
        AnimationStanceDataUtils_TransformData(pFireLocationGridArray[i], apSkeleton, arFireLocationOffset,
                      arFireLocationData.pFireLocationGridArray[i]);
}
}   // namespace f4m_1416b0d10

// @f4 0x1416b0e20
// AnimationStanceFireLocationData<NiPoint3>::GenerateData   animationstancedata.cpp:234
namespace f4m_1416b0e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct GridPoint {
  float x, y, z;

  static void *operator new[](size_t bytes) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
  }
  GridPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  GridPoint() {}
  GridPoint operator*(float scale) const {
    return GridPoint(x * scale, y * scale, z * scale);
  }
  GridPoint operator+(const GridPoint &p) const {
    return GridPoint(x + p.x, y + p.y, z + p.z);
  }
  GridPoint &operator=(const GridPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct StanceSceneNode {
  char nodeState[0x6c];
  float scale;
};
struct StanceGridSize {
  signed char x, y;
  StanceGridSize &operator=(const StanceGridSize &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct StanceGridPair {
  float x, y;
  StanceGridPair &operator=(const StanceGridPair &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct AnimationStanceGrid {
  GridPoint origin;
  StanceGridSize size;
  StanceGridPair first, second;
  GridPoint *points;
};

inline GridPoint transformPoint(const GridPoint &point,
                                const StanceSceneNode *node,
                                const GridPoint &translation) {
  return point * (node ? node->scale : 1.0f) + translation;
}

// Transforms the origin and samples of an animation stance grid.
void AnimationStanceFireLocationData_GenerateData(const AnimationStanceGrid &source,
                   const StanceSceneNode *node, const GridPoint &translation,
                   AnimationStanceGrid &result) {
  result.origin = transformPoint(source.origin, node, translation);
  result.size = source.size;
  result.first = source.first;
  result.second = source.second;
  unsigned count = source.size.x * source.size.y;
  result.points = count ? new GridPoint[count] : 0;
  for (unsigned i = 0; i < count; ++i) {
    const GridPoint &point = source.points[i];
    GridPoint &target = result.points[i];
    target = transformPoint(point, node, translation);
  }
}
}   // namespace f4m_1416b0e30

// @f4 0x1416b12a0
// AnimationStanceData<AnimationBoneTransform>::GenerateFireLocationDataArray   animationstancedata.cpp:408
namespace f4m_1416b12b0 {
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Frees a block through the memory manager singleton, initialising it on first use.
inline void Free_1416b12b0(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, apMemory, false);
}

// src: PC_PDB_2019 AnimationBoneTransform
struct AnimationBoneTransform;
// src: RTTI NiAVObject
class NiAVObject;

// src: PC_PDB_2019 AnimationStanceFireLocationData
template <class T>
class AnimationStanceFireLocationData;

// Fire location data generated for one stance; owns a heap block.
template <>
class AnimationStanceFireLocationData<NiPoint3>
{
public:
    AnimationStanceFireLocationData() : pData(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arData);
    ~AnimationStanceFireLocationData() { Free_1416b12b0(pData); }

    char unk00[0x20];
    void* pData;  // 20
};

template <>
class AnimationStanceFireLocationData<AnimationBoneTransform>
{
public:
    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, AnimationStanceFireLocationData<NiPoint3>& arData) const;

    uint64_t unk00[7];
};

// src: PC_PDB_2019 BSTTuple
template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: RTTI IAnimationStanceData (the vtable pointer is declared by the derived class here)
class IAnimationStanceData
{
public:
    uint64_t unk08;
};

// src: PC_PDB_2019 AnimationStanceData<AnimationBoneTransform>
template <class T>
class AnimationStanceData;

template <>
class AnimationStanceData<AnimationBoneTransform> : public IAnimationStanceData
{
public:
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > OutEntry_1416b12b0;
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry_1416b12b0;

    virtual void AnimationStanceData_GenerateFireLocationDataArray(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry_1416b12b0, BSTArrayHeapAllocator>& arFireLocationArray);

    BSTArray<BSTTuple<unsigned int, uint64_t>, BSTArrayHeapAllocator> NodeLocationDataArray;  // 10
    BSTArray<FireEntry_1416b12b0, BSTArrayHeapAllocator> FireLocationDataArray;               // 28
};

// src: PC_PDB_2019 0x1416b12b0
void AnimationStanceData<AnimationBoneTransform>::AnimationStanceData_GenerateFireLocationDataArray(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry_1416b12b0, BSTArrayHeapAllocator>& arFireLocationArray)
{
    unsigned int uiKeyGroup = auiFireLocationKey & 0xFFFF0000;

    OutEntry_1416b12b0* pOut = static_cast<OutEntry_1416b12b0*>(arFireLocationArray.data);
    if (pOut)
    {
        uint32_t uiSize = arFireLocationArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pOut[i].second.~AnimationStanceFireLocationData<NiPoint3>();
        arFireLocationArray.size = 0;
    }

    FireEntry_1416b12b0* pIter = FireLocationDataArray.begin();
    FireEntry_1416b12b0* pEnd = FireLocationDataArray.end();
    for (; pIter != pEnd; ++pIter)
    {
        if (auiFireLocationKey == 0xFFFFFFFF || (pIter->first & 0xFFFF0000) == uiKeyGroup)
        {
            uint32_t uiIndex = arFireLocationArray.Add(auiFireLocationKey == 0xFFFFFFFF ? pIter->first : (unsigned short)pIter->first, AnimationStanceFireLocationData<NiPoint3>());
            pIter->second.GenerateData(apSkeleton, arFireLocationOffset, arFireLocationArray[uiIndex].second);
        }
    }
}
}   // namespace f4m_1416b12b0

// @f4 0x1416b1400
// AnimationStanceData<NiPoint3>::GenerateFireLocationDataArray   animationstancedata.cpp:408
namespace f4m_1416b1410 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// AnimationStanceData<NiPoint3>::GenerateFireLocationDataArray  // src: PC_PDB_2019 0x1416b1410

struct NiAVObject;  // src: PDB 1.10.155

// AnimationStanceFireLocationData<NiPoint3>  // src: PDB 1.10.155
struct FireLocationData {
    char pad[0x20];
    void* pFireLocationGridArray;  // +0x20
};

// BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>  // src: PDB 1.10.155
struct FireLocationTuple {
    uint32_t key;  // +0x00
    char pad[4];
    FireLocationData data;  // +0x08
};

// BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct FireLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// AnimationStanceData<NiPoint3>  // src: PDB 1.10.155
struct AnimationStanceData {
    char pad[40];
    FireLocationArray FireLocationDataArray;  // +0x28

    void AnimationStanceData_GenerateFireLocationDataArray_2(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                       const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray);
};

extern void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned int* fence);
extern void MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, bool freeAll);
extern uint32_t BSTArray_Add_2(FireLocationArray* array, uint32_t key, FireLocationData* item);
extern void AnimationStanceFireLocationData_GenerateData(const void* source, const NiAVObject* skeleton, const NiPoint3& offset,
                          FireLocationData* dest);

void AnimationStanceData::AnimationStanceData_GenerateFireLocationDataArray_2(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                                        const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray)
{
    const NiAVObject* skeleton = apSkeleton;
    uint32_t keyHigh = auiFireLocationKey & 0xFFFF0000;
    FireLocationTuple* outBuffer = (FireLocationTuple*)arFireLocationArray->data;
    if (arFireLocationArray->data != nullptr)
    {
        uint32_t count = arFireLocationArray->size;
        if (arFireLocationArray->size != 0)
        {
            void** entry = (void**)((char*)outBuffer + 0x28);
            int64_t remaining = count;
            do
            {
                void* ptr = *entry;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, ptr, false);
                entry = (void**)((char*)entry + 0x30);
            } while (--remaining != 0);
            skeleton = apSkeleton;
        }
        arFireLocationArray->size = 0;
    }

    uint32_t srcCount1 = this->FireLocationDataArray.size;
    char* pBuffer = srcCount1 == 0 ? nullptr : (char*)this->FireLocationDataArray.data;
    uint32_t srcCount2 = this->FireLocationDataArray.size;
    char* pEnd = srcCount2 == 0 ? nullptr : (char*)this->FireLocationDataArray.data + (uint64_t)srcCount2 * 48;
    if (pBuffer != pEnd)
    {
        for (;;)
        {
            if (auiFireLocationKey == 0xFFFFFFFF ||
                ((*(uint32_t*)pBuffer & 0xFFFF0000) == keyHigh))
            {
                uint32_t foundKey = auiFireLocationKey == 0xFFFFFFFF ? *(uint32_t*)pBuffer : *(uint16_t*)pBuffer;
                FireLocationData item;
                item.pFireLocationGridArray = nullptr;
                uint32_t index = BSTArray_Add_2(arFireLocationArray, foundKey, &item);
                AnimationStanceFireLocationData_GenerateData(pBuffer + 8, skeleton, arFireLocationOffset,
                              (FireLocationData*)((char*)arFireLocationArray->data + (uint64_t)index * 48 + 8));
            }
            pBuffer += 48;
            if (pBuffer == pEnd)
                return;
        }
    }
}
}   // namespace f4m_1416b1410

// @f4 0x1416b1560
// AnimationStanceData<AnimationBoneTransform>::GenerateNodeLocationDataArray   animationstancedata.cpp:392
namespace f4m_1416b1570 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	bool SetSize(unsigned int auiSize);

	unsigned int GetSize() const { return size; }
	T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
	const T& operator[](unsigned int i) const { return static_cast<T*>(this->data)[i]; }
};

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class NiAVObject;

struct AnimationBoneTransform
{
	float data[7];
};

template <class T>
class AnimationStanceNodeLocationData
{
public:
	T Locations[3];
};

namespace AnimationStanceDataUtils
{
	void TransformData(const AnimationBoneTransform& arSource, const NiAVObject* apSkeleton, const NiPoint3& arOffset, NiPoint3& arResult);
}

class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray) = 0;

	unsigned int uiRefCount;
};

template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray);

	BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

// src: PC_PDB_2019 0x1416b1570
template <class T>
void AnimationStanceData<T>::GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray)
{
	arNodeLocationArray.SetSize(NodeLocationDataArray.GetSize());
	for (unsigned int i = 0; i < NodeLocationDataArray.GetSize(); ++i)
	{
		arNodeLocationArray[i].first = NodeLocationDataArray[i].first;
		const AnimationStanceNodeLocationData<T>& rSource = NodeLocationDataArray[i].second;
		AnimationStanceNodeLocationData<NiPoint3>& rResult = arNodeLocationArray[i].second;
		for (unsigned int j = 0; j < 3; ++j)
		{
			AnimationStanceDataUtils::TransformData(rSource.Locations[j], apSkeleton, NiPoint3_ZERO, rResult.Locations[j]);
		}
	}
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace f4m_1416b1570

// @f4 0x1416b1640
// AnimationStanceData<NiPoint3>::GenerateNodeLocationDataArray   animationstancedata.cpp:392
namespace f4m_1416b1650 {
struct Rest {
    uint32_t words[9];
};

struct Entry40 {
    uint32_t id;
    Rest rest;
};

struct SourceList {
    uint8_t pad0[0x10];
    Entry40* data;
    uint8_t pad1[0x8];
    uint32_t count;
};

struct DestList {
    Entry40* data;
};

void BSTArray_SetSize(DestList* dest, uint32_t count);
void AnimationStanceNodeLocationData_GenerateData(const Rest* source, void* context, Rest* dest);

void AnimationStanceData_GenerateNodeLocationDataArray(SourceList* source, void* context, DestList* dest)
{
    BSTArray_SetSize(dest, source->count);
    for (uint32_t i = 0; i < source->count; ++i) {
        dest->data[i].id = source->data[i].id;
        AnimationStanceNodeLocationData_GenerateData(&source->data[i].rest, context, &dest->data[i].rest);
    }
}
}   // namespace f4m_1416b1650

// @f4 0x1416b16d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:236
namespace f4m_1416b16e0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IAnimationStanceData>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIAnimationStanceDataEntry* BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries)
{
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entry = nullptr;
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
}   // namespace f4m_1416b16e0

// @f4 0x1416b1730
// AnimationStanceData<AnimationBoneTransform>::GetType   animationstancedata.cpp:428
namespace f4m_1416b1740 {
extern char DAT_145b03108;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceData_GetType() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceData_GetType() const
{
    return &DAT_145b03108;
}
}   // namespace f4m_1416b1740

// @f4 0x1416b1740
// AnimationStanceData<NiPoint3>::GetType   animationstancedata.cpp:428
namespace f4m_1416b1750 {
extern char DAT_145b03100;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceData_GetType_2() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceData_GetType_2() const
{
    return &DAT_145b03100;
}
}   // namespace f4m_1416b1750

// @f4 0x1416b1750
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:217
namespace f4m_1416b1760 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1416b1760

// @f4 0x1416b1770
// AnimationStanceFireLocationData<AnimationBoneTransform>::Init   animationstancedata.cpp:200
namespace f4m_1416b1780 {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static MemoryManager* GetSingleton();
protected:
    static void UpdateInitState(char* state, unsigned int* initStatus);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct AnimationBoneTransform {
    float components[7];
    static void* operator new[](size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }
};
struct AnimationBoneTransformData;
namespace AnimationStanceDataUtils {
    void ConvertTransformData(const AnimationBoneTransformData& source, AnimationBoneTransform& dest);
}

template <class T> class BSTPointDefaultOps {};
template <class T, class Ops> class BSTPoint2 {
public:
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& other) { x = other.x; y = other.y; return *this; }
};

template <class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
    void Init(const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);
};

// src: PC_PDB_2019 0x1416b1780
template <>
void AnimationStanceFireLocationData<AnimationBoneTransform>::Init(
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize) {
    AnimationStanceDataUtils::ConvertTransformData(arFireLocationTransformData, FireLocation);
    GridExtents = arGridExtents;
    GridStart = arGridStart;
    GridSize = arGridSize;
    unsigned int count = GridExtents.x * GridExtents.y;
    if (count != 0) {
        pFireLocationGridArray = new AnimationBoneTransform[count];
        memset(pFireLocationGridArray, 0, sizeof(AnimationBoneTransform) * count);
    }
}
}   // namespace f4m_1416b1780

// @f4 0x1416b1840
// AnimationStanceFireLocationData<NiPoint3>::Init   animationstancedata.cpp:200
namespace f4m_1416b1850 {
// Fallout 4 animation stance types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1416b1850

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct AnimationBoneTransform
{
    float Rotate[4];    // 0x00
    NiPoint3 Translate; // 0x10
    float Scale;        // 0x1c
};

class AnimationBoneTransformData;

struct BSTPoint2Char
{
    char x;
    char y;
    BSTPoint2Char& operator=(const BSTPoint2Char& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct BSTPoint2Float
{
    float x;
    float y;
    BSTPoint2Float& operator=(const BSTPoint2Float& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct FireLocationData
{
    NiPoint3 FireLocation;            // 0x00
    BSTPoint2Char GridExtents;        // 0x0c
    BSTPoint2Float GridStart;         // 0x10
    BSTPoint2Float GridSize;          // 0x18
    NiPoint3* pFireLocationGridArray; // 0x20
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

extern "C" void AnimationStanceDataUtils_ConvertTransformData(const void*, void*);
extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);
extern "C" void* MemoryManager_Allocate(void*, unsigned long long, unsigned int, int);

void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
}

extern "C" void AnimationStanceFireLocationData_Init(FireLocationData* self, const AnimationBoneTransformData& arFireLocationTransformData,
                              const BSTPoint2Char& arGridExtents, const BSTPoint2Float& arGridStart,
                              const BSTPoint2Float& arGridSize)
{
    AnimationBoneTransform transform;
    AnimationStanceDataUtils_ConvertTransformData(&arFireLocationTransformData, &transform);

    self->FireLocation.x = transform.Translate.x;
    self->FireLocation.y = transform.Translate.y;
    self->FireLocation.z = transform.Translate.z;

    self->GridExtents = arGridExtents;
    self->GridStart = arGridStart;
    self->GridSize = arGridSize;

    unsigned int numPoints = (unsigned int)(self->GridExtents.x * self->GridExtents.y);
    if (numPoints != 0)
    {
        self->pFireLocationGridArray = new NiPoint3[numPoints];
        memset(self->pFireLocationGridArray, 0, numPoints * sizeof(NiPoint3));
    }
}
}   // namespace f4m_1416b1850

// @f4 0x1416b1b80
// AnimationStanceNodeLocationData<NiPoint3>::Init   animationstancedata.cpp:129
namespace f4m_1416b1b90 {
// Fills the three points of a triangle-like record (12 bytes each) from three source entries (32 bytes each):
// each entry is converted by AnimationStanceDataUtils_ConvertTransformData and the point part of the result is kept. Real names unknown.

// src: Gamebryo (NiPoint3)
struct NiPoint31416b1b90
{
    NiPoint31416b1b90& operator=(const NiPoint31416b1b90& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

struct Converted1416b1b90
{
    char unk00[0x10];
    NiPoint31416b1b90 point;   // 10
    float unk1c;               // 1c
};

struct Source1416b1b90
{
    Converted1416b1b90 AnimationStanceDataUtils_ConvertTransformData() const;

    char data[0x20];
};

struct Triangle1416b1b90
{
    void SetPoints(const Source1416b1b90* sources);

    NiPoint31416b1b90 points[3];     // 00
};

void Triangle1416b1b90::SetPoints(const Source1416b1b90* sources)
{
    for (int i = 0; i < 3; ++i) {
        Converted1416b1b90 converted = sources[i].AnimationStanceDataUtils_ConvertTransformData();
        points[i] = converted.point;
    }
}
}   // namespace f4m_1416b1b90

// @f4 0x1416b1c10
// AnimationStanceData<AnimationBoneTransform>::LoadBinary   animationstancedata.cpp:437
namespace f4m_1416b1c20 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};

struct AnimationBoneTransform {
    float rotation[4];
    float translation[3];
};

template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned BSTArray_Add_3(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<AnimationBoneTransform> value);
extern unsigned BSTArray_Add(FireArray* self, unsigned key, AnimationStanceFireLocationData<AnimationBoneTransform> value);
extern void AnimationStanceFireLocationData_LoadBinary(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1c20
bool AnimationStanceData<AnimationBoneTransform>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = BSTArray_Add_3(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<AnimationBoneTransform>());
        AnimationBoneTransform* t = reinterpret_cast<AnimationBoneTransform*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(AnimationBoneTransform));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = BSTArray_Add(fires, uistanceKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        AnimationStanceFireLocationData_LoadBinary(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace f4m_1416b1c20

// @f4 0x1416b1e20
// AnimationStanceData<NiPoint3>::LoadBinary   animationstancedata.cpp:437
namespace f4m_1416b1e30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);

class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};

struct NiPoint3 {
    float x, y, z;
};

template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned BSTArray_Add_4(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<NiPoint3> value);
extern unsigned BSTArray_Add_2(FireArray* self, unsigned key, AnimationStanceFireLocationData<NiPoint3> value);
extern void AnimationStanceFireLocationData_LoadBinary_2(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1e30
bool AnimationStanceData<NiPoint3>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = BSTArray_Add_4(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<NiPoint3>());
        NiPoint3* t = reinterpret_cast<NiPoint3*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(NiPoint3));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = BSTArray_Add_2(fires, uistanceKey, AnimationStanceFireLocationData<NiPoint3>());
        AnimationStanceFireLocationData_LoadBinary_2(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace f4m_1416b1e30

// @f4 0x1416b2030
// AnimationStanceFireLocationData<AnimationBoneTransform>::LoadBinary   animationstancedata.cpp:252
namespace f4m_1416b2040 {
// The MemoryManager singleton state used by array allocations.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// BSTPoint2<char, BSTPointDefaultOps<char>>::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_ZERO;
extern unsigned char DAT_145b5bc21;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct AnimationBoneTransform {   // src: PDB 1.10.155 (name and size; fields reasoned)
    float translate[3];
    float rotation[4];

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<int, BSTPointDefaultOps> GridStart;
    BSTPoint2<int, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PDB 1.10.155
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = BSTPoint2_ZERO;
            GridExtents.y = DAT_145b5bc21;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<AnimationBoneTransform>;
}   // namespace f4m_1416b2040

// @f4 0x1416b21e0
// AnimationStanceFireLocationData<NiPoint3>::LoadBinary   animationstancedata.cpp:252
namespace f4m_1416b21f0 {
// The MemoryManager singleton state used by array allocations.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// BSTPoint2<char, BSTPointDefaultOps<char> >::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_ZERO;
extern unsigned char DAT_145b5bc21;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct NiPoint3 {   // src: PDB 1.10.155
    float x;
    float y;
    float z;

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<float, BSTPointDefaultOps> GridStart;
    BSTPoint2<float, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PC_PDB_2019 0x1416b21f0
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = BSTPoint2_ZERO;
            GridExtents.y = DAT_145b5bc21;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<NiPoint3>;
}   // namespace f4m_1416b21f0

// @f4 0x1416b2390
// AnimationStanceNodeLocationData<AnimationBoneTransform>::LoadBinary   animationstancedata.cpp:148
namespace f4m_1416b23a0 {
struct CountingRecordStream {
  void **vtable;
  uint64_t transferred;
};

// src: reasoned transfer of three consecutive 28-byte records.
void TransferThreeRecords(void *records, CountingRecordStream *stream) {
  uint8_t *record = static_cast<uint8_t *>(records);
  uint64_t remaining = 3;
  do {
    typedef uint64_t (*Transfer)(CountingRecordStream *, void *, uint64_t);
    uint64_t transferred =
        reinterpret_cast<Transfer>(stream->vtable[5])(stream, record, 0x1C);
    record += 0x1C;
    stream->transferred += transferred;
  } while (--remaining);
}
}   // namespace f4m_1416b23a0

// @f4 0x1416b23e0
// AnimationStanceNodeLocationData<NiPoint3>::LoadBinary   animationstancedata.cpp:148
namespace f4m_1416b23f0 {
// The stream's vtable, addressed by the read slot.  src: reasoned name
struct StreamVtable {
    void* pad00[5];
    size_t (*read)(void* self, void* dest, size_t size);   // +0x28
};

// The stream being read.  src: reasoned name
struct Stream {
    StreamVtable* vtable;   // +0x00
    char* position;         // +0x08
};

// Reads three twelve-byte records into the destination.
void AnimationStanceNodeLocationData_LoadBinary(char* dest, Stream* stream)
{
    int64_t count = 3;
    do {
        size_t size = stream->vtable->read(stream, dest, 12);
        dest += 12;
        stream->position += size;
    } while (--count != 0);
}
}   // namespace f4m_1416b23f0

// @f4 0x1416b24e0
// BSTFactoryManager<BSFixedString,IBSTCreator<IAnimationStanceData>,4,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1416b24f0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl(&member, first, &second);
    return true;
}
}   // namespace f4m_1416b24f0

// @f4 0x1416b2500
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:916
namespace f4m_1416b2510 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1416b2510

// @f4 0x1416b25c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase   bstscattertable.h:370
namespace f4m_1416b25d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416b25d0

// @f4 0x1416b2710
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IAnimationStanceData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<B   bstscattertable.h:1077
namespace f4m_1416b2720 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        BSTScatterTableBase_Rehash(self);
        found = BSTScatterTableKernel_SetAt(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace f4m_1416b2720

// @f4 0x1416b27a0
// BSTArray<BSTTuple<unsigned int,AnimationStanceNodeLocationData<NiPoint3> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1416b27b0 {
// BSTArrayHeapAllocator::Allocate (0x141b10ff0) and ::Reallocate (0x141b11070) are not declared on the allocator in
// the shared BSTArray.h yet, so they are called through their address placeholders.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (class name)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The positions of the stance nodes.  src: PC_PDB_2019 (class layout)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    // The engine declares this empty destructor (0x1416afed0); the array code is built around it.
    ~AnimationStanceNodeLocationData() {}

    T NodeLocationArray[3];
};

// src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1416b27b0
template bool BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1416b27b0

// @f4 0x142ae0bd0
// `anonymous namespace'::`dynamic initializer for 'AnimationStanceDataType_AnimationBoneTransform''   animationstancedata.cpp:21
namespace f4m_142ae0be0 {
class BSFixedString;
extern BSFixedString DAT_145b03108;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_AnimationStanceDataType_AnimationBoneTransform();
int atexit_f(void (*cleanup)());

// src: reasoned from the "AnimationBoneTransform" string literal.
void InitializeAnimationBoneTransformFixedString()
{
    BSFixedString_ctor_2(&DAT_145b03108, "AnimationBoneTransform");
    atexit_f(destroy_AnimationStanceDataType_AnimationBoneTransform);
}
}   // namespace f4m_142ae0be0

// @f4 0x142ae0c00
// `anonymous namespace'::`dynamic initializer for 'AnimationStanceDataType_NiPoint3''   animationstancedata.cpp:20
namespace f4m_142ae0c10 {
class BSFixedString;
extern BSFixedString DAT_145b03100;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_AnimationStanceDataType_NiPoint3();
int atexit_f(void (*cleanup)());

// src: reasoned from the "NiPoint3" string literal.
void InitializeNiPoint3FixedString()
{
    BSFixedString_ctor_2(&DAT_145b03100, "NiPoint3");
    atexit_f(destroy_AnimationStanceDataType_NiPoint3);
}
}   // namespace f4m_142ae0c10

// @f4 0x142bfc6a0
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationStanceDataType_AnimationBoneTransform''
namespace f4m_142bfc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03108;
void BSFixedString_dtor(void *object);

void destroy_AnimationStanceDataType_AnimationBoneTransform() { BSFixedString_dtor(&DAT_145b03108); }
}   // namespace f4m_142bfc6b0

// @f4 0x142bfc6b0
// `anonymous namespace'::`dynamic atexit destructor for 'AnimationStanceDataType_NiPoint3''
namespace f4m_142bfc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03100;
void BSFixedString_dtor(void *object);

void destroy_AnimationStanceDataType_NiPoint3() { BSFixedString_dtor(&DAT_145b03100); }
}   // namespace f4m_142bfc6c0

// @f4 0x142bfc6c0
// `AnimationStanceDataUtils::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimationStanceData_AnimationBoneTransform''
namespace f4m_142bfc6d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc0b80;
extern void* registerAnimationStanceData_AnimationBoneTransform_f;

void InitSDM_2_destroy_registerAnimationStanceData_AnimationBoneTransform_2()
{
    registerAnimationStanceData_AnimationBoneTransform_f = &DAT_142dc0b80;
}
}   // namespace f4m_142bfc6d0

// @f4 0x142bfc6d0
// `AnimationStanceDataUtils::InitSDM'::`2'::`dynamic atexit destructor for 'registerAnimationStanceData_NiPoint3''
namespace f4m_142bfc6e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc0b80;
extern void* registerAnimationStanceData_NiPoint3_f;

void InitSDM_2_destroy_registerAnimationStanceData_NiPoint3_2()
{
    registerAnimationStanceData_NiPoint3_f = &DAT_142dc0b80;
}
}   // namespace f4m_142bfc6e0
