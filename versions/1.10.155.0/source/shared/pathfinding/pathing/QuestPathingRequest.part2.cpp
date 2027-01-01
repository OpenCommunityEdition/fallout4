#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>

// @f4 0x1402889a0
// QuestPathingRequest::GetType   questpathingrequest.cpp:44
namespace f4m_1402889b0 {
extern int crc_f;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int QuestPathingRequest_GetType()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    return crc_f;
}
}   // namespace f4m_1402889b0

// @f4 0x1402889e0
// QuestPathingRequest::GetClassType   questpathingrequest.cpp:51
namespace f4m_1402889f0 {
extern int crc_f;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int QuestPathingRequest_GetClassType()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    return crc_f;
}
}   // namespace f4m_1402889f0

// @f4 0x140288ad0
// QuestPathingRequestBuilder::BuildPath   questpathingrequest.cpp:109
namespace f4m_140288ae0 {
struct BSPathingLocation { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; };
struct BSPathingNodeEntry : BSPathingLocation { uint64_t unk30; };

struct QuestPathingRequest {
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation kStart;
    uint64_t unk40[3];
    BSPathingLocation kEnd;
    uint64_t unk88[0x13];
    BSPathingNodeEntry* pEntries;
    uint64_t unk128;
    uint32_t uiCount;
    uint32_t unk134;
    bool unk138;
    bool bFlag139;
    uint8_t unk13a[0x4e];
    bool bResult;
};

struct BSVirtualPathingNodeArray {
    uint64_t unk00;
};
void BSTArray_Add(BSVirtualPathingNodeArray* apArray, const BSPathingLocation* apValue);

struct BSPathingSolution {
    uint64_t unk00;
    BSVirtualPathingNodeArray kNodes;
    uint8_t unk10[0x9c];
    bool bFlag;
};

template <class T> struct BSTSmartPointer { T* pPtr; };
struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<QuestPathingRequest> ReqPtr;
typedef BSTSmartPointer<BSPathingSolution> SolPtr;

class QuestPathingRequestBuilder {
public:
    bool BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const;
};

bool QuestPathingRequestBuilder_BuildPathInternal(const QuestPathingRequestBuilder* apBuilder, const ReqPtr& arspRequest, BSPathingLocation& arStart, BSPathingLocation& arEnd, bool abFlag);
BSPathingLocation* BSPathingLocation_ctor(BSPathingLocation* apThis, const BSPathingLocation& arSource);


// src: PC_PDB_2019 0x140288ae0
bool QuestPathingRequestBuilder::BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const
{
    bool bFlag = arspRequest.pPtr->bFlag139;
    BSPathingLocation* pStart = &arspRequest.pPtr->kStart;
    BSPathingLocation* pEnd = &arspRequest.pPtr->kEnd;
    bool bResult = false;
    if (QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, *pEnd, bFlag)) {
        bResult = true;
        arspRequest.pPtr->bResult = false;
    } else if (arspRequest.pPtr->uiCount >= 2) {
        bResult = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *arspRequest.pPtr->pEntries, *pEnd, bFlag);
        if (!bResult)
            bResult = QuestPathingRequestBuilder_BuildPathInternal(this, arspRequest, *pStart, arspRequest.pPtr->pEntries[arspRequest.pPtr->uiCount - 1], bFlag);
        arspRequest.pPtr->bResult = bResult;
    }
    if (bResult) {
        BSPathingLocation kTemp;
        BSPathingSolution* pSolution = arspSolution.pPtr;
        BSTArray_Add(&pSolution->kNodes, BSPathingLocation_ctor(&kTemp, arspRequest.pPtr->kStart));
        pSolution = arspSolution.pPtr;
        BSTArray_Add(&pSolution->kNodes, BSPathingLocation_ctor(&kTemp, arspRequest.pPtr->kStart));
    }
    arspSolution.pPtr->bFlag = false;
    return bResult;
}
}   // namespace f4m_140288ae0

// @f4 0x140288c20
// QuestPathingRequestBuilder::BuildPathInternal   questpathingrequest.cpp:170
namespace f4m_140288c30 {
// src: PC_PDB_2019 0x140288c30

class BSPathingLocation;
class BSPathingCell;
class TeleportPath;
class BSPathingLockData;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Traits>
class BSTSmartPointer {
public:
    T* pPtr;
};

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class TeleportPath {
public:
    void Clear();
};

class QuestPathingRequest {
public:
    char pad000[0xd0];
    void* pLockData;
    unsigned int flags;
    bool IsLocked() const { return (flags & 0xc) == 4; }
    char pad0dc[0x64];
    TeleportPath teleportPath;
};

class BSPathingLocation {
public:
    float Location[3];
    void const* pNavMesh;
    void const* pNavMeshes;
    char pad020[0x10];
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    BSPathingCellPtr const& GetCell() const;
};

class BSPathingCell {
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
    virtual bool CanPathTo(BSPathingCellPtr const&);
};

extern void* DAT_1458cd038;

bool Pathing_BuildLowStraightLinePath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*);
bool Pathing_BuildLowPath(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*,
                   BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION, bool);

class QuestPathingRequestBuilder {
public:
    bool BuildPathInternal(
        BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
        BSPathingLocation& arPathingStart,
        BSPathingLocation& arPathingEnd,
        bool aUseStraightLinePath) const;
};

bool QuestPathingRequestBuilder::BuildPathInternal(
    BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSPathingLocation& arPathingStart,
    BSPathingLocation& arPathingEnd,
    bool aUseStraightLinePath) const {
    arspRequest.pPtr->teleportPath.Clear();

    if (aUseStraightLinePath) {
        if (arPathingStart.GetCell().pPtr != 0 && arPathingEnd.GetCell().pPtr != 0) {
            if (arPathingStart.GetCell().pPtr->CanPathTo(arPathingEnd.GetCell())) {
                return Pathing_BuildLowStraightLinePath(
                    DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath);
            }
        }
    }

    void* lockData = arspRequest.pPtr->pLockData;
   return Pathing_BuildLowPath(
        DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath,
        (BSPathingLockData*)lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(arspRequest.pPtr->IsLocked() ? 1 : 2), true);
}
}   // namespace f4m_140288c30

// @f4 0x140289fc0
// AutoRegisterPathBuilderFactory<QuestPathingRequest,QuestPathingRequestBuilder>::BuildPath   bspathfind.h:563
namespace f4m_140289fd0 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t crc_f;
bool QuestPathingRequestBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath(uint8_t *self,int64_t *a1, uint8_t *a3)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *home_10;

    v2 = (int64_t *)*a1;
    if (v2 != (int64_t *)0x0) {
        if (crc_f == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&crc_f), (char const *__restrict)("QuestPathingRequest"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = crc_f;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*a1;
            home_10 = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = QuestPathingRequestBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&home_10,a3);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB_1407905c2;
        }
    }
    v5 = false;
LAB_1407905c2:
    this_00 = *(uint8_t **)a3;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace f4m_140289fd0

// @f4 0x14028a110
// BSTDerivedCreator<QuestPathingRequest,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14028a120 {
struct Result1;

struct Member140_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	Member140_Result1 k140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c69cb8[];
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_ctor(Result1*);
void TeleportPath_ctor(void*);
void TeleportPath_Clear(void*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x190, 0, false));
	if (r1)
	{
	BSPathingRequest_ctor(r1);
	r1->pVtable = DAT_142c69cb8;
	TeleportPath_ctor(&r1->k140);
	TeleportPath_Clear(&r1->k140);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14028a120

// @f4 0x14028a200
// BSPathingRequest::GetActorLockData   bspathingrequest.h:164
namespace f4m_14028a210 {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_GetActorLockData(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_14028a210

// @f4 0x14028a220
// BSPathingRequest::GetIgnoreLocks   bspathingrequest.h:247
namespace f4m_14028a230 {
// Reasoned: whether the 2-bit state in bits 2-3 of the flags at 0xd8 is 1.
struct FUN_14028a230_Object
{
    bool BSPathingRequest_GetIgnoreLocks() const;

    uint8_t           unk00[0xd8];
    volatile uint32_t flags; // 0xd8, updated by other threads
};

bool FUN_14028a230_Object::BSPathingRequest_GetIgnoreLocks() const
{
    return (flags & 0xC) == 4;
}
}   // namespace f4m_14028a230

// @f4 0x1429bf4e0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterQuestPathBuilder''   questpathingrequest.cpp:27
namespace f4m_1429bf4f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSCRC32_GenerateCRC(uint32_t* object, const char* name, void* context, void* reserved);
void AutoRegisterPathBuilderFactory_ctor(unsigned char* object, uint32_t value);
int atexit_f(void* destructor);

extern uint32_t crc_f;
extern unsigned char DAT_1458e1bf0[];
extern unsigned char destroy_autoRegisterQuestPathBuilder[];

void init_autoRegisterQuestPathBuilder()
{
    if (crc_f == 0)
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", nullptr, nullptr);
    AutoRegisterPathBuilderFactory_ctor(DAT_1458e1bf0, crc_f);
    atexit_f(destroy_autoRegisterQuestPathBuilder);
}
}   // namespace f4m_1429bf4f0

// @f4 0x1429bf530
// `anonymous namespace'::`dynamic initializer for 'autoRegisterQuestPathingRequest''   questpathingrequest.cpp:24
namespace f4m_1429bf540 {
extern int crc_f;
extern unsigned char DAT_1458e1be8[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterQuestPathingRequest();

void init_autoRegisterQuestPathingRequest()
{
    if (crc_f == 0)
    {
        BSCRC32_GenerateCRC(&crc_f, "QuestPathingRequest", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_1458e1be8, crc_f);
    atexit_f(destroy_autoRegisterQuestPathingRequest);
}
}   // namespace f4m_1429bf540

// @f4 0x142b61bf0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterQuestPathBuilder''
namespace f4m_142b61c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_1458e1bf0;

void destroy_autoRegisterQuestPathBuilder_2()
{
    DAT_1458e1bf0 = &DAT_142c69d00;
}
}   // namespace f4m_142b61c00

// @f4 0x142b61c00
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterQuestPathingRequest''
namespace f4m_142b61c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_1458e1be8;

void destroy_autoRegisterQuestPathingRequest()
{
    DAT_1458e1be8 = &DAT_142c69d18;
}
}   // namespace f4m_142b61c10
