#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1418db1f0
// hknpRagdollData::hknpRagdollData   hknpragdoll.cpp:24
namespace f4m_1418db200 {
extern uint8_t DAT_142dd1d00[];
void hknpPhysicsSystemData_ctor();

uint64_t * hknpRagdollData_ctor(uint64_t *argument1)

{
  hknpPhysicsSystemData_ctor();
  *argument1 = (uint64_t)DAT_142dd1d00;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  *(uint32_t *)(argument1 + 0x11) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x8c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_1418db200

// @f4 0x1418db240
// hknpRagdollData::hknpRagdollData   hknpragdoll.cpp:29
namespace f4m_1418db250 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpPhysicsSystemData_ctor_2(ConstructedObject* object);

extern const char DAT_142dd1d00;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpRagdollData_ctor_2(ConstructedObject* object)
{
    hknpPhysicsSystemData_ctor_2(object);
    object->vtable = &DAT_142dd1d00;
    return object;
}
}   // namespace f4m_1418db250

// @f4 0x1418db270
// hknpRagdollData::hknpRagdollData   hknpragdoll.cpp:34
namespace f4m_1418db280 {
// src: PC_PDB_2019 0x1418db280
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();mutable PackedReferenceCount count;void Add()const{if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}};
class hkaSkeleton:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;int countBones;};
class hknpPhysicsSystemData:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hknpPhysicsSystemData();};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value){if(value)value->Add();p=value;}};
extern unsigned char hkContainerHeapAllocator_s_alloc;void hkArrayUtil_reserve(unsigned*,void*,void*,int,int);
template<class T>class hkArray{public:T*data;int size,capacity;hkArray():data(0),size(0),capacity((int)0x80000000){}void SetSize(int n){int cap=capacity&0x3fffffff;if(cap<n){unsigned result;hkArrayUtil_reserve(&result,&hkContainerHeapAllocator_s_alloc,this,n<2*cap?2*cap:n,sizeof(T));}size=n;}};
class hknpRagdollData:public hknpPhysicsSystemData{public:hkRefPtr<const hkaSkeleton>m_skeleton;hkArray<int>m_boneToBodyMap;hknpRagdollData(const hknpPhysicsSystemData*,const hkaSkeleton*);void copyPhysicsSystemData(const hknpPhysicsSystemData*);};
hknpRagdollData::hknpRagdollData(const hknpPhysicsSystemData*system,const hkaSkeleton*skeleton):hknpPhysicsSystemData(),m_skeleton(skeleton),m_boneToBodyMap(){copyPhysicsSystemData(system);m_boneToBodyMap.SetSize(m_skeleton.p->countBones);for(int i=0;i<m_skeleton.p->countBones;++i)m_boneToBodyMap.data[i]=i;}
}   // namespace f4m_1418db280

// @f4 0x1418db380
// hknpRagdollData::hknpRagdollData   hknpragdoll.cpp:46
namespace f4m_1418db390 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
extern void* DAT_142dd1d00[];
struct Ref{void* vtable;union Count{long raw;struct{unsigned short references,size;} words;}count;void AddReference(){if(count.words.size){long expected,desired;do{expected=count.raw;desired=(expected&~0xffff)|((expected+1)&0xffff);}while(_InterlockedCompareExchange(&count.raw,desired,expected)!=expected);}}};
struct Array{int* data;int count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};
struct Object{void* vtable;
void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;Ref* ref;Array array;void hknpPhysicsSystemData_ctor(void*);void hknpRagdollData_copyPhysicsSystemData(void*);Object* hknpRagdollData_ctor_3(void*,Ref*,const Array&);};
Object* Object::hknpRagdollData_ctor_3(void* context,Ref* r,const Array& rhs){hknpPhysicsSystemData_ctor(context);vtable=DAT_142dd1d00;if(r)r->AddReference();ref=r;array.Init();hknpRagdollData_copyPhysicsSystemData(context);
 if((array.capacity&0x3fffffff)<rhs.count){if(array.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(array.data,(array.capacity&0x3fffffff)*4);int bytes=rhs.count*4;array.data=(int*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);array.capacity=bytes/4;}
 int n=rhs.count;array.count=n;int* d=array.data;int* s=rhs.data;for(int i=0;i<n;++i)d[i]=s[i];return this;
}
}   // namespace f4m_1418db390

// @f4 0x1418dbed0
// hknpRagdollData::checkConsistency   hknpragdoll.cpp:64
namespace f4m_1418dbee0 {
// src: PC_PDB_2019 (hknpRagdollData), 144 bytes
class hknpRagdollData {
public:
    virtual void checkConsistency() const;
};

// The base ragdoll data has no consistency checks of its own.
// src: PC_PDB_2019 0x1418dbee0
void hknpRagdollData::checkConsistency() const
{
}
}   // namespace f4m_1418dbee0

// @f4 0x1418dbff0
// hknpRagdoll::~hknpRagdoll   hknpragdoll.cpp:112
namespace f4m_1418dc000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142dd1d30[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hknpPhysicsSystem_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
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

void hknpRagdoll_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1d30;
    int value = (&apArg1->m54)[0];
    apArg1->m50 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m48, (value & 0x3fffffff) * 4);
    }
    apArg1->m48 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    if (apArg1->m40 != 0)
    {
        HkRemoveReference(apArg1->m40);
    }
    apArg1->m40 = 0;
    hknpPhysicsSystem_dtor(apArg1);
}
}   // namespace f4m_1418dc000

// @f4 0x1418dc0b0
// hknpRagdoll::getPoseWorldSpace   hknpragdoll.cpp:116
namespace f4m_1418dc0c0 {
extern unsigned char hkQsTransformf_identityStorage_f[];
void hknpRagdoll_getPoseWorldSpace(void*, void*, void*, int);

void hknpRagdoll_getPoseWorldSpace_2(void* apArg1, void* apArg2)
{
    hknpRagdoll_getPoseWorldSpace(apArg1, apArg2, hkQsTransformf_identityStorage_f, 0);
}
}   // namespace f4m_1418dc0c0

// @f4 0x1418dc350
// hknpRagdoll::setPoseWorldSpace   hknpragdoll.cpp:160
namespace f4m_1418dc360 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    static hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_value = InvalidValue;
        return id;
    }
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
    void setBodyLinearVelocity(hknpBodyId id, const hkVector4f& velocity);
    void setBodyAngularVelocity(hknpBodyId id, const hkVector4f& velocity);
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpPhysicsSystemData;
class hknpPhysicsSystem : public hkReferencedObject {
protected:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hknpConstraintId> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    void setPoseWorldSpace(const hkQsTransformf* poseWorld);

private:
    hknpBodyId getBodyIdOfBone(int boneIndex) const
    {
        const int bodyIndex = m_boneToBodyMap[boneIndex];
        return bodyIndex != -1 ? m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    }

    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int> m_boneToBodyMap;
};

extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x1418dc360
void hknpRagdoll::setPoseWorldSpace(const hkQsTransformf* poseWorld)
{
    for (int boneIndex = 0; boneIndex < m_skeleton->m_bones.getSize(); ++boneIndex) {
        const hknpBodyId body = getBodyIdOfBone(boneIndex);
        if (body.isValid()) {
            hkTransformf bodyTransform;
            poseWorld[boneIndex].copyToTransformNoScale(bodyTransform);
            m_world->setBodyTransform(body, bodyTransform, hknpActivationBehavior::ACTIVATE);
            m_world->setBodyLinearVelocity(body, DAT_143828470);
            m_world->setBodyAngularVelocity(body, DAT_143828470);
        }
    }
}
}   // namespace f4m_1418dc360

// @f4 0x1418ddc30
// hknpRagdoll::`scalar deleting destructor'
namespace f4m_1418ddc40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdoll_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418ddc40(hkObj* self, uint32_t flags) {
    hknpRagdoll_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ddc40

// @f4 0x1418ddc90
// hknpRagdollData::`scalar deleting destructor'
namespace f4m_1418ddca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418ddca0(hkObj* self, uint32_t flags) {
    hknpRagdollData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ddca0
