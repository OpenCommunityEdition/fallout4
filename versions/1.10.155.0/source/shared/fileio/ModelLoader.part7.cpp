#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <new>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSFaceGenAnimationData.h"
#include "MemoryManager.h"
#include <atomic>
#include "BSSimpleList.h"
#include <utility>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1400e0d60
// <lambda_1b9035d84490ca82ffb662ac9a3c1255>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400e0d60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1b9035d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1400e0d60

// @f4 0x1400e0e10
// QueuedModel::PostProcess   modelloader.cpp:324
namespace f4m_1400e0e10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void QueuedModel_PostProcess(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_1400e0e10

// @f4 0x1400e0e20
// QueuedModel::GenerateKey   modelloader.cpp:328
namespace f4m_1400e0e20 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedModel {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400e0e20
void QueuedModel::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) +
        ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1400e0e20

// @f4 0x1400e0e70
// QueuedModel::QueuedModel   modelloader.cpp:299
namespace f4m_1400e0e70 {
extern uint8_t DAT_142c4f558[];
extern uint8_t DAT_142c4f610[];
extern uint8_t DAT_142c54978[];
extern uint8_t DAT_142c54a40[];
void BSQueuedResourceCollectionBase_ctor(uint64_t, uint64_t, uint64_t, uint8_t);
void BSTArrayBase_ctor(uint64_t);

uint64_t * QueuedModel_ctor(uint64_t *argument1,uint64_t argument2)

{
  BSQueuedResourceCollectionBase_ctor((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(0),(uint8_t)(1));
  *argument1 = (uint64_t)DAT_142c4f558;
  argument1[0xc] = (uint64_t)DAT_142c4f610;
  *(uint32_t *)(argument1 + 0x11) = 0x80000000;
  BSTArrayBase_ctor((uint64_t)(argument1 + 0x18));
  *(uint32_t *)(argument1 + 0x19) = 0xffffffff;
  *(uint32_t *)(argument1 + 0x1a) = 0xffffffff;
  *argument1 = (uint64_t)DAT_142c54978;
  argument1[0xc] = (uint64_t)DAT_142c54a40;
  return argument1;
}
}   // namespace f4m_1400e0e70

// @f4 0x1400e0ef0
// QueuedModel::RequestBaseModel   modelloader.cpp:309
namespace f4m_1400e0ef0 {
uint64_t TESModelDB_TESQueuedHandles_AddRequest();

uint64_t QueuedModel_RequestBaseModel(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    const uint64_t callResult1 = TESModelDB_TESQueuedHandles_AddRequest();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    if (value1 >= value3) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xd0) = value1;
    return callResult1;
}
}   // namespace f4m_1400e0ef0

// @f4 0x1400e0f30
// QueuedModel::DoRequestHandles   modelloader.cpp:319
namespace f4m_1400e0f30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void QueuedModel_DoRequestHandles(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_1400e0f30

// @f4 0x1400e0f40
// QueuedReference::QueuedReference   modelloader.cpp:342
namespace f4m_1400e0f40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58u];
    void* m60; // +0x60
    uint8_t pad68[376];
    void* m1e0; // +0x1e0
    int m1e8; // +0x1e8
    uint8_t pad1ec[0x10c];
    void* m2f8; // +0x2f8
    int32_t m300; // +0x300
    uint8_t pad304[0x4];
    int m308; // +0x308
    uint8_t pad30c[0x4];
    void* m310; // +0x310
    void* m318; // +0x318
    int m320; // +0x320
    unsigned short m324; // +0x324
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_142c54a68[];
extern uint8_t DAT_142c54b50[];
void QueuedModel_ctor(void*, uint32_t) throw();
void* QueuedReference_ctor(Object* apArg1, Object2* apArg2, int32_t apArg3)
{
    QueuedModel_ctor(apArg1, apArg3);
    apArg1->m0 = DAT_142c54a68;
    apArg1->m60 = DAT_142c54b50;
    (&apArg1->m1e0)[0] = 0;
    apArg1->m1e8 = 0;
    (&apArg1->m2f8)[0] = 0;
    (&apArg1->m300)[0] = 0;
    apArg1->m308 = (&apArg2->m0)[0];
    apArg1->m310 = 0;
    apArg1->m318 = 0;
    (&apArg1->m320)[0] = 0x1;
    (&apArg1->m324)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1400e0f40

// @f4 0x1400e0fd0
// QueuedReference::~QueuedReference   modelloader.cpp:345
namespace f4m_1400e0fd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0(int);
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_142c4fc68[];
extern unsigned char DAT_142c4fd20[];
extern unsigned char DAT_142c54a68[];
extern unsigned char DAT_142c54b50[];
void BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
void AnimationSystemUtils_QueuedReferenceAnimationTask_ctor(__int64, __int64, __int64, int, int);
unsigned char IAnimationGraphManagerHolder_HasAnimationGraphManager(__int64);
void IAnimationGraphManagerLoadingTask_dtor(__int64);
void BSModelDB_QueuedHandles_dtor(__int64);

void QueuedReference_dtor(__int64 a0)
{
    {
    struct { __int64 q[100]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    int v_lh0;
    __int64 v_lh2;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    unsigned char v1033;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1078;
    __int64 v1092;
    unsigned int v1093;
    unsigned int v1095;
    __int64 v1096;
    __int64 v1110;
    unsigned int v1111;
    __int64 v1112;
    unsigned int v1113;
    __int64 v1127;
    __int64 v1128;
    __int64 v1142;
    __int64 t13;
    unsigned int t15;
    __int64 t20;
    unsigned int t22;
    __int64 t26;
    int t28;
    __int64 t33;
    int t35;
    v1006 = (__int64)((__int64)DAT_142c54a68);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1006);
    v1009 = (__int64)((__int64)DAT_142c54b50);
    v1010 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 96) = (__int64)(v1009);
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 776));
    v1012 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1011);
    v_lh2 = (__int64)(v1010);
    BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1012), (__int64)(v1008));
    v1026 = (__int64)(v_lh2);
    v1027 = (unsigned int)((int)(-1));
    if (v1026 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1026) + 240) == v1010) {
            v1028 = (__int64)(v1026 + (__int64)72);
            v1033 = (unsigned char)IAnimationGraphManagerHolder_HasAnimationGraphManager((__int64)(v1028));
            if (v1033 != (unsigned char)0) {
                v1042 = (__int64)(v1007 + (__int64)216);
                v1043 = (unsigned int)((unsigned int)(v1010) + (unsigned int)2);
                v1044 = (__int64)((__int64)&v_lh2);
                v1045 = (__int64)((__int64)&lframe);
                AnimationSystemUtils_QueuedReferenceAnimationTask_ctor((__int64)(v1045), (__int64)(v1044), (__int64)(v1042), (int)((int)(v1043)), (int)((int)3));
                v1059 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 792));
                if (v1059 != (__int64)0) {
                    v1060 = (__int64)(v1059 + (__int64)32);
                    v1061 = (unsigned int)(v1027);
                    t13 = (__int64)((__int64)&*(int*)((char*)(v1060) + 8));
                    v1063 = (int)_InterlockedDecrement((long*)(t13));
                    t15 = (unsigned int)(v1063 & (unsigned int)1023);
                    if (t15 == (unsigned int)0) {
                        v1064 = (__int64)(*(__int64*)((char*)(v1060)));
                        ((vc0*)(v1060))->s1();
                    }
                }
                v1078 = (__int64)((__int64)&lframe);
                IAnimationGraphManagerLoadingTask_dtor((__int64)(v1078));
            }
            v1026 = (__int64)(v_lh2);
        }
        if (v1026 != (__int64)0) {
            v1092 = (__int64)(v1026 + (__int64)32);
            v1093 = (unsigned int)(v1027);
            t20 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            v1095 = (int)_InterlockedDecrement((long*)(t20));
            t22 = (unsigned int)(v1095 & (unsigned int)1023);
            if (t22 == (unsigned int)0) {
                v1096 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc1*)(v1092))->s1();
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1007) + 792));
    v1111 = (unsigned int)((int)1);
    if (v1110 != (__int64)0) {
        t26 = (__int64)((__int64)&*(int*)((char*)(v1110) + 48));
        t28 = (int)_InterlockedDecrement((long*)(t26));
        if (t28 == (int)0) {
            v1112 = (__int64)(*(__int64*)((char*)(v1110)));
            v1113 = (unsigned int)(v1111);
            ((vc2*)(v1110))->s0((int)((int)(v1113)));
        }
    }
    v1127 = (__int64)(*(__int64*)((char*)(v1007) + 784));
    if (v1127 != (__int64)0) {
        t33 = (__int64)((__int64)&*(int*)((char*)(v1127) + 8));
        t35 = (int)_InterlockedDecrement((long*)(t33));
        if (t35 == (int)0) {
            v1128 = (__int64)(*(__int64*)((char*)(v1127)));
            ((vc3*)(v1127))->s1();
        }
    }
    v1142 = (__int64)(v1007 + (__int64)1040);
    do {
        v1142 = (__int64)(v1142 + (__int64)(-280));
        if ((__int64)*(__int64*)((char*)(v1142)) != v1010) {
            *(__int64*)((char*)(v1142)) = (__int64)(v1010);
        }
        v1111 = (unsigned int)(v1111 - (unsigned int)1);
    } while ((int)(v1111) >= (int)0);
    }
    *(__int64*)((char*)(a0)) = (__int64)DAT_142c4fc68;
    *(__int64*)((char*)(a0) + 96) = (__int64)DAT_142c4fd20;
    BSModelDB_QueuedHandles_dtor(a0);
}
}   // namespace f4m_1400e0fd0

// @f4 0x1400e1150
// QueuedReference::UseDistant3D   modelloader.cpp:534
namespace f4m_1400e1150 {
struct FadeNode;

struct ClonedObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual FadeNode* AsFadeNode();

    uint64_t GetFlags() const
    {
        return *reinterpret_cast<const uint64_t*>(
            reinterpret_cast<const uint8_t*>(this) + 0x108);
    }
};

struct Node
{
    virtual void Slot0();
    virtual void DeleteThis();

    long refCount;
};

struct HandleObject
{
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long refCount;
};

struct Reference
{
    TESForm* GetBaseObject() const
    {
        return reinterpret_cast<TESForm* const*>(
            reinterpret_cast<const uint8_t*>(this) + 0xe0)[0];
    }

    HandleObject* GetHandleObject()
    {
        return reinterpret_cast<HandleObject*>(
            reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct Handle
{
    uint32_t value;

    Handle(const Handle& other) : value((&other.value)[0]) {}
};

struct ReferencePointer
{
    Reference* pObject;

    ReferencePointer() : pObject(0) {}
};

struct NodePointer
{
    Node* pObject;

    NodePointer() : pObject(0) {}
};

struct QueuedReference
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot15();
    virtual void Slot14();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot21();
    virtual void Slot20();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void SetCloned3D(ClonedObject* object);
    virtual void QueuedReference_UseDistant3D();
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*, ReferencePointer&);
void TESModel_GetDistantModelName(char*, TESForm*);
bool BSModelDB_FindModel(const char*, NodePointer&);
ClonedObject* NiObject_Clone(Node*);
void BSFadeNode_SetLODMultType(FadeNode*, int);

void QueuedReference::QueuedReference_UseDistant3D()
{
    const Handle& hRef = *reinterpret_cast<const Handle*>(
        reinterpret_cast<const uint8_t*>(this) + 0x308);
    Handle handle(hRef);
    ReferencePointer spref;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle.value, spref);

    Reference* ref = spref.pObject;
    if ((&ref)[0] != 0)
    {
        NodePointer spnode;
        {
          char pdistantFile[260];
          TESModel_GetDistantModelName(pdistantFile, ref->GetBaseObject());

          if (BSModelDB_FindModel(pdistantFile, spnode) && (&spnode.pObject)[0] != 0)
          {
              ClonedObject* clone = NiObject_Clone((&spnode.pObject)[0]);
              if (static_cast<uint8_t>(clone->GetFlags() >> 14) & 1)
              {
                  FadeNode* fade = clone->AsFadeNode();
                  if (fade != 0)
                      BSFadeNode_SetLODMultType(fade, 6);
              }
              SetCloned3D(clone);
          }
        }

        Node* node = (&spnode.pObject)[0];
        if (node != 0)
        {
            long count = _InterlockedDecrement(&node->refCount);
            if (!count)
                node->DeleteThis();
            ref = spref.pObject;
        }

        HandleObject* object = ref->GetHandleObject();
        long count = _InterlockedDecrement(&object->refCount);
        if ((count & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_1400e1150

// @f4 0x1400e14e0
// QueuedReference::Process   modelloader.cpp:753
namespace f4m_1400e14e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
};


void QueuedReference_Process(Object* apArg1)
{
    apArg1->vf27();
}
}   // namespace f4m_1400e14e0

// @f4 0x1400e14f0
// QueuedReference::FinishAttach   modelloader.cpp:860
namespace f4m_1400e14f0 {
// Does nothing (an empty override or callback).
void QueuedReference_FinishAttach()
{
}
}   // namespace f4m_1400e14f0

// @f4 0x1400e1f90
// QueuedReference::DoOnCanceled   modelloader.cpp:662
namespace f4m_1400e1f90 {
struct QueuedReference;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct QueuedReference
{
    uint8_t pad0[0x308];
    int m308;
    uint8_t pad30c[0x4];
    Object3* m310;
    Object2* m318;
};

struct Object2
{
    uint8_t pad0[0x34];
    int m34;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void* vf136(int, unsigned char);
};

struct Object5
{
    uint8_t pad0[0xb8];
    void* mb8;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern void* DAT_1458cee90;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ModelLoader_RemoveReferenceFromMap(void*, void*);
void* TESObjectCELL_DecQueuedRefCount(void*);
void* TESObjectCELL_DecCriticalQueuedRefCount(void*);
void* TESObjectCELL_DecQueuedDistantRefCount(void*, void*);
unsigned char TESObjectREFR_GetVisibleDistant(void*);
unsigned char TESObjectREFR_Is3DCritical(void*);
void* TESObjectREFR_Set3DVerySimple(void*, void*);

void QueuedReference_DoOnCanceled(QueuedReference* apThis)
{
    void* tmp;
    int tmp2;
    int tmp3;
    if (apThis->m318 != 0)
    {
        apThis->m318->m34 = 6;
    }
    tmp2 = apThis->m308;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
    Object6* value16 = (Object6*)tmp;
    if (tmp != 0)
    {
        Object5* value10 = (Object5*)tmp;
        if (apThis->m310 != 0)
        {
            void* value4 = tmp;
            TESObjectREFR_Set3DVerySimple(tmp, apThis->m310);
            Object4* value8 = (Object4*)value4;
            if (apThis->m310 != 0)
            {
                Object3* value6 = apThis->m310;
                apThis->m310 = 0;
                if (_InterlockedDecrement((long*)&value6->m8) == 0)
                {
                    value6->vf1();
                }
                value8 = (Object4*)tmp;
            }
            value8->vf136(0, 1);
            value10 = (Object5*)value8;
        }
        if (value10->mb8 != 0)
        {
            TESObjectCELL_DecQueuedRefCount(value10->mb8);
            unsigned char result6 = TESObjectREFR_Is3DCritical(value10);
            if (result6 != 0)
            {
                TESObjectCELL_DecCriticalQueuedRefCount(value10->mb8);
            }
            unsigned char result8 = TESObjectREFR_GetVisibleDistant(value10);
            if (result8 != 0)
            {
                TESObjectCELL_DecQueuedDistantRefCount(value10->mb8, value10);
            }
        }
        value16 = (Object6*)value10;
    }
    tmp3 = apThis->m308;
    ModelLoader_RemoveReferenceFromMap(DAT_1458cee90, &tmp3);
    if (value16 != 0)
    {
        Object7* sub = (Object7*)&value16->m20;
        int value21 = -1;
        value21 = _InterlockedExchangeAdd((long*)&sub->m8, value21) - 1;
        if ((value21 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1400e1f90

// @f4 0x1400e25a0
// QueuedReference::DoAttach   modelloader.cpp:758
namespace f4m_1400e25a0 {
extern "C" void QueuedReference_DoAttach3D(void* self);
// src: PC_PDB_2019 0x1400e25a0
void QueuedReference_DoAttach(void* self) { QueuedReference_DoAttach3D(self); }
}   // namespace f4m_1400e25a0

// @f4 0x1400e25b0
// QueuedReference::DoOnCollectionFinished   modelloader.cpp:609
namespace f4m_1400e25b0 {
class NiAVObject;
class ExtraDataList;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *pExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
      previous.Release();
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : value(other.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x14000ac90
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

class BGSMaterialSwap;
class BGSModelMaterialSwap;
struct MaterialSwapArray {
  void *allocation;
  unsigned capacity;
  unsigned reserved;
  unsigned size;
};
class TBO_InstanceData {
public:
  struct Methods {
    void *instanceOperations[10];
    MaterialSwapArray *(*GetMaterialSwaps)(TBO_InstanceData *);
  } *methods;
  MaterialSwapArray *GetMaterialSwaps() {
    return methods->GetMaterialSwaps(this);
  }
};
class ExtraDataList {
public:
  bool HasExtra(unsigned char) const;
  TBO_InstanceData *GetInstanceData() const throw();
  BGSMaterialSwap *GetMaterialSwap() const throw();
};
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskData[7];
  unsigned char priority;
  char schedulerData[0x20];
  long referenceCount;
  unsigned state;
  char fileData[0x88 - 0x38];
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
class QueuedHandlesWithCallback : public QueuedHandles {
public:
  char textureRequests[0xd0 - sizeof(QueuedHandles)];
  void *callbackData;
  void (*callback)(void *);
};
} // namespace BSTextureDB
template <class T> class BSAutoQueuedResourceCollection {
public:
  T *handles;
  QueuedFile *parent;
  unsigned priority;
  BSAutoQueuedResourceCollection(QueuedFile *task, unsigned p)
      : handles(0), parent(task), priority(p) {}
  virtual ~BSAutoQueuedResourceCollection() throw() {
    if (handles) {
      handles->QueueMe();
      T *collection = handles;
      if (collection) {
        long count = _InterlockedDecrement(&collection->referenceCount);
        if (!count)
          delete collection;
      }
    }
  }
};
typedef BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>
    SwapCollection;
extern BSTextureDB::QueuedHandlesWithCallback *const &
BSAutoQueuedResourceCollection_op_arrow(SwapCollection *) throw();
extern BSTextureDB::QueuedHandlesWithCallback &
BSAutoQueuedResourceCollection_op_times(SwapCollection *) throw();
class BGSModelMaterialSwap {
public:
  static void SwapMaterials(NiAVObject *, const BGSModelMaterialSwap *,
                            const BGSMaterialSwap *, const TBO_InstanceData *,
                            BSTextureDB::QueuedHandles *) throw();
};
struct ModelResource {
  char resourceKey[12];
  volatile unsigned state;
  char resourceData[16];
  NiAVObject *object;
  bool IsLoaded() const {
    unsigned stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
class QueuedModel : public QueuedFile {
public:
  struct ModelEntry {
    ModelResource *model;
    char requestData[16];
  };
  unsigned capacity;
  union {
    ModelEntry *entries;
    ModelEntry localEntries[2];
  };
  unsigned count;
  char modelSettings[12];
  unsigned uiBaseModelIndex;
  ModelEntry *GetModels() {
    return capacity & 0x80000000 ? localEntries : entries;
  }
};
class QueuedReference : public QueuedModel {
  char ProjectToLoadA[560];
  RefHandle hRef;
  NiAVObject *spCloned3D;
  QueuedFile *spAttachDistant3DTask;
  long WaitCount;
  bool bQueuedAnimations;
  bool bQueuedSwapTextures;
  bool PopulateProjectToLoadArray(const TESObjectREFR &, const NiAVObject *);
  bool NeedsToBeQueued() const;
  void QueueAnimationData(const NiPointer<TESObjectREFR> &, bool);
  static void DoTaskFinishedWork(void *);
  virtual void DoOnCollectionFinished();
};

// src: PC_PDB_2019 0x1400e25b0
void QueuedReference::DoOnCollectionFinished() {
  if (state == 6)
    return;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(RefHandle(hRef), spref);
  TESObjectREFR *held = spref;
  if (held) {
    if (uiBaseModelIndex != ~0u) {
      ModelEntry &entry = GetModels()[uiBaseModelIndex];
      if (entry.model) {
        if (entry.model->IsLoaded()) {
          NiAVObject *model = entry.model->object;
          held = spref;
          if (PopulateProjectToLoadArray(*held, model) && NeedsToBeQueued())
            QueueAnimationData(spref, true);
          if (!bQueuedSwapTextures) {
            TBO_InstanceData *instance;
            if (held->pExtraList->HasExtra(0xb9) ||
                ((instance = held->pExtraList->GetInstanceData()) &&
                 instance->GetMaterialSwaps() &&
                 instance->GetMaterialSwaps()->size)) {
              SwapCollection queuedswap(this, priority);
              BSTextureDB::QueuedHandlesWithCallback *task =
                  BSAutoQueuedResourceCollection_op_arrow(&queuedswap);
              task->callbackData = this;
              task->callback = DoTaskFinishedWork;
              const TBO_InstanceData *data =
                  held->pExtraList->GetInstanceData();
              ExtraDataList *extras = held->pExtraList;
              NiAVObject *object = entry.model->object;
              BGSModelMaterialSwap::SwapMaterials(
                  object, 0, extras->GetMaterialSwap(), data,
                  &BSAutoQueuedResourceCollection_op_times(&queuedswap));
              bQueuedSwapTextures = true;
              _InterlockedIncrement(&WaitCount);
            } else
              goto finished;
          } else
            goto finished;
        }
        held = spref;
      }
    }
  finished:
    DoTaskFinishedWork(this);
    held->Release();
  }
}
}   // namespace f4m_1400e25b0

// @f4 0x1400e29e0
// QueuedReference::NeedsToBeQueued   modelloader.cpp:945
namespace f4m_1400e29e0 {
// src: reasoned name
bool HasNonemptyStringWhenEnabled(const void* object)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(object);
    if (bytes[0x324] == 0) {
        uint16_t storedLength = *reinterpret_cast<const uint16_t*>(bytes + 0x1e8);
        uint32_t length;
        if (storedLength == 0xffff) {
            const char* text = *reinterpret_cast<const char* const*>(bytes + 0x1e0);
            length = static_cast<uint32_t>(strlen(text));
        } else {
            length = storedLength;
        }
        if (length != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1400e29e0

// @f4 0x1400e3270
// QueuedAnimationObject::QueuedAnimationObject   modelloader.cpp:1397
namespace f4m_1400e3270 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x70];
	unsigned __int64 ud8;
};

extern void* DAT_142c54b78[];
extern void* DAT_142c54c40[];
void QueuedModel_ctor(Object*, unsigned int);

Object* QueuedAnimationObject_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	QueuedModel_ctor(apThis, (unsigned int)auiArg2);
	apThis->ud8 = auiArg1;
	apThis->pVtable = DAT_142c54b78;
	apThis->pVtable60 = DAT_142c54c40;
	return apThis;
}
}   // namespace f4m_1400e3270

// @f4 0x1400e32c0
// QueuedAnimationObject::GetDescription   modelloader.cpp:1431
namespace f4m_1400e32c0 {
class QueuedAnimationResource {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual const char* Name() const;
};

struct QueuedAnimationObject {
    char reserved[0xD8];
    QueuedAnimationResource* resource;
};

extern const char DAT_142c551e8[];
int BSsprintf(char* buffer, size_t capacity, const char* format, ...);

bool QueuedAnimationObject_GetDescription(QueuedAnimationObject* animation, char* buffer, unsigned int capacity) {
    const char* name = animation->resource->Name();
    BSsprintf(buffer, capacity, DAT_142c551e8, name);
    return true;
}
}   // namespace f4m_1400e32c0

// @f4 0x1400e3310
// QueuedAnimationObject::QueueModels   modelloader.cpp:1402
namespace f4m_1400e3310 {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

struct Query_1400e3310
{
    char pad[0x30];
    void* handler;
};

struct Source_1400e3310
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual Query_1400e3310* GetQuery();    // 0x48
};

struct Params_1400e3310
{
    uint32_t zeroLo;
    uint32_t zeroHi;
    uint8_t f0 : 1;
    uint8_t f1 : 1;
    uint8_t f2 : 1;
    uint8_t f3 : 1;
    uint8_t f4 : 1;
    uint8_t f5 : 1;
};

struct Queued_1400e3310
{
    char pad[0xc0];
    uint32_t count;
    char padc4[0xc];
    uint32_t last;
    char padd4[4];
    Source_1400e3310* source;

    void QueuedAnimationObject_QueueModels();
};

void TESModel_QueueChildData(Source_1400e3310* source, Queued_1400e3310* self, uint32_t tls);
void TESModelDB_TESQueuedHandles_AddRequest(Queued_1400e3310* self, Source_1400e3310* source, Params_1400e3310* params);

void Queued_1400e3310::QueuedAnimationObject_QueueModels()
{
    TESModel_QueueChildData(source, this, ModelLoader_uiTextureLoadLevel);
    Params_1400e3310 params;
    params.zeroLo = params.zeroHi = 0;
    params.f0 = 1;
    params.f1 = 0;
    params.f2 = 1;
    params.f3 = 1;
    params.f4 = 0;
    params.f5 = 1;
    Query_1400e3310* query = source->GetQuery();
    if (query && query->handler)
        params.f5 = 0;
    uint32_t saved = count;
    TESModelDB_TESQueuedHandles_AddRequest(this, source, &params);
    if (saved < count)
        last = saved;
}
}   // namespace f4m_1400e3310

// @f4 0x1400e33c0
// QueuedAnimationObject::DoOnCollectionFinished   modelloader.cpp:1416
namespace f4m_1400e33c0 {
extern void* pIOManager;
extern void IOManager_AddPostProcessTask(void* manager, void* task);
// src: RTTI for QueuedAnimationObject, reasoned dispatch of a task without a dependency.
void DispatchUnlinkedAnimationTask(void* task)
{
    const uint8_t* data = static_cast<const uint8_t*>(task);
    if (!*reinterpret_cast<void* const*>(data + 0x48) &&
        *reinterpret_cast<const uint32_t*>(data + 0x34) != 6) {
        IOManager_AddPostProcessTask(pIOManager, task);
    }
}
}   // namespace f4m_1400e33c0

// @f4 0x1400e33f0
// QueuedAnimationObject::DoAttach   modelloader.cpp:1424
namespace f4m_1400e33f0 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueAttachAnimationObject(void*, void*);

void QueuedAnimationObject_DoAttach(void* apArg1)
{
    TaskQueueInterface_QueueAttachAnimationObject(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace f4m_1400e33f0

// @f4 0x1400e3410
// BackgroundProcessThread::BackgroundProcessThread   modelloader.cpp:1504
namespace f4m_1400e3410 {
// src: PC_PDB_2019 0x1400e3410
// BackgroundProcessThread::BackgroundProcessThread

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes,
                                                              int bManualReset,
                                                              int bInitialState,
                                                              const char* lpName);
extern __declspec(thread) volatile int etMemContextS;

class BSTaskThread
{
public:
    BSTaskThread();
    virtual void FUN_1424e8b00();
};

namespace IOManager
{
    class ProcessQueue
    {
    public:
        ProcessQueue();

        unsigned char m_pad[0x1280];
    };
}

class BackgroundProcessThread : public BSTaskThread
{
public:
    BackgroundProcessThread();
    virtual void BSTArray_ctor();

    unsigned char m_pad08[0xF8];      // +0x0008
    IOManager::ProcessQueue m_kQueue; // +0x0100
    void* m_hEvent;                   // +0x1380
    unsigned int m_uiState;           // +0x1388
};

BackgroundProcessThread::BackgroundProcessThread()
    : BSTaskThread()
    , m_kQueue()
{
    m_hEvent = CreateEventA(0, 0, 1, 0);
    m_uiState = 0;

    etMemContextS = etMemContextS;
}
}   // namespace f4m_1400e3410

// @f4 0x1400e3490
// BackgroundProcessThread::~BackgroundProcessThread   modelloader.cpp:1512
namespace f4m_1400e3490 {
extern void* DAT_142c54c60;
extern "C" __declspec(thread) volatile int etMemContextS;
extern "C" void (*imp_CloseHandle)(void*);

extern "C" void BSTaskThread_SignalTask();
extern "C" void BSTaskThread_dtor(void* p);
extern "C" void BSThread_Close(void* p);
extern "C" void IOManager_ProcessQueue_dtor(void* queue);

class BackgroundProcessThread
{
public:
    virtual ~BackgroundProcessThread();

private:
    uint8_t pad08[0x88];
    bool field90;
    uint8_t pad91[0x36f];
    void* field400;
    uint8_t pad408[0xf78];
    void* field1380;
};

// src: PC_PDB_2019 0x1400e3490
BackgroundProcessThread::~BackgroundProcessThread()
{
    *(void**)this = &DAT_142c54c60;
    field90 = true;
    BSTaskThread_SignalTask();
    BSThread_Close(this);
    etMemContextS = etMemContextS;
    imp_CloseHandle(field1380);
    IOManager_ProcessQueue_dtor((uint8_t*)this + 0x100);
    BSTaskThread_dtor(this);
}
}   // namespace f4m_1400e3490

// @f4 0x1400e3710
// BackgroundProcessThread::Pause   modelloader.cpp:1531
namespace f4m_1400e3710 {
struct Widget
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
};

extern int (*imp_GetCurrentThreadId)();
extern void (*imp_WaitForSingleObjectEx)(void* target, int index, int value);

void BSTaskThread_SignalTask(void* self);

void BackgroundProcessThread_Pause(Widget* self)
{
    int saved = self->unk40;
    if (saved != imp_GetCurrentThreadId())
    {
        BSTaskThread_SignalTask(self);
        imp_WaitForSingleObjectEx(*(void**)((char*)self + 0x1380), -1, 0);
    }
}
}   // namespace f4m_1400e3710

// @f4 0x1400e3760
// BackgroundProcessThread::Resume   modelloader.cpp:1539
namespace f4m_1400e3760 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void BSTaskThread_SignalTask(void* object);
}

// src: reasoned name from the owning thread check and event signal.
void SignalEventFromOtherThread(void* object)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(object);
    const uint32_t owningThread = *reinterpret_cast<const uint32_t*>(bytes + 0x40);
    if (owningThread != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(object);
        SetEvent(*reinterpret_cast<void* const*>(bytes + 0x1380));
    }
}
}   // namespace f4m_1400e3760

// @f4 0x1400e37a0
// BackgroundProcessThread::AddTask   modelloader.cpp:1634
namespace f4m_1400e37a0 {
// BackgroundProcessThread_AddTask: runs IOManager_ProcessQueue_Push on its part at +0x100, then BSTaskThread_SignalTask on itself.
// src: reasoned (name unknown)
struct Inner_1400e37a0 {
    uint64_t unk00;  // 00

    void IOManager_ProcessQueue_Push();
};

struct Object_1400e37a0 {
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_1400e37a0 part;  // 100

    void BSTaskThread_SignalTask();
    void BackgroundProcessThread_AddTask();
};

void Object_1400e37a0::BackgroundProcessThread_AddTask()
{
    part.IOManager_ProcessQueue_Push();
    BSTaskThread_SignalTask();
}
}   // namespace f4m_1400e37a0

// @f4 0x1400e3810
// BackgroundProcessThread::TestPause   modelloader.cpp:1527
namespace f4m_1400e3810 {
// src: reasoned — polls the object's wait handle without blocking.
bool TryWaitForObjectHandle(const void* object)
{
    HANDLE handle = *reinterpret_cast<HANDLE const*>(static_cast<const uint8_t*>(object) + 0x1380);
    return WaitForSingleObject(handle, 0) == WAIT_OBJECT_0;
}
}   // namespace f4m_1400e3810

// @f4 0x1400e3a00
// ModelLoader::~ModelLoader   modelloader.cpp:1771
namespace f4m_1400e3a00 {
class ModelLoader;
class NiBinaryStream;
namespace BSModelDB { void OutputCache(NiBinaryStream *, unsigned int); }
void ModelLoader_dtor(uint8_t *self);
class ModelLoader {
public:
    void Shutdown();
};

extern uint64_t DAT_1458cee90;
extern int DAT_1458d07b0;
extern __declspec(thread) uint32_t etMemContextS;

void BSTScatterTableBase_dtor(uint8_t *);

void IOManager_ProcessQueue_dtor(uint8_t *);

void ModelLoader_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint64_t *v2;

    w_v1.v = etMemContextS;
    etMemContextS = 0x56;
    BSModelDB::OutputCache((NiBinaryStream *)((uint8_t *)0x0), 2);
    if (DAT_1458d07b0 == 0) {
        ((ModelLoader *)(self))->Shutdown();
    }
    v2 = *(uint64_t **)(self + 0x1300);
    if (v2 != (uint64_t *)0x0) {
        (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
    }
    etMemContextS = w_v1.v;
    IOManager_ProcessQueue_dtor((uint8_t *)(self + 0x80));
    BSTScatterTableBase_dtor ((uint8_t *)(self + 0x40));
    BSTScatterTableBase_dtor ((uint8_t *)(self + 0x10));
    DAT_1458cee90 = 0;
    return;
}
}   // namespace f4m_1400e3a00

// @f4 0x1400e3ab0
// ModelLoader::BoundObjectInfo::BoundObjectInfo   modelloader.cpp:2612
namespace f4m_1400e3ab0 {
// The object reached through the extra field.
struct Sub
{
    unsigned char pad10[0x10];
    uint32_t flags;           // 0x10
    unsigned char pad14[6];
    uint8_t type;             // 0x1a
};

// The second input.
struct B
{
    unsigned char padE0[0xe0];
    Sub* extra;               // 0xe0
};

// The first input.
struct A;

// The result.
struct Result
{
    void* field0;             // 0x00
    int32_t field8;           // 0x08
};

static __forceinline bool TestFlag(Sub* sub)
{
    uint8_t bit = (uint8_t)(sub->flags >> 6);
    return (bit & 1) != 0;
}

extern "C" void* GetModelForBoundObject_f(A* a, B* b, uint8_t c);
extern "C" bool TESObjectREFR_GetVisibleDistant(B* b);
extern "C" bool TESObjectREFR_IsMarker(B* b);
extern "C" int32_t TES_GetLODMult(A* a);

// Classifies the inputs and stores the result.
extern "C" Result* ModelLoader_BoundObjectInfo_ctor(Result* out, A* a, B* b, uint8_t c)
{
    out->field0 = GetModelForBoundObject_f(a, b, c);

    if (b != 0 &&
        (TESObjectREFR_GetVisibleDistant(b) || TESObjectREFR_IsMarker(b) ||
         (b->extra != 0 && b->extra->type == 0x1b && TestFlag(b->extra))))
    {
        out->field8 = 6;
    }
    else
    {
        out->field8 = TES_GetLODMult(a);
    }

    return out;
}
}   // namespace f4m_1400e3ab0

// @f4 0x1400e3b60
// ModelLoader::OutputModelMapContents   modelloader.cpp:1795
namespace f4m_1400e3b60 {
void BSModelDB_OutputCache(void*, int, int);

void ModelLoader_OutputModelMapContents(void* apArg1, void* apArg2, int apArg3)
{
    BSModelDB_OutputCache(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1400e3b60

// @f4 0x1400e41f0
// ModelLoader::CancelReference   modelloader.cpp:1973
namespace f4m_1400e41f0 {
extern "C" {
void* TESObjectREFR_GetHandle(void* source, uint64_t* result);
void ModelLoader_CancelReferenceHelper(void* self, void* source, void* item, uint32_t flags);
}

// src: reasoned name
void ProcessFirstItem(void* self, void* source)
{
    if (source) {
        if (*reinterpret_cast<const uint32_t*>(
                static_cast<const uint8_t*>(source) + 0x28) > 0u) {
            uint64_t result;
            void* item = TESObjectREFR_GetHandle(source, &result);
            ModelLoader_CancelReferenceHelper(self, source, item, 0);
        }
    }
}
}   // namespace f4m_1400e41f0

// @f4 0x1400e4680
// ModelLoader::IsReferenceQueued   modelloader.cpp:2077
namespace f4m_1400e4680 {
struct Record_1400e4680
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned short field108;
    unsigned char state;
};

// src: reasoned - tests whether the record's state byte equals one.
bool IsStateByteOne(const void*, const Record_1400e4680* record)
{
    return record->state == 1;
}
}   // namespace f4m_1400e4680

// @f4 0x1400e46a0
// ModelLoader::UpdateQueuedReferencePriorities   modelloader.cpp:2173
namespace f4m_1400e46a0 {
// addr: 0x1400e46a0
// src: public symbols PC_PDB_2019 0x1400e46a0 ModelLoader::UpdateQueuedReferencePriorities

class TESObjectCELL;

class BSReadWriteLock_1400e46a0
{
public:
    unsigned int m_owningThread;   // 0x00
    unsigned int m_count;          // 0x04
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock_1400e46a0* a1);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock_1400e46a0* a1);

class BSAutoReadLock_1400e46a0
{
public:
    BSAutoReadLock_1400e46a0(BSReadWriteLock_1400e46a0& arLock) : m_lock(&arLock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock_1400e46a0() { if (m_lock) BSReadWriteLock_UnlockRead(m_lock); }
    BSReadWriteLock_1400e46a0* m_lock;
};

struct PriorityUpdater_1400e46a0
{
    PriorityUpdater_1400e46a0(TESObjectCELL* apCell) : apCriticalCell(apCell) {}
    TESObjectCELL* apCriticalCell;   // 0x00
};

struct ScatterTable_1400e46a0
{
    char m_data[0x28];
};

extern "C" void BSTScatterTableBase_ForEachImpl(ScatterTable_1400e46a0* a1, PriorityUpdater_1400e46a0* a2);

struct ReferenceMap_1400e46a0
{
    char pad000[8];
    ScatterTable_1400e46a0 m_table;   // 0x08
    void ForEach(PriorityUpdater_1400e46a0& arFunctor) { BSTScatterTableBase_ForEachImpl(&m_table, &arFunctor); }
};

class ModelLoader_1400e46a0
{
public:
    char pad000[8];
    ReferenceMap_1400e46a0 QueuedReferences;    // 0x08
    char pad038[0x30];
    BSReadWriteLock_1400e46a0 LockReferences;   // 0x68

    void ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell);
};

void ModelLoader_1400e46a0::ModelLoader_UpdateQueuedReferencePriorities(TESObjectCELL* apCriticalCell)
{
    BSAutoReadLock_1400e46a0 locker(LockReferences);
    PriorityUpdater_1400e46a0 updater(apCriticalCell);
    QueuedReferences.ForEach(updater);
}
}   // namespace f4m_1400e46a0

// @f4 0x1400e4700
// ModelLoader::PauseBackgroundProcessing   modelloader.cpp:1644
namespace f4m_1400e4700 {
extern "C" {
__declspec(dllimport) unsigned long GetCurrentThreadId();
__declspec(dllimport) unsigned long WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
void BSTaskThread_SignalTask(void* worker);
}

// src: reasoned name
void SignalAndWaitForWorker(void* self)
{
    unsigned char* worker =
        *reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(self) + 0x1300);
    const uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);

    if (workerThreadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xFFFFFFFFUL, 0);
    }
}
}   // namespace f4m_1400e4700

// @f4 0x1400e4750
// ModelLoader::ResumeBackgroundProcessing   modelloader.cpp:1649
namespace f4m_1400e4750 {
uint64_t BSTaskThread_SignalTask(uint64_t);

uint32_t ModelLoader_ResumeBackgroundProcessing(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1300);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    if (value2 == callResult1) {
        return callResult1;
    }
    BSTaskThread_SignalTask(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1 + 0x1380);
    const uint32_t callResult3 = static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value5)));
    return callResult3;
}
}   // namespace f4m_1400e4750

// @f4 0x1400e47b0
// ModelLoader::UpdateAttachDistant3DQueue   modelloader.cpp:2504
namespace f4m_1400e47b0 {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};

void IOManager_ProcessQueue_Pop(void*, void*);

bool ModelLoader_UpdateAttachDistant3DQueue(ModelLoader* apThis)
{
    void* dummy;
    void** taskSlot = &dummy + 1;
    *taskSlot = 0;
    IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
    if (*taskSlot != 0)
    {
        void* value2 = *taskSlot;
        Object2* cur = (Object2*)value2;
        do
        {
            cur->vf6();
            IOManager_ProcessQueue_Pop(&apThis->m80, taskSlot);
            cur = (Object2*)*taskSlot;
        } while (cur != 0);
    }
    return true;
}
}   // namespace f4m_1400e47b0

// @f4 0x1400e4b20
// ModelLoader::SetTextureLoadLevel   modelloader.cpp:1785
namespace f4m_1400e4b20 {
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;
// src: reasoned — replaces a thread-local state value and returns its previous
// value.
uint32_t ExchangeThreadStateValue(void *context, uint32_t value) {
  (void)context;
  uint32_t previous = ModelLoader_uiTextureLoadLevel;
  ModelLoader_uiTextureLoadLevel = value;
  return previous;
}
}   // namespace f4m_1400e4b20

// @f4 0x1400e4b50
// ModelLoader::DisplayBackgroundLoadDebugText   modelloader.cpp:2196
namespace f4m_1400e4b50 {
// Does nothing (an empty override or callback).
void ModelLoader_DisplayBackgroundLoadDebugText()
{
}
}   // namespace f4m_1400e4b50

// @f4 0x1400e4b60
// ModelLoader::DisplayDebugLoadingText   modelloader.cpp:2244
namespace f4m_1400e4b60 {
// Spin lock: owning thread id, then the recursion count.
struct SpinLock
{
    void BSReadWriteLock_LockForRead();  // lock
    void BSReadWriteLock_UnlockRead();  // unlock

    uint32_t      owningThread;  // 00
    volatile long lockCount;     // 04
};

// Holds a SpinLock for the lifetime of the scope.
struct SpinLockGuard
{
    explicit SpinLockGuard(SpinLock* held) : lock(held) { lock->BSReadWriteLock_LockForRead(); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    SpinLock* lock;
};

// Task counters read for the loading progress line.
struct TaskCounters
{
    uint8_t  unk0000[0x135c];
    volatile uint32_t unk135c;  // 135C: tasks in post processing
    uint8_t  unk1360[0x28];
    volatile uint32_t unk1388;  // 1388
    uint8_t  unk138c[0xa4];
    volatile uint32_t unk1430;  // 1430: tasks queued
};

// The main window (only its handle is used here).
struct MainWindow
{
    void* unk00[6];
    void* handle;  // 30
};

struct ReferenceLoader
{
    void ModelLoader_DisplayDebugLoadingText();

    uint8_t       unk00[0x14];
    uint32_t      unk14;    // 14: references queued
    uint32_t      unk18;    // 18: references finished
    uint8_t       unk1c[0x4c];
    SpinLock      lock;     // 68
    uint8_t       unk70[0x1290];
    TaskCounters* unk1300;  // 1300: background processing counters
};

extern bool            DAT_1461e0940;  // set while the progress title must be left alone
extern TaskCounters*   pIOManager;
extern bool            bjustDisplayedDebugText;  // the window title currently shows loading progress
extern MainWindow*     appMain;
extern const char*     pAppClassName;  // the application's normal window title ("Fallout4")
__declspec(dllimport) int DAT_142c18120(void* window, const char* text);  // sets a window's title text

int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);  // formats into buffer

// Shows how much loading work is outstanding in the main window's title, and restores the normal
// title once everything is done.
void ReferenceLoader::ModelLoader_DisplayDebugLoadingText()
{
    if (DAT_1461e0940) {
        return;
    }

    uint32_t references;
    {
        SpinLockGuard guard(&lock);
        references = unk14 - unk18;
    }

    TaskCounters* counters = unk1300;
    uint32_t background = counters->unk1388 + counters->unk135c;
    uint32_t tasks = pIOManager->unk1430;
    uint32_t postProcessing = pIOManager->unk135c;
    if (tasks == 0 && background == 0 && references == 0 && postProcessing == 0) {
        if (bjustDisplayedDebugText) {
            bjustDisplayedDebugText = false;
            DAT_142c18120(appMain->handle, pAppClassName);
        }
    } else {
        char title[260];
        BSsprintf(title, sizeof(title),
                      "Loading %u references( %u background processing ) and %u tasks( %u post processing )",
                      references, background, tasks, postProcessing);
        bjustDisplayedDebugText = true;
    }
}
}   // namespace f4m_1400e4b60

// @f4 0x1400e4c70
// ModelLoader::Shutdown   modelloader.cpp:2548
namespace f4m_1400e4c70 {
// Win32 imports.  src: reasoned name
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

// The per-thread save worker.  src: reasoned name
struct SaveWorker {
    char pad00[0x40];
    uint32_t threadId;         // +0x40
    char pad44[0x90 - 0x44];
    uint8_t active;            // +0x90
    char pad91[0x1380 - 0x91];
    void* wakeEvent;           // +0x1380
};

// The engine-wide save state.  src: reasoned name
struct SaveState {
    char pad00[0x13e8];
    uint64_t field13e8;        // +0x13e8
    uint64_t field13f0;        // +0x13f0
    uint64_t field13f8;        // +0x13f8
    uint64_t field1400;        // +0x1400
    uint64_t field1408;        // +0x1408
    uint64_t field1410;        // +0x1410
    uint64_t field1418;        // +0x1418
};

// The save context that owns the worker.  src: reasoned name
struct SaveContext {
    char pad00[0x1300];
    SaveWorker* worker;        // +0x1300
};

// src: reasoned name
extern "C" SaveState* pIOManager;
extern "C" uint32_t DAT_1458d07b0;

extern "C" void ModelLoader_CancelAllFiles(SaveContext* self);
extern "C" void BSThread_Close(SaveWorker* worker);
extern "C" void BSTaskThread_SignalTask(SaveWorker* worker);
extern "C" void IOManager_UnregisterAllResourceDB(SaveState* state);

// Wakes the save worker and clears the pending save state.
void ModelLoader_Shutdown(SaveContext* self)
{
    ModelLoader_CancelAllFiles(self);

    self->worker->active = 1;
    SaveWorker* worker = self->worker;
    uint32_t threadId = worker->threadId;
    if (threadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        SetEvent(worker->wakeEvent);
    }

    BSThread_Close(self->worker);

    if (pIOManager != NULL) {
        IOManager_UnregisterAllResourceDB(pIOManager);
        pIOManager->field13f0 = 0;
        pIOManager->field13f8 = 0;
        pIOManager->field1400 = 0;
        pIOManager->field1408 = 0;
        pIOManager->field13e8 = 0;
        pIOManager->field1410 = 0;
        pIOManager->field1418 = 0;
    }

    DAT_1458d07b0 = 1;
}
}   // namespace f4m_1400e4c70

// @f4 0x1400e4d60
// ModelLoader::RemoveReferenceFromMap   modelloader.cpp:2574
namespace f4m_1400e4d60 {
struct ModelLoader;
struct Object2;

struct ModelLoader
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    void* m30; // +0x30
    uint8_t pad38[0x30];
    unsigned char m68; // +0x68
};

struct Object2
{
    int m0; // +0x0
};

extern __declspec(thread) unsigned char ModelLoader_bRemoveReferencesFromMap;
void BSTScatterTableKernel_ConditionalRemoveAt(void*, void*, int, void*, void*);
void BSCRC32_GenerateCRC(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void ModelLoader_RemoveReferenceFromMap(ModelLoader* apThis, Object2* ahRef)
{
    int tmp;
    char tmp2;
    if (ModelLoader_bRemoveReferencesFromMap != 0)
    {
        BSReadWriteLock_LockForWrite(&apThis->m68);
        BSCRC32_GenerateCRC(&tmp, ahRef->m0, 0);
        BSTScatterTableKernel_ConditionalRemoveAt(&apThis->m10, apThis->m30, tmp, ahRef, &tmp2);
        if (&apThis->m68 != 0)
        {
            BSReadWriteLock_UnlockWrite(&apThis->m68);
        }
    }
}
}   // namespace f4m_1400e4d60

// @f4 0x1400e4e00
// ModelLoader::IsProcessing   modelloader.cpp:2588
namespace f4m_1400e4e00 {
struct BSReadWriteLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // BSReadWriteLock::LockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead

// src: modding community (BSReadWriteLock: owning thread id, then the lock count)
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// src: reasoned name. Holds a read lock for its scope.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

// The two queue counters this check reads; the queue type is not identified.
struct WorkQueueCounters {
    int32_t GetQueuedTotal() const { return queuedCount + pendingCount; }

    char unknown[0x135c];
    volatile int32_t pendingCount;    // 135c
    char unknown2[0x1388 - 0x1360];
    volatile int32_t queuedCount;     // 1388
    char unknown3[0x1430 - 0x138c];
    volatile int32_t activeCount;      // 1430
};

extern WorkQueueCounters* pIOManager;

struct WorkOwner {
    bool HasPendingWork();

    char unknown[0x14];
    uint32_t added;                    // 14
    uint32_t finished;                 // 18
    char unknown2[0x68 - 0x1c];
    BSReadWriteLock lock;              // 68
    char unknown3[0x1300 - 0x70];
    WorkQueueCounters* queue;          // 1300
};

// src: reasoned name. True while the owner, its queue or the global queue still has work outstanding.
bool WorkOwner::HasPendingWork()
{
    uint32_t outstanding;
    {
        BSAutoReadLock guard(&lock);
        outstanding = added - finished;
    }
    if (outstanding != 0 || queue->GetQueuedTotal() != 0 || pIOManager->activeCount != 0 || pIOManager->pendingCount != 0)
        return true;
    return false;
}
}   // namespace f4m_1400e4e00

// @f4 0x1400e4ea0
// ModelLoader::GetQueuedReferenceCount   modelloader.cpp:2593
namespace f4m_1400e4ea0 {
struct ReadWriteLock;
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadWriteLock
{
    uint32_t owner;
    uint32_t state;
};

struct ReadLockScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct SlotTable
{
    void* vtable;
    void* slots;
    uint32_t capacity;
    uint32_t slotCount;
    uint32_t freeCount;
    uint32_t firstFree;
    unsigned char tableState[0x48];
    ReadWriteLock lock;

    uint32_t ModelLoader_GetQueuedReferenceCount();
};

uint32_t SlotTable::ModelLoader_GetQueuedReferenceCount()
{
    ReadLockScope scope;
    scope.Enter(&lock);
    uint32_t usedCount = slotCount - freeCount;
    scope.Leave();
    return usedCount;
}
}   // namespace f4m_1400e4ea0

// @f4 0x1400e4ef0
// ModelLoader::GetDelayedQueuedReferenceCount   modelloader.cpp:2601
namespace f4m_1400e4ef0 {
struct BSReadWriteLock_1400e4ef0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1400e4ef0
{
    explicit BSAutoWriteLock_1400e4ef0(BSReadWriteLock_1400e4ef0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_1400e4ef0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_1400e4ef0* lock;
};

struct Owner_1400e4ef0
{
    char pad00[0x44];
    int32_t total;                      // 0x44
    int32_t used;                       // 0x48
    char pad4c[0x68 - 0x4c];
    BSReadWriteLock_1400e4ef0 lock;     // 0x68

    int ModelLoader_GetDelayedQueuedReferenceCount();
};

int Owner_1400e4ef0::ModelLoader_GetDelayedQueuedReferenceCount()
{
    BSAutoWriteLock_1400e4ef0 guard(&lock);
    return total - used;
}
}   // namespace f4m_1400e4ef0

// @f4 0x1400e4f60
// ModelLoader::BuildNIFFileList   modelloader.cpp:2324
namespace f4m_1400e4f60 {
int FileFinder_BuildFileList(const char* path, const char* name, int flag, int zero);

int ModelLoader_BuildNIFFileList(void* unused, const char* name)
{
    char path[260];
    strcpy_s(path, "Data\\Meshes\\");
    strcat_s(path, name);
    char* slash = strrchr(path, '\\');
    if (!slash)
        return 0;
    strcpy_s(slash, path + sizeof(path) - slash, "\\*.NIF");
    return FileFinder_BuildFileList(path, name, 1, 0);
}
}   // namespace f4m_1400e4f60

// @f4 0x1400e51a0
// ModelLoader::IsFileQueuedForCell   modelloader.cpp:2374
namespace f4m_1400e51a0 {
class TESObjectCELL {
public:
    int GetCriticalQueuedRefCount() const;
};

// Noncritical queued reference count.
extern "C" int TESObjectCELL_GetQueuedRefCount(const TESObjectCELL* cell);

class ModelLoader {
public:
    bool IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly);
};

// src: PC_PDB_2019 0x1400e51a0
bool ModelLoader::IsFileQueuedForCell(TESObjectCELL* cell, bool criticalOnly) {
    return cell && (criticalOnly ? cell->GetCriticalQueuedRefCount() > 0 : TESObjectCELL_GetQueuedRefCount(cell) > 0);
}
}   // namespace f4m_1400e51a0

// @f4 0x1400e5630
// ModelLoader::LoadAddonNodes   modelloader.cpp:2450
namespace f4m_1400e5630 {
uint64_t BSXFlags_Find(uint64_t);
uint64_t ModelLoader_LoadAddons(uint64_t, uint64_t);

void ModelLoader_LoadAddonNodes(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            if (!((static_cast<uint8_t>((value261 >> 7)) & 1) != 0)) {
                const uint64_t callResult391 = BSXFlags_Find(arg3);
                if (!(callResult391 == 0)) {
                    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(callResult391 + 0x18);
                    if (!((static_cast<uint8_t>((value491 >> 4)) & 1) == 0)) {
                        ModelLoader_LoadAddons(arg1, arg3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1400e5630

// @f4 0x1400e57f0
// ModelLoader::SetThreadAffinityEnabled   modelloader.cpp:2625
namespace f4m_1400e57f0 {
// Does nothing (an empty override or callback).
void ModelLoader_SetThreadAffinityEnabled()
{
}
}   // namespace f4m_1400e57f0

// @f4 0x1400e5800
// ModelLoader::DebugMessage   modelloader.cpp:2182
namespace f4m_1400e5800 {
extern "C" const char DAT_142c55330[];

// src: reasoned name; formats a message and appends a missing newline.
void FormatMessageWithNewline(void*, const char* format, ...)
{
    char message[0x104];
    va_list args;
    va_start(args, format);
    vsprintf_s(message, sizeof(message), format, args);
    va_end(args);

    if (message[strlen(message) - 1] != '\n')
        strcat_s(message, sizeof(message), DAT_142c55330);
}
}   // namespace f4m_1400e5800

// @f4 0x1400e59e0
// <lambda_ee8d9c8eefc5e03f961d858f139d026d>::operator()   aiprocess.h:1380
namespace f4m_1400e59e0 {
void BSTArray_Add(void* apObject);

int lambda_ee8d9c8e_op_call(void** appObject)
{
	BSTArray_Add(*appObject);
	return 1;
}
}   // namespace f4m_1400e59e0

// @f4 0x1400e5a10
// <lambda_9d6e8a30662b1fe4a6f111715131e12a>::operator()   aiprocess.h:1395
namespace f4m_1400e5a10 {
void BSTArray_Add_2(void* apObject);

int lambda_9d6e8a30_op_call(void** appObject)
{
	BSTArray_Add_2(*appObject);
	return 1;
}
}   // namespace f4m_1400e5a10

// @f4 0x1400e5a30
// QueuedTree::QueuedTree   modelloader.cpp:1033
namespace f4m_1400e5a30 {
extern "C" {
void QueuedReference_ctor(void* self, uint32_t* value);
extern uint8_t DAT_142c54ec8;
extern uint8_t DAT_142c54fb0;
}

// src: QueuedTree vtable identifies the object initialized here.
void* InitializeQueuedTree(void* self, const uint32_t* value)
{
    uint32_t copy = *value;
    QueuedReference_ctor(self, &copy);
    static_cast<const void**>(self)[0] = &DAT_142c54ec8;
    static_cast<const void**>(self)[0x60 / sizeof(void*)] = &DAT_142c54fb0;
    return self;
}
}   // namespace f4m_1400e5a30

// @f4 0x1400e5bd0
// QueuedTree::BackgroundClone   modelloader.cpp:1086
namespace f4m_1400e5bd0 {
extern "C" bool QueuedReference_BackgroundClone(void* self);
// src: PC_PDB_2019 0x1400e5bd0
bool QueuedTree_BackgroundClone(void* self) { return QueuedReference_BackgroundClone(self); }
}   // namespace f4m_1400e5bd0

// @f4 0x1400e5cc0
// QueuedTree::AddTreeToManager   modelloader.cpp:1059
namespace f4m_1400e5cc0 {
// QueuedTree_AddTreeToManager: 97 bytes.
// The virtual call on vtable slot 2 returns a type descriptor; the two static
// descriptors select which handler on the shared manager to dispatch to.

struct TypeDescriptor {
    uint32_t reserved;
};

extern "C" TypeDescriptor BSTreeNode_ms_RTTI;
extern "C" TypeDescriptor BSLeafAnimNode_ms_RTTI;

struct Manager;
extern "C" Manager* DAT_1458d0890;

struct Subject {
    virtual uint32_t unused0();
    virtual uint32_t unused1();
    virtual const TypeDescriptor* GetType() const;
};

extern "C" void BSTreeManager_AddSkinnedTree(Manager* mgr, Subject* subject);
extern "C" void BSTreeManager_AddTree(Manager* mgr, Subject* subject);

struct Dispatcher {
    void QueuedTree_AddTreeToManager(Subject* subject);
};

void Dispatcher::QueuedTree_AddTreeToManager(Subject* subject)
{
    if (!subject)
        return;
    if (subject->GetType() == &BSTreeNode_ms_RTTI)
        return BSTreeManager_AddSkinnedTree(DAT_1458d0890, subject);
    if (subject->GetType() == &BSLeafAnimNode_ms_RTTI)
        BSTreeManager_AddTree(DAT_1458d0890, subject);
}
}   // namespace f4m_1400e5cc0

// @f4 0x1400e5d30
// QueuedActor::QueuedActor   modelloader.cpp:1140
namespace f4m_1400e5d30 {
uint64_t QueuedReference_ctor(uint64_t, uint64_t);

extern unsigned char DAT_142c54fd8[];
extern unsigned char DAT_142c550c0[];

uint64_t QueuedActor_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    QueuedReference_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54fd8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = reinterpret_cast<uintptr_t>(DAT_142c550c0);
    return arg1;
}
}   // namespace f4m_1400e5d30

// @f4 0x1400e5d70
// QueuedActor::DoRequestHandles   modelloader.cpp:1145
namespace f4m_1400e5d70 {
// src: PC_PDB_2019 0x1400e5d70
// QueuedActor::DoRequestHandles

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(0) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    BSHandleRefObject handleRef;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
public:
    bool ChangeProcessLevel(bool& deleted, bool force, bool keepCurrent);
    unsigned int CheckHighDetail();
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& handle);
}

unsigned int GetDesiredDegradeLevel(const NiPoint3& position, float distanceBias);

struct HandleEntry
{
    uint32_t flags;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];
extern Actor* TESObjectREFR_pPlayerRefr;
extern __declspec(thread) int32_t ModelLoader_uiTextureLoadLevel;

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : object(0) {}

    void Release()
    {
        if (object)
            object->handleRef.DecRefCount();
    }

    void Assign(TESObjectREFR* newObject)
    {
        TESObjectREFR* old = object;
        if (old != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->handleRef.refCount);
            object = newObject;
            if (old)
                old->handleRef.DecRefCount();
        }
    }

    TESObjectREFR* object;
};

inline bool ResolveHandle_14000ac90(const unsigned int* handlePointer, SmartPtr_14000ac90& out)
{
    const unsigned int handle = *handlePointer;
    if (handle == 0)
    {
        out.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
    TESObjectREFR* object = entry.object
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.object) - 0x20)
        : 0;
    out.Assign(object);
    if ((entry.flags & 0x3e00000) == age && (entry.flags & 0x4000000) != 0)
        return out.object != 0;
    out.Assign(0);
    return false;
}

struct QueuedActor
{
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void RequestReferenceHandles();

    void QueuedActor_DoRequestHandles();

    uint8_t queuedReferenceState[0x300];
    unsigned int referenceHandle;
};

void QueuedActor::QueuedActor_DoRequestHandles()
{
    SmartPtr_14000ac90 reference;
    unsigned int handle = referenceHandle;
    ResolveHandle_14000ac90(&handle, reference);
    if (reference.object)
    {
        bool deleted = false;
        Actor* actor = reference.object->formType == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor)
        {
            actor->ChangeProcessLevel(deleted, false, false);
            if (deleted)
            {
                DeferredDeleter::Add(reference.object->GetHandle());
            }
            else
            {
                const int32_t savedDegradeLevel = ModelLoader_uiTextureLoadLevel;
                if (actor == TESObjectREFR_pPlayerRefr)
                    ModelLoader_uiTextureLoadLevel = 0;
                else if (!actor->CheckHighDetail())
                    ModelLoader_uiTextureLoadLevel = GetDesiredDegradeLevel(reference.object->position, 0.0f);
                RequestReferenceHandles();
                ModelLoader_uiTextureLoadLevel = savedDegradeLevel;
            }
        }
    }
    reference.Release();
}
}   // namespace f4m_1400e5d70

// @f4 0x1400e5f90
// QueuedCharacter::QueuedCharacter   modelloader.cpp:1239
namespace f4m_1400e5f90 {
template <int32_t A, int32_t B>
class BSUntypedPointerHandle  // src: symbol registry
{
public:
	uint32_t handle;
};

class TESObjectREFR;  // src: RTTI

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle  // src: symbol registry
{
public:
	BSPointerHandle(const BSPointerHandle& a_rhs) : value(a_rhs.value) {}

	Handle value;
};

enum IO_TASK_PRIORITY
{
};

namespace BSResource
{
	class IEntryDB  // src: RTTI
	{
	public:
		class PostFlushNotify  // src: RTTI
		{
		public:
			virtual ~PostFlushNotify();
		};
	};
}

class QueuedFile  // src: RTTI
{
public:
	virtual ~QueuedFile();

	uint8_t unk08[0x58];
};

class QueuedReference :  // src: RTTI
	public QueuedFile,
	public BSResource::IEntryDB::PostFlushNotify
{
public:
	QueuedReference(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedReference();
	virtual void QueueChildren();  // first virtual added by QueuedReference

	uint8_t unk68[0x2C0];
};

struct CharacterLoadPtr
{
	CharacterLoadPtr() : ptr(0) {}

	void* ptr;
};

class QueuedCharacter : public QueuedReference  // src: RTTI
{
public:
	QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority);
	virtual ~QueuedCharacter();

	CharacterLoadPtr unk328;  // 328
};

QueuedCharacter::QueuedCharacter(BSPointerHandle<TESObjectREFR> a_handle, IO_TASK_PRIORITY a_priority) :
	QueuedReference(a_handle, a_priority)
{
}
}   // namespace f4m_1400e5f90

// @f4 0x1400e60e0
// QueuedCharacter::FinishAttach   modelloader.cpp:1343
namespace f4m_1400e60e0 {
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The queued-character update.  src: traced callee
extern "C" void QueuedCharacter_AttachHeadParts(void* self);

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// The queued character.  src: RTTI (QueuedCharacter)
struct QueuedCharacter {
    uint8_t m_pad000[0x40];
    uint32_t m_uField40;    // +0x40
    uint8_t m_pad044[0x2cc];
    void* m_pField310;      // +0x310
};

// Runs the update under the character's thread-local state.  src: reasoned name
void QueuedCharacter_FinishAttach(QueuedCharacter* self)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = self->m_uField40;

    if (!self->m_pField310)
        QueuedCharacter_AttachHeadParts(self);

    etMemContextS = state.m_uSaved;
}
}   // namespace f4m_1400e60e0

// @f4 0x1400e6130
// QueuedCharacter::AttachHeadParts   modelloader.cpp:1356
namespace f4m_1400e6130 {
typedef volatile long interlocked_long;

class NiAVObject;
class TESObjectREFR;
extern BSFixedString FixedStrings_strRaceHeadSkinned;

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : ptr(nullptr) {}
    TESObjectREFR* ptr;
};
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct RefCounted {
    void** vtable;
    uint32_t count;
};

struct REFRVTable {
    unsigned char pad[0x458];
    NiAVObject* (*get3d)(TESObjectREFR*, int);
    NiAVObject* (*getFaceRoot)(TESObjectREFR*);
};

class TESObjectREFR {
public:
    bool GetEditorDead() const;

    void** vtable;
    unsigned char pad1[0x12];
    unsigned char formType;
    unsigned char pad2[5];
    RefCounted refCounted;
};

class NiAVObject {
public:
    void* vtable;
    unsigned char pad[0x168];
    BSFaceGenAnimationData* faceGenData;
};

class BSFaceGenPendingHeadData {
public:
    void Attach(TESObjectREFR* refr);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool a, bool b);
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag { kFaceFlag = 0x1c, kDetailFlag = 0x36 };
    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool on, bool recurse, EShaderPropertyFlag other);
};

class QueuedCharacter {
public:
    void AttachHeadParts();

    unsigned char pad1[0x308];
    uint32_t handle;
    unsigned char pad2[0x1c];
    BSFaceGenPendingHeadData* spQueuedHead;
};

// src: PC_PDB_2019 0x1400e6130
void QueuedCharacter::AttachHeadParts()
{
    uint32_t handleValue = handle;
    SmartPtr_14000ac90 spref;
    ResolveHandle_14000ac90(&handleValue, spref);

    TESObjectREFR* refr = spref.ptr;
    if (!refr)
        return;

    if (spQueuedHead) {
        spQueuedHead->Attach(refr);

        if (refr->GetEditorDead()) {
            REFRVTable* vt = *reinterpret_cast<REFRVTable**>(refr);
            NiAVObject* faceRoot = vt->getFaceRoot(refr);
            NiAVObject* faceNode = BSUtilities::GetObjectByName(faceRoot, FixedStrings_strRaceHeadSkinned, true, true);
            if (faceNode) {
                BSFaceGenAnimationData* animation = faceNode->faceGenData;
                if (animation)
                    animation->SetDead(true, true);
            }
        }
    }

    TESObjectREFR* npc = (refr->formType == 0x41) ? refr : nullptr;
    if (npc && !npc->GetEditorDead()) {
        REFRVTable* vt = *reinterpret_cast<REFRVTable**>(npc);
        NiAVObject* propNode = vt->get3d(npc, 0);
        BSShaderProperty::SetFlagRecurse(propNode, BSShaderProperty::kFaceFlag, true, false, BSShaderProperty::kDetailFlag);
    }

    RefCounted* ref = &refr->refCounted;
    long previous = _InterlockedExchangeAdd(reinterpret_cast<interlocked_long*>(&ref->count), -1);
    if (((previous - 1) & 0x3ff) == 0) {
        void** vt = *reinterpret_cast<void***>(ref);
        reinterpret_cast<void (*)(RefCounted*)>(vt[1])(ref);
    }
}
}   // namespace f4m_1400e6130

// @f4 0x1400e64e0
// `anonymous namespace'::CreateBipedAnim   modelloader.cpp:1248
namespace f4m_1400e64e0 {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};

struct BSTSmartPointerIntrusiveRefCount {};
class TESObjectREFR;
class BipedAnim {
public:
    BipedAnim(TESObjectREFR* apRef, bool b) throw();
    ~BipedAnim() throw();
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void* p) {
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
    volatile long refCount;
    char pad[0x1e58 - 4];
};

template<class T, class R>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* p);
    T* pPtr;
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void SetBiped(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& sp);
};

namespace {
// src: PC_PDB_2019 0x1400e64e0
void CreateBipedAnim(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBipedAnim, TESObjectREFR* apRef)
{
    MemoryContextScope scope(0x65);
    BipedAnim* p = 0;
    BipedAnim* old = aspBipedAnim.pPtr;
    if (old) {
        aspBipedAnim.pPtr = 0;
        if (!_InterlockedDecrement(&old->refCount)) {
            old->~BipedAnim();
            BipedAnim::operator delete(old);
        }
    }
    if (apRef) {
        p = new BipedAnim(apRef, false);
        aspBipedAnim = p;
        apRef->SetBiped(aspBipedAnim);
    }
    scope.Restore();
}
}
}   // namespace f4m_1400e64e0

// @f4 0x1400e6600
// QueuedPlayer::QueuedPlayer   modelloader.cpp:1455
namespace f4m_1400e6600 {
// Base constructor.  src: reasoned name
extern "C" void QueuedReference_ctor(void* self, int* value, int arg);

extern "C" uint32_t hPlayer;
// QueuedPlayer vtables.  src: RTTI
extern "C" char DAT_142c55218[];
extern "C" char DAT_142c55300[];

// Queued player object.  src: RTTI
struct QueuedPlayer {
    void** vtable;      // +0
    char pad008[0x58];
    void* field60;      // +0x60
    char pad068[0x2c0];
    uint64_t field328;  // +0x328
    uint64_t field330;  // +0x330
};

// Constructs the queued player.  src: reasoned name
QueuedPlayer* QueuedPlayer_ctor(QueuedPlayer* self, int arg)
{
    int value = hPlayer;
    QueuedReference_ctor(self, &value, arg);

    self->field328 = 0;
    void**& vt = self->vtable;
    void*& v2 = self->field60;
    vt = (void**)DAT_142c55218;
    v2 = DAT_142c55300;
    self->field330 = 0;
    return self;
}
}   // namespace f4m_1400e6600

// @f4 0x1400e6660
// QueuedPlayer::QueueModels   modelloader.cpp:1460
namespace f4m_1400e6660 {
struct ModelRequest;
struct ModelPointer;
struct ResourceScope
{
    bool permitLoading;
    bool permitMutation;
};

struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

struct ModelLoadOptions
{
    uint64_t mode;
    uint8_t loadGeometry : 1;
    uint8_t shareGeometry : 1;
    uint8_t loadTextures : 1;
    uint8_t loadMaterials : 1;
    uint8_t loadAnimation : 1;
    uint8_t loadCollision : 1;

    ModelLoadOptions()
        : mode(3), loadGeometry(1), shareGeometry(0), loadTextures(1),
          loadMaterials(1), loadAnimation(1), loadCollision(1)
    {}
};

struct ModelLoader
{
    int32_t AllocationContext() const
    {
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x40);
    }

    uint32_t RequestKind() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x308);
    }

    ModelPointer& Model()
    {
        return *reinterpret_cast<ModelPointer*>(reinterpret_cast<char*>(this) + 0x330);
    }

    void QueuedPlayer_QueueModels();
};

extern __declspec(thread) int32_t etMemContextS;
extern ModelRequest* pPlayer;
extern uint32_t hPlayer;

void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ResourceScope* scope, bool permitLoading, bool permitMutation);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ResourceScope* scope);
void QueuedCharacter_QueueModels(ModelLoader* loader);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);
const char* BSFixedString_QString(const FixedString* name);
bool PlayerCharacter_Get1stPersonSkeletonModelName(ModelRequest* request, FixedString* path);
uint32_t BSModelDB_Request(const char* path, ModelPointer* model,
                      const ModelLoadOptions* options, uint32_t priority);

struct AllocationContextScope
{
    int32_t previous;


    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void ModelLoader::QueuedPlayer_QueueModels()
{
    AllocationContextScope allocation;
    allocation.Enter(AllocationContext());

    ResourceScope resources;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&resources, true, false);
    QueuedCharacter_QueueModels(this);

    if (RequestKind() == hPlayer)
    {
        FixedString path;
        BSFixedString_ctor(&path);
        if (PlayerCharacter_Get1stPersonSkeletonModelName(pPlayer, &path))
        {
            ModelLoadOptions options;
            BSModelDB_Request(BSFixedString_QString(&path), &Model(), &options, 1);
        }
        BSFixedString_dtor(&path);
    }

    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&resources);
    allocation.Leave();
}
}   // namespace f4m_1400e6660

// @f4 0x1400e6740
// QueuedPlayer::BackgroundClone   modelloader.cpp:1484
namespace f4m_1400e6740 {
// The thread-local value at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

extern "C" void QueuedCharacter_BackgroundClone(void* self);

struct Self
{
    char pad000[0x40];
    unsigned int m_u40;
};

void QueuedPlayer_BackgroundClone(Self* self)
{
    unsigned int old = etMemContextS;
    etMemContextS = self->m_u40;
    QueuedCharacter_BackgroundClone(self);
    etMemContextS = old;
}
}   // namespace f4m_1400e6740

// @f4 0x1400e6790
// `anonymous namespace'::UpdateQueueCallback   modelloader.cpp:1657
namespace f4m_1400e6790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void UpdateQueueCallback_f()
{
}
}   // namespace f4m_1400e6790

// @f4 0x1400e6820
// `anonymous namespace'::LoadQueuedPriorityCallback   modelloader.cpp:1685
namespace f4m_1400e6820 {
extern void* DAT_1458d0880;

void* BSTSingletonImplicit_QInstance();
void BSFaceGenManager_UpdatePendingCustomizationTextures(void*);
void Main_CheckForExit();
void MemoryLevelManager_CheckMemoryLevel(void*, int);

void LoadQueuedPriorityCallback_f()
{
    Main_CheckForExit();
    MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_QInstance(), 0);
    if (DAT_1458d0880 != 0) {
        BSFaceGenManager_UpdatePendingCustomizationTextures(DAT_1458d0880);
    }
}
}   // namespace f4m_1400e6820

// @f4 0x1400e6860
// `anonymous namespace'::LoadQueuedPriorityStartedCallback   modelloader.cpp:1707
namespace f4m_1400e6860 {
extern void* DAT_1458d0888;

void* BSTSingletonImplicit_QInstance();
void BGSDynamicPersistenceManager_QueuePausedTasks(void*);
void MemoryLevelManager_CheckMemoryLevel(void*, int);

void LoadQueuedPriorityStartedCallback_f()
{
    BGSDynamicPersistenceManager_QueuePausedTasks(DAT_1458d0888);
    MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_QInstance(), 0);
}
}   // namespace f4m_1400e6860

// @f4 0x1400e6890
// `anonymous namespace'::GetExternalCountCallback   modelloader.cpp:1721
namespace f4m_1400e6890 {
struct BSReadWriteLock {
    void LockForRead();   // 0x141b10930
    void UnlockRead();    // 0x141b10bf0
};

struct ModelLoaderStats {
    char pad0[0x135c];
    volatile uint32_t countA;
    char pad1[0x28];
    volatile uint32_t countB;
};

struct ModelLoader {
    char pad0[0x44];
    uint32_t added;
    uint32_t removed;
    char pad1[0x1c];
    BSReadWriteLock lock;
    char pad2[0x1297];
    ModelLoaderStats* stats;
};

extern ModelLoader* DAT_1458cee90;

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

inline unsigned int CountLoaded()
{
    ModelLoader* loader = DAT_1458cee90;
    BSAutoReadLock guard(&loader->lock);
    return loader->added - loader->removed;
}

inline unsigned int CountStats()
{
    ModelLoaderStats* s = DAT_1458cee90->stats;
    return s->countB + s->countA;
}

// src: PC_PDB_2019 0x1400e6890
unsigned int GetExternalCountCallback()
{
    return CountStats() + CountLoaded();
}
}   // namespace f4m_1400e6890

// @f4 0x1400e6910
// `anonymous namespace'::PauseCallback   modelloader.cpp:1727
namespace f4m_1400e6910 {
extern "C" {
extern uint8_t* DAT_1458cee90;
void BSTaskThread_SignalTask(void* worker);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* handle, unsigned long milliseconds, int alertable);
}

// src: reasoned name
void WaitForWorkerThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(DAT_1458cee90 + 0x1300);
    uint32_t threadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (threadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        WaitForSingleObjectEx(*reinterpret_cast<void**>(worker + 0x1380), 0xffffffffUL, 0);
    }
}
}   // namespace f4m_1400e6910

// @f4 0x1400e6970
// `anonymous namespace'::ResumeCallback   modelloader.cpp:1733
namespace f4m_1400e6970 {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
void BSTaskThread_SignalTask(void* worker);
extern uint8_t* DAT_1458cee90;
}

// src: reasoned name
void SignalWorkerFromOtherThread()
{
    uint8_t* worker = *reinterpret_cast<uint8_t**>(DAT_1458cee90 + 0x1300);
    uint32_t workerThreadId = *reinterpret_cast<uint32_t*>(worker + 0x40);
    if (workerThreadId != GetCurrentThreadId()) {
        BSTaskThread_SignalTask(worker);
        SetEvent(*reinterpret_cast<void**>(worker + 0x1380));
    }
}
}   // namespace f4m_1400e6970

// @f4 0x1400e69c0
// `anonymous namespace'::GetModelForBoundObject   modelloader.cpp:2091
namespace f4m_1400e69c0 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x1a - 8];
    uint8_t formType;               // 0x1a
};

class TESModel
{
public:
    virtual ~TESModel();
};

class BGSModelMaterialSwap : public TESModel
{
public:
    virtual ~BGSModelMaterialSwap();
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();
    BGSModelMaterialSwap* GetWorldTESModel(SEX aeSex);
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x2d0 - 0x20];
    TESModel* firstPersonModel;     // 0x2d0
};

class TESNPC : public TESForm
{
public:
    SEX GetSex();
};

class TESObjectREFR : public TESForm
{
public:
    TESForm* GetOwner() const;
    char pad20[0xe0 - 0x20];
    TESBoundObject* pBaseObject;    // 0xe0
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual TESModel* GetModel();       // 0x480
};

// src: PC_PDB_2019 0x1400e69c0
TESModel* GetModelForBoundObject_f(TESBoundObject* apBoundObject, TESObjectREFR* apQueuedForRef, bool aUse1stPersonModelIfAvailable)
{
    TESModel* result = 0;
    if (apBoundObject)
    {
        if (aUse1stPersonModelIfAvailable && apBoundObject->formType == 0x2b)
            result = apBoundObject->firstPersonModel;
        else if (apQueuedForRef && apQueuedForRef->pBaseObject == apBoundObject)
            result = apQueuedForRef->GetModel();
        if (!result)
        {
            result = dynamic_cast<TESModel*>(apBoundObject);
            if (!result)
            {
                TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apBoundObject);
                if (biped)
                {
                    SEX sex = SEX_MALE;
                    if (apQueuedForRef)
                    {
                        TESForm* owner = apQueuedForRef->GetOwner();
                        if (owner && owner->formType == 0x2d)
                            sex = ((TESNPC*)owner)->GetSex();
                    }
                    result = biped->GetWorldTESModel(sex);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400e69c0

// @f4 0x1400e6ad0
// <lambda_e7d02557a1602e4afdf99a1c9d1ff528>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400e6ad0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e7d02557_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6ad0

// @f4 0x1400e6bd0
// <lambda_fc7c0b212e0bef49df169704907827aa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400e6bd0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_fc7c0b21_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400e6bd0

// @f4 0x1400e6ce0
// <lambda_afa1dcd5fcd05f6664a9adb4116465ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400e6ce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afa1dcd5_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400e6ce0

// @f4 0x1400e6d30
// <lambda_afa1dcd5fcd05f6664a9adb4116465ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400e6d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_afa1dcd5(ManagedObject* const& object)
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
}   // namespace f4m_1400e6d30

// @f4 0x1400e6ec0
// <lambda_fa7d36d40251bbf7762da6b8faa1155b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400e6ec0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_2(void* context, void* entry);

bool lambda_fa7d36d4_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400e6ec0

// @f4 0x1400e6ee0
// <lambda_fa7d36d40251bbf7762da6b8faa1155b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400e6ee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_fa7d36d4(void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400e6ee0

// @f4 0x1400e7060
// <lambda_14d9952ca7c058f98c6d896a597b6167>::operator()   aiprocess.h:1441
namespace f4m_1400e7060 {
class TESForm;
class FormEntryArray;

struct FormEntry1400e7060 {
    TESForm* form;
};

struct FormTypeCollector1400e7060 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1400e7060* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1400e7060(FormTypeCollector1400e7060* collector, const FormEntry1400e7060& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1400e7060

// @f4 0x1400e70a0
// <lambda_b28c90d6fca3692401ece8f991feb54b>::operator()   aiprocess.h:1453
namespace f4m_1400e70a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_b28c90d6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1400e70a0

// @f4 0x1400e70e0
// <lambda_b665c8ddae3ff4f9f41f8dcd78f5e2ca>::operator()   aiprocess.h:1441
namespace f4m_1400e70e0 {
struct Form_1400e70e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1400e70e0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1400e70e0** form);

struct Functor_1400e70e0
{
    const uint8_t* formType;
    Collector_1400e70e0** collector;

    uint32_t operator()(Form_1400e70e0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_b665c8dd_op_call(Functor_1400e70e0* self, Form_1400e70e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1400e70e0

// @f4 0x1400e71c0
// BSCRC32::CRC<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bscrc32.h:107
namespace f4m_1400e71c0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC(int* apThis, int aiValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1400e71c0

// @f4 0x1400e71e0
// BSCRC32::CRC<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   bscrc32.h:88
namespace f4m_1400e71e0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_2(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1400e71e0

// @f4 0x1400e7200
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:606
namespace f4m_1400e7200 {
struct RefObj_1400e7200 {
    virtual ~RefObj_1400e7200();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1400e7200 {
    RefObj_1400e7200* ptr;

    __forceinline ~NiPtr_1400e7200() {
        RefObj_1400e7200* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                delete p;
            }
        }
    }

    __forceinline NiPtr_1400e7200& operator=(const NiPtr_1400e7200& o) {
        RefObj_1400e7200* old = ptr;
        RefObj_1400e7200* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_1400e7200 {
    uint32_t key;
    NiPtr_1400e7200 value;
    ScatterEntry_1400e7200* next;

    __forceinline ~ScatterEntry_1400e7200() {
        next = 0;
    }
};

struct ExtractFunctor_1400e7200 {
    NiPtr_1400e7200* outValue;
};

struct ScatterTable_1400e7200 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400e7200* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1400e7200* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1400e7200* pred);
};

// src: PC_PDB_2019 0x1400e7200
bool ScatterTable_1400e7200::ConditionalRemoveAt(ScatterEntry_1400e7200* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_1400e7200* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1400e7200* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1400e7200* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1400e7200* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1400e7200();
                    } else {
                        cur->~ScatterEntry_1400e7200();
                        memcpy_s(cur, sizeof(ScatterEntry_1400e7200), next, sizeof(ScatterEntry_1400e7200));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1400e7200

// @f4 0x1400e7360
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:606
namespace f4m_1400e7360 {
struct RefObj_1400e7360 {
    virtual ~RefObj_1400e7360();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1400e7360 {
    RefObj_1400e7360* ptr;

    __forceinline ~NiPtr_1400e7360() {
        RefObj_1400e7360* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }

};

struct ScatterEntry_1400e7360 {
    uint32_t key;
    NiPtr_1400e7360 value;
    ScatterEntry_1400e7360* next;

    __forceinline ~ScatterEntry_1400e7360() {
        next = 0;
    }
};

struct AlwaysMatch_1400e7360 {};

struct ScatterTable_1400e7360 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400e7360* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1400e7360* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1400e7360* pred);
};

// src: PC_PDB_2019 0x1400e7360
bool ScatterTable_1400e7360::ConditionalRemoveAt(ScatterEntry_1400e7360* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1400e7360* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1400e7360* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1400e7360* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1400e7360* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1400e7360();
                    } else {
                        cur->~ScatterEntry_1400e7360();
                        memcpy_s(cur, sizeof(ScatterEntry_1400e7360), next, sizeof(ScatterEntry_1400e7360));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1400e7360

// @f4 0x1400e75e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:342
namespace f4m_1400e75e0 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_1400e75e0

// @f4 0x1400e7680
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:45
namespace f4m_1400e7680 {
struct TreeNode
{
    uint64_t key;
    uint64_t payload;
    TreeNode* right;
    TreeNode* left;
    uint64_t subtreeState;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }
};

TreeNode* BSTIntrusiveRBTree_Iterate(TreeNode* node)
{
    TreeNode* predecessor = 0;
    if (node)
    {
        TreeNode* child = node->left;
        if (child)
        {
            TreeNode* right = child->right;
            if (right)
            {
                do
                {
                    node = right;
                    right = right->right;
                }
                while (right);
                return node;
            }
            return child;
        }

        TreeNode* parent = node->Parent();
        while (parent && !predecessor)
        {
            if (parent->right == node)
                predecessor = parent;
            else
            {
                node = parent;
                parent = parent->Parent();
            }
        }
    }
    return predecessor;
}
}   // namespace f4m_1400e7680

// @f4 0x1400e76f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:45
namespace f4m_1400e76f0 {
// src: reasoned name
void* GetInOrderSuccessor(void* node)
{
    unsigned char* successor = 0;
    unsigned char* current = static_cast<unsigned char*>(node);
    if (current) {
        unsigned char* right = *reinterpret_cast<unsigned char**>(current + 0x18);
        if (right) {
            unsigned char* left = *reinterpret_cast<unsigned char**>(right + 0x10);
            if (left) {
                do {
                    current = left;
                    left = *reinterpret_cast<unsigned char**>(left + 0x10);
                } while (left);
                return current;
            }
            return right;
        }

        unsigned char* parent = reinterpret_cast<unsigned char*>(
            *reinterpret_cast<uintptr_t*>(current + 0x28) & ~uintptr_t(1));
        while (parent && !successor) {
            if (*reinterpret_cast<unsigned char**>(parent + 0x10) == current) {
                successor = parent;
            } else {
                current = parent;
                parent = reinterpret_cast<unsigned char*>(
                    *reinterpret_cast<uintptr_t*>(parent + 0x28) & ~uintptr_t(1));
            }
        }
    }
    return successor;
}
}   // namespace f4m_1400e76f0

// @f4 0x1400e7760
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:45
namespace f4m_1400e7760 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate_2(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_1400e7760

// @f4 0x1400e77d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:962
namespace f4m_1400e77d0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

class Shared_FUN_1400e77d0
{
public:
	virtual void Destroy(uint32_t flags);
	uint8_t unk08[0x28];
	long refCount;
};

struct Slot_FUN_1400e77d0 {
	uint32_t key;
	Shared_FUN_1400e77d0* value;
	void* next;
};

struct Key_FUN_1400e77d0 {
	uint32_t key;
};

typedef void (*Visit_FUN_1400e77d0)(Key_FUN_1400e77d0* key, Shared_FUN_1400e77d0** value);

struct Table_FUN_1400e77d0 {
	uint32_t unk00;
	uint32_t count;
	uint32_t growSize;
	uint32_t threshold;
	uint8_t unk10[0x10];
	Slot_FUN_1400e77d0* slots;

	void BSTScatterTableBase_KillTable(Visit_FUN_1400e77d0 visit, bool release);
};

void Table_FUN_1400e77d0::BSTScatterTableBase_KillTable(Visit_FUN_1400e77d0 visit, bool release)
{
	Slot_FUN_1400e77d0* slot = slots;
	if (slot) {
		uint32_t n = count;
		if (n) {
			do {
				--n;
				if (slot->next) {
					Key_FUN_1400e77d0 key;
					key.key = slot->key;
					visit(&key, &slot->value);
					slot->next = 0;
					Shared_FUN_1400e77d0* value = slot->value;
					if (value) {
						if (_InterlockedDecrement(&value->refCount) == 0)
							value->Destroy(1);
					}
				}
				++slot;
			} while (n);
		}
		if (release) {
			Slot_FUN_1400e77d0* memory = slots;
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			DAT_1438cc980.Deallocate(memory, false);
			count = 0;
			slots = 0;
		}
	} else {
		count = 0;
	}
	growSize = count;
	threshold = count;
}
}   // namespace f4m_1400e77d0

// @f4 0x1400e79b0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::ProcessBusyHandles<<lambda_1b9035d84490ca82ffb662ac9a3c1255> >   bsqueuedresourcecollection.h:192
namespace f4m_1400e79b0 {
extern "C" void* DAT_1458d0800;
extern "C" void BSResource_EntryDB_Force(void* db, void* handle);

struct ResourceEntry_1400e79b0 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_1400e79b0 {
    ResourceEntry_1400e79b0* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_1400e79b0 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_1400e79b0* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_1400e79b0* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_1400e79b0*>(localStorage) : heapData;
    }

    uint32_t DrainPending_1400e79b0();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x1400e79b0
uint32_t QueuedResourceList_1400e79b0::DrainPending_1400e79b0() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_1400e79b0* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_Force(DAT_1458d0800, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_1400e79b0

// @f4 0x1400e7b80
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:547
namespace f4m_1400e7b80 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7b80

// @f4 0x1400e7cc0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:547
namespace f4m_1400e7cc0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_3(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_4(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7cc0

// @f4 0x1400e7e00
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:547
namespace f4m_1400e7e00 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_5(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_6(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_5(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_6(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7e00

// @f4 0x1400e7f40
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:547
namespace f4m_1400e7f40 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e7f40

// @f4 0x1400e8080
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:547
namespace f4m_1400e8080 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_5(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_4(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_3(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e8080

// @f4 0x1400e81c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:547
namespace f4m_1400e81c0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_6(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_5(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_6(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_6(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_5(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1400e81c0

// @f4 0x1400e8300
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:491
namespace f4m_1400e8300 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e8300

// @f4 0x1400e8450
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:491
namespace f4m_1400e8450 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e8450

// @f4 0x1400e85a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:491
namespace f4m_1400e85a0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_3(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e85a0

// @f4 0x1400e86f0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:491
namespace f4m_1400e86f0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_4(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e86f0

// @f4 0x1400e8840
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:491
namespace f4m_1400e8840 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_5(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e8840

// @f4 0x1400e8990
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:491
namespace f4m_1400e8990 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_6(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1400e8990

// @f4 0x1400e8d80
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:438
namespace f4m_1400e8d80 {
struct QueuedRefObj_1400e8d80 {
    virtual ~QueuedRefObj_1400e8d80();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct NiPtr_1400e8d80 {
    QueuedRefObj_1400e8d80* ptr;

    __forceinline NiPtr_1400e8d80& operator=(const NiPtr_1400e8d80& other) {
        QueuedRefObj_1400e8d80* old = ptr;
        QueuedRefObj_1400e8d80* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
        return *this;
    }

    NiPtr_1400e8d80(const NiPtr_1400e8d80& other) : ptr(other.ptr) {
        QueuedRefObj_1400e8d80* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1400e8d80 {
    uint32_t key;
    NiPtr_1400e8d80 value;
    ScatterEntry_1400e8d80* next;

    ScatterEntry_1400e8d80(const uint32_t& newKey, const NiPtr_1400e8d80& newValue, ScatterEntry_1400e8d80* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1400e8d80;
extern ScatterEntry_1400e8d80* BSTScatterTableKernel_GetNewEntry(ScatterTable_1400e8d80* table, ScatterEntry_1400e8d80* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1400e8d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400e8d80* sentinel;

    bool SetAt(ScatterEntry_1400e8d80* entries, uint32_t hash, const uint32_t* key, const NiPtr_1400e8d80* value);
};

// src: PC_PDB_2019 0x1400e8d80
bool ScatterTable_1400e8d80::SetAt(ScatterEntry_1400e8d80* entries, uint32_t hash, const uint32_t* key, const NiPtr_1400e8d80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400e8d80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400e8d80(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400e8d80* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400e8d80* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1400e8d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1400e8d80(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400e8d80), entry, sizeof(ScatterEntry_1400e8d80));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1400e8d80(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400e8d80

// @f4 0x1400e8f50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1058
namespace f4m_1400e8f50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1400e8f50

// @f4 0x1400e8fe0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:646
namespace f4m_1400e8fe0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4358[4];

namespace BGSCombinedCellGeometryDB
{
    struct DBTraits;
    struct Data;
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::Data*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>
        CombinedCellDataEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::Data*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs,
                             DAP, 64>
        CombinedCellDataCacheTraits;

    template <>
    class REntryCache<CombinedCellDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(CombinedCellDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CombinedCellDataEntry* QTombstone()
        {
            return reinterpret_cast<CombinedCellDataEntry*>(DAT_1436d4358);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CombinedCellDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CombinedCellDataCacheTraits> CombinedCellDataCache;

    typedef bool CombinedCellDataIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::Data* const& arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult CombinedCellDataCache::TryRelease<CombinedCellDataIsReleasable>(CombinedCellDataEntry* apEntry,
                                                                                CombinedCellDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CombinedCellDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e8fe0

// @f4 0x1400e9100
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:646
namespace f4m_1400e9100 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4354[4];

namespace BGSCombinedCellGeometryDB
{
    namespace ModelDB
    {
        struct DBTraits;
        struct StorageType;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::StorageType*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult BSResource_REntryCache_TryRelease(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            return reinterpret_cast<ModelEntry*>(DAT_1436d4354);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::ModelDB::StorageType* const& arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult ModelCache::BSResource_REntryCache_TryRelease<ModelIsReleasable>(ModelEntry* apEntry,
                                                                              ModelIsReleasable& arIsReleasable,
                                                                              bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                    unsigned int count = TableSize;
                    unsigned int mask = TableSize - 1;
                    unsigned int index = apEntry->QNameID().uiFile & mask;
                    result = ECTRR_NOT_FOUND;
                    do
                    {
                        ModelEntry* pEntry = ppTable[index];
                        if (pEntry == apEntry)
                        {
                            ppTable[index] = QTombstone();
                            ++TombstoneCount;
                            --Active;
                            result = ECTRR_SUCCESS;
                            break;
                        }
                        if (!pEntry)
                            count = 1;
                        else
                            index = (index * 5 + 1) & mask;
                    } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9100

// @f4 0x1400e9220
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:646
namespace f4m_1400e9220 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4350[4];

namespace BSFaceGenDB
{
    namespace FG
    {
        struct CoordData;
    }
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BSFaceGenDB::FG::CoordData*, void> CoordDataEntry;

    typedef EntryCacheTraits<BSFaceGenDB::FG::CoordData*, void, DAP, 64> CoordDataCacheTraits;

    typedef bool CoordDataIsReleasable(const ID& arID, BSFaceGenDB::FG::CoordData* const& arData);

    template <>
    class REntryCache<CoordDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        EntryCacheTryReleaseResult BSResource_REntryCache_TryRelease_2(CoordDataEntry* apEntry, CoordDataIsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CoordDataEntry* QTombstone()
        {
            return reinterpret_cast<CoordDataEntry*>(DAT_1436d4350);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CoordDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CoordDataCacheTraits> CoordDataCache;
}

using namespace BSResource;

EntryCacheTryReleaseResult CoordDataCache::BSResource_REntryCache_TryRelease_2(CoordDataEntry* apEntry,
                                                         CoordDataIsReleasable& arIsReleasable,
                                                         bool abWaitLock)
{
    EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
    BSSafeSleep sleeper;
    bool retry = abWaitLock;
    do
    {
        if (Ctrl.CAS(WRITE_MARK, 0) == 0)
        {
            _mm_mfence();
            result = ECTRR_NO_RELEASE;
            if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
            {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CoordDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
            }
            ReleaseWriteCtrl();
            retry = false;
        }
        else if (retry)
        {
            sleeper.Sleep();
        }
    } while (retry);
    return result;
}
}   // namespace f4m_1400e9220

// @f4 0x1400e9340
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:646
namespace f4m_1400e9340 {
// src: PC_PDB_2019 0x1400e9340 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d434c[4];

namespace BSFaceGenDB
{
    namespace TRI { class TriData; struct DBTraits; }
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer { T* pointer; };
typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<TriDataPtr,
                  EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>
        TriDataEntry;

    typedef EntryCacheTraits<TriDataPtr,
                             EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs,
                             DAP, 64>
        TriDataCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<TriDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(TriDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static TriDataEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<TriDataEntry*>(DAT_1436d434c);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        TriDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<TriDataCacheTraits> TriDataCache;

    typedef bool TriDataIsReleasable(const ID& arID, TriDataPtr const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9340
    template <>
    EntryCacheTryReleaseResult TriDataCache::TryRelease<TriDataIsReleasable>(TriDataEntry* apEntry,
                                                                                TriDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    TriDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9340

// @f4 0x1400e9460
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryRelease   bsresourceentrycache.h:646
namespace f4m_1400e9460 {
// src: PC_PDB_2019 0x1400e9460 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (member, CAS, AtomicSet)
template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

// src: PDB 1.10.155 (member, the constructor, Sleep)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char DAT_1436d4100[4];

class NiNode;
template <class T> class NiPointer { T* m_pObject; };

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    // src: PDB 1.10.155 (members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (member)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (members, CASCtrl, QNameID)
    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (members, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;  // 18
        T Data;        // 20
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<NiPointer<NiNode>,
                  EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs>
        ModelEntry;

    typedef EntryCacheTraits<NiPointer<NiNode>,
                             EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs,
                             DAP, 64>
        ModelCacheTraits;

    // src: PDB 1.10.155 (WRITE_MARK, members, QTombstone, ReleaseWriteCtrl, TryRelease)
    template <>
    class REntryCache<ModelCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(ModelEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static ModelEntry* QTombstone()
        {
            // The function-local static deadbeef (four bytes, DE AD BE EF), read through its placeholder because the
            // checker cannot bind it. src: PDB 1.10.155 (the static's name)
            return reinterpret_cast<ModelEntry*>(DAT_1436d4100);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        ModelEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<ModelCacheTraits> ModelCache;

    typedef bool ModelIsReleasable(const ID& arID, NiPointer<NiNode> const& arData);
}

namespace BSResource
{
    // src: PC_PDB_2019 0x1400e9460
    template <>
    EntryCacheTryReleaseResult ModelCache::TryRelease<ModelIsReleasable>(ModelEntry* apEntry,
                                                                                ModelIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    ModelEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
}   // namespace f4m_1400e9460

// @f4 0x1400e9700
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>   bstobjectarena.h:145
namespace f4m_1400e9700 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1400e9700

// @f4 0x1400e9a80
// AttachDistant3DTask::AttachDistant3DTask   modelloader.cpp:266
namespace f4m_1400e9a80 {
uint64_t IOTask_ctor(uint64_t, uint32_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c54e18[];

uint64_t AttachDistant3DTask_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    IOTask_ctor(arg1, 0, 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c54e18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg3;
    if (arg3 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg3)->value);
    return arg1;
}
}   // namespace f4m_1400e9a80

// @f4 0x1400e9b10
// BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_1400e9b10 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Member10 k10;
};
void BSFixedString_ctor(void* apThis);

Object* EntryDBTraits_CArgs_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 1;
	BSFixedString_ctor(&apThis->k10);
	return apThis;
}
}   // namespace f4m_1400e9b10

// @f4 0x1400e9d50
// BSTextureDB::QueuedHandlesWithCallback::QueuedHandlesWithCallback   bstexturedb.h:278
namespace f4m_1400e9d50 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x68];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
};
extern void* DAT_142c54898[];
void BSTextureDB_QueuedHandles_ctor(Object* apThis);
extern void* DAT_142c54950[];

Object* BSTextureDB_QueuedHandlesWithCallback_ctor(Object* apThis)
{
	BSTextureDB_QueuedHandles_ctor(apThis);
	apThis->pVtable = DAT_142c54898;
	apThis->pVtable60 = DAT_142c54950;
	apThis->ud0 = 0;
	apThis->ud8 = 0;
	return apThis;
}
}   // namespace f4m_1400e9d50

// @f4 0x1400e9d90
// QueuedHead::QueuedHead   modelloader.cpp:185
namespace f4m_1400e9d90 {
// A 32-bit object handle, copied when passed by value.
struct QueuedHead_Handle
{
    QueuedHead_Handle(const QueuedHead_Handle& other) : value(other.value) {}
    uint32_t value;
};

class QueuedHead;

// The QueuedReference-style base constructor (out of line).
void BSFaceGenPendingHeadData_ctor(QueuedHead* head, int unused, QueuedHead_Handle handle, bool a, bool b, bool c, uint32_t d, void* e);

// The intermediate base, holding the fields this class clears.
class QueuedHeadBase_1400e9d90
{
public:
    QueuedHeadBase_1400e9d90() {}
    virtual ~QueuedHeadBase_1400e9d90() {}

    uint8_t  unk08[0x80];
    uint8_t  unk88; // 0x88
    uint8_t  unk89; // 0x89
};

// src: RTTI
class QueuedHead : public QueuedHeadBase_1400e9d90
{
public:
    QueuedHead() { unk88 = 0; unk89 = 0; }
    virtual ~QueuedHead() {}

    QueuedHead* QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e);
};

// Constructor: the base, then this class's vtable and the cleared word.
QueuedHead* QueuedHead::QueuedHead_ctor(const QueuedHead_Handle& handle, bool a, bool b, bool c, uint32_t d, void* e)
{
    BSFaceGenPendingHeadData_ctor(this, 0, handle, a, b, c, d, e);
    this->QueuedHead::QueuedHead();
    return this;
}
}   // namespace f4m_1400e9d90

// @f4 0x1400e9fd0
// Scaleform::System::System   sf_system.h:48
namespace f4m_1400e9fd0 {
void Scaleform_System_Init(unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_System_ctor(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_System_Init(auiArg1, auiArg2);
	return auiArg0;
}
}   // namespace f4m_1400e9fd0

// @f4 0x1400e9ff0
// Scaleform::System::System   sf_system.h:44
namespace f4m_1400e9ff0 {
extern "C" void Scaleform_System_Init(void* parameters);

// src: reasoned name
void* ConfigureMemoryDefaults(void* self)
{
    uint64_t parameters[8];
    memset(parameters, 0, sizeof(uint32_t));
    parameters[1] = 0x10;
    parameters[2] = 0x4000;
    parameters[3] = 0x4000;
    parameters[4] = 0x40000;
    parameters[5] = 0;
    parameters[6] = 1;
    parameters[7] = 0;
    Scaleform_System_Init(parameters);
    return self;
}
}   // namespace f4m_1400e9ff0

// @f4 0x1400ea0c0
// BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>::~BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>   bsqueuedresourcecollection.h:310
namespace f4m_1400ea0c0 {
// BSAutoQueuedResourceCollection_dtor_2: ~BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>.
class BShkbHkxDB {
public:
    class QueuedHandles {};
};

class ResourceObject_1400ea0c0 {
public:
    virtual ~ResourceObject_1400ea0c0() throw() {}
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

void QueuedFile_QueueMe(ResourceObject_1400ea0c0* object);

class ResourceRef_1400ea0c0 {
public:
    ~ResourceRef_1400ea0c0() throw()
    {
        ResourceObject_1400ea0c0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
    ResourceObject_1400ea0c0* object;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (resource.object) {
            QueuedFile_QueueMe(resource.object);
        }
    }

    void BSAutoQueuedResourceCollection_dtor_2() { this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection(); }

    ResourceRef_1400ea0c0 resource;     // 0x08
};

template class BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>;
}   // namespace f4m_1400ea0c0

// @f4 0x1400ea410
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1024
namespace f4m_1400ea410 {
struct RefObject_1400ea410
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;                  
};

struct MapEntry_1400ea410
{
    uint32_t key;                   
    uint32_t unk04;
    RefObject_1400ea410* value;     
    uint64_t unk10;                 
};

struct HashMap_1400ea410
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    void* allocator;                
    MapEntry_1400ea410* buckets;    
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(uint32_t* key, RefObject_1400ea410** value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BSTScatterTableBase_dtor(HashMap_1400ea410* map)
{
    MapEntry_1400ea410* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor(&key, &entry->value);
                    RefObject_1400ea410* value = entry->value;
                    entry->unk10 = 0;
                    if (value != 0 && _InterlockedDecrement(&value->refCount) == 0)
                        value->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1400ea410

// @f4 0x1400ea9e0
// AttachDistant3DTask::~AttachDistant3DTask   modelloader.cpp:268
namespace f4m_1400ea9e0 {
extern const unsigned char DAT_142c54e18[];

// src: PDB 1.10.155
struct IOTask
{
    void* vftable;                  // IOTask_vtbl
    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    int eState;                     // BS_TASK_STATE
    bool bPausable;
};

struct TESObjectREFR;

// src: PDB 1.10.155 (NiRefObject, the base of NiNode)
struct NiNode
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};

// src: PDB 1.10.155 (NiPointer<NiNode>)
struct NiPointer_NiNode
{
    NiNode* m_pObject;
};

// src: PDB 1.10.155
struct AttachDistant3DTask : IOTask
{
    TESObjectREFR* pRef;
    NiPointer_NiNode spNode;
    ~AttachDistant3DTask();
};

extern "C" void IOTask_dtor(IOTask* task); // IOTask::~IOTask

// src: PDB 1.10.155
AttachDistant3DTask::~AttachDistant3DTask()
{
    vftable = (void*)DAT_142c54e18;
    NiNode* node = spNode.m_pObject;
    if (node != nullptr && _InterlockedDecrement(&node->m_uiRefCount) == 0)
        node->DeleteThis();
    IOTask_dtor(this);
}
}   // namespace f4m_1400ea9e0

// @f4 0x1400eab20
// `anonymous namespace'::CancelRefData::~CancelRefData
namespace f4m_1400eab20 {
struct CancelRefData;
struct Object2;
struct Object3;
struct Object4;

struct CancelRefData
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CancelRefData_dtor(CancelRefData* apThis)
{
    if (apThis->m10 != 0)
    {
        Object2* value = apThis->m10;
        long count0 = _InterlockedDecrement((long*)&apThis->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apThis->m8 != 0)
    {
        Object4* sub = (Object4*)&apThis->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
}
}   // namespace f4m_1400eab20

// @f4 0x1400eac20
// QueuedActor::~QueuedActor
namespace f4m_1400eac20 {
extern "C" void QueuedReference_dtor(void* self);
// src: PC_PDB_2019 0x1400eac20
void QueuedActor_dtor(void* self) { QueuedReference_dtor(self); }
}   // namespace f4m_1400eac20

// @f4 0x1400eac30
// QueuedAnimationObject::~QueuedAnimationObject   modelloader.h:239
namespace f4m_1400eac30 {
struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
};
extern void* DAT_142c4fc68[];
extern void* DAT_142c4fd20[];
void BSModelDB_QueuedHandles_dtor(Object* apThis);

void QueuedAnimationObject_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c4fc68;
	apThis->pVtable60 = DAT_142c4fd20;
	BSModelDB_QueuedHandles_dtor(apThis);
}
}   // namespace f4m_1400eac30

// @f4 0x1400eac50
// QueuedCharacter::~QueuedCharacter
namespace f4m_1400eac50 {
uint64_t QueuedReference_dtor(uint64_t);
class DispatchInterface1400eac50_23 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t QueuedCharacter_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x328);
    if (value1 == 0) {
        return QueuedReference_dtor(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return QueuedReference_dtor(arg1);
    }
    reinterpret_cast<DispatchInterface1400eac50_23*>(value1)->Invoke(1);
    return QueuedReference_dtor(arg1);
}
}   // namespace f4m_1400eac50

// @f4 0x1400eacb0
// QueuedPlayer::~QueuedPlayer
namespace f4m_1400eacb0 {
class EntryBase_1400eacb0;

struct EntryQueue_1400eacb0
{
    EntryBase_1400eacb0* pHead;
    EntryBase_1400eacb0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    void BSResource_EntryQueue_Push_4(EntryBase_1400eacb0* apEntry) throw();
};

struct EntryDB_1400eacb0
{
    char pad00000[558848];
    EntryQueue_1400eacb0 queues[512];
    uint32_t uiQueueIndex;
    
};

extern EntryDB_1400eacb0* DAT_1458cd0a0;

char BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1400eacb0* apEntry) throw();

struct RHandle_1400eacb0
{
    EntryBase_1400eacb0* pEntry;

    ~RHandle_1400eacb0() throw()
    {
        EntryBase_1400eacb0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400eacb0* pDB = DAT_1458cd0a0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = (&pDB->uiQueueIndex)[0] + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400eacb0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_4(pOld);
            }
        }
    }
};

struct NiNode_1400eacb0;

template <class T, class CArgs>
struct Entry_1400eacb0
{
    uint8_t pad00[0x20];
};

struct QueuedReference_1400eacb0
{
    uint8_t pad8[0x28];
    uint32_t uiRefCount;
    virtual ~QueuedReference_1400eacb0() throw();
};

void QueuedReference_dtor(QueuedReference_1400eacb0* apThis) throw();

struct QueuedPlayer_1400eacb0 : QueuedReference_1400eacb0
{
    uint8_t pad008[0x2f0];
    QueuedReference_1400eacb0* spQueuedObject;
    RHandle_1400eacb0 hFirstPersonSkeletonModel;

    void QueuedPlayer_dtor() throw();
};

void QueuedPlayer_1400eacb0::QueuedPlayer_dtor() throw()
{
    hFirstPersonSkeletonModel.~RHandle_1400eacb0();

    QueuedReference_1400eacb0* pObject = spQueuedObject;
    if (pObject)
    {
        long lNewCount = _InterlockedDecrement((long*)&pObject->uiRefCount);
        if (lNewCount == 0)
            delete pObject;
    }

    QueuedReference_dtor(this);
}
}   // namespace f4m_1400eacb0

// @f4 0x1400ead40
// AnimationSystemUtils::QueuedReferenceAnimationTask::~QueuedReferenceAnimationTask
namespace f4m_1400ead40 {
// The refcounted object's virtual table.  src: reasoned name
struct RefVtbl
{
    char pad000[0x08];
    void (*m_pfn8)(void* aSelf);  // 0x08
};

// The refcounted object.  src: reasoned name
struct Ref
{
    RefVtbl* m_pVtbl;            // 0x00
    volatile long m_refCount;    // 0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char* m_p318;  // 0x318
};

// Releases the owner's reference.  src: reasoned name
extern "C" void IAnimationGraphManagerLoadingTask_dtor(Self* self);

// Drops the sub-object's reference and destroys the owner.
// src: reasoned name
void AnimationSystemUtils_QueuedReferenceAnimationTask_dtor(Self* self)
{
    char* base = self->m_p318;
    if (base != NULL)
    {
        Ref* ref = (Ref*)(base + 0x20);
        if ((_InterlockedDecrement(&ref->m_refCount) & 0x3ff) == 0)
            ref->m_pVtbl->m_pfn8(ref);
    }

    IAnimationGraphManagerLoadingTask_dtor(self);
}
}   // namespace f4m_1400ead40

// @f4 0x1400eae20
// BSTaskThread::operator new   iomanager.h:89
namespace f4m_1400eae20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTaskThread_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 64, true);
}
}   // namespace f4m_1400eae20

// @f4 0x1400eae70
// BSTaskThread::operator delete   iomanager.h:89
namespace f4m_1400eae70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTaskThread_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1400eae70

// @f4 0x1400eaee0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1400eaee0 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; BSTScatterTableEntry_op_assign copies another one into it (the copy assignment).
struct PointerRecordeaee0
{
	unsigned int                  m_key;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0& BSTScatterTableEntry_op_assign(const PointerRecordeaee0& a_other);
};

PointerRecordeaee0& PointerRecordeaee0::BSTScatterTableEntry_op_assign(const PointerRecordeaee0& a_other)
{
	m_key = a_other.m_key;
	RefObjectCountAt30* old = m_object.m_object;
	RefObjectCountAt30* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_1400eaee0

// @f4 0x1400eafc0
// NiPointer<AttachDistant3DTask>::operator=   nismartpointer.h:155
namespace f4m_1400eafc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1400eafc0

// @f4 0x1400eb000
// NiPointer<QueuedHead>::operator=   nismartpointer.h:143
namespace f4m_1400eb000 {
struct SharedEffect
{
    virtual void Destroy(uint32_t flags);

    unsigned char effectState[0x28];
    volatile long referenceCount;
};

struct EffectPointer
{
    SharedEffect* effect;

    EffectPointer& NiPointer_op_assign_2(const EffectPointer& source);
};

EffectPointer& EffectPointer::NiPointer_op_assign_2(const EffectPointer& source)
{
    SharedEffect* replacement = source.effect;
    SharedEffect* previous = effect;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->referenceCount);
        effect = replacement;
        if (previous && !_InterlockedDecrement(&previous->referenceCount))
            previous->Destroy(1);
    }
    return *this;
}
}   // namespace f4m_1400eb000

// @f4 0x1400eb130
// BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1400eb130 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	unsigned char u6;
	unsigned char u7;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
};

void BSFixedString_op_assign(void*, void*);

Object* EntryDBTraits_CArgs_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u5 = (unsigned char)apArg1->u5;
	apThis->u6 = (unsigned char)apArg1->u6;
	apThis->u7 = (unsigned char)apArg1->u7;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSFixedString_op_assign(&apThis->k10, &apArg1->k10);
	return apThis;
}
}   // namespace f4m_1400eb130

// @f4 0x1400eb450
// BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_1400eb450 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BSTextureDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb450
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow_2();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb450::BSAutoQueuedResourceCollection_op_arrow_2()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? BSTextureDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1400eb450

// @f4 0x1400eb500
// BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_1400eb500 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xe0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* BShkbHkxDB_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwnereb500
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& BSAutoQueuedResourceCollection_op_arrow_3();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwnereb500::BSAutoQueuedResourceCollection_op_arrow_3()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xe0, 0, false);
		RefObjectCountAt30* object = memory ? BShkbHkxDB_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_1400eb500

// @f4 0x1400eb5b0
// BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>::operator->   bsqueuedresourcecollection.h:291
namespace f4m_1400eb5b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2c];
    void* m60; // +0x60
    uint8_t pad68[0x68];
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c54898[];
extern unsigned char DAT_142c54950[];
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTextureDB_QueuedHandles_ctor(Object2*, int, void*);

void* BSAutoQueuedResourceCollection_op_arrow(Object* apArg1)
{
    if (apArg1->m8 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        Object2* result2 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0xe0, 0, 0));
        Object2* value5;
        if (result2 != 0)
        {
            BSTextureDB_QueuedHandles_ctor(result2, apArg1->m18, apArg1->m10);
            result2->md0 = 0;
            result2->m0 = DAT_142c54898;
            result2->md8 = 0;
            result2->m60 = DAT_142c54950;
            value5 = result2;
        }
        else
        {
            value5 = 0;
        }
        if ((void*)value5 != (void*)apArg1->m8)
        {
            Object3* value7 = apArg1->m8;
            if (value5 != 0)
            {
                void* value6 = apArg1->m8;
                _InterlockedIncrement((long*)&value5->m30);
                value7 = (Object3*)value6;
            }
            apArg1->m8 = (Object3*)value5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m30);
                if (count0 == 0)
                {
                    value7->vf0(1);
                }
            }
        }
    }
    return &apArg1->m8;
}
}   // namespace f4m_1400eb5b0

// @f4 0x1400eb710
// BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>::operator*   bsqueuedresourcecollection.h:300
namespace f4m_1400eb710 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

class SharedObject
{
public:
    virtual ~SharedObject();

    uint8_t unk08[0x28];
    long refCount;

    SharedObject* BShkbHkxDB_QueuedHandles_ctor(uint32_t kind, void* owner);
};

template <class T>
class SharedPointer
{
public:
    SharedPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct LazyObject
{
    void* unk00;
    SharedPointer<SharedObject> object;
    void* owner;
    uint32_t kind;

    SharedObject* BSAutoQueuedResourceCollection_op_times_2();
};

SharedObject* LazyObject::BSAutoQueuedResourceCollection_op_times_2()
{
    if (!object.object)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0xe0, 0, false);
        object = memory ? static_cast<SharedObject*>(memory)->BShkbHkxDB_QueuedHandles_ctor(kind, owner) : 0;
    }
    return object.object;
}
}   // namespace f4m_1400eb710

// @f4 0x1400eb7c0
// BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandlesWithCallback>::operator*   bsqueuedresourcecollection.h:300
namespace f4m_1400eb7c0 {
struct HandleVtable_1400eb7c0 {
    void (*Release)(void* object, uint32_t flags);
};

struct HandleObject_1400eb7c0 {
    HandleVtable_1400eb7c0* vtbl;   
    uint8_t unk08[0x28];            
    long refCount;                  
    uint8_t unk34[0x2c];            
    void* unk60;                    
    uint8_t unk68[0x68];            
    void* unkD0;                    
    void* unkD8;                    
};

struct Holder_1400eb7c0 {
    uint64_t unk00;                       
    HandleObject_1400eb7c0* handle;       
    void* unk10;                          
    uint32_t unk18;                       
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c54898[];
extern char DAT_142c54950[];

void MemoryManager_UpdateInitState(void* lock, int* state);
void BSTextureDB_QueuedHandles_ctor(HandleObject_1400eb7c0* object, uint32_t flags, void* source);

HandleObject_1400eb7c0* BSAutoQueuedResourceCollection_op_times(Holder_1400eb7c0* holder)
{
    if (holder->handle == 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<MemoryManager*>(&DAT_1438cc980), &DAT_1438cce00);

        HandleObject_1400eb7c0* created = (HandleObject_1400eb7c0*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0xe0, 0, false);
        if (created != 0)
        {
            BSTextureDB_QueuedHandles_ctor(created, holder->unk18, holder->unk10);
            created->unkD0 = 0;
            created->vtbl = (HandleVtable_1400eb7c0*)DAT_142c54898;
            created->unkD8 = 0;
            created->unk60 = DAT_142c54950;
        }
        else
        {
            created = 0;
        }

        HandleObject_1400eb7c0* previous = holder->handle;
        if (created != previous)
        {
            if (created != 0)
                _InterlockedIncrement(&created->refCount);
            holder->handle = created;
            if (previous != 0)
            {
                long count0 = _InterlockedDecrement(&previous->refCount);
                if (count0 == 0)
                    previous->vtbl->Release(previous, 1);
            }
        }
    }

    return holder->handle;
}
}   // namespace f4m_1400eb7c0

// @f4 0x1400ebab0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:137
namespace f4m_1400ebab0 {
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}
}   // namespace f4m_1400ebab0

// @f4 0x1400ebbe0
// Scaleform::AcquireInterface::`vector deleting destructor'
namespace f4m_1400ebbe0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142c54d40;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

void* Scaleform_AcquireInterface_vector_deleting_destructor(void* object, uint8_t flags)
{
    if (flags & 2)
    {
        int count = *(int*)((char*)object - 8);
        void** element = (void**)((char*)object + (int64_t)count * 8);
        --count;
        if (count >= 0)
        {
            do
            {
                --count;
                element -= 1;
                *element = &DAT_142c54d40;
            } while (count >= 0);
        }
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate((void*)&DAT_1438cc980, (char*)object - 8, 0);
        }
        return (char*)object - 8;
    }
    else
    {
        *(void**)object = &DAT_142c54d40;
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate((void*)&DAT_1438cc980, object, 0);
        }
        return object;
    }
}
}   // namespace f4m_1400ebbe0

// @f4 0x1400ebd10
// Scaleform::Event::`default constructor closure'
namespace f4m_1400ebd10 {
namespace Scaleform {
// src: PC_PDB_2019 0x1400ebd10
class Event {
public:
    char pad0[32];
    volatile bool State;
    volatile bool Temporary;
    char pad1[54];

    Event(bool setInitially = false, bool multiConnection = false);
};
}

Scaleform::Event g_dummyEvents[2];
}   // namespace f4m_1400ebd10

// @f4 0x1400ebd90
// Scaleform::Mutex::`default constructor closure'
namespace f4m_1400ebd90 {
struct MutexStorage
{
    void* volatile fields[5];
};

MutexStorage* Scaleform_Mutex_ctor(MutexStorage* self, bool a, bool b);

void Scaleform_Mutex_default_constructor_closure(MutexStorage* self)
{
    MutexStorage local = *Scaleform_Mutex_ctor(self, true, false);
}
}   // namespace f4m_1400ebd90

// @f4 0x1400ebdd0
// Scaleform::Semaphore::`default constructor closure'
namespace f4m_1400ebdd0 {
namespace Scaleform {
// src: PC_PDB_2019 Scaleform::Semaphore (88 bytes; only the counters are spelled out)
class Semaphore {
public:
    void* apWaitableData[4];         // +0x00 Waitable, AcquireInterface
    int MaxValue;                    // +0x20
    volatile int Value;              // +0x24
    void* apMutexAndCondition[6];    // +0x28 ValueMutex, ValueWaitCondition

    Semaphore(int maxValue = 1, bool multiWait = false);
};
}

// src: PC_PDB_2019 0x1400ebdd0 (Scaleform::Semaphore's default constructor closure, which this array makes the compiler emit)
Scaleform::Semaphore g_dummySemaphores[2];
}   // namespace f4m_1400ebdd0

// @f4 0x1400ebe50
// Scaleform::SysAllocStatic::`default constructor closure'
namespace f4m_1400ebe50 {
void Scaleform_SysAllocStatic_ctor(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_SysAllocStatic_default_constructor_closure(unsigned __int64 auiArg0)
{
	Scaleform_SysAllocStatic_ctor(auiArg0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1400ebe50

// @f4 0x1400ebe90
// Scaleform::System::`default constructor closure'
namespace f4m_1400ebe90 {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
};

extern int DAT_1458d0878;
extern unsigned char DAT_142c54d08[];
extern unsigned char DAT_1458d0870;
extern void* DAT_1458d0860;
extern void* DAT_1458d0868;
void Scaleform_System_Init(void*, void*);

void Scaleform_System_default_constructor_closure()
{
    StackObj20 tmp;
    if ((DAT_1458d0878 & 1) == 0)
    {
        DAT_1458d0878 = DAT_1458d0878 | 1;
    }
    DAT_1458d0860 = DAT_142c54d08;
    DAT_1458d0870 = 1;
    DAT_1458d0868 = &DAT_1458d0860;
    tmp.m8 = 0x10;
    tmp.m10 = 0x4000;
    tmp.m0 = 0;
    tmp.m28 = 0;
    tmp.m38 = 0;
    tmp.m18 = 0x4000;
    tmp.m20 = 0x40000;
    tmp.m30 = 1;
    Scaleform_System_Init(&tmp, &DAT_1458d0860);
}
}   // namespace f4m_1400ebe90

// @f4 0x1400ebf20
// Scaleform::Thread::`default constructor closure'
namespace f4m_1400ebf20 {
namespace Scaleform
{
    // src: PC_PDB_2019
    class Waitable
    {
    public:
        virtual bool IsSignaled() const;

    private:
        volatile long RefCount;
        struct HandlerArray;
        HandlerArray* Handlers;
    };

    // src: PC_PDB_2019
    class AcquireInterface
    {
    public:
        virtual bool CanAcquire();
    };

    // src: PC_PDB_2019 0x1400ebf20
    class Thread : public Waitable, public AcquireInterface
    {
    public:
        Thread(size_t stackSize = 128 * 1024, int processor = -1);

    private:
        typedef int (*ThreadFn)(Thread*, void*);
        enum ThreadPriority : int;

        ThreadFn ThreadFunction;
        void* UserHandle;
        volatile unsigned long ThreadFlags;
        volatile long SuspendCount;
        size_t StackSize;
        int Processor;
        ThreadPriority Priority;
        void* ThreadHandle;
        void* IdValue;
        int ExitCode;
    };
}

// src: reasoned name for an array of default-constructed threads.
template <class T>
T* CreateThreads(size_t count)
{
    return new T[count];
}

template Scaleform::Thread* CreateThreads<Scaleform::Thread>(size_t);
}   // namespace f4m_1400ebf20

// @f4 0x1400ec040
// BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles>::`scalar deleting destructor'
namespace f4m_1400ec040 {
extern "C" void* DAT_142c54eb8[];
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct HandleBlock_1400ec040 {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of BShkbHkxDB): vtable at 0, handle block at 8.
struct QueuedCollection_1400ec040 {
    void* vtbl;
    HandleBlock_1400ec040* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr_1400ec040() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection_1400ec040::DeletingDtor(uint32_t flags)
{
    vtbl = DAT_142c54eb8;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    HandleBlock_1400ec040* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr_1400ec040(), this, false);
    }
    return this;
}
}   // namespace f4m_1400ec040

// @f4 0x1400ec160
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1400ec160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m30) == 0)
        {
            value->vf0(1);
        }
    }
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
}   // namespace f4m_1400ec160

// @f4 0x1400ec480
// Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc,Scaleform::SysAlloc>::`scalar deleting destructor'
namespace f4m_1400ec480 {
// The event sink's virtual table.
extern const void* const DAT_142c54c78[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);

void* Scaleform_SysAllocBase_SingletonSupport_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142c54c78;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((void*)&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate((void*)&DAT_1438cc980, (void*)sink, 0);
    }
    return sink;
}
}   // namespace f4m_1400ec480

// @f4 0x1400ec4d0
// AttachDistant3DTask::`scalar deleting destructor'
namespace f4m_1400ec4d0 {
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

// Reference-counted scene object (NiRefObject: count at 0x08, slot 1 deletes it).
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long refCount;  // 0x08
};

class IOTask;

void IOTask_dtor(IOTask* task) throw();

// Queued background task (base part destroyed by IOTask_dtor).
class IOTask
{
public:
    virtual void Run();

    uint8_t pad08[0x48 - 0x08];
};

// Task that attaches distant 3D to its object.
class AttachDistant3DTask : public IOTask
{
public:
    virtual ~AttachDistant3DTask() throw()
    {
        NiRefObject* object = node;
        if (object && !_InterlockedDecrement(&object->refCount))
            object->DeleteThis();
        IOTask_dtor(this);
    }

    AttachDistant3DTask* AttachDistant3DTask_scalar_deleting_destructor(uint32_t flags);

    NiRefObject* node;  // 0x48
};

// Deleting destructor: destroys the task and frees it when asked to.
AttachDistant3DTask* AttachDistant3DTask::AttachDistant3DTask_scalar_deleting_destructor(uint32_t flags)
{
    this->AttachDistant3DTask::~AttachDistant3DTask();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1400ec4d0

// @f4 0x1400ec550
// BackgroundProcessThread::`scalar deleting destructor'
namespace f4m_1400ec550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BackgroundProcessThread_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundProcessThread_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BackgroundProcessThread_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1400ec550

// @f4 0x1400ec5b0
// BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1400ec5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace f4m_1400ec5b0

// @f4 0x1400ec6f0
// `anonymous namespace'::CancelRefData::`scalar deleting destructor'
namespace f4m_1400ec6f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CancelRefData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m30);
        if (count0 == 0)
        {
            value->vf0(-1 + 2);
        }
    }
    int value4 = -1;
    if (apArg1->m8 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m8->m20;
        long result = _InterlockedDecrement((long*)&sub->m8);
        if (((result) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value4 = result;
    }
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
}   // namespace f4m_1400ec6f0

// @f4 0x1400ec8a0
// QueuedActor::`scalar deleting destructor'
namespace f4m_1400ec8a0 {
class QueuedActor {
public:
    void* QueuedActor_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedActor::QueuedActor_scalar_deleting_destructor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ec8a0

// @f4 0x1400ec900
// QueuedAnimationObject::`scalar deleting destructor'
namespace f4m_1400ec900 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const DAT_142c4fc68[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const DAT_142c4fd20[];
void BSModelDB_QueuedHandles_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor_1400ec900(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = DAT_142c4fc68;
    object->vtablePostFlushNotify = DAT_142c4fd20;
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400ec900

// @f4 0x1400ec970
// QueuedCharacter::`scalar deleting destructor'
namespace f4m_1400ec970 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x328];
    Object2* m328; // +0x328
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* QueuedReference_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* QueuedCharacter_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m328 != 0)
    {
        Object2* value = apArg1->m328;
        if (_InterlockedDecrement((long*)&apArg1->m328->m30) == 0)
        {
            value->vf0(1);
        }
    }
    QueuedReference_dtor(apArg1);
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
}   // namespace f4m_1400ec970

// @f4 0x1400ec9f0
// BSTextureDB::QueuedHandlesWithCallback::`scalar deleting destructor'
namespace f4m_1400ec9f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSTextureDB_QueuedHandles_dtor(void* object);

void* BSTextureDB_QueuedHandlesWithCallback_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSTextureDB_QueuedHandles_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec9f0

// @f4 0x1400eca50
// QueuedHead::`scalar deleting destructor'
namespace f4m_1400eca50 {
class QueuedHead {
public:
    void* QueuedHead_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFaceGenPendingHeadData_dtor(void* object);

void* QueuedHead::QueuedHead_scalar_deleting_destructor(unsigned int flags)
{
    BSFaceGenPendingHeadData_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400eca50

// @f4 0x1400ecab0
// QueuedModel::`scalar deleting destructor'
namespace f4m_1400ecab0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// TESModelDB_TESQueuedHandles (src: RTTI)
struct TESModelDB_TESQueuedHandles {
    const void* const* vtable;
    char unknown08[0x58];
    const void* const* vtablePostFlushNotify;
};

// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6B@
extern const void* const DAT_142c4fc68[];
// src: RTTI vtable ??_7TESQueuedHandles@TESModelDB@@6BPostFlushNotify@IEntryDB@BSResource@@@
extern const void* const DAT_142c4fd20[];
void BSModelDB_QueuedHandles_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the TESModelDB_TESQueuedHandles vtable)
TESModelDB_TESQueuedHandles* TESModelDB_TESQueuedHandles_ScalarDeletingDestructor_1400ecab0(TESModelDB_TESQueuedHandles* object, uint32_t flags)
{
    object->vtable = DAT_142c4fc68;
    object->vtablePostFlushNotify = DAT_142c4fd20;
    BSModelDB_QueuedHandles_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1400ecab0

// @f4 0x1400ecb20
// QueuedPlayer::`scalar deleting destructor'
namespace f4m_1400ecb20 {
struct MemoryManager;
struct ResourceObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void QueuedPlayer_dtor(ResourceObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ResourceObject* QueuedPlayer_scalar_deleting_destructor(ResourceObject* object, uint32_t deleteFlags)
{
    QueuedPlayer_dtor(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ecb20

// @f4 0x1400ecb80
// QueuedReference::`scalar deleting destructor'
namespace f4m_1400ecb80 {
class QueuedReference {
public:
    void* QueuedReference_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedReference::QueuedReference_scalar_deleting_destructor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ecb80

// @f4 0x1400ecbe0
// QueuedTree::`scalar deleting destructor'
namespace f4m_1400ecbe0 {
class QueuedTree {
public:
    void* QueuedTree_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void QueuedReference_dtor(void* object);

void* QueuedTree::QueuedTree_scalar_deleting_destructor(unsigned int flags)
{
    QueuedReference_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400ecbe0

// @f4 0x1400ecc40
// Scaleform::SysAlloc::`scalar deleting destructor'
namespace f4m_1400ecc40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAlloc_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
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
}   // namespace f4m_1400ecc40

// @f4 0x1400ecc90
// Scaleform::SysAllocBase::`scalar deleting destructor'
namespace f4m_1400ecc90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAllocBase_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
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
}   // namespace f4m_1400ecc90

// @f4 0x1400ecce0
// Scaleform::SysAllocMalloc::`scalar deleting destructor'
namespace f4m_1400ecce0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c54c78[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Scaleform_SysAllocMalloc_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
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
}   // namespace f4m_1400ecce0

// @f4 0x1400ecd90
// `vector copy constructor iterator'
namespace f4m_1400ecd90 {
void vector_copy_constructor_iterator(void* object, void* source, uint64_t stride, int count, void* (*allocator)(void*, void*))
{
    if (--count < 0)
        return;
    char* current = static_cast<char*>(source);
    int64_t distance = static_cast<char*>(object) - static_cast<char*>(source);
    do
    {
        char* target = current + distance;
        allocator(target, current);
        current += stride;
    } while (--count >= 0);
}
}   // namespace f4m_1400ecd90

// @f4 0x1400ecf90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:365
namespace f4m_1400ecf90 {
// addr: 0x1400ecf90
// src: PC_PDB_2019 0x1400ecf90
// src: reasoned

void* BSFixedString_op_assign(void* apThis, const void* apRHS);

class BSFixedString_1400ecf90
{
public:
    BSFixedString_1400ecf90& operator=(const BSFixedString_1400ecf90& arRHS)
    {
        BSFixedString_op_assign(this, &arRHS);
        return *this;
    }
    const char* pData;
};

struct Entry_1400ecf90;

// texture database entry creation arguments
struct CArgs_1400ecf90
{
    uint32_t uiFlags;
    bool bA;
    bool bB;
    bool bC;
    bool bD;
    bool bE;
    BSFixedString_1400ecf90 kName;
};

struct Request_1400ecf90
{
    uint8_t pad00[0x38];
    Entry_1400ecf90* pEntry;
};

// resource streamer with 1024 request slots
struct Streamer_1400ecf90
{
    uint8_t pHeader[0x4000];
    Request_1400ecf90 kRequests[1024];
    uint8_t pQueue[0x8400];
    CArgs_1400ecf90 kArgs[1024];

    // AcquireEntry
    Entry_1400ecf90* BSResource_Streamer_AcquireEntry_3(Request_1400ecf90* apReq, CArgs_1400ecf90& arArgs);
};

Entry_1400ecf90* Streamer_1400ecf90::BSResource_Streamer_AcquireEntry_3(Request_1400ecf90* apReq, CArgs_1400ecf90& arArgs)
{
    Entry_1400ecf90* pEntry = apReq->pEntry;
    uint32_t uiIndex = (uint32_t)(apReq - kRequests);
    arArgs = kArgs[uiIndex];
    apReq->pEntry = 0;
    return pEntry;
}
}   // namespace f4m_1400ecf90

// @f4 0x1400ed020
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:185
namespace f4m_1400ed020 {
struct RefCounted_1400ed020 {
    uint8_t unk00[0x28];
    long refCount28;
};

struct RefCounted2_1400ed020 {
    uint8_t unk00[0x30];
    long refCount30;
};

struct Source_1400ed020 {
    uint32_t value;
    uint32_t pad04;
    RefCounted_1400ed020* first;
    RefCounted2_1400ed020* second;
};

struct Dest_1400ed020 {
    uint32_t value;
    uint32_t pad04;
    RefCounted_1400ed020* first;
    RefCounted2_1400ed020* second;
};

struct Container_1400ed020 {
    uint8_t unk00[0x38];
    uint32_t count;
};

Dest_1400ed020* BSTObjectArena_Reserve(Container_1400ed020* container);

uint32_t BSTObjectArena_Add(Container_1400ed020* container, Source_1400ed020* source)
{
    Dest_1400ed020* dest = BSTObjectArena_Reserve(container);
    if (dest) {
        dest->value = source->value;
        dest->first = source->first;
        RefCounted_1400ed020* first = source->first;
        if (first)
            _InterlockedIncrement(&first->refCount28);
        dest->first = first;
        dest->second = source->second;
        RefCounted2_1400ed020* second = source->second;
        if (second)
            _InterlockedIncrement(&second->refCount30);
        dest->second = second;
    }
    return container->count - 1;
}
}   // namespace f4m_1400ed020

// @f4 0x1400ed300
// ModelLoader::AddBackgroundProcessTask   modelloader.h:349
namespace f4m_1400ed300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1300];
    Object2* m1300; // +0x1300
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSTaskThread_SignalTask(void*);
void IOManager_ProcessQueue_Push(void*);

void ModelLoader_AddBackgroundProcessTask(Object* apArg1)
{
    void* value = apArg1->m1300;
    IOManager_ProcessQueue_Push(&apArg1->m1300->m100);
    BSTaskThread_SignalTask(value);
}
}   // namespace f4m_1400ed300

// @f4 0x1400ed3e0
// Scaleform::SysAllocMalloc::Alloc   heapmh_sysallocmalloc.h:71
namespace f4m_1400ed3e0 {
// src: PC_PDB_2019 0x1400ed3e0

namespace Scaleform
{
    class SysAllocMalloc;
}

// The process-wide memory manager. It keeps its state in a static buffer and a
// one-time initialisation fence, and records each request's size and alignment
// in a single byte each.
class MemoryManager
{
    friend class Scaleform::SysAllocMalloc;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool irremovable);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace Scaleform
{
    class SysAllocMalloc
    {
    public:
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    };

    void* SysAllocMalloc::Alloc(unsigned __int64 size, unsigned __int64 align)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate((unsigned char)size, (unsigned char)align, true);
    }
}
}   // namespace f4m_1400ed3e0

// @f4 0x1400ed430
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1400ed430 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry), 0, false);
}
}   // namespace f4m_1400ed430

// @f4 0x1400ed510
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_1400ed510 {
struct Page
{
    unsigned char data[0xc00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0xc00 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_1400ed510

// @f4 0x1400ed810
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_1400ed810 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObjA_1400ed810 {
    virtual void Destroy(uint32_t flags);
    uint8_t pad08[0x28];
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            Destroy(1);
        }
        return r;
    }
};

struct RefSubB_1400ed810 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        long prev = _InterlockedExchangeAdd(&refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct RefObjB_1400ed810 {
    uint8_t pad00[0x20];
    RefSubB_1400ed810 sub;

    void DecRef() {
        sub.DecRef();
    }
};

struct Item_1400ed810 {
    uint64_t f00;
    RefObjB_1400ed810* pB;
    RefObjA_1400ed810* pA;

    ~Item_1400ed810() {
        if (pA) {
            pA->DecRef();
        }
        if (pB) {
            pB->DecRef();
        }
    }
};

struct Page_1400ed810 {
    Item_1400ed810 items[128];
    Page_1400ed810* next;
};

struct ChunkQueue_1400ed810 {
    uint64_t unk00;
    Page_1400ed810* head;
    Page_1400ed810** tailNext;
    Page_1400ed810* tail;
    Page_1400ed810* freeList;
    Item_1400ed810* headPtr;
    Item_1400ed810* curItem;
    uint32_t count;

    void PopFrontPage(Page_1400ed810* cur, Page_1400ed810* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1400ed810
void ChunkQueue_1400ed810::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1400ed810();
        Page_1400ed810* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page_1400ed810* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1400ed810

// @f4 0x1400edb70
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_1400edb70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    Object6* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void BSTObjectArena_RemoveHeadPage(Object*, int);

void BSTObjectArena_ClearFront(Object* abFreeMemory, unsigned char apArg1)
{
    Object2* value4 = abFreeMemory->m30;
    if (abFreeMemory->m30->m10 != 0)
    {
        void* value = abFreeMemory->m30;
        Object3* value2 = abFreeMemory->m30->m10;
        long count0 = _InterlockedDecrement((long*)&abFreeMemory->m30->m10->m30);
        if (count0 == 0)
        {
            value2->vf0(-1 + 2);
        }
        value4 = (Object2*)value;
    }
    int value8 = -1;
    if (value4->m8 != 0)
    {
        Object5* sub = (Object5*)&value4->m8->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = result2;
    }
    Object6* value9 = abFreeMemory->m8;
    (*(__int64*)&abFreeMemory->m30) += 0x18;
    if ((void*)abFreeMemory->m30 >= (void*)&value9->mc00)
    {
        BSTObjectArena_RemoveHeadPage(abFreeMemory, apArg1);
    }
    --abFreeMemory->m38;
}
}   // namespace f4m_1400edb70

// @f4 0x1400ee160
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1400ee160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400ee160

// @f4 0x1400ee3f0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_1400ee3f0 {
struct UnkTarget_1400ee3f0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_1400ee3f0
{
    UnkTarget_1400ee3f0* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_1400ee3f0
{
    unsigned int capacity;  // 0x00
    UnkSlot_1400ee3f0* heapSlots;     // 0x08

    UnkSlot_1400ee3f0* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_1400ee3f0*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_1400ee3f0
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_1400ee3f0 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount(UnkSlotList_1400ee3f0* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_1400ee3f0* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_1400ee3f0

// @f4 0x1400ee490
// BSTextureDB::QueuedHandlesWithCallback::DoOnCollectionFinished   bstexturedb.h:289
namespace f4m_1400ee490 {
typedef void (*CompletionCallback)(void*);

extern "C" void BSQueuedResourceCollectionBase_DoOnCollectionFinished(void* self);

// src: reasoned name, performs the base operation and invokes the optional completion callback.
void CompleteOperation(void* self)
{
    BSQueuedResourceCollectionBase_DoOnCollectionFinished(self);

    unsigned char* object = static_cast<unsigned char*>(self);
    CompletionCallback callback = *reinterpret_cast<CompletionCallback*>(object + 0xd8);
    if (callback)
        callback(*reinterpret_cast<void**>(object + 0xd0));
}
}   // namespace f4m_1400ee490

// @f4 0x1400ee4c0
// QueuedHead::DoOnTaskFinished   modelloader.cpp:251
namespace f4m_1400ee4c0 {
// Does nothing (an empty override or callback).
void QueuedHead_DoOnTaskFinished()
{
}
}   // namespace f4m_1400ee4c0

// @f4 0x1400ee4f0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:361
namespace f4m_1400ee4f0 {
void** BSTHashMapBase_End(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_1400ee4f0

// @f4 0x1400ee520
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::End   bstobjectarena.h:535
namespace f4m_1400ee520 {
uint64_t BSTObjectArena_End(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    if (value2 < (value1 + 0xc00)) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value1 + 0xc00));
    *reinterpret_cast<uint64_t*>(arg2) = (value3 != 0) ? value3 : value2;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
    return arg2;
}
}   // namespace f4m_1400ee520

// @f4 0x1400ee590
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1354
namespace f4m_1400ee590 {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24_1400ee590 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24_1400ee590::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace f4m_1400ee590

// @f4 0x1400ee5c0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1340
namespace f4m_1400ee5c0 {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24_1400ee5c0 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24_1400ee5c0::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace f4m_1400ee5c0

// @f4 0x1400ee620
// AttachDistant3DTask::Finish   modelloader.cpp:272
namespace f4m_1400ee620 {
// Does nothing (an empty override or callback).
void AttachDistant3DTask_Finish()
{
}
}   // namespace f4m_1400ee620

// @f4 0x1400ee860
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_1400ee860 {
struct LocalString_1400ee860
{
    uint64_t unk00;
    uint64_t unk08;
};

struct LookupOptions_1400ee860
{
    uint64_t unk00;
    uint8_t unk08;
};

struct OwnerObject_1400ee860
{
    uint8_t unk00[0x100];
    uint64_t table;
};

void BSFixedString_ctor(void* str);
void* BSResource_Streamer_PopMatchingEntry(void* table, void* key, LookupOptions_1400ee860* options);
void BSResource_EntryDBBase_LoadEntryFromQueue(OwnerObject_1400ee860* owner, void* key, LookupOptions_1400ee860* options, void* unused);
void BSFixedString_dtor(void**);

void BSResource_EntryDBBase_ForceLoadEntry_5(OwnerObject_1400ee860* owner, void* key)
{
    LocalString_1400ee860 localString;
    LookupOptions_1400ee860 options;
    options.unk00 = 0;
    options.unk08 = 1;

    BSFixedString_ctor(&localString);

    void* entry = BSResource_Streamer_PopMatchingEntry((void*)((uint8_t*)owner + 0x100), key, &options);
    if (entry != 0)
        BSResource_EntryDBBase_LoadEntryFromQueue(owner, key, &options, 0);

    BSFixedString_dtor((void**)&localString);
}
}   // namespace f4m_1400ee860

// @f4 0x1400ee9d0
// Scaleform::SysAllocMalloc::Free   heapmh_sysallocmalloc.h:78
namespace f4m_1400ee9d0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint8_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void Scaleform_SysAllocMalloc_Free(uint64_t argument1,int64_t argument2)
{
  if (argument2 != 0) {
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(argument2), (uint8_t)(1));
  }
  return;
}
}   // namespace f4m_1400ee9d0

// @f4 0x1400eea50
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_1400eea50 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400eea50
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1400eea50

// @f4 0x1400eeab0
// BSFaceGenNiNode::GetAnimationData   bsfacegenninode.h:78
namespace f4m_1400eeab0 {
struct Obj { char m_pad[1]; };
Obj* BSFaceGenNiNode_GetAnimationData(Obj* self) { return (Obj*)((char*)self + 0x170); }
}   // namespace f4m_1400eeab0

// @f4 0x1400eeac0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:388
namespace f4m_1400eeac0 {
class QueuedReference {
public:
    virtual void Release(int deleteFlags);
    uint64_t queueData[5];
    volatile long referenceCount;
};

struct QueueEntry {
    uint32_t handle;
    QueuedReference* value;
};

struct QueueIterator {
    const QueueEntry* current;
};

struct QueueMap {
    void BSTHashMapBase_GetAt(const QueueIterator& position, uint32_t& handle, QueuedReference*& value);
};

void QueueMap::BSTHashMapBase_GetAt(const QueueIterator& position, uint32_t& handle, QueuedReference*& value)
{
    if (!position.current) {
        return;
    }

    handle = position.current->handle;
    QueuedReference* previous = value;
    QueuedReference* incoming = position.current->value;
    if (previous == incoming) {
        return;
    }

    if (incoming) {
        _InterlockedIncrement(&incoming->referenceCount);
    }
    value = incoming;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
        previous->Release(1);
    }
}
}   // namespace f4m_1400eeac0

// @f4 0x1400eeb00
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:211
namespace f4m_1400eeb00 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, uint32_t keyValue, uint32_t seed);
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, const uint32_t* key, void* value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool BSTHashMapBase_GetAt_2(TableOwner* owner, const uint32_t* key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, *key, 0);
    return BSTScatterTableKernel_GetAt(table, table->entries, hash, key, value);
}
}   // namespace f4m_1400eeb00

// @f4 0x1400eeb60
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:301
namespace f4m_1400eeb60 {
// One entry of the hash map: key, value, chain link.
struct Entry1400eeb60 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1400eeb60* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1400eeb60 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1400eeb60* sentinel;   // 10 (end of chain)

    Entry1400eeb60* BSTScatterTableKernel_GetAt_2(Entry1400eeb60* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1400eeb60* ScatterTable1400eeb60::BSTScatterTableKernel_GetAt_2(Entry1400eeb60* entries, uint32_t hash, const uint32_t& key)
{
    Entry1400eeb60* result = NULL;
    if (entries != NULL)
    {
        Entry1400eeb60* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1400eeb60

// @f4 0x1400eec00
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1133
namespace f4m_1400eec00 {
struct Source;
struct Owner;

void BSCRC32_GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_GetAt(Owner* owner, void* field, uint32_t hash, Source* source, void* extra);

struct Source
{
    uint32_t unknown000;
};

struct Owner
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

bool BSTScatterTableBase_GetAtImpl(Owner* owner, Source* source, void* extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, source->unknown000, 0);
    return BSTScatterTableKernel_GetAt(owner, owner->unknown020, hash, source, extra);
}
}   // namespace f4m_1400eec00

// @f4 0x1400eed40
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:236
namespace f4m_1400eed40 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<QueuedReference>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel::BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entry = nullptr;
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
}   // namespace f4m_1400eed40

// @f4 0x1400eeeb0
// TESRace::GetTESModel   tesrace.h:440
namespace f4m_1400eeeb0 {
struct TextStorage;

struct TextHandle
{
    TextStorage* storage;
};

struct TextEntry
{
    uint64_t entryKey;
    TextHandle text;
    uint64_t metadata10;
    uint64_t metadata18;
    uint64_t metadata20;
    uint64_t metadata28;
};

uint32_t BSFixedString_QLength(const TextHandle* text);

TextEntry* TESRace_GetTESModel(TextEntry* entries, int32_t index, bool alternate)
{
    const ptrdiff_t entryIndex = index;
    TextEntry* entry = entries + (alternate ? entryIndex + 6 : entryIndex + 4);
    return !BSFixedString_QLength(&entry->text) ? entries + 4 : entry;
}
}   // namespace f4m_1400eeeb0

// @f4 0x1400ef000
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::Hash   bstscattertable.h:1634
namespace f4m_1400ef000 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_1400ef000

// @f4 0x1400ef070
// Scaleform::GFx::System::Init   gfx_loader.h:1700
namespace f4m_1400ef070 {
void GFx_System_Init(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void GFx_System_Init_2(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    GFx_System_Init(&settings, object);
}
}   // namespace f4m_1400ef070

// @f4 0x1400ef0c0
// Scaleform::System::Init   sf_system.h:67
namespace f4m_1400ef0c0 {
void Scaleform_System_Init(void* settings, void* object);

struct Settings {
    uint32_t unknown000;
    uint8_t unknown004[0x04];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
};

void Scaleform_System_Init_2(void* object)
{
    Settings settings;
    settings.unknown000 = 0;
    settings.unknown008 = 0x10;
    settings.unknown010 = 0x4000;
    settings.unknown018 = 0x4000;
    settings.unknown020 = 0x40000;
    settings.unknown028 = 0;
    settings.unknown030 = 1;
    settings.unknown038 = 0;
    Scaleform_System_Init(&settings, object);
}
}   // namespace f4m_1400ef0c0

// @f4 0x1400ef170
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:94
namespace f4m_1400ef170 {
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >,
    4096> Traits_1400ef170;

extern "C" const Traits_1400ef170::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_1400ef170::StreamRequestKey Traits_1400ef170::RBTNodeAccess::GetKey(const Traits_1400ef170::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef170
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef170::StreamRequest,
    Traits_1400ef170::StreamRequestKey,
    Traits_1400ef170::RBTNodeAccess>::Insert(
    Traits_1400ef170::StreamRequest*& arpTreeRoot,
    Traits_1400ef170::StreamRequest* apInsertNode,
    Traits_1400ef170::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef170::StreamRequest* pparent;
    Traits_1400ef170::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef170::StreamRequestKey& insertKey = Traits_1400ef170::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef170::StreamRequestKey& curKey = Traits_1400ef170::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef170::StreamRequest* cur = apInsertNode;
        Traits_1400ef170::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef170::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef170::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef170::StreamRequest* grandParent = Traits_1400ef170::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef170

// @f4 0x1400ef360
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:94
namespace f4m_1400ef360 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >,
    512> Traits_1400ef360;

extern "C" const Traits_1400ef360::StreamRequest BSResource_StreamerTraits_MaxKeyValue_2;

template <>
inline Traits_1400ef360::StreamRequestKey Traits_1400ef360::RBTNodeAccess::GetKey(const Traits_1400ef360::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_2);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef360
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef360::StreamRequest,
    Traits_1400ef360::StreamRequestKey,
    Traits_1400ef360::RBTNodeAccess>::Insert(
    Traits_1400ef360::StreamRequest*& arpTreeRoot,
    Traits_1400ef360::StreamRequest* apInsertNode,
    Traits_1400ef360::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef360::StreamRequest* pparent;
    Traits_1400ef360::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef360::StreamRequestKey& insertKey = Traits_1400ef360::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef360::StreamRequestKey& curKey = Traits_1400ef360::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef360::StreamRequest* cur = apInsertNode;
        Traits_1400ef360::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef360::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef360::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef360::StreamRequest* grandParent = Traits_1400ef360::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef360

// @f4 0x1400ef550
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:94
namespace f4m_1400ef550 {
class NiTexture;
template <class T> class NiPointer {};
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >,
    1024> Traits_1400ef550;

extern "C" const Traits_1400ef550::StreamRequest BSResource_StreamerTraits_MaxKeyValue_3;

template <>
inline Traits_1400ef550::StreamRequestKey Traits_1400ef550::RBTNodeAccess::GetKey(const Traits_1400ef550::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_3);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1400ef550
template <>
void BSTIntrusiveRBTree<
    Traits_1400ef550::StreamRequest,
    Traits_1400ef550::StreamRequestKey,
    Traits_1400ef550::RBTNodeAccess>::Insert(
    Traits_1400ef550::StreamRequest*& arpTreeRoot,
    Traits_1400ef550::StreamRequest* apInsertNode,
    Traits_1400ef550::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1400ef550::StreamRequest* pparent;
    Traits_1400ef550::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1400ef550::StreamRequestKey& insertKey = Traits_1400ef550::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1400ef550::StreamRequestKey& curKey = Traits_1400ef550::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1400ef550::StreamRequest* cur = apInsertNode;
        Traits_1400ef550::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1400ef550::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1400ef550::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1400ef550::StreamRequest* grandParent = Traits_1400ef550::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1400ef550

// @f4 0x1400eff00
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:148
namespace f4m_1400eff00 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1400eff00

// @f4 0x1400eff10
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_1400eff10 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1400eff10

// @f4 0x1400eff30
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_1400eff30 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT(Obj* self) { return (Obj*)((char*)self + 0xc00); }
}   // namespace f4m_1400eff30

// @f4 0x1400efff0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:653
namespace f4m_1400efff0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400efff0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400efff0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400efff0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400efff0** ppSlot;
    Entry_1400efff0* pEntry;
};

struct LightLock_1400efff0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400efff0 {
    LightLock_1400efff0* pLock;
    explicit AutoLightLock_1400efff0(LightLock_1400efff0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400efff0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400efff0 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1400efff0** appDeadHead);
BSResource::StreamRequest_1400efff0* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_1400efff0* entry);
BSResource::Entry_1400efff0* __fastcall BSResource_Streamer_AcquireEntry(void* streamer, BSResource::StreamRequest_1400efff0* req, BSResource::CArgs_1400efff0* dst);
BSResource::StreamRequest_1400efff0* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_1400efff0* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1400efff0* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1400efff0*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400efff0 {
    uint8_t pad00[0x90400];
    LightLock_1400efff0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400efff0* pBestNode;
    StreamRequest_1400efff0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400efff0* PopMatchingEntry(const Entry_1400efff0* apEntry, CArgs_1400efff0& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400efff0
Entry_1400efff0* Streamer_1400efff0::PopMatchingEntry(const Entry_1400efff0* apEntry, CArgs_1400efff0& arArgs) {
    Entry_1400efff0* pResult = 0;
    StreamRequest_1400efff0* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_1400efff0 guard(kLock);
        StreamRequest_1400efff0* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_1400efff0** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400efff0* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400efff0

// @f4 0x1400f0110
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:653
namespace f4m_1400f0110 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f0110 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400f0110 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f0110* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400f0110** ppSlot;
    Entry_1400f0110* pEntry;
};

struct LightLock_1400f0110 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f0110 {
    LightLock_1400f0110* pLock;
    explicit AutoLightLock_1400f0110(LightLock_1400f0110& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f0110() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400f0110 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_2(void* streamer, BSResource::StreamRequest_1400f0110** appDeadHead);
BSResource::StreamRequest_1400f0110* __fastcall BSResource_Streamer_TableFind_2(void* streamer, const BSResource::Entry_1400f0110* entry);
BSResource::Entry_1400f0110* __fastcall BSResource_Streamer_AcquireEntry_2(void* streamer, BSResource::StreamRequest_1400f0110* req, BSResource::CArgs_1400f0110* dst);
BSResource::StreamRequest_1400f0110* __fastcall BSTIntrusiveRBTree_Iterate_3(BSResource::StreamRequest_1400f0110* node);
void __fastcall BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_1400f0110* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_1400f0110*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400f0110 {
    uint8_t pad00[0x11400];
    LightLock_1400f0110 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f0110* pBestNode;
    StreamRequest_1400f0110* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400f0110* PopMatchingEntry(const Entry_1400f0110* apEntry, CArgs_1400f0110& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0110
Entry_1400f0110* Streamer_1400f0110::PopMatchingEntry(const Entry_1400f0110* apEntry, CArgs_1400f0110& arArgs) {
    Entry_1400f0110* pResult = 0;
    StreamRequest_1400f0110* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_2(this, &pDeadHead);
    {
        AutoLightLock_1400f0110 guard(kLock);
        StreamRequest_1400f0110* pReq = BSResource_Streamer_TableFind_2(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_2(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_3(pReq);
            }
            BSTIntrusiveRBTree_Remove_2(pReq);
            StreamRequest_1400f0110** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400f0110* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400f0110

// @f4 0x1400f0230
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:653
namespace f4m_1400f0230 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f0230 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1400f0230 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f0230* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1400f0230** ppSlot;
    Entry_1400f0230* pEntry;
};

struct LightLock_1400f0230 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f0230 {
    LightLock_1400f0230* pLock;
    explicit AutoLightLock_1400f0230(LightLock_1400f0230& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f0230() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1400f0230 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_3(void* streamer, BSResource::StreamRequest_1400f0230** appDeadHead);
BSResource::StreamRequest_1400f0230* __fastcall BSResource_Streamer_TableFind_3(void* streamer, const BSResource::Entry_1400f0230* entry);
BSResource::Entry_1400f0230* __fastcall BSResource_Streamer_AcquireEntry_3(void* streamer, BSResource::StreamRequest_1400f0230* req, BSResource::CArgs_1400f0230* dst);
BSResource::StreamRequest_1400f0230* __fastcall BSTIntrusiveRBTree_Iterate_2(BSResource::StreamRequest_1400f0230* node);
void __fastcall BSTIntrusiveRBTree_Remove_3(BSResource::StreamRequest_1400f0230* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_3(void* streamer, BSResource::StreamRequest_1400f0230*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1400f0230 {
    uint8_t pad00[0x22400];
    LightLock_1400f0230 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f0230* pBestNode;
    StreamRequest_1400f0230* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1400f0230* PopMatchingEntry(const Entry_1400f0230* apEntry, CArgs_1400f0230& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1400f0230
Entry_1400f0230* Streamer_1400f0230::PopMatchingEntry(const Entry_1400f0230* apEntry, CArgs_1400f0230& arArgs) {
    Entry_1400f0230* pResult = 0;
    StreamRequest_1400f0230* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule_3(this, &pDeadHead);
    {
        AutoLightLock_1400f0230 guard(kLock);
        StreamRequest_1400f0230* pReq = BSResource_Streamer_TableFind_3(this, apEntry);
        if (pReq) {
            pResult = BSResource_Streamer_AcquireEntry_3(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_2(pReq);
            }
            BSTIntrusiveRBTree_Remove_3(pReq);
            StreamRequest_1400f0230** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1400f0230* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_3(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1400f0230

// @f4 0x1400f0350
// AttachDistant3DTask::PostProcess   modelloader.cpp:274
namespace f4m_1400f0350 {
class DispatchInterface1400f0350_83 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESObjectREFR_Get3D(uint64_t);
uint64_t TESObjectREFR_Set3DSimple(uint64_t, uint64_t, uint8_t);
uint64_t TES_AttachModel(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);
uint64_t TESObjectREFR_SetHasTemp3D(uint64_t, uint8_t);

extern uint64_t tes_f;

void AttachDistant3DTask_PostProcess(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_Get3D(value1);
        if (!(callResult1 != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_Set3DSimple(value4, value3, 1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            const uint64_t value7 = tes_f;
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6 + 0xb8);
            TES_AttachModel(value7, value6, value8, 0, 0, 0);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
            TESObjectREFR_SetHasTemp3D(value10, 1);
            return;
        }
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
        if (!(value3 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
            const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue5 != 0)) {
                const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
                reinterpret_cast<DispatchInterface1400f0350_83*>(value3)->Invoke();
                return;
            }
            return;
        }
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value2 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue4 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2);
            reinterpret_cast<DispatchInterface1400f0350_83*>(value2)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1400f0350

// @f4 0x1400f1020
// Scaleform::SysAllocMalloc::Realloc   heapmh_sysallocmalloc.h:84
#pragma push_macro("MemoryManager_1400f1020")
namespace f4m_1400f1020 {
// addr: 0x1400f1020
// src: public symbol PC_PDB_2019 0x1400f1020, Scaleform allocator realloc

struct SysAllocMalloc_1400f1020;

#define MemoryManager_1400f1020 MemoryManager
class MemoryManager_1400f1020
{
    friend void* Scaleform_SysAllocMalloc_Realloc(SysAllocMalloc_1400f1020* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    void Deallocate(void* p, bool aligned);
    static void* Alloc_1400f1020(unsigned char size, unsigned char align);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1400f1020 DAT_1438cc980;

inline void* MemoryManager_1400f1020::Alloc_1400f1020(unsigned char size, unsigned char align)
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, align, true);
}

struct SysAllocMalloc_1400f1020
{
    void* vtbl;
    void* pad;
};

void* Scaleform_SysAllocMalloc_Realloc(SysAllocMalloc_1400f1020* self, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    if (newSize == oldSize)
        return oldPtr;
    void* p = MemoryManager_1400f1020::Alloc_1400f1020((unsigned char)newSize, (unsigned char)align);
    if (p)
    {
        memcpy(p, oldPtr, oldSize < newSize ? oldSize : newSize);
        if (oldPtr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_1400f1020::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(oldPtr, true);
        }
    }
    return p;
}
}   // namespace f4m_1400f1020
#pragma pop_macro("MemoryManager_1400f1020")

// @f4 0x1400f1100
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400f1100 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400f1100
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400f15a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::ReleaseEntry   bsresourceentrydb.h:588
namespace f4m_1400f15a0 {
extern "C" {
extern char FUN_1436d4358;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall BGSCombinedCellGeometryDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BGSCombinedCellGeometryDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_5(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400f15a0 {
    volatile long v;
    explicit VolInt_1400f15a0(long x) : v(x) {}
};

struct Entry_1400f15a0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400f15a0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400f15a0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400f15a0 {
    uint8_t pad00[0x80];
    VolInt_1400f15a0 kLock;
    uint32_t pad84;
    Entry_1400f15a0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue_1400f15a0 aQueues[0x80];

    void ReleaseEntry(Entry_1400f15a0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400f15a0
void EntryDBBase_1400f15a0::ReleaseEntry(Entry_1400f15a0* apEntry, uint32_t auiSlot) {
    VolInt_1400f15a0 desired((long)0x80000000);
    VolInt_1400f15a0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (BGSCombinedCellGeometryDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt_1400f15a0 des2((long)0x70000000);
            VolInt_1400f15a0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400f15a0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400f15a0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400f15a0*>(&FUN_1436d4358);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_1400f15a0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        BGSCombinedCellGeometryDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (FUN_1438cce00 != 2) {
                MemoryManager_UpdateInitState(FUN_1438cc980, &FUN_1438cce00);
            }
            MemoryManager_Deallocate(FUN_1438cc980, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_5(&aQueues[(auiSlot - 1) & 0x7f], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400f15a0

// @f4 0x1400f22b0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:238
namespace f4m_1400f22b0 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool BSTHashMapBase_Remove(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return BSTScatterTableKernel_ConditionalRemoveAt(obj, data, value, id, &result);
}
}   // namespace f4m_1400f22b0

// @f4 0x1400f2300
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:204
namespace f4m_1400f2300 {
struct TaggedRBNode_1400f2300 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f2300* left;
    TaggedRBNode_1400f2300* right;
    TaggedRBNode_1400f2300** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f2300* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f2300*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f2300* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_1400f2300** rootPtr, TaggedRBNode_1400f2300*& x, TaggedRBNode_1400f2300*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(TaggedRBNode_1400f2300** rootPtr, TaggedRBNode_1400f2300*& x, TaggedRBNode_1400f2300*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f2300(TaggedRBNode_1400f2300* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f2300** rootPtr = node->rootPtr;
    TaggedRBNode_1400f2300* x;
    TaggedRBNode_1400f2300* xParent;
    TaggedRBNode_1400f2300* y = node;
    TaggedRBNode_1400f2300* cx;
    TaggedRBNode_1400f2300* cp;

    TaggedRBNode_1400f2300* left = node->left;
    TaggedRBNode_1400f2300* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f2300* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_4(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f2300

// @f4 0x1400f24a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenD   bstintrusiverbtree.h:204
namespace f4m_1400f24a0 {
struct TaggedRBNode_1400f24a0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f24a0* left;
    TaggedRBNode_1400f24a0* right;
    TaggedRBNode_1400f24a0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f24a0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f24a0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f24a0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_1400f24a0** rootPtr, TaggedRBNode_1400f24a0*& x, TaggedRBNode_1400f24a0*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_5(TaggedRBNode_1400f24a0** rootPtr, TaggedRBNode_1400f24a0*& x, TaggedRBNode_1400f24a0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f24a0(TaggedRBNode_1400f24a0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f24a0** rootPtr = node->rootPtr;
    TaggedRBNode_1400f24a0* x;
    TaggedRBNode_1400f24a0* xParent;
    TaggedRBNode_1400f24a0* y = node;
    TaggedRBNode_1400f24a0* cx;
    TaggedRBNode_1400f24a0* cp;

    TaggedRBNode_1400f24a0* left = node->left;
    TaggedRBNode_1400f24a0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f24a0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_5(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f24a0

// @f4 0x1400f2640
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits>    bstintrusiverbtree.h:204
namespace f4m_1400f2640 {
struct TaggedRBNode_1400f2640 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_1400f2640* left;
    TaggedRBNode_1400f2640* right;
    TaggedRBNode_1400f2640** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_1400f2640* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1400f2640*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_1400f2640* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TaggedRBNode_1400f2640** rootPtr, TaggedRBNode_1400f2640*& x, TaggedRBNode_1400f2640*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_6(TaggedRBNode_1400f2640** rootPtr, TaggedRBNode_1400f2640*& x, TaggedRBNode_1400f2640*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_1400f2640(TaggedRBNode_1400f2640* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_1400f2640** rootPtr = node->rootPtr;
    TaggedRBNode_1400f2640* x;
    TaggedRBNode_1400f2640* xParent;
    TaggedRBNode_1400f2640* y = node;
    TaggedRBNode_1400f2640* cx;
    TaggedRBNode_1400f2640* cp;

    TaggedRBNode_1400f2640* left = node->left;
    TaggedRBNode_1400f2640* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_1400f2640* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_3(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_6(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_1400f2640

// @f4 0x1400f27e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:691
namespace f4m_1400f27e0 {
// The worker; its fifth argument receives a value the caller does not need.
void* BSTScatterTableKernel_ConditionalRemoveAt(void* a, void* b, void* c, void* d, void** unused);

// Forward to BSTScatterTableKernel_ConditionalRemoveAt, discarding its extra output.
void* BSTScatterTableKernel_Remove(void* a, void* b, void* c, void* d)
{
    void* unused;
    return BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &unused);
}
}   // namespace f4m_1400f27e0

// @f4 0x1400f2800
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:410
namespace f4m_1400f2800 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1400f2800

// @f4 0x1400f2820
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5   bsthashmap.h:228
namespace f4m_1400f2820 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1400f2820
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1400f2820
{
	void*           vtbl;   // 00
	Table_1400f2820 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_1400f2820::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_1400f2820* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_1400f2820

// @f4 0x1400f2880
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:681
namespace f4m_1400f2880 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_1400f2880

// @f4 0x1400f28b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1442
namespace f4m_1400f28b0 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_op_assign(void* dst, const void* src);
}

struct ValObj_1400f28b0 {
    void (**vtbl)(...);
    uint8_t pad08[0x28];
    volatile long uiRefCount;
    void Destroy(uint32_t flag) {
        reinterpret_cast<void (*)(ValObj_1400f28b0*, uint32_t)>(vtbl[0])(this, flag);
    }
};
struct Entry_1400f28b0 {
    uint32_t key;
    uint32_t pad04;
    ValObj_1400f28b0* val;
    Entry_1400f28b0* next;
};

struct Iter_1400f28b0 {
    Entry_1400f28b0* cur;
    Entry_1400f28b0* end;
};

struct Table_1400f28b0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_1400f28b0* sentinel;
    uint64_t pad18;
    Entry_1400f28b0* entries;

    Iter_1400f28b0 RemoveAtImpl(Iter_1400f28b0 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x1400f28b0
Iter_1400f28b0 Table_1400f28b0::RemoveAtImpl(Iter_1400f28b0 pos)
{
    Entry_1400f28b0* cur = pos.cur;
    if (cur) {
        Entry_1400f28b0* next = cur->next;
        if (next) {
            Entry_1400f28b0* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_1400f28b0* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_1400f28b0* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy(1);
            }
            ++freeCount;
        }
        bool go = true;
        Entry_1400f28b0* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_1400f28b0 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_1400f28b0

// @f4 0x1400f29b0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1150
namespace f4m_1400f29b0 {
struct FUN_1400f29b0_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_1400f29b0_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_1400f29b0_Hash* result, uint32_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(FUN_1400f29b0_Table* table, void* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);

// Hashes the key and inserts the key and value pair into the table's entry storage.
void* BSTScatterTableBase_RemoveAtImpl_2(FUN_1400f29b0_Table* table, const uint32_t* key, uint64_t value)
{
    FUN_1400f29b0_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_1400f29b0

// @f4 0x1400f2a10
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1400f2a10 {
struct Block_1400f2a10 {
    uint64_t raw[0xc00 / 8];
    Block_1400f2a10* next;
};

struct BlockQueue_1400f2a10 {
    uint64_t unk00;
    Block_1400f2a10* head;
    Block_1400f2a10** tailPtr;
    Block_1400f2a10* tail;
    Block_1400f2a10* freeList;
    uint64_t unk28;
    Block_1400f2a10* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block_1400f2a10* blk);
    void BSTObjectArena_RemoveHeadPage(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_1400f2a10::BSTObjectArena_RemoveHeadPage(bool freeBlock) {
    Block_1400f2a10* blk = head;
    Block_1400f2a10* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_1400f2a10

// @f4 0x1400f2b00
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1159
namespace f4m_1400f2b00 {
struct Entry;

struct FormTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(FormTable* table, Entry* entries, uint32_t hash, const uint32_t& key, bool* movedEntry);

bool BSTScatterTableBase_RemoveImpl(FormTable* table, const uint32_t& key)
{
    bool movedEntry;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &movedEntry);
}
}   // namespace f4m_1400f2b00

// @f4 0x1400f2bb0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:540
namespace f4m_1400f2bb0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f2bb0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_1400f2bb0(const Entry_1400f2bb0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_1400f2bb0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f2bb0* pNextDead;
    uint8_t pad20[0x18];
    Entry_1400f2bb0* pEntry;
};

struct LightLock_1400f2bb0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f2bb0 {
    LightLock_1400f2bb0* pLock;
    explicit AutoLightLock_1400f2bb0(LightLock_1400f2bb0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f2bb0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_1400f2bb0* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_1400f2bb0* entry);
BSResource::StreamRequest_1400f2bb0* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_1400f2bb0* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1400f2bb0* node);
void __fastcall BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_1400f2bb0* req);
BSResource::StreamRequest_1400f2bb0* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_2(void* queue);
void __fastcall BSResource_Streamer_TableInsert(void* streamer, BSResource::StreamRequest_1400f2bb0* req);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1400f2bb0*& deadHead);
}

namespace BSResource {

struct Streamer_1400f2bb0 {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x40400];
    LightLock_1400f2bb0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f2bb0* pCurrent;

    void RescheduleEntry(Entry_1400f2bb0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2bb0
void Streamer_1400f2bb0::RescheduleEntry(Entry_1400f2bb0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_1400f2bb0* pDeadHead = 0;
    {
        AutoLightLock_1400f2bb0 guard(kLock);
        StreamRequest_1400f2bb0* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate(pReq);
                }
                BSTIntrusiveRBTree_Remove(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest(this, pReq);
            }
        } else {
            for (StreamRequest_1400f2bb0* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_2(kQueue)) {
                _mm_mfence();
                if (IsPending_1400f2bb0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest(this, pQReq);
                    BSResource_Streamer_TableInsert(this, pQReq);
                    continue;
                }
                StreamRequest_1400f2bb0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_1400f2bb0

// @f4 0x1400f2d90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResour   bsresourcestreamer.h:540
namespace f4m_1400f2d90 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1400f2d90 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_1400f2d90(const Entry_1400f2d90* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_1400f2d90 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1400f2d90* pNextDead;
    uint8_t pad20[0x18];
    Entry_1400f2d90* pEntry;
};

struct LightLock_1400f2d90 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1400f2d90 {
    LightLock_1400f2d90* pLock;
    explicit AutoLightLock_1400f2d90(LightLock_1400f2d90& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1400f2d90() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_1400f2d90* __fastcall BSResource_Streamer_TableFind_2(void* streamer, const BSResource::Entry_1400f2d90* entry);
BSResource::StreamRequest_1400f2d90* __fastcall BSTIntrusiveRBTree_Iterate_3(BSResource::StreamRequest_1400f2d90* node);
void __fastcall BSTIntrusiveRBTree_Remove_2(BSResource::StreamRequest_1400f2d90* node);
void __fastcall BSResource_Streamer_ScheduleRequest_2(void* streamer, BSResource::StreamRequest_1400f2d90* req);
BSResource::StreamRequest_1400f2d90* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
void __fastcall BSResource_Streamer_TableInsert_2(void* streamer, BSResource::StreamRequest_1400f2d90* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_2(void* streamer, BSResource::StreamRequest_1400f2d90*& deadHead);
}

namespace BSResource {

struct Streamer_1400f2d90 {
    uint8_t pad0[0xa000];
    uint8_t kQueue[0x7400];
    LightLock_1400f2d90 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1400f2d90* pCurrent;

    void RescheduleEntry(Entry_1400f2d90* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x1400f2d90
void Streamer_1400f2d90::RescheduleEntry(Entry_1400f2d90* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_1400f2d90* pDeadHead = 0;
    {
        AutoLightLock_1400f2d90 guard(kLock);
        StreamRequest_1400f2d90* pReq = BSResource_Streamer_TableFind_2(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_3(pReq);
                }
                BSTIntrusiveRBTree_Remove_2(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_2(this, pReq);
            }
        } else {
            for (StreamRequest_1400f2d90* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
                _mm_mfence();
                if (IsPending_1400f2d90(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_2(this, pQReq);
                    BSResource_Streamer_TableInsert_2(this, pQReq);
                    continue;
                }
                StreamRequest_1400f2d90* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_2(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_1400f2d90

// @f4 0x1400f2f70
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_1400f2f70 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xc00];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xc00) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0xc08);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace f4m_1400f2f70

// @f4 0x1400f30c0
// AttachDistant3DTask::Run   modelloader.cpp:270
namespace f4m_1400f30c0 {
// Does nothing (an empty override or callback).
void AttachDistant3DTask_Run()
{
}
}   // namespace f4m_1400f30c0

// @f4 0x1400f32f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSP   bstscattertable.h:370
namespace f4m_1400f32f0 {
struct ScatterEntry
{
    uint32_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
}   // namespace f4m_1400f32f0

// @f4 0x1400f3440
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<QueuedReference>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPoi   bstscattertable.h:1077
namespace f4m_1400f3440 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1400f3440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1400f3440* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1400f3440* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_1400f3440* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1400f3440

// @f4 0x1400f3f60
// BSTObjectArena<`anonymous namespace'::CancelRefData,BSTObjectArenaScrapAlloc,128>::begin   bstobjectarena.h:555
namespace f4m_1400f3f60 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1400f3f60

// @f4 0x1400f40c0
// ourMemalign   newoverloads.h:183
namespace f4m_1400f40c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Allocate(void*, void*, int, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void ourMemalign_f(int apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Allocate(DAT_1438cc980, apArg2, apArg1, 1);
}
}   // namespace f4m_1400f40c0

// @f4 0x1400f4110
// ourMemalignFree   newoverloads.h:205
namespace f4m_1400f4110 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

void ourMemalignFree_f(void* object)
{
    if (object == nullptr)
        return;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, true);
}
}   // namespace f4m_1400f4110

// @f4 0x1400f4160
// Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc,Scaleform::SysAlloc>::shutdownHeapEngine   sf_sysalloc.h:300
namespace f4m_1400f4160 {
struct FunctionTable_1400f4160
{
    void (*callback)(void* holder, uint64_t arg);
};

struct CallbackTarget_1400f4160
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t flag;
};

struct CallbackHolder_1400f4160
{
    FunctionTable_1400f4160* table;
    CallbackTarget_1400f4160* target;
};

bool Scaleform_SysAlloc_shutdownHeapEngine();

bool Scaleform_SysAllocBase_SingletonSupport_shutdownHeapEngine(CallbackHolder_1400f4160* holder)
{
    bool result = Scaleform_SysAlloc_shutdownHeapEngine();
    CallbackTarget_1400f4160* target = holder->target;
    if (target != nullptr)
    {
        target->flag = 0;
        FunctionTable_1400f4160* table = holder->table;
        table->callback(holder, 0);
        holder->target = nullptr;
    }
    return result;
}
}   // namespace f4m_1400f4160

// @f4 0x1400f41c0
// strrchr   string.h:222
namespace f4m_1400f41c0 {
extern void (*imp_strrchr)(void);

void strrchr_f(void)
{
    imp_strrchr();
    return;
}
}   // namespace f4m_1400f41c0

// @f4 0x1429a78a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429a78b0 {
// The global 3x4 matrix, stored as three four-component rows.
struct Vec4 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
    float w;   // 0x0c
};

extern Vec4 Render_Matrix3x4_Identity;

// Resets the global 3x4 matrix to identity.
// src: reasoned name
void init_Identity()
{
    float* m = (float*)&Render_Matrix3x4_Identity;
    for (int i = 0; i < 12; ++i)
        m[i] = 0.0f;
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
}
}   // namespace f4m_1429a78b0

// @f4 0x1429a7930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a7940 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a7940

// @f4 0x1429a7940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429a7950 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a7950

// @f4 0x1429a7950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a7960 {
extern uint8_t destroy_MaxKeyValue_7;
void* atexit_f(void*);

void* init_MaxKeyValue_7(void) {
    return atexit_f(&destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429a7960

// @f4 0x1429a7960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_1429a7970 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429a7970

// @f4 0x1429a7970
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_1429a7980 {
extern uint8_t destroy_MaxKeyValue_9;
void* atexit_f(void*);

void* init_MaxKeyValue_9(void) {
    return atexit_f(&destroy_MaxKeyValue_9);
}
}   // namespace f4m_1429a7980

// @f4 0x1429a7980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a7990 {
extern uint8_t destroy_MaxKeyValue_10;
void* atexit_f(void*);

void* init_MaxKeyValue_10(void) {
    return atexit_f(&destroy_MaxKeyValue_10);
}
}   // namespace f4m_1429a7990

// @f4 0x1429a7990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a79a0 {
extern uint8_t destroy_MaxKeyValue_11;
void* atexit_f(void*);

void* init_MaxKeyValue_11(void) {
    return atexit_f(&destroy_MaxKeyValue_11);
}
}   // namespace f4m_1429a79a0

// @f4 0x1429a79e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a79f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a79f0

// @f4 0x1429a79f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a7a00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a7a00

// @f4 0x1429a7b10
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a7b20 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a7b20

// @f4 0x1429a7b70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a7b80 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d07f4;
extern "C" float DAT_1458d07f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d07f4 = v;
    DAT_1458d07f8 = v;
}
}   // namespace f4m_1429a7b80

// @f4 0x1429a7ba0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a7bb0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d07e4;
extern "C" float DAT_1458d07e8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d07e4 = v;
    DAT_1458d07e8 = v;
}
}   // namespace f4m_1429a7bb0

// @f4 0x142b55310
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b55320 {
class BSHandleRefObject142b55320 {
public:
    virtual ~BSHandleRefObject142b55320();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b55320 {
    BSHandleRefObject142b55320* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b55320 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b55320()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b55320* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b55320* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b55320

// @f4 0x142b553b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b553c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_16()
{
}
}   // namespace f4m_142b553c0

// @f4 0x142b553c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b553d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_17()
{
}
}   // namespace f4m_142b553d0

// @f4 0x142b553d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b553e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_18()
{
}
}   // namespace f4m_142b553e0

// @f4 0x142b553e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142b553f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_19()
{
}
}   // namespace f4m_142b553f0

// @f4 0x142b553f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142b55400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_20()
{
}
}   // namespace f4m_142b55400

// @f4 0x142b55400
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b55410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_21()
{
}
}   // namespace f4m_142b55410

// @f4 0x142b55410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b55420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_22()
{
}
}   // namespace f4m_142b55420
