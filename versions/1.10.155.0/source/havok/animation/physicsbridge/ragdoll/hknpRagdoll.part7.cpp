#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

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

