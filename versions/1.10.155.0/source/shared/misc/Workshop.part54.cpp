#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401ff350
// `anonymous namespace'::GetSnappedReference   workshop.cpp:1195
namespace f4m_1401ff360 {
struct WorkshopReference;
struct ConnectionPoint;
struct ConnectionFilter;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const void* entry;
};

void BSFixedString_dtor(FixedString* string);

struct ConnectionNames
{
    long references;
    FixedString source;
    FixedString destination;
};

struct ConnectionResult
{
    uint32_t status;
    ConnectionNames* names;

    ConnectionResult() : status(4), names(0) {}

    void ReleaseNames()
    {
        ConnectionNames* previous = names;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSFixedString_dtor(&previous->destination);
            BSFixedString_dtor(&previous->source);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, previous, false);
        }
    }
};

WorkshopReference* GetSnappedReference_f(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, ConnectionResult& result, float radius);

WorkshopReference* GetSnappedReference_2(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, float radius)
{
    ConnectionResult result;
    WorkshopReference* target = GetSnappedReference_f(source, point, filter, result, radius);
    result.ReleaseNames();
    return target;
}
}   // namespace f4m_1401ff360

// @f4 0x1401ff4d0
// <lambda_4b299c8a200705ad441c2845ed38a042>::operator()   workshop.cpp:1209
namespace f4m_1401ff4e0 {
uint64_t IsValidSnapPoint(uint64_t);

bool lambda_4b299c8a_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = IsValidSnapPoint(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_1401ff4e0

// @f4 0x1401ff740
// <lambda_9dace97028ed6782c305bf9b35cffcb0>::operator()   workshop.cpp:1247
namespace f4m_1401ff750 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};

extern unsigned char ForEachConnectPoint_20_destroy_parentNameStr[];
extern unsigned char DAT_142c63848[];
extern unsigned char DAT_1458e0b40[];
extern unsigned char DAT_1458e0b48[];
extern unsigned char BSConnectPoint_Parents_TagS[];
unsigned char IsValidSnapPoint(__int64);
void BSTArray_ForEach(__int64, __int64);
void BSFixedString_ctor(__int64, __int64);
__int64 NiObjectNET_GetExtraData(__int64, __int64);
void atexit_f(__int64);

int lambda_9dace970_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    unsigned int v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    unsigned int v1115;
    __int64 v_l8;
    unsigned char t9;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)IsValidSnapPoint((__int64)(v1005));
    v1020 = (unsigned int)((unsigned int)0);
    if (v1011 != (unsigned char)0) {
        v1021 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1022 = (__int64)(*(__int64*)((char*)(v1004)));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1021);
        v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1022);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1023);
        v1024 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        v_lh0 = (__int64)(v1020);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1024);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 32));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1025);
        v1026 = (__int64)(*(__int64*)((char*)(v1004) + 40));
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1026);
        v1027 = (__int64)(*(__int64*)((char*)(v1004) + 48));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1027);
        v1028 = (__int64)(*(__int64*)((char*)(v1004) + 56));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1028);
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 64));
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1029);
        v1030 = (__int64)(*(__int64*)((char*)(v1004) + 72));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1030);
        v1031 = (__int64)(*(__int64*)((char*)(v1004) + 80));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        if (v1022 != (__int64)0) {
            v1032 = (__int64)(*(__int64*)((char*)(v1022)));
            v1037 = (__int64)((vc0*)(v1022))->s140();
            if (v1037 != (__int64)0) {
                v1046 = (__int64)((__int64)BSConnectPoint_Parents_TagS);
                v1047 = (__int64)(v1037);
                v1052 = (__int64)NiObjectNET_GetExtraData((__int64)(v1047), (__int64)(v1046));
                v1061 = (__int64)(v1052);
                if (v1052 != (__int64)0) {
                    v1062 = (unsigned int)((int)(*(int*)DAT_1458e0b48));
                    t9 = (unsigned char)((unsigned char)(v1062) & (unsigned char)1);
                    if (t9 == (unsigned char)0) {
                        v1063 = (unsigned int)(v1062 | (unsigned int)1);
                        v1064 = (__int64)((__int64)DAT_142c63848);
                        *(int*)DAT_1458e0b48 = (int)(v1063);
                        v1065 = (__int64)((__int64)DAT_1458e0b40);
                        BSFixedString_ctor((__int64)(v1065), (__int64)(v1064));
                        v1079 = (__int64)((__int64)ForEachConnectPoint_20_destroy_parentNameStr);
                        atexit_f((__int64)(v1079));
                    }
                    v1093 = (__int64)((__int64)&v_lh0);
                    v1094 = (__int64)(v1061 + (__int64)24);
                    v1095 = (__int64)((__int64)&lframe);
                    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1093);
                    v1096 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1096);
                    BSTArray_ForEach((__int64)(v1094), (__int64)(v1095));
                }
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    v1111 = (__int64)((__int64)&v_l8);
    v1112 = (__int64)(*(__int64*)((char*)(v1111) + 24));
    v1113 = (__int64)(*(__int64*)((char*)(v1111) + 32));
    v1114 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1110)) == (unsigned char)(v1020));
    v1115 = (unsigned int)(v1114);
    v_w_rsp = (__int64)(v1111);
    return (int)((int)(v1115));
}
}   // namespace f4m_1401ff750

// @f4 0x1401fff10
// SplineUtils::AddPowerLink   workshop.cpp:1419
namespace f4m_1401fff20 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void ExtraDataList_AddPowerLink(unsigned __int64);

void SplineUtils_AddPowerLink(Object* apThis)
{
	ExtraDataList_AddPowerLink(apThis->u100);
	apThis->V13(0x200);
}
}   // namespace f4m_1401fff20

// @f4 0x1401fffb0
// SplineUtils::RebuildBendableSpline   workshop.cpp:1461
namespace f4m_1401fffc0 {
extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRebuildBendableSpline(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void SplineUtils_RebuildBendableSpline(unsigned __int64 auiArg0, unsigned char auiArg1, unsigned __int64 auiArg2)
{
	TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, auiArg0, (unsigned char)auiArg1, auiArg2);
}
}   // namespace f4m_1401fffc0

// @f4 0x1401fffd0
// SplineUtils::GetLinkTypeForSnapPoint   workshop.cpp:1495
namespace f4m_1401fffe0 {
// The first accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerInputString;

// The second accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerOutputString;

// The default kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopSnapPointString;

// The classified object.  src: reasoned name
struct ClassifiedObject {
    uint8_t m_pad000[0x10];
    void* m_pField10;   // +0x10
};

// Classifies the object and reports whether it is usable.  src: reasoned name
bool SplineUtils_GetLinkTypeForSnapPoint(ClassifiedObject** self, uint32_t* out)
{
    void* kind = (*self)->m_pField10;
    uint32_t v;

    if (kind == FixedStrings_strWorkshopPowerInputString)
        v = 1;
    else if (kind == FixedStrings_strWorkshopPowerOutputString)
        v = 2;
    else
        v = 0;

    *out = v;
    return v != 0 || (*self)->m_pField10 == FixedStrings_strWorkshopSnapPointString;
}
}   // namespace f4m_1401fffe0

// @f4 0x140200020
// SplineUtils::SnapPointMatchesLinkType   workshop.cpp:1509
namespace f4m_140200030 {
// addr: 0x140200030
// src: reasoned

extern void* FixedStrings_strWorkshopSnapPointString;
extern void* FixedStrings_strWorkshopPowerInputString;
extern void* FixedStrings_strWorkshopPowerOutputString;

struct Object_140200030
{
    uint8_t unk00[0x10];
    void*   type;
};

bool SplineUtils_SnapPointMatchesLinkType(Object_140200030* const* object, int kind)
{
    void* type = (*object)->type;
    int k = 0;
    if (type == FixedStrings_strWorkshopPowerInputString)
    {
        k = 1;
    }
    else
    {
        k = (type == FixedStrings_strWorkshopPowerOutputString) ? 2 : 0;
    }
    if (k || type == FixedStrings_strWorkshopSnapPointString)
    {
        if (k == kind)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140200030

// @f4 0x140200070
// SplineUtils::GetSplineSnapPointLocation   workshop.cpp:1523
namespace f4m_140200080 {
// src: PC_PDB_2019 0x140200080

struct BSFixedString_200080 { const char* data; };
struct NiTransform_200080 { float rot[12]; float trans[3]; float scale; };

class TESObjectREFR
{
public:
    void** vtbl;
    unsigned char pad[0xc8];
    unsigned int fD0, fD4, fD8;
};

extern BSFixedString_200080 BSConnectPoint_Parents_TagS;
extern unsigned int DAT_1458e0af8;
extern BSFixedString_200080 DAT_1458e0af0;
extern unsigned char ForEachConnectPoint_20_destroy_parentNameStr_2[];
extern float DAT_142c48d60;

void TESObjectREFR_GetTransform(TESObjectREFR* obj, NiTransform_200080* out);
void* NiObjectNET_GetExtraData(void* obj, const BSFixedString_200080* name);
void BSFixedString_ctor(BSFixedString_200080* str, const char* text);
void atexit_f(void* fn);
void BSTArray_ForEach_2(void* target, void** args);

void SplineUtils_GetSplineSnapPointLocation(TESObjectREFR* obj, unsigned int linkType, unsigned int* out)
{
    out[0] = obj->fD0;
    out[1] = obj->fD4;
    out[2] = obj->fD8;

    TESObjectREFR* parent = ((TESObjectREFR* (*)())obj->vtbl[0x8c])();
    if (parent == 0)
        return;

    NiTransform_200080 transform;
    transform.scale = 1.0f;
    TESObjectREFR_GetTransform(obj, &transform);

    void* holder;
    void** args[5];
    args[0] = (void**)&linkType;
    args[1] = (void**)&parent;
    args[2] = (void**)obj;
    args[3] = (void**)out;
    args[4] = (void**)&transform;

    (&holder)[0] = 0;
    TESObjectREFR* parent2 = ((TESObjectREFR* (*)(TESObjectREFR*))obj->vtbl[0x8c])(obj);
    if (parent2 == 0)
        return;

    void* extra = NiObjectNET_GetExtraData(parent2, &BSConnectPoint_Parents_TagS);
    if (extra == 0)
        return;

    if ((DAT_1458e0af8 & 1) == 0) {
        DAT_1458e0af8 |= 1;
        BSFixedString_ctor(&DAT_1458e0af0, "WorkshopConnectPoints");
        atexit_f(ForEachConnectPoint_20_destroy_parentNameStr_2);
    }

    void** indirect[2];
    indirect[0] = &holder;
    indirect[1] = (void**)args;
    BSTArray_ForEach_2((void*)((unsigned char*)extra + 0x18), (void**)indirect);
}
}   // namespace f4m_140200080

// @f4 0x140200990
// SplineUtils::HasSplineBetweenReferences   workshop.cpp:1700
namespace f4m_1402009a0 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void ReleaseObject();

    long countAndFlags;
};

struct LinkedReferenceList;
struct WorldReference
{
    void* dispatch;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t formState;
    ReferenceCounter counter;
    unsigned char referenceData[0xd0];
    LinkedReferenceList* linkedReferences;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct ReferencePointer
{
    WorldReference* reference;

    ReferencePointer() : reference(0) {}

    static void Release(WorldReference* object)
    {

        if (object)
        {
            ReferenceCounter* counter = &object->counter;
            if (!(_InterlockedDecrement(&counter->countAndFlags) & 0x3ff))
            {
                counter->ReleaseObject();
            }
        }
    }
};

struct LinkedReferenceQuery
{
    const ReferenceHandle* source;
    const ReferenceHandle* target;
    uint32_t* matches;
    uint32_t* visited;
    bool* found;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, ReferencePointer* resolved);
void ExtraDataList_ForEachPowerLink(LinkedReferenceList* list, const LinkedReferenceQuery* query);

bool SplineUtils_HasSplineBetweenReferences(const ReferenceHandle& source, const ReferenceHandle& target, uint32_t requiredMatches)
{
    uint32_t matches = 0;
    uint32_t visited = 0;
    bool found = false;
    ReferenceHandle targetHandle = target;
    ReferenceHandle sourceHandle = source;
    ReferencePointer reference;
    BSPointerHandleManagerInterface_GetSmartPointer(&sourceHandle, &reference);
    WorldReference* object = reference.reference;
    if (object)
    {
        LinkedReferenceList* list = object->linkedReferences;
        LinkedReferenceQuery query = { &sourceHandle, &targetHandle, &matches, &visited, &found };
        ExtraDataList_ForEachPowerLink(list, &query);
    }
    const bool hasMatch = found;
    ReferencePointer::Release(object);
    if (hasMatch && (!requiredMatches || matches == requiredMatches))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1402009a0

// @f4 0x140200a80
// SplineUtils::GetEndPointsForSpline   workshop.cpp:1720
namespace f4m_140200a90 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void ExtraDataList_ForEachPowerLink_2(void* self, void* args);

extern "C" void SplineUtils_GetEndPointsForSpline(void* self, uint32_t* out1, uint32_t* out2, uint32_t* out3, uint64_t arg5)
{
    uint32_t value = BSUntypedPointerHandle_hNull;
    uint64_t args[4];
    args[0] = reinterpret_cast<uint64_t>(out1);
    args[1] = reinterpret_cast<uint64_t>(out2);
    *out3 = value;
    args[2] = reinterpret_cast<uint64_t>(out3);
    *out1 = BSUntypedPointerHandle_hNull;
    args[3] = arg5;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100);
    ExtraDataList_ForEachPowerLink_2(target, args);
}
}   // namespace f4m_140200a90

// @f4 0x140200e40
// SplineUtils::ConnectSpline   workshop.cpp:1800
namespace f4m_140200e50 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
extern uint64_t DAT_1458dff40;
void ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
uint64_t ExtraDataList_GetLinkedRef(uint64_t, uint64_t, uint8_t);

void SplineUtils_ConnectSpline(int64_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4,
                  int64_t *argument5)

{
  int64_t *value1;
  
  ExtraDataList_AddPowerLink((uint64_t)(argument1[0x20]),(uint64_t)(argument5),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument3[0x20]),(uint64_t)(argument5),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x68)))((uint64_t)(argument3), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument5[0x20]),(uint64_t)(argument1),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback3*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument5[0x20]),(uint64_t)(argument3),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback4*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  value1 = (int64_t *)ExtraDataList_GetLinkedRef((uint64_t)(argument1[0x20]),(uint64_t)(DAT_1458dff40),(uint8_t)(1));
  if (value1 != (int64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x68)))((uint64_t)(value1), (uint64_t)(0x200));
  }
  return;
}
}   // namespace f4m_140200e50

// @f4 0x140200f40
// SplineUtils::DisconnectSpline   workshop.cpp:1818
namespace f4m_140200f50 {
struct InventoryOwner;
struct ExtraDataList;
struct InventoryEntry;
struct Reference;
struct SpinLock;

void ExtraDataList_ForEachPowerLink_3(InventoryOwner* owner, Reference* const* reference);
void BSReadWriteLock_LockForWrite(SpinLock* lock);
void BSReadWriteLock_UnlockWrite(SpinLock* lock);
void BaseExtraList_RemoveExtra(ExtraDataList* list, uint8_t type);
Reference* ExtraDataList_GetLinkedRef(InventoryOwner* owner, InventoryEntry* entry, bool create);
extern InventoryEntry* DAT_1458dff40;

struct ExtraDataList
{
    void* head;
    void* presence;
    void* allocator;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct InventoryOwner
{
    void* vtable;
    ExtraDataList extraData;
    SpinLock lock;
};

struct ExtraDataGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct ReferenceChanges
{
    void (*precedingMethods[13])(Reference*);
    void (*MarkChanged)(Reference*, uint32_t);
};

struct Reference
{
    ReferenceChanges* methods;
    uint8_t referenceData[0xf8];
    InventoryOwner* inventory;
};

void SplineUtils_DisconnectSpline(Reference* reference)
{
    Reference* trackedReference = reference;
    ExtraDataList_ForEachPowerLink_3(reference->inventory, &trackedReference);

    InventoryOwner* inventory = reference->inventory;
    ExtraDataGuard guard;
    guard.Enter(&inventory->lock);
    BaseExtraList_RemoveExtra(&inventory->extraData, 0xd0);
    guard.Leave();

    reference->methods->MarkChanged(reference, 0x200);
    Reference* related = ExtraDataList_GetLinkedRef(reference->inventory, DAT_1458dff40, true);
    if (related)
        related->methods->MarkChanged(related, 0x200);
}
}   // namespace f4m_140200f50
