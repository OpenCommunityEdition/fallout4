#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f687f0
// BSInterpValueModifier::BSInterpValueModifier   bsinterpvaluemodifier.cpp:24
namespace f4m_141f68800 {
extern "C" uint8_t DAT_142ea50b8[];

extern "C" void hkbNode_ctor(void* self, uint32_t size);

// src: RTTI (??_7BSInterpValueModifier@@6B@)
struct BSInterpValueModifier
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint64_t m_uFlags30;  // 0x30
    uint8_t m_auGap38[0x18];
    uint8_t m_bEnabled;   // 0x50
    uint8_t m_auGap51[7];
    void* m_pField58;     // 0x58
    void* m_pField60;     // 0x60
    uint32_t m_uField68;  // 0x68
};

// src: reasoned name — initialises the interpolation value modifier.
BSInterpValueModifier* BSInterpValueModifier_ctor(BSInterpValueModifier* self)
{
    hkbNode_ctor(self, 0x70);
    self->m_pVtable = DAT_142ea50b8;
    self->m_bEnabled = 1;
    self->m_pField58 = NULL;
    self->m_pField60 = NULL;
    self->m_uField68 = 0;
    self->m_uFlags30 |= 2;
    return self;
}
}   // namespace f4m_141f68800

// @f4 0x141f68840
// BSInterpValueModifier::BSInterpValueModifier   bsinterpvaluemodifier.cpp:32
namespace f4m_141f68850 {
// Stand-in for BSInterpValueModifier's base class; its constructor is hkbNode_ctor_2.
class BSInterpModifierBase_FUN_1418bb890
{
public:
    BSInterpModifierBase_FUN_1418bb890() throw();
    virtual ~BSInterpModifierBase_FUN_1418bb890();

    char pad08[0x30 - 0x8];
    uint64_t flags;             // 0x30
    char pad38[0x43 - 0x38];
    uint8_t interpMode;         // 0x43
};

struct InterpOptions_141f68850
{
    int interpolate;
};

// src: RTTI (??_7BSInterpValueModifier@@6B@)
class BSInterpValueModifier : public BSInterpModifierBase_FUN_1418bb890
{
public:
    BSInterpValueModifier(InterpOptions_141f68850 options);
    virtual ~BSInterpValueModifier();
};

BSInterpValueModifier::BSInterpValueModifier(InterpOptions_141f68850 options)
{
    flags |= 2;
    if (options.interpolate)
        interpMode = 0x70;
}
}   // namespace f4m_141f68850

// @f4 0x141f68880
// BSInterpValueModifier::isValid   bsinterpvaluemodifier.cpp:87
namespace f4m_141f68890 {
class BSInterpValueModifier;

bool BSInterpValueModifier_isValid(const BSInterpValueModifier*)
{
    return true;
}
}   // namespace f4m_141f68890

// @f4 0x141f68890
// BSInterpValueModifier::cloneNode   bsinterpvaluemodifier.cpp:58
namespace f4m_141f688a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSInterpValueModifier_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f688a0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x70);
    return mem ? BSInterpValueModifier_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f688a0

// @f4 0x141f688e0
// BSInterpValueModifier::activate   bsinterpvaluemodifier.cpp:65
namespace f4m_141f688f0 {
// Modifier that interpolates a value over time.
struct BSInterpValueModifier
{
    uint8_t pad00[0x68];
    uint32_t state;  // 0x68

    void BSInterpValueModifier_activate();
};

// Resets the interpolation state.
void BSInterpValueModifier::BSInterpValueModifier_activate()
{
    state = 0;
}
}   // namespace f4m_141f688f0

// @f4 0x141f688f0
// BSInterpValueModifier::update   bsinterpvaluemodifier.cpp:74
namespace f4m_141f68900 {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbVariableBindingSet;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, hkReal timestep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode {
    hkBool m_enable;
    hkBool m_padModifier[3];
};

namespace BSCustomUtils {
float CalcTimeDeltaAdjustedGain(float gain, float timeDelta);
}

class BSInterpValueModifier : public hkbModifier {
public:
    void update(const hkbContext& context, hkReal timestep) override;

private:
    hkReal m_source;
    hkReal m_target;
    hkReal m_result;
    hkReal m_gain;
    hkReal m_timeStep;
};

static_assert(sizeof(hkbModifier) == 0x58, "Modifier base layout");
static_assert(sizeof(BSInterpValueModifier) == 0x70, "Interpolation modifier layout");

// src: PC_PDB_2019 0x141f68900
void BSInterpValueModifier::update(const hkbContext&, hkReal timestep)
{
    const hkReal source = m_source;
    m_timeStep = timestep;
    m_result = BSCustomUtils::CalcTimeDeltaAdjustedGain(m_gain, timestep) * (m_target - source) + source;
}
}   // namespace f4m_141f68900

// @f4 0x141f68940
// BSInterpValueModifier::BSInterpValueModifier   bsinterpvaluemodifier.cpp:50
namespace f4m_141f68950 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
};

extern void* DAT_142def588[];
extern void* DAT_142ea50b8[];
void hkbNode_ctor_3();

Object* BSInterpValueModifier_ctor_2(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_3();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea50b8;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = apArg1->u60;
	apThis->u64 = apArg1->u64;
	unsigned int v0 = apArg1->u68;
	apThis->u30 = apThis->u30 | 2;
	apThis->u68 = v0;
	return apThis;
}
}   // namespace f4m_141f68950

// @f4 0x141f68a40
// BSInterpValueModifier::`scalar deleting destructor'
namespace f4m_141f68a50 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSInterpValueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSInterpValueModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 112 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68a50
