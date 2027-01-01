#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x14252f770
// MovementAgentSaveLoadCompatibility::InitSDM   movementagentsaveloadcompatibility.cpp:170
namespace f4m_14252f780 {
struct FixedString { const char* data; };
struct FactoryDispatch;
struct Creator { const FactoryDispatch* dispatch; };
struct Entry { FixedString key; Creator* value; Entry* next; };
struct Registry {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    Entry local[64];
    Entry* entries;
};
struct OverwriteExisting {};
struct Manager { void* dispatch; Registry factories; };

extern void BSFixedString_ctor(FixedString*, const char*);
extern int atexit_f(void (*)());
extern Manager* BSTSingletonImplicit_QInstance();
extern void BSCRC32_GenerateCRC(unsigned*, const char*, unsigned);
extern bool BSTScatterTableKernel_SetAt(Registry*, Entry*, unsigned, const FixedString*, Creator* const*, const OverwriteExisting&);
extern void BSTScatterTableBase_Rehash(Registry*);
extern void MovementAgent_RegisterSaveType(unsigned char, const FixedString*);
extern __declspec(thread) unsigned etMemContextS;
extern unsigned DAT_1465949e0;
extern FixedString DAT_1465949a8;
extern unsigned DAT_1465949b0;
extern Creator autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f;
extern const FactoryDispatch DAT_143032828, DAT_143032868;
extern void QClassAgentType_2_destroy_typeString();
extern void InitSDM_2_destroy_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper();
extern FixedString DAT_1465949b8;
extern unsigned DAT_1465949c0;
extern Creator autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f;
extern const FactoryDispatch DAT_1430328a8, DAT_1430328e8;
extern void QClassAgentType_2_destroy_typeString_2();
extern void InitSDM_2_destroy_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper();
extern FixedString DAT_1465949c8;
extern unsigned DAT_1465949d0;
extern Creator autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f;
extern const FactoryDispatch DAT_143032928, DAT_143032968;
extern void QClassAgentType_2_destroy_typeString_3();
extern void InitSDM_2_destroy_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper();

inline void registerFactory(const FixedString* name, Creator* const& creator) {
    Registry* registry = &BSTSingletonImplicit_QInstance()->factories;
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, name->data, 0);
    unsigned keyHash = hash;
    OverwriteExisting overwrite;
    while (!BSTScatterTableKernel_SetAt(registry, registry->entries, keyHash, name, &creator, overwrite))
        BSTScatterTableBase_Rehash(registry);
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

void MovementAgentSaveLoadCompatibility_InitSDM() {
    MemoryContext context(76);
    if (!(DAT_1465949e0 & 1)) {
        DAT_1465949e0 |= 1;
        if (!(DAT_1465949b0 & 1)) {
            DAT_1465949b0 |= 1;
            BSFixedString_ctor(&DAT_1465949a8, "Angle Controller");
            atexit_f(QClassAgentType_2_destroy_typeString);
        }
        autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f.dispatch = &DAT_143032828;
        registerFactory(&DAT_1465949a8, &autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f);
        autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f.dispatch = &DAT_143032868;
        MovementAgent_RegisterSaveType(2, &DAT_1465949a8);
        atexit_f(InitSDM_2_destroy_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper);
    }
    if (!(DAT_1465949e0 & 2)) {
        DAT_1465949e0 |= 2;
        if (!(DAT_1465949c0 & 1)) {
            DAT_1465949c0 |= 1;
            BSFixedString_ctor(&DAT_1465949b8, "Large Delta Idle");
            atexit_f(QClassAgentType_2_destroy_typeString_2);
        }
        autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f.dispatch = &DAT_1430328a8;
        registerFactory(&DAT_1465949b8, &autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f);
        autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f.dispatch = &DAT_1430328e8;
        MovementAgent_RegisterSaveType(6, &DAT_1465949b8);
        atexit_f(InitSDM_2_destroy_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper);
    }
    if (!(DAT_1465949e0 & 4)) {
        DAT_1465949e0 |= 4;
        if (!(DAT_1465949d0 & 1)) {
            DAT_1465949d0 |= 1;
            BSFixedString_ctor(&DAT_1465949c8, "Translation Controller");
            atexit_f(QClassAgentType_2_destroy_typeString_3);
        }
        autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f.dispatch = &DAT_143032928;
        registerFactory(&DAT_1465949c8, &autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f);
        autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f.dispatch = &DAT_143032968;
        MovementAgent_RegisterSaveType(9, &DAT_1465949c8);
        atexit_f(InitSDM_2_destroy_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper);
    }
    context.restore();
}
}   // namespace f4m_14252f780

// @f4 0x142530500
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142530510 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143032658[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(Result1*);

Result1* BSTDerivedCreator_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = DAT_143032658;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142530510

// @f4 0x142530570
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142530580 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1430326e8[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(Result1*);

Result1* BSTDerivedCreator_Create_2()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = DAT_1430326e8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142530580

// @f4 0x1425305e0
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1425305f0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143032778[];
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgent_ctor(Result1*);

Result1* BSTDerivedCreator_Create_3()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	if (r1)
	{
	MovementAgent_ctor(r1);
	r1->pVtable = DAT_143032778;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1425305f0

// @f4 0x1425306e0
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::GetAgentType   movementagentsaveloadcompatibility.cpp:34
namespace f4m_1425306f0 {
extern int DAT_1465949b0;
extern unsigned char DAT_1465949a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAngleControllerLoadScrapper_GetAgentType()
{
    if ((DAT_1465949b0 & 1) == 0)
    {
        DAT_1465949b0 = DAT_1465949b0 | 1;
        BSFixedString_ctor(DAT_1465949a8, "Angle Controller");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_1465949a8;
}
}   // namespace f4m_1425306f0

// @f4 0x142530740
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::GetAgentType   movementagentsaveloadcompatibility.cpp:79
namespace f4m_142530750 {
extern int DAT_1465949c0;
extern unsigned char DAT_1465949b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentType()
{
    if ((DAT_1465949c0 & 1) == 0)
    {
        DAT_1465949c0 = DAT_1465949c0 | 1;
        BSFixedString_ctor(DAT_1465949b8, "Large Delta Idle");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return DAT_1465949b8;
}
}   // namespace f4m_142530750

// @f4 0x1425307a0
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::GetAgentType   movementagentsaveloadcompatibility.cpp:131
namespace f4m_1425307b0 {
extern int DAT_1465949d0;
extern unsigned char DAT_1465949c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_3();

void* MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentType()
{
    if ((DAT_1465949d0 & 1) == 0)
    {
        DAT_1465949d0 = DAT_1465949d0 | 1;
        BSFixedString_ctor(DAT_1465949c8, "Translation Controller");
        atexit_f(QClassAgentType_2_destroy_typeString_3);
    }
    return DAT_1465949c8;
}
}   // namespace f4m_1425307b0

// @f4 0x142530840
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::LoadGame   movementagentsaveloadcompatibility.cpp:102
namespace f4m_142530850 {
class MovementHandlerAgentLargeDeltaLoadScrapper;

struct Source_142530850 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentLargeDeltaLoadScrapper's vtable); the function's
// name is not known. Reads one value from the source it is given into a local and discards it.
void MovementHandlerAgentLargeDeltaLoadScrapper_LoadGame(MovementHandlerAgentLargeDeltaLoadScrapper* object, Source_142530850* source)
{
    uint32_t value;
    source->Read(&value);
}
}   // namespace f4m_142530850

// @f4 0x142530860
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::LoadGame   movementagentsaveloadcompatibility.cpp:154
namespace f4m_142530870 {
class MovementHandlerAgentTranslationControllerLoadScrapper;

struct Source_142530870 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(uint32_t* value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void ReadFlag(bool* value);
};

// src: RTTI (slot 12 of the anonymous-namespace MovementHandlerAgentTranslationControllerLoadScrapper's vtable); the
// function's name is not known. Reads a flag and a 32-bit value from the source and discards both.
void MovementHandlerAgentTranslationControllerLoadScrapper_LoadGame(MovementHandlerAgentTranslationControllerLoadScrapper* object, Source_142530870* source)
{
    bool flag = false;
    source->ReadFlag(&flag);
    uint32_t value;
    source->ReadValue(&value);
}
}   // namespace f4m_142530870

// @f4 0x1425308c0
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::QClassAgentType   movementagentsaveloadcompatibility.cpp:27
namespace f4m_1425308d0 {
extern int DAT_1465949b0;
extern unsigned char DAT_1465949a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentAngleControllerLoadScrapper_QClassAgentType()
{
    if ((DAT_1465949b0 & 1) == 0)
    {
        DAT_1465949b0 = DAT_1465949b0 | 1;
        BSFixedString_ctor(DAT_1465949a8, "Angle Controller");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return DAT_1465949a8;
}
}   // namespace f4m_1425308d0

// @f4 0x142530920
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::QClassAgentType   movementagentsaveloadcompatibility.cpp:72
namespace f4m_142530930 {
extern int DAT_1465949c0;
extern unsigned char DAT_1465949b8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentLargeDeltaLoadScrapper_QClassAgentType()
{
    if ((DAT_1465949c0 & 1) == 0)
    {
        DAT_1465949c0 = DAT_1465949c0 | 1;
        BSFixedString_ctor(DAT_1465949b8, "Large Delta Idle");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return DAT_1465949b8;
}
}   // namespace f4m_142530930

// @f4 0x142530980
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::QClassAgentType   movementagentsaveloadcompatibility.cpp:124
namespace f4m_142530990 {
extern int DAT_1465949d0;
extern unsigned char DAT_1465949c8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_3();

void* MovementHandlerAgentTranslationControllerLoadScrapper_QClassAgentType()
{
    if ((DAT_1465949d0 & 1) == 0)
    {
        DAT_1465949d0 = DAT_1465949d0 | 1;
        BSFixedString_ctor(DAT_1465949c8, "Translation Controller");
        atexit_f(QClassAgentType_2_destroy_typeString_3);
    }
    return DAT_1465949c8;
}
}   // namespace f4m_142530990

// @f4 0x142c03030
// `MovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentAngleControllerLoadScrapper''
namespace f4m_142c03040 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementHandlerAgentAngleControllerLoadScrapper()
{
    autoRegisterMovementHandlerAgentAngleControllerLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142c03040

// @f4 0x142c03040
// `MovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper''
namespace f4m_142c03050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper()
{
    autoRegisterMovementHandlerAgentLargeDeltaLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142c03050

// @f4 0x142c03050
// `MovementAgentSaveLoadCompatibility::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper''
namespace f4m_142c03060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f;

void InitSDM_2_destroy_autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper()
{
    autoRegisterMovementHandlerAgentTranslationControllerLoadScrapper_f = &DAT_142c69048;
}
}   // namespace f4m_142c03060

// @f4 0x142c03060
// ``anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949a8;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&DAT_1465949a8); }
}   // namespace f4m_142c03070

// @f4 0x142c03070
// ``anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949b8;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&DAT_1465949b8); }
}   // namespace f4m_142c03080

// @f4 0x142c03080
// ``anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949c8;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_3() { BSFixedString_dtor(&DAT_1465949c8); }
}   // namespace f4m_142c03090
