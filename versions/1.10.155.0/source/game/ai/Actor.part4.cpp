#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <string.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include <algorithm>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <atomic>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSExtraData.h"
#include "Actor.h"
#include <float.h>
#include "BSPathingLocation.h"
#include "NiPoint3A.h"
#include <math.h>
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "AIProcess.h"
#include <DirectXMath.h>
#include "NiObject.h"
#include <cstdint>
#include <stdlib.h>

// @f4 0x140de16f0
// BSTStaticFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType,16>::BSTStaticFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType,16>   bstfreelist.h:350
namespace f4m_140de1700 {
template<int N>class ActorMovementMessageMap {public:struct RawMessageHandlerWrapperType {char Buffer[24];};};
template<class T>struct BSTFreeListElem {unsigned char RawElem[sizeof(T)];BSTFreeListElem* pNext;BSTFreeListElem():pNext(0){}};
template<class T>class BSTFreeList {public:
 virtual ~BSTFreeList();unsigned uiLock;BSTFreeListElem<T>* pFree;
 BSTFreeList():uiLock(0),pFree(0){}
 void Lock(){while(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock),1,0)!=0){} _mm_mfence();}
 void Unlock(){_mm_mfence();_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock),0,1);}
};
template<class T,int N>class BSTStaticFreeList:public BSTFreeList<T>{public:BSTFreeListElem<T> Elems[N];BSTStaticFreeList();virtual ~BSTStaticFreeList();};
// src: PC_PDB_2019 0x140de1700
template<> BSTStaticFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType,16>::BSTStaticFreeList(){
 pFree=Elems;
 Lock();
 BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>* entry=Elems;
 for(int i=1;i<16;++i){entry->pNext=entry+1;++entry;}
 entry->pNext=0;
 Unlock();
}
}   // namespace f4m_140de1700

// @f4 0x140deba30
// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init   bstfreelist.h:233
namespace f4m_140deba40 {
struct BSTFreeListElem {
    char rawElem[24];
    BSTFreeListElem* pNext;
};

struct BSTFreeList {
    void* vtable;
    volatile long uiLock;
    BSTFreeListElem* pFree;
};

// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init  // src: PDB 1.10.155
void BSTFreeList_Init(BSTFreeList* freeList, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    freeList->pFree = apElem;
    while (_InterlockedCompareExchange(&freeList->uiLock, 1, 0) != 0)
        ;
    _mm_mfence();
    unsigned int count = auiNumElem - 1;
    if (count != 0) {
        unsigned __int64 remaining = count;
        do {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }
    apElem->pNext = nullptr;
    _mm_mfence();
    _InterlockedCompareExchange(&freeList->uiLock, 0, 1);
}
}   // namespace f4m_140deba40

// @f4 0x142aa4f00
// `dynamic initializer for 'FXPickBoneBaseName''   actor.cpp:37540
namespace f4m_142aa4f10 {
class BSFixedString;

extern BSFixedString FXPickBoneBaseName_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FXPickBoneBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeFixedString()
{
    BSFixedString_ctor(&FXPickBoneBaseName_f, "FXPickNode");
    atexit_f(destroy_FXPickBoneBaseName);
}
}   // namespace f4m_142aa4f10

// @f4 0x142aa4f30
// `dynamic initializer for 'FXPickBoneVariableName''   actor.cpp:37601
namespace f4m_142aa4f40 {
class BSFixedString;

extern BSFixedString FXPickBoneVariableName_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FXPickBoneVariableName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendFixedString()
{
    BSFixedString_ctor(&FXPickBoneVariableName_f, "FXPickNodeBlend");
    atexit_f(destroy_FXPickBoneVariableName);
}
}   // namespace f4m_142aa4f40

// @f4 0x142aa4f60
// `dynamic initializer for 'FXPickBoneVariableType''   actor.cpp:37602
namespace f4m_142aa4f70 {
class BSFixedString;

extern BSFixedString FXPickBoneVariableType_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FXPickBoneVariableType();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendWaterFixedString()
{
    BSFixedString_ctor(&FXPickBoneVariableType_f, "FXPickNodeBlendWater");
    atexit_f(destroy_FXPickBoneVariableType);
}
}   // namespace f4m_142aa4f70

// @f4 0x142aa4f90
// `dynamic initializer for 'FXPickEndBaseName''   actor.cpp:37541
namespace f4m_142aa4fa0 {
class BSFixedString;

extern BSFixedString FXPickEndBaseName_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_FXPickEndBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickEndNodeFixedString()
{
    BSFixedString_ctor(&FXPickEndBaseName_f, "FXPickEndNode");
    atexit_f(destroy_FXPickEndBaseName);
}
}   // namespace f4m_142aa4fa0

// @f4 0x142aa4fd0
// `anonymous namespace'::`dynamic initializer for 'ManualGraphChange''   actor.cpp:37053
namespace f4m_142aa4fe0 {
class BSFixedString;

extern BSFixedString ManualGraphChange_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ManualGraphChange();

// src: The initializer's string literal supplies the name.
void InitializeBManualGraphChangeFixedString()
{
    BSFixedString_ctor(&ManualGraphChange_f, "bManualGraphChange");
    atexit_f(destroy_ManualGraphChange);
}
}   // namespace f4m_142aa4fe0

// @f4 0x142bdd0d0
// `dynamic atexit destructor for 'FXPickBoneBaseName''
namespace f4m_142bdd0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneBaseName_f;
void BSFixedString_dtor(void *object);

void destroy_FXPickBoneBaseName() { BSFixedString_dtor(&FXPickBoneBaseName_f); }
}   // namespace f4m_142bdd0e0

// @f4 0x142bdd0e0
// `dynamic atexit destructor for 'FXPickBoneVariableName''
namespace f4m_142bdd0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableName_f;
void BSFixedString_dtor(void *object);

void destroy_FXPickBoneVariableName() { BSFixedString_dtor(&FXPickBoneVariableName_f); }
}   // namespace f4m_142bdd0f0

// @f4 0x142bdd0f0
// `dynamic atexit destructor for 'FXPickBoneVariableType''
namespace f4m_142bdd100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableType_f;
void BSFixedString_dtor(void *object);

void destroy_FXPickBoneVariableType() { BSFixedString_dtor(&FXPickBoneVariableType_f); }
}   // namespace f4m_142bdd100

// @f4 0x142bdd100
// `dynamic atexit destructor for 'FXPickEndBaseName''
namespace f4m_142bdd110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickEndBaseName_f;
void BSFixedString_dtor(void *object);

void destroy_FXPickEndBaseName() { BSFixedString_dtor(&FXPickEndBaseName_f); }
}   // namespace f4m_142bdd110

// @f4 0x142bdd110
// `anonymous namespace'::`dynamic atexit destructor for 'ManualGraphChange''
namespace f4m_142bdd120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ManualGraphChange_f;
void BSFixedString_dtor(void *object);

void destroy_ManualGraphChange() { BSFixedString_dtor(&ManualGraphChange_f); }
}   // namespace f4m_142bdd120
