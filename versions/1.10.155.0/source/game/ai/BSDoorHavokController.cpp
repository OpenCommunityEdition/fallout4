#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>

// @f4 0x140e90a70
// BSDoorHavokController::CopyMembers   bsdoorhavokcontroller.cpp:170
namespace f4m_140e90a80 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void NiTimeController_CopyMembers();

void BSDoorHavokController_CopyMembers(void*, Arg1* apArg1)
{
	NiTimeController_CopyMembers();
	apArg1->u10 = apArg1->u10 & 0xfff7;
}
}   // namespace f4m_140e90a80

// @f4 0x140e90aa0
// BSDoorHavokController::BSDoorHavokController   bsdoorhavokcontroller.cpp:40
namespace f4m_140e90ab0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142d42bf8[];
void NiTimeController_ctor(Object* apThis);

Object* BSDoorHavokController_ctor(Object* apThis)
{
	NiTimeController_ctor(apThis);
	apThis->pVtable = DAT_142d42bf8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140e90ab0

// @f4 0x140e90af0
// BSDoorHavokController::AttachController   bsdoorhavokcontroller.cpp:52
namespace f4m_140e90b00 {
extern "C" void* NiObjectNET_GetController(void* self, void* type);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t align, bool a);
extern "C" void NiTimeController_ctor(void* self);
extern "C" void* BSDoorHavokController_ms_RTTI;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142d42bf8;

struct Cls_140e90b00 {
    uint8_t unk00[0x10];
    uint16_t flags;
    uint8_t unk12[0x36];
    uint8_t unk48;
};

extern "C" void BSDoorHavokController_AttachController(Cls_140e90b00* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(r);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[4])(r);
    if (obj == nullptr) {
        return;
    }
    void* found = NiObjectNET_GetController(obj, &BSDoorHavokController_ms_RTTI);
    if (found != nullptr) {
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(found) + 0x10) |= 8;
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(found) + 0x48) = 1;
        return;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    void* nb;
    if (mem != nullptr) {
        NiTimeController_ctor(mem);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(mem) + 0x48) = 0;
        *reinterpret_cast<void**>(mem) = &DAT_142d42bf8;
        nb = mem;
    } else {
        nb = nullptr;
    }
    void** nvtbl = *reinterpret_cast<void***>(nb);
    reinterpret_cast<void(*)(void*, void*)>(nvtbl[0x2b])(nb, obj);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(nb) + 0x10) |= 8;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(nb) + 0x48) = 1;
}
}   // namespace f4m_140e90b00

// @f4 0x140e90be0
// BSDoorHavokController::Update   bsdoorhavokcontroller.cpp:83
namespace f4m_140e90bf0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4();
};

extern unsigned char imp_LeaveCriticalSection[];
extern unsigned char imp_EnterCriticalSection[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char FixedStrings_strOpenString;
extern unsigned char FixedStrings_strCloseString[];
extern unsigned char DAT_145ac7a68[];
extern unsigned char DAT_145ac7a70[];
extern unsigned char BSDoorHavokController_ListCritSection[];
extern "C" __int64 NiControllerManager_GetSequenceByName(__int64, __int64);
extern "C" __int64 TESObjectREFR_FindReferenceFor3D(__int64);
extern "C" __int64 MemoryManager_Allocate(__int64, int, int, int);
__declspec(noalias) void MemoryManager_UpdateInitState(__int64, __int64);
extern "C" __int64 NiControllerManager_GetNiControllerManager(__int64);

void BSDoorHavokController_Update(__int64 a0, int unusedArg2)
{
    unsigned int v1004;
    
    unsigned char v1006;
    __int64 v1008;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1030;
    
    __int64 v1040;
    
    __int64 v1046;
    __int64 v1055;
    
    __int64 v1061;
    unsigned int v1070;
    __int64 v1071;
    __int64 v1076;
    
    __int64 v1086;
    __int64 v1100;
    __int64 v1101;
    unsigned int v1115;
    __int64 v1116;
    unsigned int v1117;
    unsigned int v1118;
    __int64 v1123;
    __int64 v1133;
    __int64 v1132;
    __int64 v1134;
    __int64 v1135;
    unsigned char t1;
    v1004 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 16));
    
    v1006 = (unsigned char)((unsigned char)(v1004) >> (unsigned char)3);
    t1 = (v1006 & (unsigned char)1);
    if ((v1006 & t1) != (unsigned char)0) {
        if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 72) != (unsigned char)0) {
            *(unsigned char*)((char*)((__int64)(a0)) + 72) = (unsigned char)((unsigned char)0);
            return;
        }
        v1008 = (__int64)((*(__int64*)((char*)((__int64)(a0)) + 56)));
        if (v1008 != (__int64)0) {
            (*(__int64*)((char*)(v1008)));
            v1014 = (__int64)((vc0*)(v1008))->s4();
            v1023 = (__int64)(v1014);
            if (v1014 == (__int64)0) goto L140e90c51;
            if ((unsigned short)*(unsigned short*)((char*)(v1014) + 306) <= (unsigned short)0) goto L140e90c51;
            auto t2 = *(__int64*)((char*)(v1014) + 296);
            v1024 = (__int64)(t2);
            v1025 = (__int64)(*(__int64*)((char*)(v1024)));
            goto L140e90c53;
        }
        v1023 = (unsigned int)((int)0);
        L140e90c51:;
        v1025 = (unsigned int)((unsigned int)0);
        L140e90c53:;
        v1030 = (__int64)NiControllerManager_GetNiControllerManager((__int64)(v1025));
        
        if (v1030 != (__int64)0) {
            v1040 = (__int64)((__int64)(&FixedStrings_strOpenString));
            
            v1046 = (__int64)NiControllerManager_GetSequenceByName((__int64)(v1030), (__int64)(v1040));
            if (v1046 != (__int64)0) {
                if ((int)*(int*)((char*)(v1046) + 104) != (int)1) {
                    v1055 = (__int64)((__int64)FixedStrings_strCloseString);
                    
                    v1061 = (__int64)NiControllerManager_GetSequenceByName((__int64)(v1030), (__int64)(v1055));
                    if (v1061 != (__int64)0) {
                        if ((int)*(int*)((signed char*)(v1061) + 104) != (int)1) {
                            v1070 = (unsigned int)((int)65527);
                            v1071 = (__int64)(v1023);
                            *(unsigned short*)((char*)(a0) + 16) &= (unsigned short)(v1070);
                            v1076 = (__int64)TESObjectREFR_FindReferenceFor3D((__int64)(v1071));
                            
                            if (v1076 != (__int64)0) {
                                v1086 = (__int64)((__int64)BSDoorHavokController_ListCritSection);
                                ((void (*)(__int64))((__int64)(*(__int64*)imp_EnterCriticalSection)))((__int64)(v1086));
                                if ((__int64)(*(__int64*)DAT_145ac7a68) != (__int64)0) {
                                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                                        v1100 = (__int64)((__int64)DAT_1438cce00);
                                        v1101 = ((__int64)DAT_1438cc980);
                                        MemoryManager_UpdateInitState((__int64)(v1101), (__int64)(v1100));
                                    }
                                    v1115 = (int)((unsigned int)0);
                                    v1116 = (__int64)((__int64)DAT_1438cc980);
                                    v1117 = (unsigned int)((unsigned int)0);
                                    v1118 = (unsigned int)(v1115 + (unsigned int)16);
                                    v1123 = (__int64)MemoryManager_Allocate((__int64)(v1116), (int)((int)(v1118)), (int)((int)(v1117)), (int)((int)(v1115)));
                                    v1132 = (__int64)(v1123);
                                    if (v1123 != (__int64)0) {
                                        v1133 = (__int64)((__int64)(*(__int64*)DAT_145ac7a68));
                                        *(__int64*)((char*)(v1123) + 8) = (__int64)((__int64)0);
                                        *(__int64*)((char*)(v1123)) = (__int64)(v1133);
                                    } else {
                                        v1132 = (unsigned int)((unsigned int)0);
                                    }
                                    v1134 = (__int64)((__int64)(*(__int64*)DAT_145ac7a70));
                                    *(__int64*)((char*)(v1132) + 8) = (__int64)(v1134);
                                    *(__int64*)DAT_145ac7a70 = (__int64)(v1132);
                                }
                                *(__int64*)DAT_145ac7a68 = (__int64)(v1076);
                                v1135 = (__int64)((__int64)BSDoorHavokController_ListCritSection);
                                ((void (*)(__int64))((__int64)(*(__int64*)imp_LeaveCriticalSection)))((__int64)(v1135));
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140e90bf0

// @f4 0x140e90d60
// BSDoorHavokController::ReenableDoors   bsdoorhavokcontroller.cpp:130
namespace f4m_140e90d70 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
void BSSimpleList_dtor(BSSimpleList<class TESObjectREFR*>* node) throw();

class TESObjectREFR
{
public:
    virtual void v0();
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
    virtual void Reenable();
};

extern BSSimpleList<TESObjectREFR*> DAT_145ac7a68;   // DoorsToReenable

class BSDoorHavokController
{
public:
    static void ReenableDoors();
};

// src: PC_PDB_2019 0x140e90d70
void BSDoorHavokController::ReenableDoors()
{
    BSSimpleList<TESObjectREFR*>* node = DAT_145ac7a68.m_pkNext;
    TESObjectREFR* item = DAT_145ac7a68.m_item;
    while (node || item)
    {
        item->Reenable();
        node = DAT_145ac7a68.m_pkNext;
        if (node)
        {
            DAT_145ac7a68.m_pkNext = node->m_pkNext;
            DAT_145ac7a68.m_item = node->m_item;
            node->m_pkNext = 0;
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        else
        {
            DAT_145ac7a68.m_item = 0;
        }
        item = DAT_145ac7a68.m_item;
        node = DAT_145ac7a68.m_pkNext;
    }
}
}   // namespace f4m_140e90d70

// @f4 0x140e90e10
// BSDoorHavokController::ReleaseDoor   bsdoorhavokcontroller.cpp:144
namespace f4m_140e90e20 {
// src: PC_PDB_2019 0x140e90e20
class TESObjectREFR;extern BSSimpleList<TESObjectREFR*>DAT_145ac7a68;
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap DAT_1438cc980;void BSSimpleList_dtor(BSSimpleList<TESObjectREFR*>*);
class BSDoorHavokController:public BSSimpleList<TESObjectREFR*>{public:static void ReleaseDoor(TESObjectREFR*);};
void BSDoorHavokController::ReleaseDoor(TESObjectREFR*apSetting){if(apSetting){BSSimpleList<TESObjectREFR*>*next=DAT_145ac7a68.m_pkNext;if(next||DAT_145ac7a68.m_item){BSSimpleList<TESObjectREFR*>*current=&DAT_145ac7a68;BSSimpleList<TESObjectREFR*>*previous=current;while(current){if(current->m_item==apSetting)break;previous=current;current=current->m_pkNext;}if(current){if(current==&DAT_145ac7a68){if(next){DAT_145ac7a68.m_pkNext=next->m_pkNext;DAT_145ac7a68.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_dtor(next);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(next,false);}else DAT_145ac7a68.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_dtor(current);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(current,false);}}}
}}
}   // namespace f4m_140e90e20

// @f4 0x140e90f40
// BSDoorHavokController::TargetIsRequiredType   bsdoorhavokcontroller.cpp:152
namespace f4m_140e90f50 {
struct T {
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void* r4();
};
struct A {
    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30;
    T* unk38;
};
bool BSDoorHavokController_TargetIsRequiredType(A* self) {
    T* t = self->unk38;
    return t ? t->r4() != nullptr : false;
}
}   // namespace f4m_140e90f50

// @f4 0x140e90f80
// <lambda_dc15e7d02b2cbff3ad72069ede635956>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e90f90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dc15e7d0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e90f90

// @f4 0x140e91000
// <lambda_ad5662b770eb3cb2aaf2e7aa663bd228>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e91010 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ad5662b7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e91010

// @f4 0x140e91090
// <lambda_92620c8a95663916a1ea564677a1193c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e910a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92620c8a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e910a0

// @f4 0x140e910e0
// <lambda_92620c8a95663916a1ea564677a1193c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e910f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92620c8a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e910f0

// @f4 0x140e91160
// <lambda_bda9dc37ce992a2a5542276ef8f4ef5e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e91170 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_bda9dc37_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e91170

// @f4 0x140e91180
// <lambda_bda9dc37ce992a2a5542276ef8f4ef5e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e91190 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_bda9dc37(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e91190

// @f4 0x140e911b0
// BSDoorHavokController::`scalar deleting destructor'
namespace f4m_140e911c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSDoorHavokController, vtable slot 0 is its scalar deleting destructor)
class BSDoorHavokController
{
public:
	virtual ~BSDoorHavokController() { NiTimeController_dtor(this); }

	void* BSDoorHavokController_scalar_deleting_destructor(unsigned int flags);
};

void* BSDoorHavokController::BSDoorHavokController_scalar_deleting_destructor(unsigned int flags)
{
	this->BSDoorHavokController::~BSDoorHavokController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e911c0

// @f4 0x140e91210
// BSDoorHavokController::GetRTTI   bsdoorhavokcontroller.h:45
namespace f4m_140e91220 {
struct NiRTTI;
extern const NiRTTI BSDoorHavokController_ms_RTTI;

class BSDoorHavokController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDoorHavokController::GetRTTI() const
{
    return &BSDoorHavokController_ms_RTTI;
}
}   // namespace f4m_140e91220

// @f4 0x142aa93f0
// `dynamic initializer for 'BSDoorHavokController::ListCritSection''   bsdoorhavokcontroller.cpp:33
namespace f4m_142aa9400 {
extern unsigned char BSDoorHavokController_ListCritSection[];
extern unsigned char destroy_ListCritSection[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_ListCritSection()
{
    InitializeCriticalSection(&BSDoorHavokController_ListCritSection);
    atexit_f((void (*)())&destroy_ListCritSection);
}
}   // namespace f4m_142aa9400

// @f4 0x142aa9440
// `dynamic initializer for 'BSDoorHavokController::ms_RTTI''   bsdoorhavokcontroller.cpp:36
namespace f4m_142aa9450 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSDoorHavokController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSDoorHavokController; registers this Gamebryo type.
void RegisterType_BSDoorHavokController()
{
    NiRTTI_ctor(&BSDoorHavokController_ms_RTTI, "BSDoorHavokController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142aa9450

// @f4 0x142aa9460
// `anonymous namespace'::`dynamic initializer for 'DoorsToReenable''   bsdoorhavokcontroller.cpp:31
namespace f4m_142aa9470 {
void destroy_DoorsToReenable();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_DoorsToReenable()
{
    atexit_f(destroy_DoorsToReenable);
}
}   // namespace f4m_142aa9470

// @f4 0x142aa9470
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9480 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9480

// @f4 0x142bdff80
// `dynamic atexit destructor for 'BSDoorHavokController::ListCritSection''
namespace f4m_142bdff90 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSDoorHavokController_ListCritSection;

void destroy_ListCritSection_2()
{
    DeleteCriticalSection(&BSDoorHavokController_ListCritSection);
}
}   // namespace f4m_142bdff90

// @f4 0x142bdffb0
// `anonymous namespace'::`dynamic atexit destructor for 'DoorsToReenable''
namespace f4m_142bdffc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7a68;
void BSSimpleList_dtor(void *object);

void destroy_DoorsToReenable() { BSSimpleList_dtor(&DAT_145ac7a68); }
}   // namespace f4m_142bdffc0
