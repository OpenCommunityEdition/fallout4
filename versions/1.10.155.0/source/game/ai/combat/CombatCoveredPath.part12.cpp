#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <float.h>
#include <cstdint>

// @f4 0x1408ab580
// CombatCoveredPath::Update   combatcoveredpath.cpp:119
namespace f4m_1408ab590 {
void CombatCoveredPath_UpdateCover(__int64);
void CombatCoveredPath_UpdateCoveredPath(__int64);
void CombatCoveredPath_UpdateQueuedPath(__int64);
void CombatPath_Update(__int64);
void CombatPath_SetLastState(__int64, int);

void CombatCoveredPath_Update(__int64 obj)
{
    unsigned int value;
    value = *(int*)((char*)obj + 0x14);
    if (value + -4 > 2) {
        CombatPath_SetLastState(obj, value);
        if ((((unsigned int)*(int*)((char*)obj + 0x40) - 7) & -3) != 0) {
            if (*(__int64*)((char*)obj + 0x48) != 0) {
                CombatCoveredPath_UpdateCoveredPath(obj);
                return;
            }
            if (*(__int64*)((char*)obj + 0x50) == 0) goto done;
            if (((unsigned char)((unsigned int)*(int*)((char*)obj + 0x38) >> 13) & 1) == 0) goto done;
            CombatCoveredPath_UpdateCover(obj);
            return;
        }
        CombatCoveredPath_UpdateQueuedPath(obj);
        return;
    }
    if (value != 4) goto done2;
    done:
    CombatPath_Update(obj);
    return;
    done2:
    return;
}
}   // namespace f4m_1408ab590

// @f4 0x1408ab610
// CombatCoveredPath::Queue   combatcoveredpath.cpp:597
namespace f4m_1408ab620 {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x40; virtual slot 26 cancels it.
class StatedRequest_40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x28];
    uint32_t outerState;    // 40
};

void CombatPath_SetState(StatedRequest_40* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatCoveredPath_Queue(StatedRequest_40* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace f4m_1408ab620

// @f4 0x1408ab650
// CombatCoveredPath::Start   combatcoveredpath.cpp:580
namespace f4m_1408ab660 {
struct CombatCoveredPath;
struct Object2;

struct CombatCoveredPath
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
    virtual Object2* vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x28];
    int m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x144];
    unsigned int m144; // +0x144
};

void CombatCoveredPath_BeginPath(CombatCoveredPath*);
void* CombatPath_SetState(CombatCoveredPath*, int);

void CombatCoveredPath_Start(CombatCoveredPath* apThis)
{
    int value3;
    void* result;
    Object2* result2;
    void* result3;
    if (apThis->m40 != 8)
    {
        if (((unsigned int)(apThis->m14 - 5)) > 1)
        {
            result = apThis->vf26();
        }
        if (apThis->m14 == 2)
        {
            result2 = (Object2*)apThis->vf17();
            if (!((((uint8_t)(result2->m144 >> 1) & 1)) == 0 || ((*(unsigned char*)&result2->m144) & 1) == 0))
            {
                value3 = 2;
                goto L_55;
            }
        }
        value3 = 1;
        L_55: ;
        result3 = CombatPath_SetState(apThis, value3);
        apThis->m40 = 7;
        return;
    }
    CombatCoveredPath_BeginPath(apThis);
}
}   // namespace f4m_1408ab660

// @f4 0x1408ab7a0
// CombatCoveredPath::GetPathDestination   combatcoveredpath.cpp:638
namespace f4m_1408ab7b0 {
class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (pointer types and intrusive policy)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 (template name); storage and count use the shared array bases.
template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 (class layout)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 (class name); location and stride inferred from indexing.
class BSPathingNode
{
public:
    BSPathingLocation Location;

private:
    uint64_t unresolved030, unresolved038, unresolved040;
};

// src: PC_PDB_2019 (class and method names); array layout inferred from its allocator and count.
class BSPathingSolution
{
public:
    BSPathingNode* GetLastNode()
    {
        if (nodes.GetSize() == 0)
            return nullptr;
        return &nodes[nodes.GetSize() - 1];
    }

private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

// src: PC_PDB_2019 (class name); solution field inferred from its node array.
class CombatPathingRequest
{
private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088, unresolved090, unresolved098;
    uint64_t unresolved0A0, unresolved0A8, unresolved0B0, unresolved0B8;
    uint64_t unresolved0C0, unresolved0C8, unresolved0D0, unresolved0D8;
    uint64_t unresolved0E0, unresolved0E8, unresolved0F0, unresolved0F8;
    uint64_t unresolved100, unresolved108, unresolved110, unresolved118;
    uint64_t unresolved120, unresolved128, unresolved130, unresolved138;
    uint64_t unresolved140, unresolved148, unresolved150, unresolved158;
    uint64_t unresolved160, unresolved168;

public:
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 (class and destination member); request accessor inferred from use.
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual const CombatPathingRequest* GetPathingRequest() const;

private:
    uint64_t unresolved008, unresolved010, unresolved018, unresolved020;
    uint64_t unresolved028, unresolved030, unresolved038;
};

// src: PC_PDB_2019 (class layout)
class CombatCoveredPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

private:
    uint32_t eInternalState;
    NiPointer<CombatPath> spCoveredPath;
};

// src: PC_PDB_2019 0x1408ab7b0
bool CombatCoveredPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    const CombatPath& basePath = *this;
    const CombatPath* coveredPath = spCoveredPath;
    bool foundDestination = true;
    if (coveredPath)
    {
        const CombatPathingRequest& request = *coveredPath->GetPathingRequest();
        arDestination = request.spSolution->GetLastNode()->Location;
    }
    else
    {
        foundDestination = basePath.CombatPath::GetPathDestination(arDestination);
    }

    return foundDestination;
}
}   // namespace f4m_1408ab7b0

// @f4 0x1408ab960
// CombatCoveredPath::CheckFinalPathSegment   combatcoveredpath.cpp:687
namespace f4m_1408ab970 {
// src: reasoned name. An object tested before the general check: flags at +0x38, a kind at +0x40 and two links.
struct GatedObject {
    char unk00[0x38];
    uint32_t flags;  // 38
    char unk3C[4];
    int32_t kind;    // 40
    char unk44[4];
    void* first;     // 48
    void* second;    // 50

    bool IsHeld() const { return (flags >> 13) & 1; }
};

bool CombatPath_CheckFinalPathSegment(GatedObject* object);  // the general check

// src: reasoned name. False while the object is linked (or held through its second link) or of kind 7; else the
// general check.
bool CombatCoveredPath_CheckFinalPathSegment(GatedObject* object)
{
    if (object->first || (object->second && object->IsHeld())) {
        return false;
    }
    if (object->kind != 7) {
        return CombatPath_CheckFinalPathSegment(object);
    }
    return false;
}
}   // namespace f4m_1408ab970

// @f4 0x1408abc60
// CombatCoveredPath::SaveGame   combatcoveredpath.cpp:695
namespace f4m_1408abc70 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	Member70_Object k70;
};

void CombatPath_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatObjectT_Save_2(unsigned __int64, unsigned __int64);
unsigned __int64 AITimer_SaveGame(void*, unsigned __int64);
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);

void CombatCoveredPath_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPath_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u48);
	CombatObjectT_Save(auiArg1, apThis->u50);
	CombatObjectT_Save(auiArg1, apThis->u58);
	CombatObjectT_Save(auiArg1, apThis->u60);
	CombatObjectT_Save_2(auiArg1, apThis->u68);
	unsigned __int64 r6 = AITimer_SaveGame(&apThis->k70, auiArg1);
	unsigned __int64 v0 = r6;
	BGSSaveGameBuffer_SaveDataEndian(auiArg1, &apThis->k40, 4, 4, 0);
}
}   // namespace f4m_1408abc70

// @f4 0x1408abcf0
// CombatCoveredPath::LoadGame   combatcoveredpath.cpp:711
namespace f4m_1408abd00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};
struct vc5 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction[];
extern unsigned char CombatEventT_uiEventID[];
__int64 BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 CombatEventSource_Register(__int64, int, __int64);
void CombatPtr_ctor(__int64, __int64);
void BGSLoadGameBuffer_LoadDataEndian(__int64, __int64, int, int);
void AITimer_LoadGame(__int64, __int64);
__int64 CombatObjectT_Load(__int64);
__int64 CombatObjectT_Load_2(__int64);
void CombatPath_LoadGame();

void CombatCoveredPath_LoadGame(__int64 a0, __int64 a1)
{
    struct { __int64 q[5]; } lframe;
    
    
    
    __int64 v1024;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;
    
    __int64 v1054;
    __int64 v1063;
    __int64 v1064;
    
    __int64 v1083;
    __int64 v1092;
    __int64 v1093;
    
    __int64 v1112;
    __int64 v1121;
    __int64 v1122;
    
    __int64 v1141;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;
    
    unsigned int v1180;
    __int64 v1181;
    
    
    unsigned int v1197;
    __int64 v1198;
    __int64 v1199;
    int v_lh0;
    __int64 v1204;
    __int64 v1213;
    unsigned int v1214;
    __int64 v1215;
    
    unsigned int v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1246;
    unsigned int v1248;
    __int64 v1249;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t16;
    int t18;
    __int64 t20;
    int t22;
    __int64 t28;
    int t30;
    __int64 t32;
    int t34;
    __int64 t40;
    int t42;
    __int64 t44;
    int t46;
    __int64 t52;
    int t54;
    __int64 t56;
    int t58;
    unsigned char t72;
    __int64 t79;
    unsigned int t81;
    
    
    CombatPath_LoadGame();
    
    v1024 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1033 = (__int64)(*(__int64*)((char*)(a0) + 72));
    v1034 = (unsigned int)((int)(-1));
    if (v1033 != v1024) {
        if (v1024 != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(v1024) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(a0) + 72) = (__int64)(v1024);
        if (v1033 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1033) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1035 = (__int64)(*(__int64*)((char*)(v1033)));
                ((vc0*)(v1033))->s1();
            }
        }
    }
    
    v1054 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1063 = (__int64)(*(__int64*)((char*)(a0) + 80));
    if (v1063 != v1054) {
        if (v1054 != (__int64)0) {
            t16 = (__int64)((__int64)&*(int*)((char*)(v1054) + 8));
            t18 = (int)_InterlockedIncrement((long*)(t16));
        }
        *(__int64*)((char*)(a0) + 80) = (__int64)(v1054);
        if (v1063 != (__int64)0) {
            t20 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t22 = (int)_InterlockedDecrement((long*)(t20));
            if (t22 == (int)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1063)));
                ((vc1*)(v1063))->s1();
            }
        }
    }
    
    v1083 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1092 = (__int64)(*(__int64*)((char*)(a0) + 88));
    if (v1092 != v1083) {
        if (v1083 != (__int64)0) {
            t28 = (__int64)((__int64)&*(int*)((char*)(v1083) + 8));
            t30 = (int)_InterlockedIncrement((long*)(t28));
        }
        *(__int64*)((char*)(a0) + 88) = (__int64)(v1083);
        if (v1092 != (__int64)0) {
            t32 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            t34 = (int)_InterlockedDecrement((long*)(t32));
            if (t34 == (int)0) {
                v1093 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc2*)(v1092))->s1();
            }
        }
    }
    
    v1112 = (__int64)CombatObjectT_Load((__int64)(a1));
    v1121 = (__int64)(*(__int64*)((char*)(a0) + 96));
    if (v1121 != v1112) {
        if (v1112 != (__int64)0) {
            t40 = (__int64)((__int64)&*(int*)((char*)(v1112) + 8));
            t42 = (int)_InterlockedIncrement((long*)(t40));
        }
        *(__int64*)((char*)(a0) + 96) = (__int64)(v1112);
        if (v1121 != (__int64)0) {
            t44 = (__int64)((__int64)&*(int*)((char*)(v1121) + 8));
            t46 = (int)_InterlockedDecrement((long*)(t44));
            if (t46 == (int)0) {
                v1122 = (__int64)(*(__int64*)((char*)(v1121)));
                ((vc3*)(v1121))->s1();
            }
        }
    }
    
    v1141 = (__int64)CombatObjectT_Load_2((__int64)(a1));
    v1150 = (__int64)(*(__int64*)((char*)(a0) + 104));
    if (v1150 != v1141) {
        if (v1141 != (__int64)0) {
            t52 = (__int64)((__int64)&*(int*)((char*)(v1141) + 8));
            t54 = (int)_InterlockedIncrement((long*)(t52));
        }
        *(__int64*)((char*)(a0) + 104) = (__int64)(v1141);
        if (v1150 != (__int64)0) {
            t56 = (__int64)((__int64)&*(int*)((char*)(v1150) + 8));
            t58 = (int)_InterlockedDecrement((long*)(t56));
            if (t58 == (int)0) {
                v1151 = (__int64)(*(__int64*)((char*)(v1150)));
                ((vc4*)(v1150))->s1();
            }
        }
    }
    v1165 = (__int64)(a0 + (__int64)112);
    
    AITimer_LoadGame((__int64)(v1165), (__int64)(a1));
    v1180 = (unsigned int)((int)4);
    v1181 = (__int64)(a0 + (__int64)64);
    
    
    BGSLoadGameBuffer_LoadDataEndian((__int64)(a1), (__int64)(v1181), (int)((int)(v1180)), (int)((int)(v1180)));
    v1197 = (unsigned int)(*(unsigned int*)((char*)(a0) + 16));
    v1198 = (__int64)((__int64)&lframe);
    v1199 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1197);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    v1204 = (__int64)BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1199), (__int64)(v1198));
    v1213 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1213 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1213) + 808) != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(a0) + 80) != (__int64)0) {
                v1214 = (unsigned int)(*(unsigned int*)((char*)(a0) + 56));
                unsigned int v1214b = v1214 >> 13;
                t72 = (unsigned char)((unsigned char)(v1214b) & (unsigned char)1);
                if (t72 != (unsigned char)0) {
                    v1215 = (__int64)((__int64)&lframe + (__int64)16);
                    
                    CombatPtr_ctor((__int64)(v1215), (__int64)(a0));
                    v1230 = (unsigned int)((int)(*(int*)CombatEventT_uiEventID));
                    v1231 = (__int64)((__int64)CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction);
                    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1231);
                    v1232 = (__int64)(*(__int64*)((char*)(v1213) + 808));
                    v1233 = (__int64)((__int64)&lframe + (__int64)16);
                    v1204 = (__int64)CombatEventSource_Register((__int64)(v1232), (int)((int)(v1230)), (__int64)(v1233));
                }
            }
        }
        v1246 = (__int64)(v1213 + (__int64)32);
        t79 = (__int64)((__int64)&*(int*)((char*)(v1246) + 8));
        v1248 = (int)_InterlockedDecrement((long*)(t79));
        t81 = (unsigned int)(v1248 & (unsigned int)1023);
        if (t81 == (unsigned int)0) {
            v1249 = (__int64)(*(__int64*)((char*)(v1246)));
            v1204 = (__int64)((vc5*)(v1246))->s1();
        }
    }
}
}   // namespace f4m_1408abd00

// @f4 0x1408abec0
// CombatCoveredPath::UpdateCover   combatcoveredpath.cpp:279
namespace f4m_1408abed0 {
class HandleManager;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(Actor* apObject)
    {
        if (m_pObject != apObject)
        {
            Actor* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator Actor*() const { return m_pObject; }
    Actor* operator->() const { return m_pObject; }
    Actor& operator*() const { return *m_pObject; }

    Actor* m_pObject;
    Actor* unk08;
};

struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern float AITimer_fTimer;
extern float DAT_143721878;
extern float DAT_143721860;

extern "C" bool CombatCoverActorUtilities_StartAttackFromCover(Actor* actor);

struct CoverTimerType
{
    float fStartTime;
    float fTargetTime;

    void Reset(float fT, float fI) { fStartTime = fT; fTargetTime = fI; }
    void ExtendTo(float fT) { fTargetTime = fT + AITimer_fTimer - fStartTime; }
};

class CombatAimController : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    unsigned int uiFlags;

    bool IsBitSet(unsigned int uiBit) const { return (uiFlags & (1u << uiBit)) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    unsigned int uiShotsLeft;
    unsigned int uiShotsTotal;
};

class CombatPath
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle() const { return hActor; }

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

class CombatCoveredPath : public CombatPath
{
protected:
    void Repath();
    void UpdateCover();

    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    CoverTimerType CoverTimer;
};

// src: PC_PDB_2019 0x1408abed0
void CombatCoveredPath::UpdateCover()
{
    float fCurrentTime = CoverTimer.fStartTime;
    float fMaxTime = AITimer_fTimer;
    float fRemaining = fMaxTime - fCurrentTime;
    if (!(fRemaining >= CoverTimer.fTargetTime))
        return;
    CoverTimer.ExtendTo(DAT_143721878);

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);

    Actor* pActor = spactor;

    if (pActor != 0)
    {
        CombatAimController* pAim = spAimController;
        if (pAim != 0)
        {
            if (!pAim->IsBitSet(0))
            {
                goto doAttack;
            }
            if (pAim->IsBitSet(14))
            {
            doAttack:
                if (CombatCoverActorUtilities_StartAttackFromCover(pActor))
                {
                    spAimController->uiFlags &= 0xffffbfffu;
                    CoverTimer.Reset(AITimer_fTimer, DAT_143721860);
                    goto releaseActor;
                }
            }
        }
    }

    {
        CombatSuppressiveFireBehavior* pBehavior = spSuppressiveFireBehavior;
        if (pBehavior != 0)
        {
            if (!pBehavior->uiShotsLeft ||
                pBehavior->m_uiRefCount < (pBehavior->uiShotsLeft != pBehavior->uiShotsTotal ? 2u : 1u))
            {
                spSuppressiveFireBehavior = 0;
            }
            else
            {
                goto releaseActor;
            }
        }
    }
    Repath();

releaseActor:
    if (spactor.m_pObject)
        spactor.m_pObject->DecRefCount();
}
}   // namespace f4m_1408abed0

// @f4 0x1408acd50
// CombatCoveredPath::StartQueuedPath   combatcoveredpath.cpp:484
namespace f4m_1408acd60 {
class Actor;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatPathController;
class CombatSuppressiveFireBehavior;
class BSPathingRequest;

// Stand-in for the engine's ref-counted pointer (one member, no code of its own is used here).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Stand-in for the combat flag word: the accessors the combat code uses on it.
template <class T>
struct CombatFlagsT
{
    T Flags;

    bool IsSet(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void ClearFlag(T mask)
    {
        Flags &= ~mask;
    }
};

// Stand-in for the path request: only the flag word's offset is known; the rest is left as gaps.
class CombatPathingRequest
{
public:
    enum FLAG_BIT
    {
        FINISHED = 0,
        BUILT = 1,
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    CombatFlagsT<unsigned int> Flags;
};

// Stand-in for the combat object base: the virtual slots up to the path's own.
class CombatObject
{
public:
    virtual ~CombatObject() = 0;
    virtual void DeleteThis() = 0;
    virtual unsigned int GetObjectType() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadGameBuffer* buffer) = 0;

    unsigned int uiRefCount;
};

// Stand-in for the base path: virtual slots in vtable order, members at their offsets.
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };

    enum SPEED
    {
        SPEED_NONE = 0,
    };

    enum FLAG
    {
        HAS_CHILD_PATH = 2,
    };

    virtual void Update() = 0;
    virtual void Queue() = 0;
    virtual void Start() = 0;
    virtual void* GetPathDestination(unsigned int index) = 0;
    virtual bool GetPathDestination(BSPathingLocation& location) const = 0;
    virtual bool GetPathDistance(float& distance) const = 0;
    virtual bool CheckFinalPathSegment() const = 0;
    virtual bool CalculatePathLocation(float distance, NiPoint3& location) const = 0;
    virtual void SetSpeed(float speed) = 0;
    virtual void SetSpeed(SPEED speed) = 0;
    virtual void SetAccelerationDecelerationMult(float acceleration, float deceleration) = 0;
    virtual void* GetPathRequest(unsigned int index) = 0;
    virtual CombatPathingRequest* GetRequest() = 0;
    virtual BSPathingRequest* GetPathingRequest() = 0;
    virtual unsigned int GetPathType() = 0;
    virtual unsigned int GetRequestType() = 0;
    virtual void BuildRequest(CombatFlagsT<int64_t> flags) = 0;
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;

protected:
    bool StartQueuedPath();
    void SetState(STATE state);
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QFinished() const { return eState == COMPLETED || eState == FAILED; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// The covered path (the class whose function this is): members at their offsets.
class CombatCoveredPath : public CombatPath
{
protected:
    bool StartQueuedPath();

    STATE eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

// src: PC_PDB_2019 0x1408acd60
bool CombatCoveredPath::StartQueuedPath()
{
    STATE eNextState;

    if (eInternalState == NONE)
    {
        if (!QFinished())
            QueueRequest();

        if (QFollowing())
        {
            CombatPathingRequest* pRequest;
            // Q14: the request is fetched on both arms of this test (the state is NONE here); the two
            // assignments give the request pointer its own register for the flag tests below.
            if (eInternalState == NONE)
                pRequest = GetRequest();
            else
                pRequest = GetRequest();

            if (pRequest->Flags.IsSet(CombatPathingRequest::BUILT) && pRequest->Flags.IsSet(CombatPathingRequest::FINISHED))
                eNextState = FOLLOWING;
            else
                eNextState = BUILDING;
        }
        else
            eNextState = BUILDING;

        SetState(eNextState);
        eInternalState = QUEUED;
        return true;
    }

    if (CombatPath::StartQueuedPath())
    {
        eNextState = FOLLOWING;
        SetState(eNextState);
        eInternalState = eNextState;
        Flags.ClearFlag(HAS_CHILD_PATH);
        return true;
    }

    return false;
}
}   // namespace f4m_1408acd60

// @f4 0x1408ace10
// CombatCoveredPath::BeginPath   combatcoveredpath.cpp:502
namespace f4m_1408ace20 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1408ace20
{
    virtual ~NiRefObject_1408ace20();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Controller_1408ace20
{
    void CombatCoveredPath_BeginPath();
    void CombatPath_SetState(int32_t state); // sets the state
    void CombatCoveredPath_LeaveCoverLocation();
    bool CombatCoveredPath_StartCoveredPath();
    bool CombatCoveredPath_StartQueuedPath();
    void CombatCoveredPath_Repath();

    uint8_t                unk00[0x14];
    int32_t                state;     // 0x14
    uint8_t                unk18[0x28];
    int32_t                nextState; // 0x40
    uint32_t               unk44;
    void*                  target;    // 0x48
    uint8_t                unk50[8];
    NiRefObject_1408ace20* pending;   // 0x58
};

// Advances the controller's state and drops the pending object.
void Controller_1408ace20::CombatCoveredPath_BeginPath()
{
    if (state == 7)
    {
        CombatPath_SetState(8);
        nextState = 8;
        return;
    }
    CombatCoveredPath_LeaveCoverLocation();
    if (target && CombatCoveredPath_StartCoveredPath())
    {
        CombatPath_SetState(2);
        nextState = 2;
    }
    else
    {
        int32_t s = state;
        if (s == 2)
            s = nextState;
        CombatPath_SetState(s);
        if (!CombatCoveredPath_StartQueuedPath())
            CombatCoveredPath_Repath();
    }
    NiRefObject_1408ace20* old = pending;
    if (old)
    {
        pending = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1408ace20

// @f4 0x1408acec0
// CombatCoveredPath::Repath   combatcoveredpath.cpp:528
namespace f4m_1408aced0 {
extern "C" void CombatPath_SetState(void* self, uint32_t mode);
extern "C" void CombatPath_Repath(void* self);

struct Cls_1408aced0 {
    void* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint32_t unk40;
};

extern "C" void CombatCoveredPath_Repath(Cls_1408aced0* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1408aced0*)>(vtbl[0x16])(self);
    uint32_t edx = self->unk14;
    if (edx == 6) {
        return;
    }
    uint32_t edi = self->unk40;
    if (edi == 7) {
        return;
    }
    if (edi == 8) {
        edi = 0;
    }
    if (edx == 1) {
        edx = 3;
    }
    CombatPath_SetState(self, edx);
    self->unk40 = edi;
    CombatPath_Repath(self);
}
}   // namespace f4m_1408aced0

// @f4 0x1408acfd0
// CombatCoveredPath::LeaveCoverLocation   combatcoveredpath.cpp:554
namespace f4m_1408acfe0 {
struct Reference_1408afa90;

struct RefCounted_1408acfe0
{
    void** vtable;                 
    long refCount;                 
};

struct LookedUpObject_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    RefCounted_1408acfe0 ref20;    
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
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    uint64_t unkC0;                
    uint64_t unkC8;                
    uint64_t unkD0;                
    uint64_t unkD8;                
    uint64_t unkE0;                
    uint64_t unkE8;                
    uint64_t unkF0;                
    uint64_t unkF8;                
    uint64_t unk100;               
    uint64_t unk108;               
    uint64_t unk110;               
    uint64_t unk118;               
    uint64_t unk120;               
    uint64_t unk128;               
    uint64_t unk130;               
    uint64_t unk138;               
    uint64_t unk140;               
    uint64_t unk148;               
    uint64_t unk150;               
    uint64_t unk158;               
    uint64_t unk160;               
    uint64_t unk168;               
    uint64_t unk170;               
    uint64_t unk178;               
    uint64_t unk180;               
    uint64_t unk188;               
    uint64_t unk190;               
    uint64_t unk198;               
    uint64_t unk1A0;               
    uint64_t unk1A8;               
    uint64_t unk1B0;               
    uint64_t unk1B8;               
    uint64_t unk1C0;               
    uint64_t unk1C8;               
    uint64_t unk1D0;               
    uint64_t unk1D8;               
    uint64_t unk1E0;               
    uint64_t unk1E8;               
    uint64_t unk1F0;               
    uint64_t unk1F8;               
    uint64_t unk200;               
    uint64_t unk208;               
    uint64_t unk210;               
    uint64_t unk218;               
    uint64_t unk220;               
    uint64_t unk228;               
    uint64_t unk230;               
    uint64_t unk238;               
    uint64_t unk240;               
    uint64_t unk248;               
    uint64_t unk250;               
    uint64_t unk258;               
    uint64_t unk260;               
    uint64_t unk268;               
    uint64_t unk270;               
    uint64_t unk278;               
    uint64_t unk280;               
    uint64_t unk288;               
    uint64_t unk290;               
    uint64_t unk298;               
    uint64_t unk2A0;               
    uint64_t unk2A8;               
    uint64_t unk2B0;               
    uint64_t unk2B8;               
    uint64_t unk2C0;               
    uint64_t unk2C8;               
    uint64_t unk2D0;               
    uint64_t unk2D8;               
    uint64_t unk2E0;               
    uint64_t unk2E8;               
    uint64_t unk2F0;               
    uint64_t unk2F8;               
    uint64_t unk300;               
    uint64_t unk308;               
    uint64_t unk310;               
    uint64_t unk318;               
    uint64_t unk320;               
    RefCounted_1408acfe0* ref328;  
};

struct LookupResult_1408acfe0
{
    LookedUpObject_1408acfe0* object; 
    uint64_t unk08;                    
};

struct TempData_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
};

struct Object_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint32_t formID10;             
    uint32_t unk14;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint32_t flags38;              
    uint32_t unk3c;                
    uint64_t unk40;                
    uint64_t unk48;                
    RefCounted_1408acfe0* ref50;   
    uint64_t unk58;                
    RefCounted_1408acfe0* ref60;   
    uint64_t unk68;                
    uint32_t unk70;                
    uint32_t unk74;                
};

extern int CombatEventT_uiEventID;
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1408afa90**);
void CombatController_ClearStance(RefCounted_1408acfe0* object);
void CombatPtr_ctor(TempData_1408acfe0* data, Object_1408acfe0* self);
void CombatEventSource_Unregister(RefCounted_1408acfe0* object, uint32_t value, TempData_1408acfe0* data);

void CombatCoveredPath_LeaveCoverLocation(Object_1408acfe0* self)
{
    uint32_t key = self->formID10;
    LookupResult_1408acfe0 lookup;
    lookup.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer((const uint32_t*)&key, (Reference_1408afa90**)&lookup);
    LookedUpObject_1408acfe0* found = lookup.object;

    if (found != 0)
    {
        if (found->ref328 != 0)
        {
            if (self->ref50 != 0)
            {
                uint8_t flag = (uint8_t)(self->flags38 >> 13);
                if (flag & 1)
                {
                    CombatController_ClearStance(found->ref328);
                    TempData_1408acfe0 temp;
                    CombatPtr_ctor(&temp, self);
                    CombatEventSource_Unregister(found->ref328, CombatEventT_uiEventID, &temp);
                    self->flags38 &= 0xffffdfff;
                }
            }
        }
    }

    self->unk70 = 0xff7fffff;
    (&self->unk74)[0] = 0xff7fffff;

    RefCounted_1408acfe0* first = self->ref60;
    if (first != 0)
    {
        self->ref60 = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            ((void (*)(RefCounted_1408acfe0*))first->vtable[1])(first);
    }

    RefCounted_1408acfe0* second = self->ref50;
    if (second != 0)
    {
        self->ref50 = 0;
        if (_InterlockedDecrement(&second->refCount) == 0)
            ((void (*)(RefCounted_1408acfe0*))second->vtable[1])(second);
    }

    if (lookup.object != 0)
    {
        RefCounted_1408acfe0* third = &lookup.object->ref20;
        if ((_InterlockedDecrement(&third->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted_1408acfe0*))third->vtable[1])(third);
    }
}
}   // namespace f4m_1408acfe0

// @f4 0x1408ad0e0
// CombatCoveredPath::ShouldPeek   combatcoveredpath.cpp:355
namespace f4m_1408ad0f0 {
struct CombatState {
    uint8_t unk00[0x21];
    bool active;
    uint8_t unk22;
    bool fleeing;
};
struct ActorProcess {
    uint8_t unk00[0x48];
    CombatState* combat;
};
struct Actor {
    uint32_t GetLifeState() const { return (flags134 >> 11) & 7; }

    uint8_t unk00[0x134];
    uint32_t flags134;
    uint8_t unk138[0x1f0];
    ActorProcess* process;
};
struct CombatSettings {
    bool AllowsAny() const { return (flags >> 10) & 1; }
    bool AllowsTarget() const { return (flags >> 11) & 1; }

    uint8_t unk00[0xac];
    uint32_t flags;
};

struct CombatFilter {
    bool CombatCoveredPath_ShouldPeek(Actor* actor);

    uint8_t unk00[0x50];
    CombatSettings* settings;
};

// True when the actor qualifies as a combat target.
bool CombatFilter::CombatCoveredPath_ShouldPeek(Actor* actor) {
    if (actor && actor->process) {
        CombatState* combat = actor->process->combat;
        if (combat->active && !combat->fleeing) {
            uint32_t state = actor->GetLifeState();
            if (state - 2 <= 3 || settings->AllowsAny()) {
                if (settings->AllowsTarget()) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1408ad0f0

// @f4 0x1408ad5c0
// CombatCoveredPathParameters::SaveGame   combatcoveredpath.cpp:775
namespace f4m_1408ad5d0 {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
  char* pBuffer;             // 0x00
};

struct BGSSaveGameBuffer_vtbl;

// Save buffer holding the write cursor used by this serializer.
// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
  BGSSaveGameBuffer_vtbl* __vftable;  // 0x00
  BGSSaveLoadBuffer Buffer;           // 0x08
  unsigned int iBufferSize;           // 0x10
  unsigned int iBufferPosition;       // 0x14

  // Appends one value at the current position, growing the buffer if needed.
  template <typename T>
  void Put(T value)
  {
    unsigned int uiNewPosition = iBufferPosition + sizeof(T);
    if (uiNewPosition > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, uiNewPosition);
    *(T*)&Buffer.pBuffer[iBufferPosition] = value;
    iBufferPosition = uiNewPosition;
  }
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int auiNewPosition);  // BGSSaveGameBuffer::ExpandBuffer

// src: PDB 1.10.155
struct CombatCoveredPathParameters
{
  float fAdvanceDistance;
  float fStopDistance;
  float fActorHeading;
  unsigned int uiCoverKey;

  // Serializes the covered-path parameters into the save buffer.
  void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);  // src: PDB 1.10.155
};

void CombatCoveredPathParameters::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
  apSaveGameBuffer->Put(fAdvanceDistance);
  apSaveGameBuffer->Put(fStopDistance);
  apSaveGameBuffer->Put(fActorHeading);
  apSaveGameBuffer->Put(uiCoverKey);
}
}   // namespace f4m_1408ad5d0

// @f4 0x1408ad7a0
// CombatPathRequestCovered::SaveGame   combatcoveredpath.cpp:820
namespace f4m_1408ad7b0 {
struct BGSSaveGameBuffer;
class CombatCoveredPathParameters;
class CombatPathRequestCovered;
class CombatCoveredPathParameters {
public:
    void SaveGame(BGSSaveGameBuffer *);
};
class CombatPathRequestCovered {
public:
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
};

uint8_t PathingStreamSaveGame_ctor(uint8_t *, uint8_t *);
void PathingStreamSaveGame_dtor(uint8_t *);
void CombatObjectT_Save(uint8_t *, uint8_t *);

inline void decref_13(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x1408ad7b0
void CombatPathRequestCovered::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    int *v1;
    uint64_t *home_8;
    int64_t s28 [2];
    int64_t s18 [2];

    PathingStreamSaveGame_ctor((uint8_t *)s28,a1);
    home_8 = *(uint64_t **)self;
    if (home_8 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(home_8 + 1));
    }
    (*(void (**)(int64_t *, uint64_t * *))(s28[0] + 0x60))(s28,&home_8);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_13(v1, home_8);
    }
    PathingStreamSaveGame_dtor((uint8_t *)s28);
    CombatObjectT_Save(a1,*(uint8_t **)(self + 8));
    ((CombatCoveredPathParameters *)((uint8_t *)(self + 0x18)))->SaveGame((BGSSaveGameBuffer *)(a1));
    PathingStreamSaveGame_ctor((uint8_t *)s18,a1);
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x68))(s18,self + 0x10);
    PathingStreamSaveGame_dtor((uint8_t *)s18);
    return;
}
}   // namespace f4m_1408ad7b0

// @f4 0x1408ad860
// CombatPathRequestCovered::LoadGame   combatcoveredpath.cpp:833
namespace f4m_1408ad870 {
uint64_t CombatPathRequest_LoadGame(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
uint64_t CombatCoveredPathParameters_LoadGame(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_ctor(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1408ad870_6b)(uint64_t, uint64_t);
uint64_t PathingStreamLoadGame_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408ad870_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatPathRequestCovered_LoadGame(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    CombatPathRequest_LoadGame(arg1, arg2, arg3, arg4);
    const uint64_t callResult241 = CombatObjectT_Load(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface1408ad870_41*>(value291)->Invoke();
            }
        }
    }
    CombatCoveredPathParameters_LoadGame(arg1 + 0x18, arg2);
    PathingStreamLoadGame_ctor(reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    const uint64_t value931 = outputValue1;
    (*reinterpret_cast<const MemberCallback1408ad870_6b*>(value931 + 0x70))(reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10);
    const uint64_t callResult1151 = PathingStreamLoadGame_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1151;
}
}   // namespace f4m_1408ad870

// @f4 0x1408ada50
// CombatPathingRequestCovered::SetupSearch   combatcoveredpath.cpp:913
namespace f4m_1408ada60 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TargetHolder {
    uint64_t unk00;
    NiRefObject* target;
};

struct PackageData;
TargetHolder* CombatNavmeshSearch_GetGoalPolicy(PackageData* data);

struct PackageOwner {
    bool IsLocked() const { return ((flags >> 1) & 1) != 0; }

    bool CombatPathingRequestCovered_SetupSearch(PackageData* data);
    bool CombatPathingRequest_SetupSearch(PackageData* data);

    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t flagByte;
    };
    uint8_t unk148[0x20];
    NiRefObject* target;
};

// Starts the package and hands it this owner's target unless locked and pinned.
bool PackageOwner::CombatPathingRequestCovered_SetupSearch(PackageData* data) {
    bool started = CombatPathingRequest_SetupSearch(data);
    if (started) {
        if (!IsLocked() || !(flagByte & 1)) {
            TargetHolder* holder = CombatNavmeshSearch_GetGoalPolicy(data);
            NiRefObject* old = holder->target;
            NiRefObject* other = target;
            if (old != other) {
                if (other) {
                    _InterlockedIncrement(&other->refCount);
                }
                holder->target = other;
                if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                    old->DeleteThis();
                }
            }
        }
    }
    return started;
}
}   // namespace f4m_1408ada60

// @f4 0x1408adb00
// CombatPathingRequestCovered::SetData   combatcoveredpath.cpp:930
namespace f4m_1408adb10 {
uint64_t BSTSmartPointer_op_assign(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408adb10_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t CombatPathingRequestCovered_SetData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x168);
    if (!(value181 == arg2)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x168) = arg2;
        if (!(value181 == 0)) {
            const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
            if (!(atomicValue571 != 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value181);
                reinterpret_cast<DispatchInterface1408adb10_42*>(value181)->Invoke();
            }
        }
    }
    BSTSmartPointer_op_assign(arg1 + 0x170, arg3);
    const uint32_t value841 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x178) = value841;
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x17c) = value971;
    const uint32_t value1061 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value1061;
    const uint32_t value1151 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value1151;
    return value1151;
}
}   // namespace f4m_1408adb10

// @f4 0x1408adb90
// CombatPathingRequestCovered::CopyTo   combatcoveredpath.cpp:985
namespace f4m_1408adba0 {
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();
    long m_count;
};
struct RefPtr { RefCounted* m_p; };
struct CombatPathingRequest {
    uint8_t m_pad000[0x168];
    RefPtr m_ref;
    uint64_t m_sub;
    uint32_t m_f178; uint32_t m_f17c; uint32_t m_f180; uint32_t m_f184; uint32_t m_f188;
};
extern "C" void CombatPathingRequest_CopyTo(void* source, void* dest);
extern "C" void BSTSmartPointer_op_assign(void* dest, void* source);

void CopyCombatPathingRequest(CombatPathingRequest* self, CombatPathingRequest* dest)
{
    CombatPathingRequest_CopyTo(self, dest);

    RefCounted* previous = dest->m_ref.m_p;
    RefCounted* source = self->m_ref.m_p;
    if (previous != source) {
        if (source != NULL)
            _InterlockedIncrement(&source->m_count);
        dest->m_ref.m_p = source;
        if (previous != NULL) {
            long left = _InterlockedDecrement(&previous->m_count);
            if (left == 0)
                previous->Release();
        }
    }

    BSTSmartPointer_op_assign(&dest->m_sub, &self->m_sub);

    dest->m_f178 = self->m_f178;
    dest->m_f17c = self->m_f17c;
    dest->m_f180 = self->m_f180;
    dest->m_f184 = self->m_f184;
    dest->m_f188 = self->m_f188;
}
}   // namespace f4m_1408adba0

// @f4 0x1408adc40
// CombatPathingRequestCovered::SaveGame   combatcoveredpath.cpp:1000
namespace f4m_1408adc50 {
// Stand-in types: only the fields touched by this virtual function are modelled.
struct CoveredPathArray {
    uint8_t* data;      // +0x00
    uint32_t capacity;  // +0x08  (byte capacity)
    uint32_t size;      // +0x0C  (byte length)
};

struct CoveredRequest {
    void* vtable;            // +0x00
    CoveredPathArray path;   // +0x08
};

struct DispatchGuard {
    void** vtable;           // +0x00
    uint64_t extra;          // +0x08
};

struct CoveredPathingRequest {
    char pad00[0x168];
    void* lockOwner;         // +0x168
    char field170[8];        // +0x170
    char field178[8];        // +0x178
    char field180[8];        // +0x180
    uint32_t field188;       // +0x188
};

extern "C" {
    void CombatPathingRequest_SaveGame(CoveredPathingRequest* self, CoveredRequest* req);
    void CombatObjectT_Save(CoveredRequest* req, void* lock);
    void BGSSaveGameBuffer_ExpandBuffer(CoveredRequest* req, uint32_t newSize);
    void CombatCoveredPathParameters_SaveGame(char* field, CoveredRequest* req);
    void PathingStreamSaveGame_ctor(DispatchGuard* guard, CoveredRequest* req);
    void PathingStreamSaveGame_dtor(DispatchGuard* guard);
}

typedef void (*DispatchFn)(DispatchGuard*, void*);

void CombatPathingRequestCovered_SaveGame(CoveredPathingRequest* self, CoveredRequest* req)
{
    CombatPathingRequest_SaveGame(self, req);
    CombatObjectT_Save(req, self->lockOwner);

    uint32_t newSize = req->path.size + 4;
    uint32_t value = self->field188;
    if (newSize > req->path.capacity)
        BGSSaveGameBuffer_ExpandBuffer(req, newSize);

    *(uint32_t*)(req->path.data + req->path.size) = value;
    req->path.size = newSize;
    CombatCoveredPathParameters_SaveGame(self->field178, req);

    DispatchGuard guard;
    PathingStreamSaveGame_ctor(&guard, req);
    ((DispatchFn)guard.vtable[13])(&guard, self->field170);
    CombatObjectT_Save(req, 0);
    PathingStreamSaveGame_dtor(&guard);
}
}   // namespace f4m_1408adc50

// @f4 0x1408addc0
// CombatPathingRequestCovered::GetType   combatcoveredpath.cpp:90
namespace f4m_1408addd0 {
uint32_t* BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce44;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce40;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time (the parameter is the unused owner).
uint32_t CombatPathingRequestCovered_GetType(void* owner)
{
    uint32_t id;
    if (!(DAT_145a5ce44 & 1)) {
        DAT_145a5ce44 |= 1;
        id = 0;
        BSCRC32_GenerateCRC(&id, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = id;
    }
    return DAT_145a5ce40;
}
}   // namespace f4m_1408addd0

// @f4 0x1408af1d0
// CombatCoveredPathDebugData::GetObjectType   combatcoveredpath.cpp:92
namespace f4m_1408af1e0 {
extern uint32_t DAT_145a5ce4c;
extern const char DAT_142d0eb70[];
extern uint32_t DAT_145a5ce48;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCoveredPathDebugData_GetObjectType()
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = CombatObjectBase_GenerateClassType(DAT_142d0eb70);
    }
    return DAT_145a5ce48;
}
}   // namespace f4m_1408af1e0

// @f4 0x1408af330
// <lambda_5f96744871952936dcf3a6d91e8dedbb>::operator()   combatcoveredpath.cpp:1060
namespace f4m_1408af340 {
class IndexSource;

// src: reasoned name. One 0x30-byte entry of the table.
struct TableEntry30 {
    char unk[0x30];
};

// src: reasoned name. The table: its entries at +8.
struct EntryTable30 {
    void* unk00;            // 00
    TableEntry30* entries;  // 08
};

// src: reasoned name. A visitor holding the table (whose first word is also the index source).
struct TableVisitor30 {
    EntryTable30* table;  // 00
};

uint32_t BSTArray_Add(EntryTable30* table);  // the current index
void BSPathingLocation_ClearTriangleData(TableEntry30* entry);      // handles the entry

// src: reasoned name (one instance of a visitor template). Handles the table's current entry; asks for the next.
uint32_t lambda_5f967448_op_call(TableVisitor30* visitor)
{
    uint32_t index = BSTArray_Add(visitor->table);
    BSPathingLocation_ClearTriangleData(&visitor->table->entries[index]);
    return 1;
}
}   // namespace f4m_1408af340

// @f4 0x1408af4e0
// <lambda_cff169a14018fa6c8216c47b9ecc93d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408af4f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_cff169a1_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408af4f0

// @f4 0x1408af5f0
// <lambda_2b9a5c18ac365370a68d02328f003eed>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408af600 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2b9a5c18_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408af600

// @f4 0x1408af610
// <lambda_2b9a5c18ac365370a68d02328f003eed>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408af620 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2b9a5c18(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408af620

// @f4 0x1408af740
// <lambda_154e0a9a067353b62655818e4a3225b7>::operator()   combatpathbuilder.inl:114
namespace f4m_1408af750 {
struct BSNavmesh;
struct BSNavmeshVertex;
struct BSNavmeshTriangle;

// Element block of a BSTArray: only the data pointer is read here.
template <class T>
struct NavmeshArray
{
    T* pBuffer;       // 0x00
    char allocator[0x10];
};

// src: PDB 1.10.155 (layout of the 1.10.163 build)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];     // 0x00
    unsigned short Triangles[3];    // 0x06
    float fHeight;                  // 0x0C
    unsigned int TriangleFlags;     // 0x10
    unsigned char ucTraversalFlags; // 0x14
};

// src: PDB 1.10.155 (Vertices at 0x10, Triangles at 0x28)
struct BSNavmesh
{
    void* pVtbl;                               // 0x00
    unsigned int uiRefCount;                   // 0x08
    unsigned int uiUnused0C;                   // 0x0C
    NavmeshArray<BSNavmeshVertex> Vertices;    // 0x10
    NavmeshArray<BSNavmeshTriangle> Triangles; // 0x28
};

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location; // 0x10
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

// The handles and output slots the ray cast functor works with.  src: reasoned
struct BSNavmeshEdgeSearchContext
{
    const BSFastNavmeshTriLocation* pStartLocation; // 0x00
    bool* pbMatches;                                // 0x08
    const BSFastNavmeshTriLocation* pQueryLocation; // 0x10
    void* pEdgeHandler;                             // 0x18
    int* piEdgeIndex;                               // 0x20
};

extern const float DAT_142c4b19c;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void BSNavmesh_GetEdgeVertices(BSNavmesh* pNavMesh, unsigned short usTriangle, int iEdgeIndex,
                   NiPoint3* pVertex0, NiPoint3* pVertex1);
bool BSNavmeshMath_Find2DIntersection(const NiPoint3* pEdge0, const NiPoint3* pEdge1, const NiPoint3* pQuery,
                   const NiPoint3* pVertices, NiPoint3* pIntersection);
void lambda_b88b80e0_op_call(void* pEdgeHandler, const BSFastNavmeshTriLocation* pEdge,
                   const BSFastNavmeshEdgeHandle* pEdgeHandle);

// Matches an edge found by the navmesh ray cast against the searched triangle and hands the
// resulting edge location to the path builder.  src: PC_PDB_2019 0x1408af750
bool lambda_154e0a9a_op_call(const BSNavmeshEdgeSearchContext* pSearch, const BSFastNavmeshEdgeHandle* pEdge,
                   const BSFastNavmeshEdgeHandle* pTarget)
{
    NiPoint3 edgeVertexArray[2];
    BSNavmesh_GetEdgeVertices(pEdge->pNavMesh, pEdge->usTriangle, pEdge->iEdgeIndex, edgeVertexArray,
                  &edgeVertexArray[1]);

    NiPoint3 intersection;
    intersection.x = NiPoint3_ZERO;
    intersection.y = DAT_145c08da4;
    intersection.z = DAT_145c08da8;

    NiPoint3 center;
    BSNavmesh* pTargetNavMesh = pTarget->pNavMesh;
    const BSFastNavmeshTriLocation* pStart = pSearch->pStartLocation;
    if (pTargetNavMesh == pStart->pNavMesh && pTarget->usTriangle == pStart->usTriangle)
    {
        center.x = pStart->Location.x;
        center.y = pStart->Location.y;
        center.z = pStart->Location.z;
        *pSearch->pbMatches = true;
    }
    else
    {
        const BSNavmeshTriangle* pTriangles = pTargetNavMesh->Triangles.pBuffer;
        const BSNavmeshTriangle& triangle = pTriangles[pTarget->usTriangle];
        const BSNavmeshVertex* pVertices = pTargetNavMesh->Vertices.pBuffer;
        const BSNavmeshVertex* pVertex = &pVertices[triangle.Vertices[0]];
        center.x = pVertex->Location.x;
        center.y = pVertex->Location.y;
        center.z = pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[1]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[2]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        center.x *= DAT_142c4b19c;
        center.y *= DAT_142c4b19c;
        center.z *= DAT_142c4b19c;

        if (BSNavmeshMath_Find2DIntersection(edgeVertexArray, &edgeVertexArray[1], &pSearch->pQueryLocation->Location,
                          &pSearch->pStartLocation->Location, &intersection))
        {
            center.x -= intersection.x;
            center.y -= intersection.y;
            center.z -= intersection.z;
            center.x *= 0.02f;
            center.y *= 0.02f;
            center.z *= 0.02f;
            center.x += intersection.x;
            center.y += intersection.y;
            center.z += intersection.z;
        }
    }

    BSFastNavmeshTriLocation result;
    result.pNavMesh = pTarget->pNavMesh;
    result.usTriangle = pTarget->usTriangle;
    result.Location.x = center.x;
    result.Location.y = center.y;
    result.Location.z = center.z;
    lambda_b88b80e0_op_call(pSearch->pEdgeHandler, &result, pEdge);
    *pSearch->piEdgeIndex = pTarget->iEdgeIndex;
    return *pSearch->pbMatches == false;
}
}   // namespace f4m_1408af750

// @f4 0x1408af9b0
// <lambda_f74b16a995374df68015091fe79ac045>::operator()   combatsharedpath.inl:260
namespace f4m_1408af9c0 {
struct Reference_1408afa90;
struct Reference_140853bf0;

struct Object_1408af9c0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408af9c0 handleRef;
};

struct PathSource_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408af9c0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1408af9c0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1408af9c0 {
    Params_1408af9c0* params;
};

struct __declspec(align(16)) ReferenceHolder_1408af9c0 {
    Reference_1408af9c0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_1408afa90**);
float CombatUtilities_CalculateDistanceSquared(Reference_1408afa90*,const void*);

static inline const void* PointsOrNull_1408af9c0(const PathSource_1408af9c0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408af9c0(const Filter_1408af9c0* self, Reference_1408af9c0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_1408afa90*)((Reference_140853bf0*)reference), PointsOrNull_1408af9c0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408af9c0
int lambda_f74b16a9_op_call(Filter_1408af9c0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408af9c0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_1408afa90**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1408af9c0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408af9c0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408af9c0

// @f4 0x1408afa80
// <lambda_52d3705c5e64a305cee65a9df9485e87>::operator()   combatsharedpath.inl:260
namespace f4m_1408afa90 {
struct Object_1408afa90 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408afa90 handleRef;
};

struct PathSource_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1408afa90* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1408afa90 {
    Params_1408afa90* params;
};

struct __declspec(align(16)) ReferenceHolder_1408afa90 {
    Reference_1408afa90* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_1408afa90** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_1408afa90* reference, const void* points);

static inline const void* PointsOrNull_1408afa90(const PathSource_1408afa90* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408afa90(const Filter_1408afa90* self, Reference_1408afa90* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_1408afa90(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408afa90
int lambda_52d3705c_op_call(Filter_1408afa90* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408afa90 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_1408afa90* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408afa90(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408afa90

// @f4 0x1408aff60
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:219
namespace f4m_1408aff70 {
// src: PC_PDB_2019 0x1408aff70

extern const unsigned char DAT_142c49db8[];
extern const unsigned char DAT_142c496c8[];

class BSNavmesh;

// src: PDB 1.10.155 (the navmesh triangle an edge belongs to)
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (the triangle handle plus the edge's index in that triangle)
struct __declspec(align(8)) BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int iEdgeIndex;
};

// The allocator functor BSTArray hands to BSTArrayBase.  src: RTTI (vtable)
struct ScrapArrayFunctor
{
    ScrapArrayFunctor(BSScrapArrayAllocator* apAllocator) : vftable(DAT_142c49db8), allocator(apAllocator) {}

    const unsigned char* vftable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSTArrayConstIterator
{
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount) {
            ScrapArrayFunctor kFunctor(this);
            return SetAllocSize(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, auiCount, sizeof(T));
        }
        return true;
    }

    __forceinline unsigned int Grow()
    {
        ScrapArrayFunctor kFunctor(this);
        unsigned int uiIndex = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, sizeof(T));
        // the functor's destructor puts the base class vtable back
        kFunctor.vftable = DAT_142c496c8;
        return uiIndex;
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }

    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&) const;
}   // namespace f4m_1408aff70

// @f4 0x1408b0200
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,<lambda_154e0a9a067353b62655818e4a3225b7> >   bsnavmeshraycast.h:78
namespace f4m_1408b0210 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// A lambda that decides edge by edge whether the ray may cross (its type has no name in C++).
struct EdgeFilterLambda_1408b0210 {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return lambda_154e0a9a_op_call(from, to, edgeType);
    }

    // the lambda's operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_154e0a9a_op_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    bool BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterLambda_1408b0210& canTraverse,
                       BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
bool BSNavmeshRaycast::BSNavmeshRaycast_Cast(FindMatchingEdgeFunctorUseHandles& matchEdge,
                                     EdgeFilterLambda_1408b0210& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}
}   // namespace f4m_1408b0210

// @f4 0x1408b0680
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_52d3705c5e64a305cee65a9df9485e87> >   bstarray.h:614
namespace f4m_1408b0690 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b0690

// @f4 0x1408b0890
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_f74b16a995374df68015091fe79ac045> >   bstarray.h:614
namespace f4m_1408b08a0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1408b08a0

// @f4 0x1408b0fa0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::CopyTo<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >   bstarray.inl:166
namespace f4m_1408b0fb0 {
namespace CombatMathUtilities {
class __declspec(align(16)) GenericShape {
public:
    float fData[40];
};
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

typedef CombatMathUtilities::GenericShape Shape_1408b0fb0;
typedef BSTSmallArrayHeapAllocator<320> ShapeAllocator_1408b0fb0;

// src: PC_PDB_2019 0x1408b0fb0
template <>
template <>
bool BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>::CopyTo<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>(BSTArray<Shape_1408b0fb0, ShapeAllocator_1408b0fb0>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<ShapeAllocator_1408b0fb0>(&arDestArray), uiCapacity, size, sizeof(Shape_1408b0fb0)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408b0fb0

// @f4 0x1408b19e0
// CombatPathBuilderUtilities::ForEachNavmeshEdgeLocation<<lambda_b88b80e0adc4c0d35a57bdfba70d6777> >   combatpathbuilder.inl:104
namespace f4m_1408b19f0 {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Entry {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    Vec3 pos;
};

struct Arg1 {
    void* a;
    Vec3* b;
};

struct Arg3 {
    Entry* a2;
    bool* result;
    Entry* a1;
    void* a4;
    uint32_t* a3;
};

struct Arg4 {
    void* ptr;
    uint16_t id;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t val;
    uint32_t pad14;
    Vec3 pos;
};

void BSNavmeshRaycast_Cast(Arg1*, void*, Arg3*, Arg4*);

bool CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(Entry* a1, Entry* a2, uint32_t* a3, void* a4)
{
    bool result = false;
    if (a1->id == a2->id && a1->ptr == a2->ptr)
    {
        return true;
    }

    Arg3 arg3;
    arg3.a2 = a2;
    arg3.result = &result;
    arg3.a1 = a1;
    arg3.a4 = a4;
    arg3.a3 = a3;

    Arg4 arg4;
    arg4.ptr = a1->ptr;
    arg4.id = a1->id;
    arg4.val = *a3;
    arg4.pos.x = a1->pos.x;
    arg4.pos.y = a1->pos.y;
    arg4.pos.z = a1->pos.z;

    Arg1 arg1;
    arg1.a = &arg4;
    arg1.b = &a2->pos;

    void* out;
    BSNavmeshRaycast_Cast(&arg1, &out, &arg3, &arg4);
    return result;
}
}   // namespace f4m_1408b19f0

// @f4 0x1408b1ab0
// CombatPathBuilderUtilities::ForEachNavmeshEdgeLocation<<lambda_b88b80e0adc4c0d35a57bdfba70d6777> >   combatpathbuilder.h:187
namespace f4m_1408b1ac0 {
class QuerySubject;
class QueryKey;
class QueryResult;

// Looks the key up for the subject; writes the found index (or -1) through index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(QuerySubject* subject, QueryKey* key, int32_t* index, void* extra);

// src: reasoned name. The same lookup when the caller does not need the index.
QueryResult* CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation_2(QuerySubject* subject, QueryKey* key, void* extra)
{
    int32_t index = -1;
    return CombatPathBuilderUtilities_ForEachNavmeshEdgeLocation(subject, key, &index, extra);
}
}   // namespace f4m_1408b1ac0

// @f4 0x1408b1d80
// BSTArray<CombatNavmeshSearchNode,BSScrapArrayAllocator>::PrependTo<CombatNavmeshSearchNode,BSTArrayHeapAllocator>   bstarray.inl:252
namespace f4m_1408b1d90 {
// Gamebryo point; its assignment copies the three coordinates.
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// A 40-byte array element. Assignment copies the named members and leaves the words at +0x0C and +0x1C alone.
struct Entry {
    void* unk00;
    uint16_t unk08;
    uint32_t unk0C;
    NiPoint3 unk10;
    uint32_t unk1C;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
    uint8_t unk27;

    Entry& operator=(const Entry& other) {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk26 = other.unk26;
        unk27 = other.unk27;
        return *this;
    }
};

// BSTArray of entries; BSTArray_SetSize_2 resizes it to newSize elements.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize_2(uint32_t newSize);

    Entry* begin() {
        return size == 0 ? 0 : static_cast<Entry*>(data);
    }
    Entry* end() {
        return size == 0 ? 0 : static_cast<Entry*>(data) + size;
    }
};

struct EntryOwner {
    void* unk00;
    EntryArray entries;

    bool BSTArray_PrependTo(EntryArray& out);
};

// Grows out by this object's entries, shifts out's old entries up and copies this object's entries in front.
bool EntryOwner::BSTArray_PrependTo(EntryArray& out) {
    uint32_t count = out.size;
    if (out.BSTArray_SetSize_2(entries.size + count)) {
        out.MoveItems(out.data, entries.size, 0, count, sizeof(Entry));
        uint32_t index = 0;
        for (Entry& entry : entries) {
            static_cast<Entry*>(out.data)[index++] = entry;
        }
    }
    return false;
}
}   // namespace f4m_1408b1d90

// @f4 0x1408b1f50
// AutoRegisterCombatObject<CombatCoveredPathDebugData>::AutoRegisterCombatObject<CombatCoveredPathDebugData>   combatobject.h:106
namespace f4m_1408b1f60 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0ed18;
extern char DAT_142d0ed58;
extern unsigned int DAT_145a5ce48;
extern unsigned int DAT_145a5ce4c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = CombatObjectBase_GenerateClassType("CombatCoveredPathDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5ce48;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0ed18;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d0ed58;
    return object;
}
}   // namespace f4m_1408b1f60

// @f4 0x1408b2090
// AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1408b20a0 {
// Constructor of the auto-registering creator for CombatCoveredPathDebugData: registers the creator with the combat
// object factory manager under its key.  src: RTTI (class and vtable names)

class CombatObjectBase;              // src: RTTI
class CombatCoveredPathDebugData;    // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void BSTScatterTableBase_SetAtImpl(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();  // the singleton

	uint64_t unk00;  // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterFactory(const uint32_t& a_key)
	{
		IBSTCreator<CombatObjectBase>* creator = this;
		Manager::BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(a_key, creator);
	}

	virtual CombatObjectBase* Create();
};

template <class T, class Manager>
class AutoRegisterCreator :
	public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const uint32_t& a_key);

	virtual CombatObjectBase* Create();
};

template <>
AutoRegisterCreator<CombatCoveredPathDebugData, CombatObjectFactoryManager>::AutoRegisterCreator(const uint32_t& a_key) :
	AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, CombatObjectFactoryManager>(a_key)
{
}
}   // namespace f4m_1408b20a0

// @f4 0x1408b2180
// AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPath   bstfactory.h:205
namespace f4m_1408b2190 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPathDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1408b2190

// @f4 0x1408b27a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>   combatpathbuilder.inl:203
namespace f4m_1408b27b0 {
struct CombatPathBuilder;
struct Object2;
struct Object3;

struct CombatPathBuilder
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    Object3* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned char m1e0; // +0x1e0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    int m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142d0edd8[];
void CombatCoverSearch_SetRequest(void*, void*);
void CombatNavmeshSearch_ctor(void*);
void CombatPathingSearchPolicyStandard_Setup(Object2*, void*);

void* CombatNavmeshSearchT_ctor(CombatPathBuilder* apBuilder)
{
    CombatNavmeshSearch_ctor(apBuilder);
    apBuilder->m1d0 = 0;
    apBuilder->m1d8 = 0;
    Object2* sub = (Object2*)&apBuilder->m1e0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m10 = 0x10000;
    sub->m18 = NiPoint3_ZERO;
    sub->m1c = DAT_145c08da4;
    sub->m20 = DAT_145c08da8;
    (&sub->m24)[0] = 0;
    Object3* value2 = apBuilder->m170;
    apBuilder->m0 = DAT_142d0edd8;
    if (value2->vf8(apBuilder) == 0)
    {
        apBuilder->m1c8 = 2;
    }
    void* value3 = apBuilder->m1d8;
    apBuilder->m1d0 = apBuilder;
    CombatCoverSearch_SetRequest(value3, (&apBuilder->m170)[0]);
    CombatPathingSearchPolicyStandard_Setup(sub, apBuilder);
    return apBuilder;
}
}   // namespace f4m_1408b27b0

// @f4 0x1408b2c90
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>   combatpath.h:256
namespace f4m_1408b2ca0 {
uint64_t CombatPath_ctor(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142d0e938[];
extern unsigned char DAT_142d0f0d8[];

uint64_t CombatPathT_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    CombatPath_ctor(arg1, arg2, arg5);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0e938);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value611;
    const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value821 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value821)->value);
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value941;
    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    if (!(value1051 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1051)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value1051;
    const uint64_t value1251 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = value1251;
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    if (!(value1361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1361)->value);
    }
    const uint32_t value1481 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = value1481;
    const uint32_t value1571 = *reinterpret_cast<const uint32_t*>(arg3 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = value1571;
    const uint32_t value1661 = *reinterpret_cast<const uint32_t*>(arg3 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value1661;
    const uint32_t value1751 = *reinterpret_cast<const uint32_t*>(arg3 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x9c) = value1751;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0f0d8);
    return arg1;
}
}   // namespace f4m_1408b2ca0

// @f4 0x1408b3360
// BSScrapArray<BSTTuple<NiPoint3,float> >::~BSScrapArray<BSTTuple<NiPoint3,float> >
namespace f4m_1408b3370 {
struct BSTTupleNiPoint3Float;  // BSTTuple<NiPoint3,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<NiPoint3,float>, BSScrapArrayAllocator>
struct BSTTupleNiPoint3FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleNiPoint3FloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1408b3370

// @f4 0x1408b3390
// BSScrapArray<CombatNavmeshSearchNode>::~BSScrapArray<CombatNavmeshSearchNode>
namespace f4m_1408b33a0 {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>
struct CombatNavmeshSearchNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatNavmeshSearchNodeArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1408b33a0

// @f4 0x1408b4020
// AutoRegisterCombatObject<CombatCoveredPathDebugData>::`scalar deleting destructor'
namespace f4m_1408b4030 {
class CombatObjectBase;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* AutoRegisterCombatObject_scalar_deleting_destructor_2(IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1408b4030

// @f4 0x1408b40c0
// AutoRegisterCreator<CombatCoveredPathDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1408b40d0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatCoveredPathDebugData_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408b40d0

// @f4 0x1408b41b0
// AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1408b41c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408b41c0

// @f4 0x1408b4390
// BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1408b43a0 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatCoveredPathDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1408b43a0

// @f4 0x1408b4520
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::`scalar deleting destructor'
namespace f4m_1408b4530 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x1d8 on top of its base part.
struct CountedRefMemberHolder1d8 {
    char base[0x1d8];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 1d8
};

void CombatNavmeshSearch_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder1d8* CombatNavmeshSearchT_scalar_deleting_destructor_2(CountedRefMemberHolder1d8* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1408b4530

// @f4 0x1408b4b40
// CombatCoveredPathDebugData::`scalar deleting destructor'
namespace f4m_1408b4b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatCoveredPathDebugData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatCoveredPathDebugData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatCoveredPathDebugData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408b4b50

// @f4 0x1408b6fd0
// BSPathingSolution::ClearCurrentPathingNodes   bspathingsolution.h:477
namespace f4m_1408b6fe0 {
void BSPathingNode_dtor(uint64_t);

void BSPathingSolution_ClearCurrentPathingNodes(int64_t argument1)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x90);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0xa0) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0xa0);

      do {

        BSPathingNode_dtor((uint64_t)(value1));

        value1 = value1 + 0x48;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    *(uint32_t *)(argument1 + 0xa0) = 0;

  }

  return;

}
}   // namespace f4m_1408b6fe0

// @f4 0x1408b7030
// CombatCoverSearch::ClearSearchData   combatcoverutilities.h:397
namespace f4m_1408b7040 {
struct ArrayState
{
    void* elements;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void KeepStorageAndClear()
    {
        if (elements)
            count = 0;
    }
};

struct CacheEntry
{
    void* value;
    CacheEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(CacheEntry* entry, void* value);
void BSTScatterTableKernel_NoOpFunctor_2(CacheEntry* entry, void* value);

template <void (*ReleaseEntry)(CacheEntry*, void*)>
struct CacheTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    CacheEntry* chainEnd;
    void* allocationPolicy;
    CacheEntry* entries;

    void KeepStorageAndClear()
    {
        CacheEntry* entry = entries;
        if (entry)
        {
            uint32_t remaining = capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    ReleaseEntry(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            capacity = 0;
        }


    }
};

struct CacheState
{
    uint8_t ownerState[0x88];
    ArrayState pending;
    ArrayState active;
    ArrayState completed;
    void* cacheOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor> primary;
    void* secondaryOwner;
    CacheTable<BSTScatterTableKernel_NoOpFunctor_2> secondary;

    void CombatCoverSearch_ClearSearchData();
};

void CacheState::CombatCoverSearch_ClearSearchData()
{
    pending.KeepStorageAndClear();
    active.KeepStorageAndClear();
    completed.KeepStorageAndClear();
    primary.KeepStorageAndClear();
    primary.freeCount = primary.capacity;
    primary.freeSearchIndex = primary.capacity;
    secondary.KeepStorageAndClear();
    secondary.freeCount = secondary.capacity;
    secondary.freeSearchIndex = secondary.capacity;
}
}   // namespace f4m_1408b7040

// @f4 0x1408b7200
// CombatPathRequest<CombatPathingRequestCovered>::CloneRequest   combatpath.h:295
namespace f4m_1408b7210 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1408b7210(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
struct CombatCoveredPathParameters
{
    CombatCoveredPathParameters() : a(0), b(0) {}
    void* a;
    void* b;
};

class CombatPathingRequestCovered : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestCovered() : spCoverSearch(0), spPath(0), Parameters(), uiPathNode(0xffffffff) {}
    virtual ~CombatPathingRequestCovered();

    static void* operator new(size_t size) { return Allocate_1408b7210(size); }

    void* spCoverSearch;            // 0x168
    void* spPath;                   // 0x170
    CombatCoveredPathParameters Parameters; // 0x178
    uint32_t uiPathNode;            // 0x188
    char pad18c[4];
};

template <class T>
class SmartPointer_1408b7210
{
public:
    SmartPointer_1408b7210& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};


// src: PC_PDB_2019 0x1408b7210
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_1408b7210<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CloneRequest();
}   // namespace f4m_1408b7210

// @f4 0x1408b7360
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408b7370 {
void BSTArray_ConstructDefaultItems_2(uint8_t *self,uint32_t a1,uint32_t a2)
{
    struct { uint64_t v; } w_v1;
    int64_t v2;

    v2 = *(int64_t *)self + (uint64_t)a1 * 0x28;
    if (a2 != 0) {
        w_v1.v = (uint64_t)a2;
        do {
            if (v2 != 0) {
                *(uint64_t *)(v2 + 0x20) = 0;
            }
            v2 = v2 + 0x28;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace f4m_1408b7370

// @f4 0x1408b73e0
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1408b73f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatCoverSearch;
class BSPathingSolution;
class CombatPathRequestCovered {
    CombatPathingRequest* spRequest;
    CombatCoverSearch* spCoverSearch;
    BSPathingSolution* spPath;
    struct CombatCoveredPathParameters {
        unsigned __int64 values[2];
    } Parameters;
public:
    CombatPathRequestCovered() : spRequest(nullptr), spCoverSearch(nullptr), spPath(nullptr), Parameters() {}
};
class CombatPathDestinationNone {};
template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone> CoveredPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1408b73f0
CombatObjectBase* BSTDerivedCreator<CoveredPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CoveredPath), 0, false);
    return new (storage) CoveredPath;
}
}   // namespace f4m_1408b73f0

// @f4 0x1408b7570
// BSTDerivedCreator<CombatPathingRequestCovered,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1408b7580 {
extern uint8_t DAT_142d0ea48[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(400),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_142d0ea48;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x30] = 0;
    *(uint32_t *)(destination1 + 0x31) = 0xffffffff;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1408b7580

// @f4 0x1408b8b80
// BSTDerivedCreator<CombatCoveredPathDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
namespace f4m_1408b8b90 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_2(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8b90

// @f4 0x1408b8c90
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8ca0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1408b8ca0

// @f4 0x1408b8cc0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8cd0 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_2(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8cd0

// @f4 0x1408b8cf0
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1408b8d00 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_3(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d00

// @f4 0x1408bce10
// CombatState::QTargetUnknown   combatstate.h:105
namespace f4m_1408bce20 {
// src: reasoned name. The fields this function touches.
struct Record_1408bce20 {
    char unk0[0x21];
    bool enabled;  // 21
    char unk22[0x1];
    bool blocked;  // 23
};

// src: reasoned name. Whether the record is enabled and not blocked.
bool CombatState_QTargetUnknown(const Record_1408bce20* record)
{
    if (record->enabled && !record->blocked) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408bce20

// @f4 0x1408bd570
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1408bd580 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd580
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bd580

// @f4 0x1408bd840
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyCovered>::Search   combatpathbuilder.inl:305
namespace f4m_1408bd850 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bd850
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bd850

// @f4 0x1408bdb10
// CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1408bdb20 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyCovered {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1408bdb20
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1408bdb20

// @f4 0x1408beb60
// BSTArray<CombatNavmeshSearchNode,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408beb70 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_1408beb70 {
    uint8_t pad[0x20];
    uint64_t a;
    Elem_1408beb70() : a(0) {}
};

struct Arr_1408beb70 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_1408beb70* p = reinterpret_cast<Elem_1408beb70*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_1408beb70();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1408beb70
bool Arr_1408beb70::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_1408beb70*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_1408beb70));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_1408beb70));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_1408beb70

// @f4 0x1408bee80
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408bee90 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Membere8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
	Membere0_Object ke0;
	Membere8_Object ke8;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->ud0, apThis->ud8, &apThis->ke0, &apThis->ke8);
}
}   // namespace f4m_1408bee90

// @f4 0x1408beeb0
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408beec0 {
struct Object;

struct Membera8_Object
{
	char data[0x8];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x98];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	Membera8_Object ka8;
	Memberb0_Object kb0;
};

void CombatPathingRequestCovered_SetData(unsigned __int64, unsigned __int64, void*, void*);

void CombatPathT_SetupRequest_2(Object* apThis)
{
	CombatPathingRequestCovered_SetData(apThis->u98, apThis->ua0, &apThis->ka8, &apThis->kb0);
}
}   // namespace f4m_1408beec0

// @f4 0x1408beee0
// CombatPathT<CombatCoveredPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408beef0 {
// src: reasoned name. The fields this function touches.
struct Record_1408beef0 {
    char unk0[0x78];
    void* first;  // 78
    void* second;  // 80
    void* third;  // 88
    void* fourth;  // 90
};

void CombatPathingRequestCovered_SetData(void* first, void* second, void* third, void* fourth);  // the call

// src: reasoned name. Calls 0x1408adb10 with the two pointers and the addresses of the next two fields.
void CombatPathT_SetupRequest_3(Record_1408beef0* record)
{
    CombatPathingRequestCovered_SetData(record->first, record->second, &record->third, &record->fourth);
}
}   // namespace f4m_1408beef0

// @f4 0x1408bef00
// CombatPathT<CombatPath,CombatPathRequestCovered,CombatPathDestinationNone>::SetupRequest   combatpath.h:270
namespace f4m_1408bef10 {
class RequestTarget;
class RequestKey;

void* CombatPathingRequestCovered_SetData(RequestTarget* target, RequestKey* key, void* result, void* extra);  // runs the request

// src: reasoned name. A stored request: target at +0x40, key at +0x48, result storage at +0x50, extra at +0x58.
class StoredRequest {
public:
    void* CombatPathT_SetupRequest_4();

    char unk00[0x40];
    RequestTarget* target;  // 40
    RequestKey* key;        // 48
    char result[8];         // 50
    char extra[8];          // 58
};

// Runs the stored request.
void* StoredRequest::CombatPathT_SetupRequest_4()
{
    return CombatPathingRequestCovered_SetData(target, key, result, extra);
}
}   // namespace f4m_1408bef10

// @f4 0x142a72380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a72390 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a72390

// @f4 0x142a72420
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestCovered''   combatcoveredpath.cpp:75
namespace f4m_142a72430 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestCovered();

void init_autoRegisterCombatPathingRequestCovered()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a5cde0, DAT_145a5ce40);
    atexit_f(destroy_autoRegisterCombatPathingRequestCovered);
}
}   // namespace f4m_142a72430

// @f4 0x142a72490
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestCoveredBuilder''   combatcoveredpath.cpp:78
namespace f4m_142a724a0 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde8[];
void AutoRegisterPathBuilderFactory_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestCoveredBuilder();

void init_autoRegisterCombatPathingRequestCoveredBuilder()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    AutoRegisterPathBuilderFactory_ctor(DAT_145a5cde8, DAT_145a5ce40);
    atexit_f(destroy_autoRegisterCombatPathingRequestCoveredBuilder);
}
}   // namespace f4m_142a724a0

// @f4 0x142a72500
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a72510 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a72510

// @f4 0x142a72580
// `anonymous namespace'::`dynamic initializer for 'registerCombatCoveredPathDebugData''   combatcoveredpath.cpp:82
namespace f4m_142a72590 {
extern unsigned char DAT_145a5cdf8[];
void AutoRegisterCombatObject_ctor_2(void*);
void atexit_f(void (*)());
void destroy_registerCombatCoveredPathDebugData();

void init_registerCombatCoveredPathDebugData()
{
    AutoRegisterCombatObject_ctor_2(DAT_145a5cdf8);
    atexit_f(destroy_registerCombatCoveredPathDebugData);
}
}   // namespace f4m_142a72590

// @f4 0x142a725a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPath_Covered_None''   combatcoveredpath.cpp:81
namespace f4m_142a725b0 {
extern unsigned char DAT_145a5cdf0[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatPath_Covered_None();

void init_registerCombatPath_Covered_None()
{
    AutoRegisterCombatObject_ctor(DAT_145a5cdf0);
    atexit_f(destroy_registerCombatPath_Covered_None);
}
}   // namespace f4m_142a725b0

// @f4 0x142a725c0
// `anonymous namespace'::`dynamic initializer for 'usCoveredPathShapeIDConst''   combatcoveredpath.cpp:84
namespace f4m_142a725d0 {
extern unsigned short usCoveredPathShapeIDConst_f;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCoveredPathShapeIDConst()
{
    usCoveredPathShapeIDConst_f = CombatObjectBase_GenerateClassType("Covered Path Shape");
}
}   // namespace f4m_142a725d0

// @f4 0x142a725e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a725f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5ce24;
extern float DAT_145a5ce28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5ce24 = fBS2HkScaleSC_f;
	DAT_145a5ce28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a725f0

// @f4 0x142a72610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a72620 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5ce14;
extern float DAT_145a5ce18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5ce14 = fHk2BSScaleSC;
	DAT_145a5ce18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a72620

// @f4 0x142bc5a40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5a50

// @f4 0x142bc5a50
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestCovered''
namespace f4m_142bc5a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a5cde0;

void destroy_autoRegisterCombatPathingRequestCovered()
{
    DAT_145a5cde0 = &DAT_142c69d18;
}
}   // namespace f4m_142bc5a60

// @f4 0x142bc5a60
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestCoveredBuilder''
namespace f4m_142bc5a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a5cde8;

void destroy_autoRegisterCombatPathingRequestCoveredBuilder()
{
    DAT_145a5cde8 = &DAT_142c69d00;
}
}   // namespace f4m_142bc5a70

// @f4 0x142bc5a70
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatCoveredPathDebugData''
namespace f4m_142bc5a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf8;

void destroy_registerCombatCoveredPathDebugData()
{
    DAT_145a5cdf8 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a80

// @f4 0x142bc5a80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPath_Covered_None''
namespace f4m_142bc5a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cdf0;

void destroy_registerCombatPath_Covered_None()
{
    DAT_145a5cdf0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5a90
