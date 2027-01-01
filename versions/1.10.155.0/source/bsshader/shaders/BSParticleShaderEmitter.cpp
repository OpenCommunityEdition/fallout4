#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <new>
#include <stdint.h>

// @f4 0x14284a830
// BSParticleShaderEmitter::~BSParticleShaderEmitter   bsparticleshaderemitter.cpp:180
namespace f4m_14284a840 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c842d8;
extern "C" void* DAT_142c4cc38;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct BSParticleShaderEmitter_14284a840 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
};

extern "C" void BSParticleShaderEmitter_dtor(BSParticleShaderEmitter_14284a840* self)
{
    void* rdi = self->unk28;
    self->vtable = &DAT_142c842d8;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
    self->vtable = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_14284a840

// @f4 0x14284a8a0
// BSParticleShaderEmitter::GetBoundsObject   bsparticleshaderemitter.cpp:188
namespace f4m_14284a8b0 {
class BSParticleShaderEmitter;

int BSParticleShaderEmitter_GetBoundsObject(const BSParticleShaderEmitter*)
{
    return 0;
}
}   // namespace f4m_14284a8b0

// @f4 0x14284a8b0
// BSParticleShaderObjectEmitter::GetBoundsObject   bsparticleshaderemitter.cpp:196
namespace f4m_14284a8c0 {
struct Obj {
    char m_pad_0x0[0xed0];
    void* m_value;
};

void* BSParticleShaderObjectEmitter_GetBoundsObject(Obj* self) { return self->m_value; }
}   // namespace f4m_14284a8c0

// @f4 0x14284a8c0
// BSParticleShaderGeometryEmitter::CollectObjects   bsparticleshaderemitter.cpp:210
namespace f4m_14284a8d0 {
class BSGeometry;
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
struct NiRTTI;

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(const NiPointer& other)
    {
        T* retained = other.object;
        if (retained)
            retained->IncRefCount();
        object = retained;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    void ReplaceRetained(T* retained) { object = retained; }

private:
    T* object;
};

// src: PC_PDB_2019, array allocator and member names
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    unsigned int GetSize() const { return this->size; }

    unsigned int Add();
    template <class First, class Second>
    unsigned int Add(First first, Second second) throw(); // Q14: No unwind state for the argument copies.
    bool SetAllocSize(unsigned int count);
};

// src: modding community, scene graph classes and transform components
struct NiMatrix3
{
    float entries[3][4];
};
struct NiTransform
{
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};
struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019, NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: modding community
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    unsigned int uiDirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019, flattened bone tree and reference class names
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform local;
        NiTransform world;
        short parentIndex;
        short childIndex;
        unsigned int flags;
        NiPointer<NiNode> node;
        BSFixedString name;
        NiTransform* skinTransform;
    };

    unsigned int boneCount;
    unsigned int expandedBoneCount;
    FlattenedBone* bones;
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() {}
    explicit BSFlattenedBoneRef(int boneIndex) : index(boneIndex) {}

    NiPointer<NiAVObject> object;
    int index;
};

// src: PC_PDB_2019, BSSkin member signature and BoundTransform type
namespace BSSkin
{
    struct BoundTransform;
    class BoneData;
    class Instance : public NiRefObject
    {
    public:
        bool GetFlattenedBoneReference(unsigned int index, BSFlattenedBoneRef& bone) const throw(); // Q14: No unwind state for the output reference.

        BSTArray<NiAVObject*, BSTArrayHeapAllocator> bones;
        BSTArray<BoundTransform, BSTArrayHeapAllocator> transforms;
    };
}

// src: reasoned names for geometry properties and the effect shader eligibility flag
class NiProperty : public NiObjectNET
{};
class BSShaderProperty : public NiProperty
{
public:
    float fAlpha;
    int iLastRenderPassState;
    uint64_t shaderFlags;
};
class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<NiProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
    NiPointer<BSSkin::Instance> skinInstance;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiRTTI BSEffectShaderProperty_ms_RTTI;
extern const char DAT_143097f60[];
const char* BSFixedString_QString(const BSFixedString* name);

// src: PC_PDB_2019, emitter classes and geometry source array
class BSParticleShaderObjectEmitter
{
public:
    virtual ~BSParticleShaderObjectEmitter();
    virtual void UpdateParticles(float elapsed);
    virtual NiAVObject* GetBoundsObject();
    virtual bool Generate(bool worldSpace, NiPoint3& position, NiPoint3& velocity);
    virtual void CollectObjects(NiAVObject*, unsigned short, unsigned short,
                                bool (*)(const BSFixedString&));

private:
    std::aligned_storage<0xed8, 8>::type particleState;
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter
{
public:
    struct BonePair
    {
        BSFlattenedBoneRef parent;
        BSFlattenedBoneRef bone;
    };
    struct EmissionSource
    {
        NiPointer<BSGeometry> geometry;
        BSTArray<BonePair, BSTArrayHeapAllocator> bones;
    };

    virtual void CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString&));

    BSTArray<EmissionSource, BSTArrayHeapAllocator> Objects;
};

// src: PC_PDB_2019 0x14284a8d0
void BSParticleShaderGeometryEmitter::CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                                     unsigned short ausCurrentDepth,
                                                     bool (*apFilterFn)(const BSFixedString&))
{
    if (!apObject)
        return;
    if (ausDepthLimit && ausCurrentDepth >= ausDepthLimit)
        return;

    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry)
    {
        BSShaderProperty* shader = geometry->shaderProperty.get();
        if (!shader || (shader->GetRTTI() != &BSLightingShaderProperty_ms_RTTI &&
                        (shader->GetRTTI() != &BSEffectShaderProperty_ms_RTTI ||
                         (shader->shaderFlags & 0x4000000ull) <= 0)))
            return;

        unsigned int sourceIndex = Objects.Add();
        EmissionSource& source = Objects[sourceIndex];
        BSGeometry* previous = source.geometry.get();
        if (previous != geometry)
        {
            geometry->IncRefCount();
            source.geometry.ReplaceRetained(geometry);
            if (previous)
                previous->DecRefCount();
        }

        BSSkin::Instance* skin = geometry->skinInstance.get();
        if (!skin)
            return;

        unsigned int boneCount = skin->transforms.GetSize();
        if (!boneCount)
            return;

        source.bones.SetAllocSize(boneCount);
        for (unsigned int boneIndex = 0; boneIndex < boneCount; ++boneIndex)
        {
            BSFlattenedBoneRef bone(-1);
            BSFlattenedBoneRef parent;
            if (skin->GetFlattenedBoneReference(boneIndex, bone))
            {
                if (!bone.object.get())
                    continue;

                bool hasParent;
                if (bone.index >= 0)
                {
                    NiAVObject* boneObject = bone.object.get();
                    parent.index = static_cast<BSFlattenedBoneTree*>(boneObject)
                                       ->bones[bone.index].parentIndex;
                    boneObject->IncRefCount();
                    parent.object.ReplaceRetained(boneObject);
                    hasParent = true;
                }
                else
                {
                    NiNode* parentNode = bone.object.get()->m_pkParent;
                    parent.index = -1;
                    if (parentNode)
                    {
                        parentNode->IncRefCount();
                        parent.object.ReplaceRetained(parentNode);
                    }
                    hasParent = parent.object.get() != nullptr;
                }

                if (hasParent)
                    source.bones.Add(parent, bone);
            }
        }
    }
    else
    {
        NiNode* node = apObject->IsNode();
        if (!node)
            return;

        const char* name = BSFixedString_QString(&node->m_kName);
        if (name && strncmp(name, DAT_143097f60, 3) == 0)
            return;
        if (apFilterFn && apFilterFn(node->m_kName))
            return;

        unsigned int childIndex = 0;
        if (childIndex < node->m_kChildren.m_usSize)
        {
            ++ausCurrentDepth;
            do
            {
                CollectObjects(node->m_kChildren.m_pBase[childIndex].get(), ausDepthLimit,
                               ausCurrentDepth, apFilterFn);
                ++childIndex;
            } while (childIndex < node->m_kChildren.m_usSize);
        }
    }
}
}   // namespace f4m_14284a8d0

// @f4 0x14284abe0
// BSParticleShaderGeometryEmitter::Generate   bsparticleshaderemitter.cpp:288
namespace f4m_14284abf0 {
// src: PC_PDB_2019 0x14284abf0

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float initX, float initY, float initZ) : x(initX), y(initY), z(initZ) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    friend NiPoint3 operator*(float scale, const NiPoint3& point) { return NiPoint3(scale * point.x, scale * point.y, scale * point.z); }
    void Unitize();
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& matrix)
{
    return NiPoint3(point.x * matrix.m_pEntry[0][0] + point.y * matrix.m_pEntry[1][0] + point.z * matrix.m_pEntry[2][0],
                    point.x * matrix.m_pEntry[0][1] + point.y * matrix.m_pEntry[1][1] + point.z * matrix.m_pEntry[2][1],
                    point.x * matrix.m_pEntry[0][2] + point.y * matrix.m_pEntry[1][2] + point.z * matrix.m_pEntry[2][2]);
}

namespace BSRandom {
unsigned int UnsignedInt(unsigned int max);
float Float0To1();
float Float(float min, float max);
}

class NiAVObject {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    bool IsHidden() const { return ((m_uFlags >> 39) & 1) != 0; }

    void* pVtable;
    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_pExtra;
    NiAVObject* m_pkParent;
    unsigned char transformData[0xd8];
    uint64_t m_uFlags;
};

class BSFlattenedBoneSmartRef {
public:
    const NiPoint3& GetWorldTranslate() const;
    const NiMatrix3& GetWorldRotate() const;

    void* pBoneTree;
    uint32_t uiBoneIndex;
};

template <class T>
class BSTArray {
public:
    struct HeapBlock {
        T* data;
        uint32_t capacity;
    };

    T& operator[](uint32_t index) { return block.data[index]; }
    uint32_t GetSize() const { return size; }

    HeapBlock block;
    uint32_t size;
};

class BSParticleShaderObjectEmitter {
public:
    virtual ~BSParticleShaderObjectEmitter();

    unsigned char emitterData[0xed8];
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter {
public:
    struct BonePair {
        BSFlattenedBoneSmartRef Start;
        BSFlattenedBoneSmartRef End;
    };
    struct EmissionSource {
        NiAVObject* pGeometry;
        BSTArray<BonePair> Bones;
    };

    virtual bool Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal);

    BSTArray<EmissionSource> Objects;
};

bool BSParticleShaderGeometryEmitter::Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal)
{
    if (Objects.GetSize() > 0) {
        unsigned int random = BSRandom::UnsignedInt(0xffffffff);
        EmissionSource& source = Objects[random % Objects.GetSize()];
        NiAVObject* pGeometry = source.pGeometry;
        if (pGeometry->m_pkParent && !pGeometry->IsHidden() && !pGeometry->GetAppCulled() && source.Bones.GetSize() > 0) {
            // Pick a point along a random bone segment.
            random = BSRandom::UnsignedInt(0xffffffff);
            BonePair& bones = source.Bones[random % source.Bones.GetSize()];
            float t = BSRandom::Float0To1();
            arOutPosition = t * bones.Start.GetWorldTranslate() + (1.0f - t) * bones.End.GetWorldTranslate();

            NiPoint3 randNormal(BSRandom::Float(-1.0f, 1.0f), 0.0f, BSRandom::Float(-1.0f, 1.0f));
            randNormal.Unitize();
            arOutNormal = randNormal * bones.Start.GetWorldRotate();
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_14284abf0

// @f4 0x14284ae20
// BSParticleShaderCollisionEmitter::CollectObjects   bsparticleshaderemitter.cpp:414
namespace f4m_14284ae30 {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class Source_14284ae30;

class Node_14284ae30
{
public:
    virtual void Slot00();
    virtual void DeleteThis() throw();
    volatile long refCount;         // 0x08
    char pad0c[4];
    char payload[0x118];            // 0x10
    Source_14284ae30** children;    // 0x128
    char pad130[2];
    uint16_t childCount;            // 0x132
};

class Source_14284ae30
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual Node_14284ae30* GetNode();      // 0x20

    char pad08[0xf8];
    void* field100;                         // 0x100
};

struct NodeHandle_14284ae30
{
    Node_14284ae30* node;
};

void NiTArray_AddFirstEmpty(void* list, NodeHandle_14284ae30* handle) throw();

class Walker_14284ae30
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void BSParticleShaderCollisionEmitter_CollectObjects(Source_14284ae30* source, uint16_t minDepth, uint16_t depth, bool (*filter)(void*));

    char pad08[0xed8];
    char list[8];       // 0xee0
};

void Walker_14284ae30::BSParticleShaderCollisionEmitter_CollectObjects(Source_14284ae30* source, uint16_t minDepth, uint16_t depth, bool (*filter)(void*))
{
    if (!source)
        return;
    if (minDepth != 0 && depth >= minDepth)
        return;
    Node_14284ae30* node = source->GetNode();
    if (!node)
        return;
    if (source->field100)
    {
        NodeHandle_14284ae30 held;
        held.node = node;
        _InterlockedIncrement(&node->refCount);
        NiTArray_AddFirstEmpty(list, &held);
        if (AtomicDecrement(&node->refCount) == 0)
            node->DeleteThis();
    }
    if (filter && filter(node->payload))
        return;
    for (uint32_t i = 0; i < node->childCount; ++i)
        BSParticleShaderCollisionEmitter_CollectObjects(node->children[i], minDepth, depth + 1, filter);
}
}   // namespace f4m_14284ae30

// @f4 0x14284b460
// BSParticleShaderCubeEmitter::Generate   bsparticleshaderemitter.cpp:570
namespace f4m_14284b470 {
class BSParticleShaderCubeEmitter;

bool BSParticleShaderCubeEmitter_Generate(const BSParticleShaderCubeEmitter*)
{
    return false;
}
}   // namespace f4m_14284b470

// @f4 0x14284b470
// <lambda_632482aec02abc65ebb3a0f45386c193>::<lambda_632482aec02abc65ebb3a0f45386c193>   bsqueuedresourcecollection.h:216
namespace f4m_14284b480 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_632482ae_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14284b480

// @f4 0x14284b480
// <lambda_632482aec02abc65ebb3a0f45386c193>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14284b490 {
struct Manager14284b490 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager14284b490* DAT_1458d0800;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor14284b490 {
    uint32_t id;

    bool lambda_632482ae_op_call(void* const* object);
};

bool Visitor14284b490::lambda_632482ae_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry(DAT_1458d0800->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_14284b490

// @f4 0x14284b510
// <lambda_d0450b14f8813cf0aaf1878fb960c07a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14284b520 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d0450b14_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14284b520

// @f4 0x14284b530
// <lambda_d0450b14f8813cf0aaf1878fb960c07a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14284b540 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d0450b14(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14284b540

// @f4 0x14284b560
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::Add<BSFlattenedBoneRef,BSFlattenedBoneRef>   bstarray.inl:641
namespace f4m_14284b570 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_142c4a948[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArray_ConstructItems(__int64, int, int, __int64, __int64);

int BSTArray_Add(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        int fourth;
        int fifth;
        __int64 sixth;
        int seventh;
        int eighth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value4;
    __int64 value5;
    int value6;
    unsigned int value = *(int*)((char*)obj + 8);
    locals.second = obj;
    __int64 value2 = (__int64)&locals;
    __int64 value3 = obj + 16;
    locals.first = (__int64)DAT_142c4a948;
    unsigned int result = BSTArrayBase_AddUninitialized(value3, value2, value, 32);
    if (result != -1) {
        ptr = *(__int64*)obj3;
        if (ptr != 0) {
            _InterlockedIncrement((long*)((char*)ptr + 8));
        }
        ptr2 = *(__int64*)obj2;
        locals.third = ptr;
        locals.fourth = (unsigned int)*(int*)((char*)obj3 + 8);
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)((char*)ptr2 + 8));
        }
        locals.sixth = ptr2;
        value4 = *(int*)((char*)obj2 + 8);
        value5 = (__int64)&locals.sixth;
        locals.seventh = value4;
        BSTArray_ConstructItems(obj, result, 1, value5, (__int64)&locals.third);
    }
    __int64 ptr3 = *(__int64*)obj2;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)((char*)ptr3 + 8)) == 0) {
            ((VObject*)ptr3)->Unk_01();
        }
    }
    __int64 ptr4 = *(__int64*)obj3;
    if (ptr4 != 0) {
        value6 = _InterlockedDecrement((long*)((char*)ptr4 + 8));
        if (value6 == 0) {
            ((VObject2*)ptr4)->Unk_01();
        }
    }
    return result;
}
}   // namespace f4m_14284b570

// @f4 0x14284b700
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14284b710 {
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
}   // namespace f4m_14284b710

// @f4 0x14284b7b0
// BSParticleShaderGeometryEmitter::EmissionSource::EmissionSource
namespace f4m_14284b7c0 {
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

namespace BSParticleShaderGeometryEmitter {
// A geometry particles are sent from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class EmissionSource {
public:
    EmissionSource();

    void* geometry;
    BSTArray triangles;
};

// src: modding community (Buffout 4 PDB)
EmissionSource::EmissionSource() : geometry(0)
{
}
}
}   // namespace f4m_14284b7c0

// @f4 0x14284b7f0
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::~BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14284b800 {
struct Resource;
struct ResourceEntry {
    uint64_t key;
    void* context;
    Resource* resource;
    void* auxiliary;
};

struct ResourceStorage {
    ResourceEntry* entries;
    uint32_t capacity;
};

struct ResourceArray {
    ResourceStorage storage;
    uint32_t count;
};

void BSParticleShaderGeometryEmitter_BonePair_dtor(ResourceEntry*);
void BSTArrayHeapAllocator_Deallocate(ResourceStorage*);
void BSTArrayBase_dtor(uint32_t*);
void BSTArrayHeapAllocator_dtor(ResourceStorage*);

void BSTArray_dtor(ResourceArray* array)
{
    ResourceEntry* entry = array->storage.entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                BSParticleShaderGeometryEmitter_BonePair_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace f4m_14284b800

// @f4 0x14284b860
// BSFlattenedBoneSmartRef::~BSFlattenedBoneSmartRef   bsflattenedbonetree.h:150
namespace f4m_14284b870 {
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


// A holder whose reference-counted pointer sits at +0.
struct PointerHolder
{
	NiPointer<NiRefObject> m_object;  // 00

	void BSFlattenedBoneSmartRef_dtor();
};

// Releases the pointer, then sets it to null releasing what it held, then releases it once more (a teardown that
// drops the reference, clears the pointer and runs the pointer's destructor).
void PointerHolder::BSFlattenedBoneSmartRef_dtor()
{
	NiRefObject* object = m_object.m_object;
	if (object) {
		object->DecRefCount();
		object = m_object.m_object;
		if (object) {
			m_object.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_object.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace f4m_14284b870

// @f4 0x14284b8c0
// BSParticleShaderGeometryEmitter::BonePair::~BonePair
namespace f4m_14284b8d0 {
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


// An owner of two reference-counted pointers, at +0 and +0x10.
struct PointerPairOwner
{
	NiPointer<NiRefObject> m_first;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_second;  // 10

	void BSParticleShaderGeometryEmitter_BonePair_dtor();
};

// Tears down the pointer at +0x10, then the one at +0: each is released, then cleared to null releasing what it
// held, then released once more (the same steps as BSFlattenedBoneSmartRef_dtor on each).
void PointerPairOwner::BSParticleShaderGeometryEmitter_BonePair_dtor()
{
	NiRefObject* object = m_second.m_object;
	if (object) {
		object->DecRefCount();
		object = m_second.m_object;
		if (object) {
			m_second.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_second.m_object;
	if (object) {
		object->DecRefCount();
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
		object = m_first.m_object;
		if (object) {
			m_first.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace f4m_14284b8d0

// @f4 0x14284b990
// BSParticleShaderGeometryEmitter::BonePair::`scalar deleting destructor'
namespace f4m_14284b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleShaderGeometryEmitter_BonePair_dtor(void*, int);

void* BSParticleShaderGeometryEmitter_BonePair_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSParticleShaderGeometryEmitter_BonePair_dtor(apArg1, apArg2);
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
}   // namespace f4m_14284b9a0

// @f4 0x14284b9f0
// BSTArray<BSParticleShaderGeometryEmitter::EmissionSource,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_14284ba00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14284ba00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class Unknown14284ba00Geometry;

// A BSTArray of bone pairs on the heap allocator.
class Unknown14284ba00Bones {
public:
    Unknown14284ba00Bones()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An emission source: its geometry and its bones.  src: PC_PDB_2019 BSParticleShaderGeometryEmitter::EmissionSource
struct Unknown14284ba00Source {
    Unknown14284ba00Source() : geom(nullptr) {}

    Unknown14284ba00Geometry* geom;
    Unknown14284ba00Bones bones;
};

// A BSTArray of emission sources on the heap allocator.
class Unknown14284ba00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed source and returns its index.
    // src: PC_PDB_2019 0x14284ba00 (BSTArray<BSParticleShaderGeometryEmitter::EmissionSource,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add_2();
};

uint32_t Unknown14284ba00Array::BSTArray_Add_2()
{
    Unknown14284ba00Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14284ba00Source));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown14284ba00Source*>(data) + index) Unknown14284ba00Source();
    }
    return index;
}
}   // namespace f4m_14284ba00

// @f4 0x14284ba90
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty   nitarray.inl:209
namespace f4m_14284baa0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x14284baa0
template <>
unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty(const NiPointer<NiNode>& element)
{
    if (element == NiPointer<NiNode>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiNode>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_14284baa0

// @f4 0x14284bb70
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14284bb80 {
struct BSParticleShaderGeometryEmitter_BonePair;  // BSParticleShaderGeometryEmitter::BonePair

// BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_BonePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_BonePairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::BonePair) */);
}
}   // namespace f4m_14284bb80

// @f4 0x14284bbb0
// BSTArray<BSParticleShaderGeometryEmitter::EmissionSource,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14284bbc0 {
struct BSParticleShaderGeometryEmitter_EmissionSource;  // BSParticleShaderGeometryEmitter::EmissionSource

// BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_EmissionSourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_EmissionSourceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::EmissionSource) */);
}
}   // namespace f4m_14284bbc0

// @f4 0x14284bc90
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14284bca0 {
extern "C" void BSParticleShaderGeometryEmitter_BonePair_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSParticleShaderGeometryEmitter_BonePair_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14284bca0

// @f4 0x14284bd00
// BSFlattenedBoneSmartRef::ClearRef   bsflattenedbonetree.h:223
namespace f4m_14284bd10 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14284bd10_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14284bd10_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSFlattenedBoneSmartRef_ClearRef(uint64_t arg1)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value91 == 0)) {
        const uint32_t atomicValue171 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value91)->value));
        if (!(atomicValue171 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<DispatchInterface14284bd10_1f*>(value91)->Invoke();
        }
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value341 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = 0;
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value341);
                reinterpret_cast<DispatchInterface14284bd10_3a*>(value341)->Invoke();
            }
        }
    }
}
}   // namespace f4m_14284bd10

// @f4 0x14284bdb0
// NiTNewInterface<NiPointer<NiNode> >::Deallocate   nitcollection.h:42
namespace f4m_14284bdc0 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_14284bdc0

// @f4 0x14284be50
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14284be60 {
void BSParticleShaderGeometryEmitter_BonePair_dtor(void* entry);

struct EntryArrayOwner_14284be60
{
    uint8_t* entries;
};

void BSTArray_DestructItems(EntryArrayOwner_14284be60* owner, uint32_t index, uint32_t count)
{
    uint8_t* entry = owner->entries + ((uint64_t)index << 5);
    for (uint32_t i = 0; i < count; ++i)
    {
        BSParticleShaderGeometryEmitter_BonePair_dtor(entry);
        entry += 0x20;
    }
}
}   // namespace f4m_14284be60

// @f4 0x14284bfb0
// BSFlattenedBoneRef::GetParent   bsflattenedbonetree.h:490
namespace f4m_14284bfc0 {
struct NiRefObject;

struct NiRefObject_vtbl
{
    void (*dtr_NiRefObject)(NiRefObject *);
    void (*DeleteThis)(NiRefObject *);
};

struct NiRefObject
{
    NiRefObject_vtbl *__vftable;
    volatile unsigned int m_uiRefCount;
};

struct FlattenedBone;

struct NiAVObject : NiRefObject
{
    char pad0[0x18];
    NiAVObject *m_pkParent;
    char pad1[0x118];
    FlattenedBone *m_pBones;
};

struct FlattenedBone
{
    char pad0[0x80];
    short ParentIndex;
    char pad1[0x1E];
};

struct NiPointer_NiAVObject
{
    NiAVObject *m_pObject;
};

struct BSFlattenedBoneRef
{
    NiPointer_NiAVObject spBaseObj;
    int iBone;

    // BSFlattenedBoneRef::GetParent  // src: PDB 1.10.155
    bool BSFlattenedBoneRef_GetParent(BSFlattenedBoneRef *arOutParent, __int64 a3);
};

bool BSFlattenedBoneRef::BSFlattenedBoneRef_GetParent(BSFlattenedBoneRef *arOutParent, __int64 a3)
{
    NiAVObject *base = this->spBaseObj.m_pObject;
    if (base != nullptr)
    {
        int iBoneIndex = this->iBone;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (iBoneIndex >= 0)
        {
            arOutParent->iBone = base->m_pBones[iBoneIndex].ParentIndex;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *newObject = this->spBaseObj.m_pObject;
            if (*outSlot != newObject)
            {
                if (newObject != nullptr)
                    _InterlockedIncrement((long *)&newObject->m_uiRefCount);
                *outSlot = newObject;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return true;
        }
        else
        {
            arOutParent->iBone = -1;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *parent = this->spBaseObj.m_pObject->m_pkParent;
            if (*outSlot != parent)
            {
                if (parent != nullptr)
                    _InterlockedIncrement((long *)&parent->m_uiRefCount);
                *outSlot = parent;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return *outSlot != nullptr ? true : false;
        }
    }
    else
    {
        arOutParent->iBone = -1;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (*outSlot != nullptr)
        {
            NiAVObject *oldObject = *outSlot;
            *outSlot = nullptr;
            if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                oldObject->__vftable->DeleteThis(oldObject);
        }
        return false;
    }
}
}   // namespace f4m_14284bfc0

// @f4 0x14284c170
// BSFlattenedBoneSmartRef::GetWorldRotate   bsflattenedbonetree.h:207
namespace f4m_14284c180 {
// Opaque transform block.
struct Transform
{
    float data[16];
};

// Scene object whose world transform sits at 0x70.
struct TransformNode
{
    uint8_t headerData[0x70];
    Transform world;  // 0x70
};

// Per-part record: local transform at 0x40, optional attached node at 0x88.
struct PartRecord
{
    uint8_t headerData[0x40];
    Transform local;          // 0x40
    uint8_t pad80[8];
    TransformNode* attached;  // 0x88
    uint8_t pad90[0x10];
};

// Owner of the parts: its own world transform at 0x70 and the part records at 0x148.
struct PartOwner
{
    uint8_t headerData[0x70];
    Transform world;          // 0x70
    uint8_t padb0[0x98];
    PartRecord* parts;        // 0x148
};

// Handle to a part: the owner and the part index (negative for the owner itself).
struct PartHandle
{
    PartOwner* owner;
    int index;  // 0x08
};

extern const Transform NiMatrix3_IDENTITY;

// Transform the handle refers to; the shared default when the handle is empty.
const Transform* BSFlattenedBoneSmartRef_GetWorldRotate(const PartHandle* handle)
{
    PartOwner* owner = handle->owner;
    if (owner)
    {
        if (handle->index >= 0)
        {
            PartRecord* part = &owner->parts[handle->index];
            return part->attached ? &part->attached->world : &part->local;
        }
        return &owner->world;
    }
    return &NiMatrix3_IDENTITY;
}
}   // namespace f4m_14284c180

// @f4 0x14284c1c0
// BSParticleShaderProperty::GetWorldSpace   bsparticleshaderproperty.h:118
namespace f4m_14284c1d0 {
// The object this accessor reads from; the byte it returns sits at 0x70.
struct Rec14284c1d0 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint8_t unk70;    // 0x70
};

uint8_t BSParticleShaderProperty_GetWorldSpace(Rec14284c1d0* self)
{
    return self->unk70;
}
}   // namespace f4m_14284c1d0

// @f4 0x14284c1d0
// BSFlattenedBoneSmartRef::GetWorldTranslate   bsflattenedbonetree.h:206
namespace f4m_14284c1e0 {
struct BoneEntry {
    char reserved00[0x70];
    NiPoint3 localTranslate;
    char reserved7c[0x88 - 0x7c];
    BoneEntry* linked;
    char reserved90[0xa0 - 0x90];
};

struct FlattenedBoneTree {
    char reserved00[0xa0];
    NiPoint3 rootTranslate;
    char reservedac[0x148 - 0xac];
    BoneEntry* bones;
};

struct BSFlattenedBoneRef {
    FlattenedBoneTree* tree;
    int32_t boneIndex;
};

struct BSFlattenedBoneSmartRef {
    BSFlattenedBoneRef BaseRef;
    NiPoint3 const& GetWorldTranslate() const;
};

extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14284c1e0
NiPoint3 const& BSFlattenedBoneSmartRef::GetWorldTranslate() const
{
    FlattenedBoneTree* tree = BaseRef.tree;
    if (tree != nullptr) {
        int32_t index = BaseRef.boneIndex;
        if (index >= 0) {
            BoneEntry& entry = tree->bones[index];
            return entry.linked ? *(NiPoint3 const*)((char const*)entry.linked + 0xa0) : entry.localTranslate;
        }
        return tree->rootTranslate;
    }
    return NiPoint3_ZERO;
}
}   // namespace f4m_14284c1e0

// @f4 0x14284c220
// BSFlattenedBoneSmartRef::IncRef   bsflattenedbonetree.h:214
namespace f4m_14284c230 {
struct Counted_14284c230 {
    char pad00[8];
    volatile long refCount;  // 08
};

// Adds a reference to the object the holder points to, if any.
void BSFlattenedBoneSmartRef_IncRef(Counted_14284c230** holder)
{
    Counted_14284c230* object = *holder;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
}
}   // namespace f4m_14284c230

// @f4 0x14284c3c0
// BSTArray<BSParticleShaderGeometryEmitter::BonePair,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14284c3d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_14284c3d0

// @f4 0x14284c400
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::SetAt   nitarray.inl:151
namespace f4m_14284c410 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiNode : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
	T* m_pObject;

	bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
	bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
	NiPointer& operator=(const NiPointer& p)
	{
		T* old = m_pObject;
		T* next = p.m_pObject;
		if (old != next) {
			if (next)
				_InterlockedIncrement(&next->m_uiRefCount);
			m_pObject = next;
			if (old)
				old->DecRefCount();
		}
		return *this;
	}
};

extern "C" {
	extern unsigned int DAT_1467231a0;
	extern NiPointer<NiNode> DAT_146723198;
	void SetAt_2_destroy_tcmp();
	int atexit_f(void (*)());
}

class NiTArrayNiNode
{
public:
	void* vtable;
	NiPointer<NiNode>* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;

	void SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element);
};

// src: PC_PDB_2019 0x14284c410
void NiTArrayNiNode::SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element)
{
	if (!(DAT_1467231a0 & 1)) {
		DAT_1467231a0 |= 1;
		DAT_146723198.m_pObject = 0;
		atexit_f(SetAt_2_destroy_tcmp);
	}
	if (uiIndex >= m_usSize) {
		m_usSize = (unsigned short)(uiIndex + 1);
		if (element != DAT_146723198)
			++m_usESize;
	} else if (element != DAT_146723198) {
		if (m_pBase[uiIndex] == DAT_146723198)
			++m_usESize;
	} else if (m_pBase[uiIndex] != DAT_146723198) {
		--m_usESize;
	}
	m_pBase[uiIndex] = element;
}
}   // namespace f4m_14284c410

// @f4 0x14284c4d0
// NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::SetAtGrow   nitarray.inl:189
namespace f4m_14284c4e0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_SetSize(unsigned int capacity);
    void NiTArray_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_SetSize(index + growth);
    NiTArray_SetAt(index, element);
    return index;
}
}   // namespace f4m_14284c4e0

// @f4 0x142b4bfb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b4bfc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b4bfc0

// @f4 0x142c09560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c09570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c09570

// @f4 0x142c09570
// `NiTArray<NiPointer<NiNode>,NiTNewInterface<NiPointer<NiNode> > >::SetAt'::`2'::`dynamic atexit destructor for 'tcmp''
namespace f4m_142c09580 {
struct RefObject_142c09580
{
    virtual ~RefObject_142c09580();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c09580* DAT_146723198;

void SetAt_2_destroy_tcmp()
{
    RefObject_142c09580* object = DAT_146723198;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c09580
