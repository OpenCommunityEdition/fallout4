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

// @f4 0x14252fb00
// BSPathingStreamRead::ReadEnum<enum `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::LARGE_DELTA_STATE>   bspathingstream.h:142
namespace f4m_14252fb10 {
struct Self_14252fb10 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual uint32_t Read(uint32_t* value);
};

// Reads one 32-bit value through the object's fifth virtual function and stores it into *out; returns what the read reports.
uint32_t BSPathingStreamRead_ReadEnum(Self_14252fb10* object, uint32_t* out)
{
    uint32_t value;
    uint32_t result = object->Read(&value);
    *out = value;
    return result;
}
}   // namespace f4m_14252fb10

// @f4 0x14252fb20
// BSPathingStreamRead::ReadEnum<enum `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::TRANSLATION_CONTROL_TYPE>   bspathingstream.h:142
namespace f4m_14252fb30 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14252fb30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_2(Source14252fb30* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14252fb30

// @f4 0x14252fb40
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<`anonymous namespace'::Movemen   bstcreatefactory.h:124
namespace f4m_14252fb50 {
// Forward declarations of vftables // src: PDB 1.10.155
extern const void *DAT_143032828[];
extern const void *DAT_143032848[];

// Forward declarations of callees // src: PDB 1.10.155
struct BSTFactoryManager; // src: reasoned
struct BSFixedString; // src: reasoned
BSTFactoryManager *__fastcall BSTSingletonImplicit_QInstance(void);
void __fastcall BSTScatterTableBase_SetAtImpl(void *scatterTable, const BSFixedString *identifier, const void **creatorPtr);

// AutoRegisterCreator constructor // src: PDB 1.10.155
struct AutoRegisterCreator { // src: reasoned
    const void *__vftable;
};

AutoRegisterCreator *__fastcall AutoRegisterCreator_ctor( // src: PDB 1.10.155
    AutoRegisterCreator *thisPtr,
    const BSFixedString *arIdentifier)
{
    thisPtr->__vftable = DAT_143032828;
    AutoRegisterCreator *thisa = thisPtr;
    BSTFactoryManager *v4 = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl((void *)((uintptr_t)v4 + 8), arIdentifier, (const void **)&thisa);
    thisPtr->__vftable = DAT_143032848;
    return thisPtr;
}
}   // namespace f4m_14252fb50

// @f4 0x14252fb90
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<`anonymous namespace'::MovementHand   bstcreatefactory.h:124
namespace f4m_14252fba0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_1430328a8[];
extern const void* const DAT_1430328c8[];

struct FixedString14252fba0 {
    const char* data;
};

struct FactoryManager14252fba0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fba0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString14252fba0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fba0 {
    const void* const* vftable;

    AutoRegisterCreator14252fba0* AutoRegisterCreator_ctor_2(const FixedString14252fba0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fba0* AutoRegisterCreator14252fba0::AutoRegisterCreator_ctor_2(const FixedString14252fba0& name)
{
    vftable = DAT_1430328a8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_1430328c8;
    return this;
}
}   // namespace f4m_14252fba0

// @f4 0x14252fbe0
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<`anonymous namespace'::M   bstcreatefactory.h:124
namespace f4m_14252fbf0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143032928[];
extern const void* const DAT_143032948[];

struct FixedString14252fbf0 {
    const char* data;
};

struct FactoryManager14252fbf0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14252fbf0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString14252fbf0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14252fbf0 {
    const void* const* vftable;

    AutoRegisterCreator14252fbf0* AutoRegisterCreator_ctor_3(const FixedString14252fbf0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14252fbf0* AutoRegisterCreator14252fbf0::AutoRegisterCreator_ctor_3(const FixedString14252fbf0& name)
{
    vftable = DAT_143032928;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_143032948;
    return this;
}
}   // namespace f4m_14252fbf0

// @f4 0x14252fc30
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFacto   bstfactory.h:205
namespace f4m_14252fc40 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_143032828[];

struct Key14252fc40 {
    const void* data;
};

struct FactoryManager14252fc40 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc40* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key14252fc40& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc40 {
    const void* const* vftable;

    AutoRegisterFactory14252fc40* AutoRegisterFactory_ctor(const Key14252fc40& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc40* AutoRegisterFactory14252fc40::AutoRegisterFactory_ctor(const Key14252fc40& key)
{
    vftable = DAT_143032828;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fc40

// @f4 0x14252fc80
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BS   bstfactory.h:205
namespace f4m_14252fc90 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_1430328a8[];

struct Key14252fc90 {
    const void* data;
};

struct FactoryManager14252fc90 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fc90* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key14252fc90& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fc90 {
    const void* const* vftable;

    AutoRegisterFactory14252fc90* AutoRegisterFactory_ctor_2(const Key14252fc90& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fc90* AutoRegisterFactory14252fc90::AutoRegisterFactory_ctor_2(const Key14252fc90& key)
{
    vftable = DAT_1430328a8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fc90

// @f4 0x14252fcd0
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegiste   bstfactory.h:205
namespace f4m_14252fce0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_143032928[];

struct Key14252fce0 {
    const void* data;
};

struct FactoryManager14252fce0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager14252fce0* BSTSingletonImplicit_QInstance();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl(void* factories, const Key14252fce0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14252fce0 {
    const void* const* vftable;

    AutoRegisterFactory14252fce0* AutoRegisterFactory_ctor_3(const Key14252fce0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14252fce0* AutoRegisterFactory14252fce0::AutoRegisterFactory_ctor_3(const Key14252fce0& key)
{
    vftable = DAT_143032928;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, key, self);
    return this;
}
}   // namespace f4m_14252fce0

// @f4 0x14252fd20
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper>::AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoa   movementagent.h:166
namespace f4m_14252fd30 {
// Vtables stored into the object during construction.
extern void* DAT_143032828;
extern void* DAT_143032868;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143032828;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143032868;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14252fd30

// @f4 0x14252fd90
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper>::AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper>   movementagent.h:166
namespace f4m_14252fda0 {
// Vtables stored into the object during construction.
extern void* DAT_1430328a8;
extern void* DAT_1430328e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_2(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430328a8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430328e8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14252fda0

// @f4 0x14252fe00
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper>::AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentTranslationC   movementagent.h:166
namespace f4m_14252fe10 {
// Vtables stored into the object during construction.
extern void* DAT_143032928;
extern void* DAT_143032968;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_3(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143032928;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143032968;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14252fe10

// @f4 0x14252fea0
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::MovementHandlerAgentAngleControllerLoadScrapper   movementagentsaveloadcompatibility.cpp:20
namespace f4m_14252feb0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void MovementAgent_ctor(ConstructedObject* object);

extern const char DAT_143032658;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* MovementHandlerAgentAngleControllerLoadScrapper_ctor(ConstructedObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &DAT_143032658;
    return object;
}
}   // namespace f4m_14252feb0

// @f4 0x14252fed0
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::MovementHandlerAgentLargeDeltaLoadScrapper   movementagentsaveloadcompatibility.cpp:65
namespace f4m_14252fee0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_1430326e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* MovementHandlerAgentLargeDeltaLoadScrapper_ctor();
};
// Base class constructor.
void MovementAgent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::MovementHandlerAgentLargeDeltaLoadScrapper_ctor()
{
    MovementAgent_ctor(this);
    vftable = DAT_1430326e8;
    return this;
}
}   // namespace f4m_14252fee0

// @f4 0x14252ff00
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::MovementHandlerAgentTranslationControllerLoadScrapper   movementagentsaveloadcompatibility.cpp:117
namespace f4m_14252ff10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_143032778[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* MovementHandlerAgentTranslationControllerLoadScrapper_ctor();
};
// Base class constructor.
void MovementAgent_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::MovementHandlerAgentTranslationControllerLoadScrapper_ctor()
{
    MovementAgent_ctor(this);
    vftable = DAT_143032778;
    return this;
}
}   // namespace f4m_14252ff10

// @f4 0x142530020
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142530030 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530030

// @f4 0x142530070
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142530080 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530080

// @f4 0x1425300c0
// AutoRegisterCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425300d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425300d0

// @f4 0x142530110
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting
namespace f4m_142530120 {
extern const unsigned char DAT_142c69048[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate // src: PDB 1.10.155

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64>>::scalar deleting destructor // src: PDB 1.10.155
void* AutoRegisterFactory_scalar_deleting_destructor(void* thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142c69048;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_142530120

// @f4 0x142530160
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destr
namespace f4m_142530170 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530170

// @f4 0x1425301b0
// AutoRegisterFactory<BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar del
namespace f4m_1425301c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425301c0

// @f4 0x142530200
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper>::`scalar deleting destructor'
namespace f4m_142530210 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530210

// @f4 0x142530250
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper>::`scalar deleting destructor'
namespace f4m_142530260 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142530260

// @f4 0x1425302a0
// AutoRegisterMovementAgentCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper>::`scalar deleting destructor'
namespace f4m_1425302b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425302b0

// @f4 0x1425302f0
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>::`scalar deleting destructor'
namespace f4m_142530300 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementHandlerAgentAngleControllerLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAngleControllerLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142530300

// @f4 0x142530340
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,MovementAgent>::`scalar deleting destructor'
namespace f4m_142530350 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementHandlerAgentLargeDeltaLoadScrapper, MovementAgent> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentLargeDeltaLoadScrapper_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142530350

// @f4 0x142530390
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,MovementAgent>::`scalar deleting destructor'
namespace f4m_1425303a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425303a0

// @f4 0x1425303e0
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::`scalar deleting destructor'
namespace f4m_1425303f0 {
extern const void* const DAT_143032658[];
void MovementAgent_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentAngleControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentAngleControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143032658;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1425303f0

// @f4 0x142530440
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::`scalar deleting destructor'
namespace f4m_142530450 {
extern const void* const DAT_1430326e8[];
void MovementAgent_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentLargeDeltaLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentLargeDeltaLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_1430326e8;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142530450

// @f4 0x1425304a0
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::`scalar deleting destructor'
namespace f4m_1425304b0 {
extern const void* const DAT_143032778[];
void MovementAgent_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementHandlerAgentTranslationControllerLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementHandlerAgentTranslationControllerLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143032778;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1425304b0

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

// @f4 0x142530650
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142530660 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142530660
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142530670
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142530680 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142530680
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142530690
// BSTDerivedCreator<`anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1425306a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1425306a0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425306b0
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::GetAgentSaveType   movementagentsaveloadcompatibility.cpp:46
namespace f4m_1425306c0 {
// Reports the object's type tag.
char MovementHandlerAgentAngleControllerLoadScrapper_GetAgentSaveType()
{
    return 2;
}
}   // namespace f4m_1425306c0

// @f4 0x1425306c0
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::GetAgentSaveType   movementagentsaveloadcompatibility.cpp:91
namespace f4m_1425306d0 {
// Virtual slot returning the handler's delta kind: a large-delta load scrapper.
unsigned char MovementHandlerAgentLargeDeltaLoadScrapper_GetAgentSaveType()
{
    return 6;
}
}   // namespace f4m_1425306d0

// @f4 0x1425306d0
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::GetAgentSaveType   movementagentsaveloadcompatibility.cpp:143
namespace f4m_1425306e0 {
// Virtual slot returning the handler's delta kind: a translation-controller load scrapper.
unsigned char MovementHandlerAgentTranslationControllerLoadScrapper_GetAgentSaveType()
{
    return 9;
}
}   // namespace f4m_1425306e0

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

// @f4 0x142530800
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::GetPipelineStageInterface   movementagentsaveloadcompatibility.cpp:53
namespace f4m_142530810 {
// Virtual slot 3: the angle-controller load scrapper reports no extra value.
int MovementHandlerAgentAngleControllerLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace f4m_142530810

// @f4 0x142530810
// `anonymous namespace'::MovementHandlerAgentLargeDeltaLoadScrapper::GetPipelineStageInterface   movementagentsaveloadcompatibility.cpp:98
namespace f4m_142530820 {
// Virtual slot 3: the large-delta load scrapper reports no extra value.
int MovementHandlerAgentLargeDeltaLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace f4m_142530820

// @f4 0x142530820
// `anonymous namespace'::MovementHandlerAgentTranslationControllerLoadScrapper::GetPipelineStageInterface   movementagentsaveloadcompatibility.cpp:150
namespace f4m_142530830 {
// Virtual slot 3: the translation-controller load scrapper reports no extra value.
int MovementHandlerAgentTranslationControllerLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace f4m_142530830

// @f4 0x142530830
// `anonymous namespace'::MovementHandlerAgentAngleControllerLoadScrapper::LoadGame   movementagentsaveloadcompatibility.cpp:57
namespace f4m_142530840 {
// Does nothing (an empty override or callback).
void MovementHandlerAgentAngleControllerLoadScrapper_LoadGame()
{
}
}   // namespace f4m_142530840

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
