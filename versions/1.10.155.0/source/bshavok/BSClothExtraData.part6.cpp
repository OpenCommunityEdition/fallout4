#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141da6030
// BSClothExtraData::LinkObject   bsclothextradata.cpp:109
namespace f4m_141da6040 {
void NiExtraData_LinkObject();

void BSClothExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}
}   // namespace f4m_141da6040

// @f4 0x141da6040
// BSClothExtraData::RegisterStreamables   bsclothextradata.cpp:116
namespace f4m_141da6050 {
void NiExtraData_RegisterStreamables();

void BSClothExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace f4m_141da6050

// @f4 0x141da6220
// BSClothExtraData::IsEqual   bsclothextradata.cpp:123
namespace f4m_141da6230 {
void NiObject_IsEqual();

void BSClothExtraData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141da6230

// @f4 0x141da6230
// BSClothExtraData::CreateObject   bsclothextradata.cpp:101
namespace f4m_141da6240 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSClothExtraData_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141da6240 {
    uint32_t prev;

    AutoTag_141da6240(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_141da6240()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_141da6240()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x80-byte object under TLS tag 0x32.
// src: reasoned name
void* AllocWithTag_141da6240()
{
    AutoTag_141da6240 guard(0x32);
    void* obj = MemoryManager_Allocate(GetMemMgr_141da6240(), 0x80, 0, false);
    if (obj) {
        return BSClothExtraData_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_141da6240

// @f4 0x141da6400
// BSClothExtraData::BSClothExtraData   bsclothextradata.cpp:37
namespace f4m_141da6410 {
extern unsigned char DAT_142e42e48[];
extern unsigned char DAT_1438537d8[];
extern unsigned char BSClothExtraData_ExtraDataStr[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void NiExtraData_ctor(void*, void*);

static inline void InitArray(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint8_t*)array + 0x10);
}

void* BSClothExtraData_ctor(void* self)
{
    uint64_t zero = 0;
    NiExtraData_ctor(self, &BSClothExtraData_ExtraDataStr);
    ((void**)self)[0] = &DAT_142e42e48;
    InitArray((uint8_t*)self + 0x18);
    *(uint64_t*)((uint8_t*)self + 0x3c) = zero;
    *(uint32_t*)((uint8_t*)self + 0x44) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)self + 0x48) = (uint64_t)&DAT_1438537d8;
    *(uint64_t*)((uint8_t*)self + 0x58) = zero;
    InitArray((uint8_t*)self + 0x60);
    *(uint64_t*)((uint8_t*)self + 0x78) = zero;
    return self;
}
}   // namespace f4m_141da6410

// @f4 0x141da6870
// BSClothExtraData::KeepForExport   bsclothextradata.cpp:163
namespace f4m_141da6880 {
class BSClothExtraData;

bool BSClothExtraData_KeepForExport(const BSClothExtraData*)
{
    return true;
}
}   // namespace f4m_141da6880

// @f4 0x141da6bf0
// BSClothExtraData::ReleaseInstances   bsclothextradata.cpp:458
namespace f4m_141da6c00 {
void BSTArray_Clear(void* member, bool flag);

// Answers whether the count at +0x70 was non-zero, after calling BSTArray_Clear on the member at +0x60 with the flag set.
bool BSClothExtraData_ReleaseInstances(char* object)
{
    bool had = *reinterpret_cast<uint32_t*>(object + 0x70) != 0;
    BSTArray_Clear(object + 0x60, true);
    return had;
}
}   // namespace f4m_141da6c00

// @f4 0x141da6e00
// BSClothExtraData::HasWorld   bsclothextradata.cpp:414
namespace f4m_141da6e10 {
// BSClothExtraData_HasWorld: whether the pointer at +0x78 is set.
// src: reasoned (name unknown)
struct Object_141da6e10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void*    value;  // 78

    bool BSClothExtraData_HasWorld();
};

bool Object_141da6e10::BSClothExtraData_HasWorld()
{
    return value != 0;
}
}   // namespace f4m_141da6e10

// @f4 0x141da6e10
// BSClothExtraData::Teleport   bsclothextradata.cpp:245
namespace f4m_141da6e20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hclClothInstance;
class hkBitField;
class hkQsTransformf {};

namespace BSClothUtils
{
    void Teleport(hclClothInstance*, const hkQsTransformf&, const hkQsTransformf&, const hkBitField*, hkQsTransformf*);
}

extern hkQsTransformf hkQsTransformf_identityStorage_f;

class BSClothExtraData
{
public:
    void BSClothExtraData_Teleport(const hkQsTransformf& transform);

    uint8_t unknown000[0x60];
    hclClothInstance** cloths;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void BSClothExtraData::BSClothExtraData_Teleport(const hkQsTransformf& transform)
{
    hclClothInstance** current = count == 0 ? 0 : cloths;
    hclClothInstance** end = count == 0 ? 0 : cloths + count;
    for (; current != end; ++current)
        BSClothUtils::Teleport(*current, hkQsTransformf_identityStorage_f, transform, 0, 0);
}
}   // namespace f4m_141da6e20

// @f4 0x141da6ea0
// BSClothExtraData::TeleportToMatchBoneTransform   bsclothextradata.cpp:254
namespace f4m_141da6eb0 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
public:
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char *getEnd() { return m_end.val(); }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
};

// The body of Havok's HK_TIMER_INTERN macro.
static __forceinline void hkTimerIntern(hkMonitorStream &mStream, const char *name) {
    if (mStream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd());
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char *>(h + 1));
    }
}

class hkBitField {
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3 &rot);

    float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
    char objectState00[0x10];
    BSFixedString m_name;
    char objectState18[0x18];
    NiTransform m_kLocal;
};

template <class T>
static inline T *arrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data);
}

template <class T>
static inline T *arrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data) + array.size;
}

class hkaSkeleton : public hkReferencedObject {
public:
    const char *m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void *> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

namespace BSClothUtils {
class BSTransformSet;
}

class hclClothInstance {
public:
    char clothState00[0x40];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
};

class hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();

    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
    const NiTransform &GetRootTransform() const;
    void TransformUnparentedBones(const hkQsTransformf &arTransform);

    hkRefPtr<hkaSkeleton> spSkeleton;
    void *spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    NiAVObject *GetBone(unsigned index) const {
        return static_cast<NiPointer<NiAVObject> *>(BoneMap.data)[index];
    }
    char setStateA0[0x188 - 0xa0];
    unsigned uiRootIdx;
};

void Teleport(hclClothInstance *apCloth, const hkQsTransformf &arPreviousWorldFromModel, const hkQsTransformf &arNewWorldFromModel, const hkBitField *apTransformsToUpdate, hkQsTransformf *apWorldDelta);
}

// Mask off the scale lane when extracting translation.
extern const __m128 DirectX_g_XMMask3;

static __forceinline void NI2HK(const NiTransform &arNiTran, hkQsTransformf &arhkTran) {
    NiQuaternion niRotation;
    hkQuaternionf &rotation = arhkTran.m_rotation;
    niRotation.FromRotation(arNiTran.m_Rotate);
    rotation.m_vec(0) = niRotation.m_fX;
    rotation.m_vec(1) = niRotation.m_fY;
    rotation.m_vec(2) = niRotation.m_fZ;
    rotation.m_vec(3) = niRotation.m_fW;
    rotation.normalize();
    hkVector4f translate;
    translate.load<4>(&arNiTran.m_Translate.x);
    hkVector4f& translation = arhkTran.m_translation;
    translation.m_quad = _mm_and_ps(translate.m_quad, DirectX_g_XMMask3);
    arhkTran.m_scale.setAll(translate.getComponent<3>());
}

template <class T>
struct ArrayIterator {
    T* current;
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

class hclClothData;
class hclBSWorld;
class BSClothExtraData {
public:
    void TeleportToMatchBoneTransform(const BSFixedString &arBoneName);

    char extraData[24];
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    char SkeletonSet[48];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6eb0
void BSClothExtraData::TeleportToMatchBoneTransform(const BSFixedString &arBoneName) {
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, "TtTeleportToMatchBoneTransform");
    }
    typedef ArrayIterator<hkRefPtr<hclClothInstance> > Iterator;
    Iterator it = { arrayBegin(ClothInstanceA) };
    Iterator itEnd = { arrayEnd(ClothInstanceA) };
    for (; it != itEnd; ++it) {
        hclClothInstance *pCloth = *it;
        if (pCloth->m_transformSets.getSize() == 0)
            continue;
        BSClothUtils::BSTransformSet *pTransformSet = pCloth->m_transformSets[0];
        unsigned uiBoneCount = pTransformSet->BoneMap.size;
        unsigned uiRootIdx = pTransformSet->uiRootIdx;
        hkaSkeleton *pSkeleton = pTransformSet->spSkeleton;
        unsigned uiBone = 0;
        for (; uiBone < uiBoneCount; ++uiBone) {
            NiAVObject *pBone = pTransformSet->GetBone(uiBone);
            if (pBone && pBone->m_name.pData == arBoneName.pData)
                break;
        }
        if (uiBone == uiBoneCount)
            continue;
        hkQsTransformf rootFromBoneReferencePose = pSkeleton->m_referencePose[uiBone];
        hkQsTransformf rootFromBoneCurrent;
        NI2HK(pTransformSet->GetBone(uiBone)->m_kLocal, rootFromBoneCurrent);
        hkInt16 sParent = pSkeleton->m_parentIndices[uiBone];
        bool bReachedRoot = true;
        while (sParent != (hkInt16)uiRootIdx) {
            if (sParent == -1 || !pTransformSet->GetBone(sParent)) {
                bReachedRoot = false;
                break;
            }
            rootFromBoneReferencePose.setMul(pSkeleton->m_referencePose[sParent], rootFromBoneReferencePose);
            hkQsTransformf parentFromCur;
            NI2HK(pTransformSet->GetBone(sParent)->m_kLocal, parentFromCur);
            rootFromBoneCurrent.setMul(parentFromCur, rootFromBoneCurrent);
            sParent = pSkeleton->m_parentIndices[sParent];
        }
        if (!bReachedRoot)
            continue;
        hkQsTransformf rootDelta;
        rootDelta.setMulMulInverse(rootFromBoneCurrent, rootFromBoneReferencePose);
        hkQsTransformf originalTransform;
        NI2HK(pTransformSet->GetRootTransform(), originalTransform);
        hkQsTransformf newTransform = originalTransform;
        newTransform.setMulEq(rootDelta);
        hkQsTransformf worldDelta;
        BSClothUtils::Teleport(pCloth, originalTransform, newTransform, 0, &worldDelta);
        worldDelta.setMulMulInverse(newTransform, originalTransform);
        for (int i = 0; i < pCloth->m_transformSets.getSize(); ++i)
            pCloth->m_transformSets[i]->TransformUnparentedBones(worldDelta);
    }
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, DAT_142c630d0);
    }
}
}   // namespace f4m_141da6eb0

// @f4 0x141da7910
// BSClothExtraData::ScaleSkinBones   bsclothextradata.cpp:371
namespace f4m_141da7920 {
class Entry;
class Target;

extern "C" void BSClothUtils_ScaleSkinBones(Entry* entry, Target* target);

class EntryArray
{
public:
    void BSClothExtraData_ScaleSkinBones(Target* target);

    uint8_t unknown000[0x60];
    Entry** entries;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void EntryArray::BSClothExtraData_ScaleSkinBones(Target* target)
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        BSClothUtils_ScaleSkinBones(entry, target);
    }
}
}   // namespace f4m_141da7920

// @f4 0x141da7970
// BSClothExtraData::GetTimingData   bsclothextradata.cpp:381
namespace f4m_141da7980 {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
        const T* ptr;
    public:
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };
    const T* buffer() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return size == 0 ? 0 : buffer(); }
    const_iterator end() const { return size ? buffer() + size : 0; }
};

class hclClothData;
class hclClothInstance
{
    unsigned char instanceState[0x1c];
public:
    float timing;
};
class BSClothExtraData : public NiExtraData
{
    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    struct SkeletonSetStorage { unsigned char storage[0x30]; } SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
public:
    float GetTimingData() const;
};

extern unsigned int bhkWorld_uiNumClothStepsS;

// src: PC_PDB_2019 0x141da7980
float BSClothExtraData::GetTimingData() const
{
    float total = 0.0f;
    for (const auto& instance : ClothInstanceA)
    {
        const float time = bhkWorld_uiNumClothStepsS * instance->timing;
        total += time > 0.0f ? time : 0.0f;
    }
    return total;
}
}   // namespace f4m_141da7980

// @f4 0x141da79e0
// BSClothExtraData::SetTargetLODLevel   bsclothextradata.cpp:396
namespace f4m_141da79f0 {
struct SimClothInstance {
    uint8_t pad00[0x194];
    uint32_t targetLODLevel;
};

struct ClothInstance {
    uint8_t pad00[0x40];
    SimClothInstance** simCloths;
    int32_t simClothCount;
};

struct ClothInstanceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        ClothInstance** ptr;
        iterator(ClothInstance** p) : ptr(p) {}
        ClothInstance*& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data));
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data) + base.size);
    }
};

struct BSClothExtraData {
    uint8_t pad00[0x60];
    ClothInstanceArray instances;
};

void BSClothExtraData_SetTargetLODLevel(BSClothExtraData* extraData, uint32_t targetLODLevel) {
    for (ClothInstance* instance : extraData->instances) {
        if (instance->simClothCount > 0) {
            instance->simCloths[0]->targetLODLevel = targetLODLevel;
        }
    }
}
}   // namespace f4m_141da79f0

// @f4 0x141da7a30
// BSClothExtraData::SetSettleOnTransitionToSim   bsclothextradata.cpp:441
namespace f4m_141da7a40 {
template <class Entry>
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Entry* Iterator(size_t index, uint32_t length) const
    {
        Entry* iterator = 0;
        if (length)
            iterator = entries + index;
        return iterator;
    }
};

struct BehaviorNode
{
    uint8_t runtimeState[0x1b7];
    bool enabled;
};

struct NodeGroup
{
    uint8_t groupState[0x40];
    BehaviorNode** nodes;
    int32_t nodeCount;
};

struct NodeGraph
{
    uint8_t graphState[0x60];
    EntryArray<NodeGroup*> groups;

    void BSClothExtraData_SetSettleOnTransitionToSim(bool enabled);
};

void NodeGraph::BSClothExtraData_SetSettleOnTransitionToSim(bool enabled)
{
    const uint32_t count = groups.count;
    NodeGroup** current = groups.Iterator(0, count);
    NodeGroup** end = groups.Iterator(count, count);
    while (current != end)
    {
        NodeGroup* group = *current;
        if (group->nodeCount > 0)
            group->nodes[0]->enabled = enabled;
        ++current;
    }
}
}   // namespace f4m_141da7a40

// @f4 0x141da7a80
// BSClothExtraData::GatherDeformationBones   bsclothextradata.cpp:423
namespace f4m_141da7a90 {
struct SceneResource;
struct ResourceCollector;

struct ResourceGroup
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    SceneResource** resources;
    int32_t resourceCount;
};

struct GroupArray
{
    ResourceGroup** entries;
    uint64_t capacity;
    uint32_t count;

    ResourceGroup** IteratorAt(uint32_t index, uint32_t available) const
    {
        ResourceGroup** iterator = 0;
        if (available)
            iterator = entries + index;
        return iterator;
    }
};

struct ResourceGroups
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint64_t stateAt58;
    GroupArray groups;

    void BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const;
};

void BSClothUtils_BSTransformSet_GatherDeformationBones(SceneResource* resource, ResourceCollector* collector);

void ResourceGroups::BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const
{
    const uint32_t count = groups.count;
    ResourceGroup** current = groups.IteratorAt(0, count);
    ResourceGroup** end = groups.IteratorAt(count, count);
    for (; current != end; ++current)
    {
        ResourceGroup* group = *current;
        if (group->resourceCount > 0)
            BSClothUtils_BSTransformSet_GatherDeformationBones(group->resources[0], collector);
    }
}
}   // namespace f4m_141da7a90

// @f4 0x141da7b00
// <lambda_85e82267b551e5ecce0eceadf7e0b186>::operator()   bsclothextradata.cpp:47
namespace f4m_141da7b10 {
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Object with a 16-bit reference count in the low half of its count word.
class SharedResource {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void DeleteThis();

    bool IsCounted() const { return refFlags != 0; }
    void IncRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
    }
    uint16_t DecRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count - 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
        return static_cast<uint16_t>(newValue);
    }

    union {
        volatile long refWord;
        struct {
            uint16_t refCount;
            uint16_t refFlags;
        };
    };
};

struct ResourceInsertHint {};

void BSCRC32_GenerateCRC(uint32_t& crc, SharedResource* key, uint32_t seed);

struct ResourceSet {
    uint8_t unk00[0x20];
    void* entries;

    bool BSTScatterTableKernel_SetAt(void* tableEntries, uint32_t hash, SharedResource* const& key, SharedResource* const& value,
                       ResourceInsertHint& hint);
    void BSTScatterTableBase_Rehash();
};

struct ResourceOwner {
    uint8_t unk00[0x38];
    ResourceSet resources;
};

struct ResourceRegistrar {
    ResourceOwner* owner;

    int lambda_85e82267_op_call(SharedResource* resource);
};

// Adds the resource to the owner's set, growing the set until the insert succeeds.
int ResourceRegistrar::lambda_85e82267_op_call(SharedResource* resource) {
    if (resource && resource->IsCounted())
        resource->IncRef();
    SharedResource* key = resource;
    ResourceSet& set = owner->resources;
    ResourceInsertHint hint;
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, resource, 0);
    uint32_t hash = crc;
    while (!set.BSTScatterTableKernel_SetAt(set.entries, hash, key, key, hint))
        set.BSTScatterTableBase_Rehash();
    if (resource && resource->IsCounted() && resource->DecRef() == 0)
        resource->DeleteThis();
    return 1;
}
}   // namespace f4m_141da7b10

// @f4 0x141da7eb0
// CreateNS_BSClothExtraData::Create   bsclothextradata.cpp:105
namespace f4m_141da7ec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSClothExtraData_CreateObject();

void CreateNS_BSClothExtraData_Create(void)
{
    BSClothExtraData_CreateObject();
    return;
}
}   // namespace f4m_141da7ec0

// @f4 0x141da8140
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTab   bstset.h:107
namespace f4m_141da8150 {
// src: PC_PDB_2019 0x141da8150
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >

extern "C" {
    void BSTScatterTableKernel_NoOpFunctor(const void* a, const void* b);
    void BSTScatterTableBase_ForEachImpl(const void* table, const void* shim);
}

struct HkRefObj {
    void* vptr;
    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = (long)m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0)
                ((void (**)(const HkRefObj*))vptr)[3](this);
        }
    }
};

struct HkRefPtr {
    HkRefObj* ptr;
    __forceinline HkRefPtr& operator=(HkRefObj* p)
    {
        if (ptr) ptr->removeReference();
        ptr = p;
        return *this;
    }
};

struct Entry {
    HkRefPtr key;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    unsigned char pad1[0x10];
    Entry* entries;
};

struct SetBase {
    unsigned char base[8];
    Table table;
};

struct CopyValues {
    SetBase* dst;
};

struct Shim {
    const CopyValues* inner;
};

// src: PC_PDB_2019 0x141da8150
void CopyTo(const SetBase* this_, SetBase& rhs)
{
    if (this_ == &rhs)
        return;

    Entry* e = rhs.table.entries;
    unsigned int z = 0;
    if (e != (Entry*)z)
    {
        unsigned int count = rhs.table.count;
        if (count != 0)
        {
            do
            {
                --count;
                if (e->next != (Entry*)z)
                {
                    BSTScatterTableKernel_NoOpFunctor(&e->key, &e->key);
                    e->next = (Entry*)z;
                    e->key = (HkRefObj*)z;
                }
                e = e + 1;
            } while (count != 0);
        }
    }
    else
    {
        rhs.table.count = z;
    }

    unsigned int n = rhs.table.count;
    rhs.table.field8 = n;
    rhs.table.fieldC = n;
    CopyValues cv = { &rhs };
    Shim shim = { &cv };
    BSTScatterTableBase_ForEachImpl((const char*)this_ + 8, &shim);
}
}   // namespace f4m_141da8150

// @f4 0x141da8220
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::CopyTo<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141da8230 {
class hclClothData : public hkReferencedObject {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    const T* begin() const
    {
        return empty() ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return empty() ? 0 : static_cast<const T*>(data) + size;
    }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(data)[index];
    }

    bool SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::SetAllocSize(functor, capacity, newCapacity, sizeof(T));
    }

    bool SetSize(uint32_t newSize);
    uint32_t Add(const T& item);

    // src: PC_PDB_2019 0x141da8230
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const;
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, A>& arDestArray) const
{
    bool result = false;
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (const T& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.SetSize(size);
        result = true;
    } else if (arDestArray.capacity >= size || arDestArray.SetAllocSize(size)) {
        uint32_t index = 0;
        const uint32_t destSize = arDestArray.size;
        for (const T& item : *this) {
            if (index < destSize) {
                arDestArray[index++] = item;
            } else {
                arDestArray.Add(item);
            }
        }
        result = true;
    }
    return result;
}

template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::CopyTo<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>(
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_141da8230

// @f4 0x141da8460
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::ForEach<<lambda_044ceb003f8b6fa0488b947491a928b8> >   bstarray.h:700
namespace f4m_141da8470 {
struct Item;
struct Context;

uint32_t lambda_044ceb00_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_044ceb00_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_141da8470

// @f4 0x141da84d0
// BSTScrapSet<hkRefPtr<hkaSkeleton> >::ForEach<<lambda_85e82267b551e5ecce0eceadf7e0b186> >   bstscrapset.h:82
namespace f4m_141da84e0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode(void* object, void** value);
int lambda_85e82267_op_call(void* value, void* object);

void BSTScrapSet_ForEach(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_85e82267_op_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_141da84e0

// @f4 0x141da8560
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_aad48b3b19e30714e2c1176f75d07630> >   bstset.h:102
namespace f4m_141da8570 {
extern "C" uint32_t lambda_aad48b3b_op_call(void* visitor, uint64_t key);

struct _141da8570_Entry {
    uint64_t key;
    _141da8570_Entry* next;
};

struct _141da8570_Iter {
    _141da8570_Entry* cur;
    _141da8570_Entry* end;

    _141da8570_Iter(_141da8570_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8570_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8570_Entry* entries;

    _141da8570_Iter Begin() const {
        return _141da8570_Iter(entries, cap);
    }

    _141da8570_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _141da8570_TraverseEntries(_141da8570_Table* table, void* visitor) {
    _141da8570_Iter it = table->Begin();
    _141da8570_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_aad48b3b_op_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141da8570

// @f4 0x141da8730
// BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1505
namespace f4m_141da8740 {
extern "C" uint32_t lambda_aad48b3b_op_call(void* visitor, uint64_t key);

struct _141da8740_Entry {
    uint64_t key;
    _141da8740_Entry* next;
};

struct _141da8740_Iter {
    _141da8740_Entry* cur;
    _141da8740_Entry* end;

    _141da8740_Iter(_141da8740_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8740_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8740_Entry* entries;

    _141da8740_Iter Begin() const {
        return _141da8740_Iter(entries, cap);
    }

    _141da8740_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _141da8740_TraverseEntries(_141da8740_Table* table, void** visitorPtr) {
    _141da8740_Iter it = table->Begin();
    _141da8740_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_aad48b3b_op_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_141da8740

// @f4 0x141da87d0
// BSTBTreePolicy<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTScrapSet<hkRefPtr<hkaSkeleton> >::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<hkRefPtr<hkaSkeleton> >::SetForEachConstS   bstbtree.h:1018
namespace f4m_141da87e0 {
int lambda_85e82267_op_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_85e82267_op_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_141da87e0

// @f4 0x141da8860
// BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:962
namespace f4m_141da8870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct HkObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkObj* o = (HkObj*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, pTable);
                    (&pTable->m8)[0] = zero;
                    void* value = pTable->m0;
                    if (value != nullptr)
                    {
                        HkRemoveReference(value);
                    }
                    pTable->m0 = zero;
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980[0], &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980[0], block, 0);
            (&apArg1->m4)[0] = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace f4m_141da8870

// @f4 0x141da9510
// BSClothUtils::BSInstantiationUtil::~BSInstantiationUtil
namespace f4m_141da9520 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
void BSTObjectArena_dtor(void* apThis);
extern void* DAT_142c4a7c0[];

void BSClothUtils_BSInstantiationUtil_dtor(Object* apThis)
{
	BSTObjectArena_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141da9520

// @f4 0x141da99e0
// BSClothExtraData::`scalar deleting destructor'
namespace f4m_141da99f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSClothExtraData_dtor(void*, int);

void* BSClothExtraData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSClothExtraData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141da99f0

// @f4 0x141daa450
// BSClothUtils::BSTransformSet::QSkeleton   bsclothutils.h:201
namespace f4m_141daa460 {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* BSClothUtils_BSTransformSet_QSkeleton(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace f4m_141daa460

// @f4 0x141daa8b0
// BSTArray<hkRefPtr<hclClothData>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141daa8c0 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_141daa8c0 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj_141daa8c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141daa8c0 {
    hkRefObj_141daa8c0* ptr;
    Elem_141daa8c0() : ptr(0) {}
    ~Elem_141daa8c0() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize_141daa8c0 : public HeapAlloc_141daa8c0, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem_141daa8c0* p = static_cast<Elem_141daa8c0*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141daa8c0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141daa8c0
bool BSTArraySetSize_141daa8c0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_141daa8c0* p = static_cast<Elem_141daa8c0*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141daa8c0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141daa8c0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141daa8c0));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141daa8c0

// @f4 0x142af7ec0
// `dynamic initializer for 'BSClothExtraData::ExtraDataStr''   bsclothextradata.cpp:32
namespace f4m_142af7ed0 {
class BSFixedString;

extern BSFixedString BSClothExtraData_ExtraDataStr;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ExtraDataStr();

// src: The initializer's string literal supplies the name.
void InitializeCEDFixedString()
{
    BSFixedString_ctor(&BSClothExtraData_ExtraDataStr, "CED");
    atexit_f(destroy_ExtraDataStr);
}
}   // namespace f4m_142af7ed0

// @f4 0x142af7ef0
// `dynamic initializer for 'BSClothExtraData::ms_RTTI''   bsclothextradata.cpp:34
namespace f4m_142af7f00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSClothExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClothExtraData type by name.  src: STRING "BSClothExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSClothExtraData_ms_RTTI, "BSClothExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142af7f00

// @f4 0x142af7f10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af7f20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af7f20

// @f4 0x142af7f30
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af7f40 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146544224;
extern float DAT_146544228;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146544224 = fBS2HkScaleSC_f;
	DAT_146544228 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af7f40

// @f4 0x142c00100
// `dynamic atexit destructor for 'BSClothExtraData::ExtraDataStr''
namespace f4m_142c00110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSClothExtraData_ExtraDataStr;
void BSFixedString_dtor(void *object);

void destroy_ExtraDataStr() { BSFixedString_dtor(&BSClothExtraData_ExtraDataStr); }
}   // namespace f4m_142c00110
