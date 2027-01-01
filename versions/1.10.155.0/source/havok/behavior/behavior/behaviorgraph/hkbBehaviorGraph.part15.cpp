#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14173a850
// hkbBehaviorGraph::~hkbBehaviorGraph   hkbbehaviorgraph.cpp:220
namespace f4m_14173a860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern unsigned hkMemoryRouter_s_memoryRouter;
extern void* DAT_142dc2f38[];extern void* DAT_142c4a7c0[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Ref {virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->pool->Free(p,bytes);}
extern Heap hkContainerTempAllocator_s_alloc;
struct TypedRef:Ref {char fields10[0x32];unsigned char kind;};
struct Entry{void* unknown;TypedRef* target;};struct Entries{Entry** data;int count,capacity;};
struct MapPair{long long key;Ref* value;};
struct Map{MapPair* data;int count,last;int Next(int i){for(;i<=last;++i){if(data[i].key!=-1)break;}return i;}void hkMapBase_clearAndDeallocate(Heap*);void hkMapBase_dtor();void Destroy(){hkMapBase_clearAndDeallocate(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor();PoolFree(this,16);}};
struct Object;
struct LocalPair{Ref* object;void* value;};
struct LocalArray{LocalPair* data;int count,capacity;LocalArray():data(0),count(0),capacity(0x80000000u){}void Clear(){count=0;if(capacity>=0)hkContainerTempAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*16);}};
struct Owner{void hkbUtils_collectNodesLeafFirst(Object*,unsigned,LocalArray*);};
void hkDeepCopier_freeDeepCopy(void*,Owner*);
struct Object{
void** vtable;
char pad8[136];
Array a90;
Map* pa0;
Array aa8;
void* pb8;
Ref* pc0;
Ref* pc8;
Ref* pd0;
Owner* pd8;
Entries* pe0;
Ref* pe8;
Ref* pf0;
Ref* pf8;
Ref* p100;
Ref* p108;
Ref* p110;
Map* p118;
Map* p120;
Array a128;
char pad138[16];
Array a148;
Array a158;
Array a168;
Array a178;
Array a188;
Array a198;
void hkbBehaviorGraph_setEventIdMap(void*);
void hkbBehaviorGraph_setAttributeIdMap(void*);
void hkbBehaviorGraph_setVariableIdMap(void*);
void hkbBehaviorGraph_setCharacterPropertyIdMap(void*);
void hkbBehaviorGraph_setData(void*);
void hkbBehaviorGraph_setGlobalTransitionData(void*);
void hkbBehaviorGraph_deleteOnDeactivate();void hkbBehaviorGraph_clearAllJobs();void hkbGenerator_dtor();void hkbBehaviorGraph_dtor();};
void Object::hkbBehaviorGraph_dtor(){
 vtable=DAT_142dc2f38;
 if(pe0&&!p118){__int64 n=pe0->count;for(__int64 i=0;i<n;++i){TypedRef* p=pe0->data[i]->target;if(p->kind==2)p->Drop();}}
 if(pc0){Reset(pc0);if(pd8){LocalArray local;pd8->hkbUtils_collectNodesLeafFirst(this,8,&local);for(__int64 i=0,n=local.count;i<n;++i)local.data[i].object->Delete(0);local.Clear();void* result;hkDeepCopier_freeDeepCopy(&result,pd8);}}
 if(pb8)PoolFree(pb8,8);
 hkbBehaviorGraph_setEventIdMap(0);hkbBehaviorGraph_setAttributeIdMap(0);hkbBehaviorGraph_setVariableIdMap(0);hkbBehaviorGraph_setCharacterPropertyIdMap(0);hkbBehaviorGraph_setData(0);hkbBehaviorGraph_setGlobalTransitionData(0);hkbBehaviorGraph_deleteOnDeactivate();
 if(p110)p110->Drop();
 if(!p118&&pa0)pa0->Destroy();pa0=0;
 if(p118)p118->Destroy();
 if(p120){for(__int64 i=p120->Next(0);(int)i<=p120->last;i=p120->Next((int)i+1))p120->data[(int)i].value->Drop();if(p120)p120->Destroy();}
 hkbBehaviorGraph_clearAllJobs();
 a198.Clear(4);a188.Clear(4);a178.Clear(4);a168.Clear(8);a158.Clear(8);a148.Clear(2);a128.Clear(8);
 Reset(p108);Reset(p100);Reset(pf8);Reset(pf0);Reset(pe8);Reset(pd0);Reset(pc8);Reset(pc0);
 aa8.Clear(4);a90.Clear(2);hkbGenerator_dtor();
}
}   // namespace f4m_14173a860
