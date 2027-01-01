#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3b50
// finishLoadedObjecthkbFootIkControlsModifierLeg   hkbfootikcontrolsmodifierreflection.cpp:162
namespace f4m_141de3b60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlsModifierLeg_f() {
}
}   // namespace f4m_141de3b60

// @f4 0x141de3b60
// cleanupLoadedObjecthkbFootIkControlsModifierLeg   hkbfootikcontrolsmodifierreflection.cpp:168
namespace f4m_141de3b70 {
// src: PC_PDB_2019 0x141de3b70

struct hkRefObj_141de3b70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141de3b70 {
    uint8_t unk00[0x18];
    hkRefObj_141de3b70* m_pntr;
};

void target_141de3b70(hkbClipTrigger_141de3b70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3b70

// @f4 0x141de3bd0
// finishLoadedObjecthkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:278
namespace f4m_141de3be0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbFootIkControlsModifier_ctor(void* apThis);

void finishLoadedObjecthkbFootIkControlsModifier_f(void* apThis)
{
	if (apThis)
		hkbFootIkControlsModifier_ctor(apThis);
}
}   // namespace f4m_141de3be0

// @f4 0x141de3bf0
// cleanupLoadedObjecthkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:284
namespace f4m_141de3c00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbFootIkControlsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3c00

// @f4 0x141de3c00
// getVtablehkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:288
namespace f4m_141de3c10 {
// src: REASONED - constructs an hkbFootIkControlsModifier on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbFootIkControlsModifier
{
public:
    hkbFootIkControlsModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbFootIkControlsModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkControlsModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de3c10

// @f4 0x141de3c30
// hkbFootIkControlsModifier::Leg::~Leg
namespace f4m_141de3c40 {
// src: PC_PDB_2019 0x141de3c40

struct hkRefObj_141de3c40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141de3c40 {
    uint8_t unk00[0x18];
    hkRefObj_141de3c40* m_pntr;
};

void target_141de3c40(hkbClipTrigger_141de3c40* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3c40

// @f4 0x141de3cc0
// hkbFootIkControlsModifier::Leg::operator delete   hkbfootikcontrolsmodifier.h:73
namespace f4m_141de3cd0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkbFootIkControlsModifier_Leg_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141de3cd0

// @f4 0x141de3d00
// hkbFootIkControlsModifier::Leg::`scalar deleting destructor'
namespace f4m_141de3d10 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??_GLeg@hkbFootIkControlsModifier@@QEAAPEAXI@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Classes/Reflections/hkbFootIkControlsModifierReflection.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbContext;
class hkbEventBase;
class hkbEventPayload;
class hkbEventProperty;
struct hkbFootIkControlData;
class hkbFootIkControlsModifier;
struct hkbFootIkGains;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbModifier;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbEventBase
{
public:
	int m_id;
	hkbEventPayload* m_payload;
};
class hkbEventProperty : public hkbEventBase
{
public:
};
struct hkbFootIkGains
{
	float m_onOffGain;
	float m_groundAscendingGain;
	float m_groundDescendingGain;
	float m_footPlantedGain;
	float m_footRaisedGain;
	float m_footLockingGain;
	float m_worldFromModelFeedbackGain;
	float m_errorUpDownBias;
	float m_alignWorldFromModelGain;
	float m_hipOrientationGain;
	float m_maxKneeAngleDifference;
	float m_ankleOrientationGain;
};
struct hkbFootIkControlData
{
	hkbFootIkGains m_gains;
	float m_enabled[8];
};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;
	hkBool m_padModifier[3];
};
class hkbFootIkControlsModifier : public hkbModifier
{
public:
	struct Leg;
	struct Leg
	{
		hkVector4f m_groundPosition;
		hkbEventProperty m_ungroundedEvent;
		float m_verticalError;
		hkBool m_hitSomething;
		hkBool m_isPlantedMS;
		hkBool m_enabled;
	};
	unsigned char pad_0058[0x8];
	hkbFootIkControlData m_controlData;
	hkArray<hkbFootIkControlsModifier::Leg,hkContainerHeapAllocator> m_legs;
	hkVector4f m_errorOutTranslation;
	hkQuaternionf m_alignWithGroundRotation;
};
class hkbEventPayload : public hkReferencedObject
{
public:
};
void* hkl_legSdd(hkbFootIkControlsModifier::Leg* leg, unsigned int flags)
{
    hkbEventBase* ev = &leg->m_ungroundedEvent;
    hkbEventPayload* payload = ev->m_payload;
    if (payload)
    {
        payload->removeReference();
    }
    ev->m_payload = 0;
    if (flags & 1)
    {
        if (leg)
        {
            hkMemoryRouter::getInstance().heap().blockFree(leg, 0x30);
        }
    }
    return leg;
}
}   // namespace f4m_141de3d10

// @f4 0x142afc3d0
// `dynamic initializer for 'hkbFootIkControlsModifierClass''   hkbfootikcontrolsmodifierreflection.cpp:268
namespace f4m_142afc3e0 {
extern unsigned char hkbFootIkControlsModifierClass_Members[];
extern unsigned char hkbFootIkControlsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkControlsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierClass()
{
    hkClass_ctor(hkbFootIkControlsModifierClass_f, "hkbFootIkControlsModifier", hkbModifierClass, 224, 0, 0, 0, 0, hkbFootIkControlsModifierClass_Members, 4, hkbFootIkControlsModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afc3e0

// @f4 0x142afc440
// `dynamic initializer for 'hkbFootIkControlsModifierLegClass''   hkbfootikcontrolsmodifierreflection.cpp:152
namespace f4m_142afc450 {
extern unsigned char hkbFootIkControlsModifier_LegClass_Members[];
extern unsigned char hkbFootIkControlsModifierLeg_Default[];
extern unsigned char hkbFootIkControlsModifierLegClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierLegClass()
{
    hkClass_ctor(hkbFootIkControlsModifierLegClass_f, "hkbFootIkControlsModifierLeg", 0, 48, 0, 0, 0, 0, hkbFootIkControlsModifier_LegClass_Members, 6, hkbFootIkControlsModifierLeg_Default, 0, 0, 1);
}
}   // namespace f4m_142afc450

// @f4 0x142afc4b0
// `dynamic initializer for 'hkbFootIkControlsModifierTypeInfo''   hkbfootikcontrolsmodifierreflection.cpp:310
namespace f4m_142afc4c0 {
extern const void* hkbFootIkControlsModifierTypeInfo_f;
extern const void* DAT_146567438;
extern void (*DAT_146567440)();
extern void (*DAT_146567448)();
extern void* DAT_146567450;
extern unsigned __int64 DAT_146567458;
extern char DAT_142ddc998[];
extern char DAT_142e51f88[];
void* getVtablehkbFootIkControlsModifier_f();
void finishLoadedObjecthkbFootIkControlsModifier_f();
void cleanupLoadedObjecthkbFootIkControlsModifier_f();

void init_hkbFootIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkControlsModifier_f();
	hkbFootIkControlsModifierTypeInfo_f = DAT_142ddc998;
	DAT_146567438 = DAT_142e51f88;
	DAT_146567440 = finishLoadedObjecthkbFootIkControlsModifier_f;
	DAT_146567448 = cleanupLoadedObjecthkbFootIkControlsModifier_f;
	DAT_146567450 = pResult;
	DAT_146567458 = 0xe0;
}
}   // namespace f4m_142afc4c0
