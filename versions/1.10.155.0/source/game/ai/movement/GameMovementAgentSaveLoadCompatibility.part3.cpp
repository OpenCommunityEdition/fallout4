#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1409c3790
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1409c37a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct MovementPlannerAgentScrapper
{
    const void* vtable;
    void* owner;
    unsigned int flags;
};

// Base scrapper constructor.
void MovementAgent_ctor(MovementPlannerAgentScrapper* scrapper) throw();

// MovementPlannerAgentHorseControlsLoadScrapper vtable.
extern const void* DAT_142d10788[];

MovementPlannerAgentScrapper* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MovementPlannerAgentScrapper* scrapper = static_cast<MovementPlannerAgentScrapper*>(
        DAT_1438cc980.Allocate(sizeof(MovementPlannerAgentScrapper), 0, false));
    if (scrapper)
    {
        MovementAgent_ctor(scrapper);
        scrapper->vtable = DAT_142d10788;
        return scrapper;
    }
    return 0;
}
}   // namespace f4m_1409c37a0

// @f4 0x1409c3800
// BSTDerivedCreator<`anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1409c3810 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void MovementAgent_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d10818;

struct MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810 {
    void* vtable;
};

extern "C" MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* BSTDerivedCreator_Create_2()
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* obj =
        static_cast<MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810*>(
            MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0));
    if (obj != nullptr) {
        MovementAgent_ctor(obj);
        obj->vtable = &DAT_142d10818;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_1409c3810

// @f4 0x1409c38d0
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::GetAgentType   gamemovementagentsaveloadcompatibility.cpp:37
namespace f4m_1409c38e0 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        BSFixedString_ctor(DAT_145a5e380, "Planner Horse Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c38e0

// @f4 0x1409c3930
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentType   gamemovementagentsaveloadcompatibility.cpp:82
namespace f4m_1409c3940 {
extern int DAT_145a5e398;
extern unsigned char DAT_145a5e390[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType()
{
    if ((DAT_145a5e398 & 1) == 0)
    {
        DAT_145a5e398 = DAT_145a5e398 | 1;
        BSFixedString_ctor(DAT_145a5e390, "Planner Keep Offset");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return DAT_145a5e390;
}
}   // namespace f4m_1409c3940

// @f4 0x1409c39c0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame   gamemovementagentsaveloadcompatibility.cpp:105
namespace f4m_1409c39d0 {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* value);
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
    virtual void vf12(void* value);
};

namespace
{

struct MovementPlannerAgentKeepOffsetLoadScrapper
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
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x1409c39d0
void MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t scrapActorFormID;
    uint32_t scrapOffsetParams[8];

    arStream.vf12(&scrapActorFormID);
    arStream.Read(&scrapOffsetParams[0]);
    arStream.Read(&scrapOffsetParams[1]);
    arStream.Read(&scrapOffsetParams[2]);
    arStream.Read(&scrapOffsetParams[3]);
    arStream.Read(&scrapOffsetParams[4]);
    arStream.Read(&scrapOffsetParams[5]);
    arStream.Read(&scrapOffsetParams[6]);
    arStream.Read(&scrapOffsetParams[7]);
}

}
}   // namespace f4m_1409c39d0

// @f4 0x1409c3a70
// `anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentType   gamemovementagentsaveloadcompatibility.cpp:30
namespace f4m_1409c3a80 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        BSFixedString_ctor(DAT_145a5e380, "Planner Horse Controls");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c3a80

// @f4 0x1409c3ad0
// `anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentType   gamemovementagentsaveloadcompatibility.cpp:75
namespace f4m_1409c3ae0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5e390;
extern uint32_t DAT_145a5e398; // initialisation flags of the function-local name object

void BSFixedString_ctor(NodeName* name, const char* text);
int atexit_f(void (*function)());
void QClassAgentType_2_destroy_typeString_3();

NodeName* MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType()
{
    if (!(DAT_145a5e398 & 1))
    {
        DAT_145a5e398 |= 1;
        BSFixedString_ctor(&DAT_145a5e390, "Planner Keep Offset");
        atexit_f(QClassAgentType_2_destroy_typeString_3);
    }
    return &DAT_145a5e390;
}
}   // namespace f4m_1409c3ae0

// @f4 0x142bc6170
// `GameMovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementPlannerAgentHorseControlsLoadScrapper''
namespace f4m_142bc6180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementPlannerAgentHorseControlsLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper()
{
    autoRegisterMovementPlannerAgentHorseControlsLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142bc6180

// @f4 0x142bc6180
// `GameMovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper''
namespace f4m_142bc6190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper()
{
    autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142bc6190

// @f4 0x142bc6190
// ``anonymous namespace'::MovementPlannerAgentHorseControlsLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142bc61a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e380;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&DAT_145a5e380); }
}   // namespace f4m_142bc61a0

// @f4 0x142bc61a0
// ``anonymous namespace'::MovementPlannerAgentKeepOffsetLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142bc61b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a5e390;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&DAT_145a5e390); }
}   // namespace f4m_142bc61b0
