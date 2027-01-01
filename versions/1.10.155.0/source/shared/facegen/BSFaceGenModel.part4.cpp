#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x14067e7e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14067e7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14067e7f0

// @f4 0x14067e830
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14067e840 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14067e840

// @f4 0x14067e880
// BSFaceGenModelMeshData::BSFaceGenModelMeshData   bsfacegenmodel.cpp:66
namespace f4m_14067e890 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20_14067e890(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    return fields;
}
}   // namespace f4m_14067e890

// @f4 0x14067e960
// BSFaceGenModel::BSFaceGenModel   bsfacegenmodel.cpp:81
namespace f4m_14067e970 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142ceacf0[];
extern uint32_t NiRefObject_ms_uiObjects;

uint64_t * BSFaceGenModel_ctor(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *argument1 = (uint64_t)DAT_142ceacf0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  return argument1;
}
}   // namespace f4m_14067e970

// @f4 0x14067ea80
// BSFaceGenModel::BSFaceGenModel   bsfacegenmodel.cpp:87
namespace f4m_14067ea90 {
struct RefCounted_14067ea90
{
    long refCount;   
};

// src: RTTI
struct BSFaceGenModel
{
    void* vtable;              
    uint32_t unk08;            
    uint32_t unk0c;            
    RefCounted_14067ea90* unk10;         
    uint32_t unk18;            
};

extern void* DAT_142c4cc38;
extern void* DAT_142ceacf0;
extern long NiRefObject_ms_uiObjects;

BSFaceGenModel* BSFaceGenModel_ctor_2(BSFaceGenModel* self, BSFaceGenModel* source)
{
    self->vtable = &DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    self->vtable = &DAT_142ceacf0;

    self->unk10 = source->unk10;
    RefCounted_14067ea90* ref = source->unk10;
    if (ref)
        _InterlockedIncrement(&ref->refCount);

    self->unk18 = 0;
    return self;
}
}   // namespace f4m_14067ea90

// @f4 0x14067ead0
// BSFaceGenModel::operator=   bsfacegenmodel.cpp:96
namespace f4m_14067eae0 {
void BSTSmartPointer_op_assign(unsigned __int64, unsigned __int64);

unsigned __int64 BSFaceGenModel_op_assign(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSTSmartPointer_op_assign(auiArg0 + 0x10, auiArg1 + 0x10);
	return auiArg0;
}
}   // namespace f4m_14067eae0

// @f4 0x14067eb00
// BSFaceGenModel::GetSkinInstance   bsfacegenmodel.cpp:104
namespace f4m_14067eb10 {
namespace BSSkin
{
    // src: modding community skin instance type
    class Instance : public NiObject
    {
    };
}

// src: PC_PDB_2019 smart pointer layout and reasoned ownership operations
template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }

    NiPointer& operator=(T* object)
    {
        if (m_pObject == object) {
            return *this;
        }

        T* previous = m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
        if (previous) {
            previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiProperty;

// src: modding community scene object layouts
class NiObjectNET : public NiObject
{
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t maxExtraDataSize;
};

class NiMatrix3
{
    float entries[3][4];
};

class NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
    NiPoint3 center;
    float radius;
};

class NiAVObject : public NiObjectNET
{
    NiNode* parent;
    NiPointer<NiCollisionObject> collisionObject;
    NiTransform local;
    NiTransform world;
    NiTransform previousWorld;
    NiBound worldBound;
    uint64_t flags;
    uint64_t updateState; // src: reasoned name for scene object state
};

class BSGeometry : public NiAVObject
{
    NiBound modelBound;
    NiPointer<NiProperty> properties[2];

public:
    NiPointer<BSSkin::Instance> skinInstance; // src: reasoned from the geometry's skin accessor
};

// src: reasoned mesh data layout from ownership and the mesh access chain
class BSFaceGenModelMeshData
{
    uint32_t refCount;
    NiRefObject* morphData;

public:
    BSGeometry* mesh;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 smart pointer type and single-pointer representation
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 lock type and reasoned state based on acquisition and release
class BSNonReentrantSpinLock
{
public:
    bool TryLock()
    {
        bool acquired = _InterlockedCompareExchange(&lockState, 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lockState, 0);
    }

private:
    long lockState;
};

// src: PC_PDB_2019 class layout
class BSFaceGenModel : public NiRefObject
{
public:
    bool GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const;

private:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067eb10
bool BSFaceGenModel::GetSkinInstance(NiPointer<BSSkin::Instance>& arspResult) const
{
    const bool locked = MeshProtect.TryLock();
    arspResult = nullptr;

    if (locked && spMeshData.get() && spMeshData.get()->mesh) {
        arspResult = spMeshData.get()->mesh->skinInstance.get();
    }

    const bool found = arspResult.get() != nullptr;
    if (locked) {
        MeshProtect.Unlock();
    }
    return found;
}
}   // namespace f4m_14067eb10

// @f4 0x14067ebc0
// BSFaceGenModel::GetMorph   bsfacegenmodel.cpp:117
namespace f4m_14067ebd0 {
// src: RTTI and the intrusive reference-count operations.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// src: RTTI.
class BSFaceGenMorphData : public NiRefObject {};

// src: PC_PDB_2019 0x14067ebd0
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer() {
        T* previous = m_pObject;
        if (previous && _InterlockedExchangeAdd(&previous->refCount, -1) - 1 == 0)
            previous->DeleteThis();
    }

    NiPointer& operator=(NiPointer&& other) {
        if (m_pObject != other.m_pObject) {
            T* previous = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = previous;
        }
        return *this;
    }

    NiPointer& operator=(T* object) {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->DeleteThis();
        }
        return *this;
    }

    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140004c90, with the flag identified by the lock operations.
class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        long expected = 0;
        const bool acquired = CompareExchange(expected, 1);
        if (acquired)
            _mm_mfence();
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&locked, 0);
    }

private:
    bool CompareExchange(long& expected, long desired) {
        const long comparand = expected;
        expected = _InterlockedCompareExchange(&locked, desired, comparand);
        return expected == comparand;
    }

    long locked;
};

// src: PC_PDB_2019 0x14066ba30 and the resource lookup in GetMorph.
namespace BSFaceGenDB {
namespace TRI {
class TriData {
    // The fields preceding the morph are opaque here.
    uint64_t resourceState;
    uint64_t fileHeader;
    uint64_t vertexState;
    uint64_t triangleState;
    uint64_t textureState;
    uint64_t morphState;
    uint64_t modifierState;
    uint64_t vertexData;
    uint64_t triangleData;
    uint64_t textureData;
    uint64_t modifierData;

public:
    BSFaceGenMorphData* morph;
};
}
}

// src: PC_PDB_2019 0x14067fa80, with members named for the lookup in GetMorph.
struct FaceGenTriEntry {
    uint64_t resourceID;
    uint64_t cacheState;
    uint64_t streamState;
    uint64_t entryState;
    BSFaceGenDB::TRI::TriData* triData;
};

// src: PC_PDB_2019 0x14067e890, with members named for the mesh and TRI resources.
class BSFaceGenModelMeshData {
    long refCount;
    void* mesh;
    void* meshEntry;

public:
    FaceGenTriEntry* triEntry;

    BSFaceGenDB::TRI::TriData* GetTriData() const {
        return triEntry ? triEntry->triData : nullptr;
    }
};

class BSFaceGenModel : public NiRefObject {
public:
    bool GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const;

private:
    // src: PC_PDB_2019 0x14067ebd0
    BSFaceGenModelMeshData* spMeshData;
    mutable BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067ebd0
bool BSFaceGenModel::GetMorph(NiPointer<BSFaceGenMorphData>& arspResult) const {
    const bool acquired = MeshProtect.TryLock();
    arspResult = NiPointer<BSFaceGenMorphData>();
    if (acquired && spMeshData) {
        const BSFaceGenDB::TRI::TriData* triData = spMeshData->GetTriData();
        arspResult = triData ? triData->morph : nullptr;
    }
    const bool hasMorph = static_cast<bool>(arspResult);
    if (acquired)
        MeshProtect.Unlock();
    return hasMorph;
}
}   // namespace f4m_14067ebd0

// @f4 0x14067ec90
// BSFaceGenModel::LoadModel   bsfacegenmodel.cpp:132
namespace f4m_14067eca0 {
void BSFaceGenModel_LoadModelMesh(void* a, void* b, void* c, void* d, bool e);

// Reasoned: forwards to BSFaceGenModel_LoadModelMesh.
void BSFaceGenModel_LoadModel(void* a, void* b, void* c, void* d, bool e)
{
    BSFaceGenModel_LoadModelMesh(a, b, c, d, e);
}
}   // namespace f4m_14067eca0

// @f4 0x14067eea0
// BSFaceGenModel::ApplyMorphToNewMesh   bsfacegenmodel.cpp:226
namespace f4m_14067eeb0 {
struct ActionContext;
struct ActionSource;
struct ActionTarget;
struct ActionName;

// Argument whose name decides whether the action can run.
struct ActionArgument
{
    void* vtable;
    ActionName* name;  // 0x08
};

bool BSFaceGenModel_CreateNewMesh(ActionContext* context, ActionTarget* target);
int BSFixedString_QLength(ActionName** name);
bool BSFaceGenModel_ApplyMorphToExistingMesh(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value, bool immediate);

// Runs the action right away when the target accepts it and the argument is named.
bool BSFaceGenModel_ApplyMorphToNewMesh(ActionContext* context, ActionSource* source, ActionArgument* argument, ActionTarget* target,
                   float value)
{
    if (BSFaceGenModel_CreateNewMesh(context, target) && BSFixedString_QLength(&argument->name))
        return BSFaceGenModel_ApplyMorphToExistingMesh(context, source, argument, target, value, true);
    return false;
}
}   // namespace f4m_14067eeb0

// @f4 0x14067f070
// BSFaceGenModel::UnloadMeshData   bsfacegenmodel.cpp:321
namespace f4m_14067f080 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSNonReentrantSpinLock {
public:
    bool TryLock() {
        bool locked = (_InterlockedCompareExchange(&uiLock, 1, 0) == 0);
        if (locked) {
            _mm_mfence();
        }
        return locked;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

class NiRefObject {
public:
    void* vtbl;
    volatile long m_uiRefCount;
    uint32_t pad;
};

class BSFaceGenModelMeshData {
public:
    ~BSFaceGenModelMeshData();

    volatile long m_uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0) {
                old->~T();
                MemoryManager::GetSingleton()->Deallocate(old, false);
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSFaceGenModel : public NiRefObject {
public:
    void UnloadMeshData();

    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

// src: PC_PDB_2019 0x14067f080
void BSFaceGenModel::UnloadMeshData() {
    if (MeshProtect.TryLock()) {
        spMeshData = 0;
        MeshProtect.Unlock();
    }
}
}   // namespace f4m_14067f080

// @f4 0x14067f4d0
// BSFaceGenModelExtraData::SetBoneName   bsfacegenmodel.cpp:295
namespace f4m_14067f4e0 {
// One 8-byte smart-pointer slot.
struct RefSlot {
    void* ptr;
};

// An array object whose element storage begins at offset 0x20.
struct RefSlotArray {
    char header[0x20];
    RefSlot slots[1];
};

// Assigns the smart pointer in the source slot into the destination slot.
void BSFixedString_op_assign(void* destination, void* source);

// Assign element `index` of the array from the given smart-pointer slot.
void BSFaceGenModelExtraData_SetBoneName(RefSlotArray* self, uint32_t index, void* value)
{
    BSFixedString_op_assign(&self->slots[index], value);
}
}   // namespace f4m_14067f4e0

// @f4 0x14067f4f0
// BSFaceGenModelExtraData::InitSDM   bsfacegenmodel.cpp:308
namespace f4m_14067f500 {
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_op_assign_2(void* self, void* str);
extern "C" char DAT_142ceae80;
extern "C" char BSFaceGenModelExtraData_sTag;

extern "C" void BSFaceGenModelExtraData_InitSDM()
{
    char buffer[8];
    void* str = BSFixedString_ctor(buffer, &DAT_142ceae80);
    BSFixedString_op_assign_2(&BSFaceGenModelExtraData_sTag, str);
    BSFixedString_dtor(buffer);
}
}   // namespace f4m_14067f500

// @f4 0x14067f740
// BSFaceGenDB::TRI::DBTraits::ArgsType::ArgsType   bsfacegendb.h:61
namespace f4m_14067f750 {
// Stand-in for the engine string type whose constructor runs first.
class BSFixedString
{
public:
    BSFixedString(const char* str);

private:
    const char* m_data;
};

// Stand-in record; the target is its constructor (no PDB name).
struct Object_14067f750
{
    BSFixedString name;     // +0x00
    unsigned int field08;   // +0x08
    unsigned char field0C;  // +0x0c
    unsigned char field0D;  // +0x0d
    unsigned char field0E;  // +0x0e

    Object_14067f750(unsigned char arg2, unsigned int arg3,
                     unsigned char arg4, unsigned char arg5,
                     const char* text);
};

// src: reasoned name (record constructor)
Object_14067f750::Object_14067f750(unsigned char arg2, unsigned int arg3,
                                   unsigned char arg4, unsigned char arg5,
                                   const char* text)
    : name(text)
{
    field08 = arg3;
    field0C = arg2;
    field0D = arg4;
    field0E = arg5;
}
}   // namespace f4m_14067f750

// @f4 0x14067fb70
// BSFaceGenModel::`scalar deleting destructor'
namespace f4m_14067fb80 {
// Forward declarations from DECLS.txt
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Callees
void __fastcall BSFaceGenModel_dtor(void *thisPtr);
void __fastcall MemoryManager_UpdateInitState(unsigned char *cbuffer, unsigned *uiinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char *cbuffer, void *ptr, int bSub);

// BSFaceGenModel scalar deleting destructor // src: PDB 1.10.155
void *__fastcall BSFaceGenModel_scalar_deleting_destructor(void *thisPtr, int flags)
{
    BSFaceGenModel_dtor(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_14067fb80

// @f4 0x14067fbd0
// BSFaceGenModelExtraData::`scalar deleting destructor'
namespace f4m_14067fbe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* __restrict m18; // +0x18
    bool pad20[0x400];
    unsigned char m420; // +0x420
};

struct Object2
{
    virtual void vf0() throw();
    virtual void* vf1() throw();
    unsigned int m8; // +0x8
};


extern int DAT_1438cce00;
extern bool DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* NiExtraData_dtor(void*);

void* BSFaceGenModelExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* cur = &apArg1->m420;
    int32_t cur2 = 0x7f;
    do
    {
        auto t1 = (int8_t*)cur;
        auto t2 = (uint8_t*)cur;
        cur = (t1) - 0x8;
        BSFixedString_dtor(t2 - 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    if ((&apArg1->m18)[0] != 0)
    {
        Object2* __restrict value4 = (&apArg1->m18)[0];
        long fc_t1 = _InterlockedDecrement ( ( long * ) & apArg1 -> m18 -> m8 ) ;
        if ( !fc_t1 ) {
            value4->vf1();
        }
    }
    NiExtraData_dtor(apArg1);
    if ((1 & apArg2) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14067fbe0

// @f4 0x14067fd10
// BSFaceGenModelMeshData::GetTri   bsfacegenmodel.h:78
namespace f4m_14067fd20 {
// BSFaceGenModelMeshData_GetTri: returns the address of the part at +0x20 of the object held at +0x18.
// src: reasoned (name unknown)
struct Part_14067fd20 {
    uint64_t unk00;  // 00
};

struct Inner_14067fd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Part_14067fd20 part;  // 20
};

struct Object_14067fd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_14067fd20* inner;  // 18

    Part_14067fd20* BSFaceGenModelMeshData_GetTri();
};

Part_14067fd20* Object_14067fd20::BSFaceGenModelMeshData_GetTri()
{
    return &inner->part;
}
}   // namespace f4m_14067fd20

// @f4 0x14067fd30
// BSFaceGenModelMeshData::QMorphData   bsfacegenmodel.h:80
namespace f4m_14067fd40 {
struct InnerData
{
    uint8_t unk00[0x58];
    uint64_t value;
};

struct MiddleData
{
    uint8_t unk00[0x20];
    InnerData* innerData;
};

struct TargetStruct
{
    uint8_t unk00[0x18];
    MiddleData* middleData;
};

extern "C" uint64_t BSFaceGenModelMeshData_QMorphData(TargetStruct* self)
{
    if (self->middleData != nullptr)
    {
        if (self->middleData->innerData != nullptr)
        {
            return self->middleData->innerData->value;
        }
    }

    return 0;
}
}   // namespace f4m_14067fd40

// @f4 0x14067fd50
// BSFaceGenModelMeshData::QTriData   bsfacegenmodel.h:81
namespace f4m_14067fd60 {
struct Object;
struct Type1_18;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
};

struct Type1_18
{
	char pad00[0x20];
	unsigned __int64 u20;
};



unsigned __int64 BSFaceGenModelMeshData_QTriData(Object* apThis)
{

	return apThis->p18->u20 + 0x10;
}
}   // namespace f4m_14067fd60

// @f4 0x142a53a60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a53a70 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a53a70

// @f4 0x142a53a70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a53a80 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a53a80

// @f4 0x142a53a80
// `dynamic initializer for 'BSFaceGenModelExtraData::ms_RTTI''   bsfacegenmodel.cpp:58
namespace f4m_142a53a90 {
// src: reasoned name

extern unsigned char BSFaceGenModelExtraData_ms_RTTI[];
extern unsigned char NiExtraData_ms_RTTI[];
void* NiRTTI_ctor(void*, void*, void*);

void* init_ms_RTTI()
{
    return NiRTTI_ctor(BSFaceGenModelExtraData_ms_RTTI, "BSFaceGenModelExtraData", NiExtraData_ms_RTTI);
}
}   // namespace f4m_142a53a90

// @f4 0x142a53aa0
// `dynamic initializer for 'BSFaceGenModelExtraData::sTag''   bsfacegenmodel.cpp:302
namespace f4m_142a53ab0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_sTag();
extern uint64_t BSFaceGenModelExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_sTag() {
    BSFixedString_ctor_2(&BSFaceGenModelExtraData_sTag);
    atexit_f(destroy_sTag);
}
}   // namespace f4m_142a53ab0

// @f4 0x142bb7400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bb7410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bb7410

// @f4 0x142bb7410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb7420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bb7420

// @f4 0x142bb7420
// `dynamic atexit destructor for 'BSFaceGenModelExtraData::sTag''
namespace f4m_142bb7430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFaceGenModelExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag_2() { BSFixedString_dtor(&BSFaceGenModelExtraData_sTag); }
}   // namespace f4m_142bb7430
