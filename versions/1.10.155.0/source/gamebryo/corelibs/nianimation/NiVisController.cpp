#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <float.h>

// @f4 0x141c25d30
// NiVisController::CreateClone   niviscontroller.cpp:70
namespace f4m_141c25d40 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1e7c8[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBoolInterpController_ctor(void* mem);
void NiBoolInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c25d40_Tls {
    uint32_t prev;
    _141c25d40_Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~_141c25d40_Tls() {
        etMemContextS = prev;
    }
};

struct _141c25d40_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141c25d40(void* self, void* arg) {
    _141c25d40_Tls guard(0x74);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _141c25d40_Obj* obj = (_141c25d40_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        NiBoolInterpController_ctor(obj);
        obj->vtbl = DAT_142e1e7c8;
    } else {
        obj = 0;
    }
    NiBoolInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace f4m_141c25d40

// @f4 0x141c25e10
// NiVisController::LoadBinary   niviscontroller.cpp:85
namespace f4m_141c25e20 {
void NiBoolInterpController_LoadBinary();

void NiVisController_LoadBinary(void)
{
    NiBoolInterpController_LoadBinary();
    return;
}
}   // namespace f4m_141c25e20

// @f4 0x141c25e20
// NiVisController::LinkObject   niviscontroller.cpp:90
namespace f4m_141c25e30 {
void NiBoolInterpController_LinkObject();

void NiVisController_LinkObject(void)
{
    NiBoolInterpController_LinkObject();
    return;
}
}   // namespace f4m_141c25e30

// @f4 0x141c25e30
// NiVisController::RegisterStreamables   niviscontroller.cpp:95
namespace f4m_141c25e40 {
void NiBoolInterpController_RegisterStreamables();

void NiVisController_RegisterStreamables(void)
{
    NiBoolInterpController_RegisterStreamables();
    return;
}
}   // namespace f4m_141c25e40

// @f4 0x141c25e40
// NiVisController::SaveBinary   niviscontroller.cpp:100
namespace f4m_141c25e50 {
void NiBoolInterpController_SaveBinary();

void NiVisController_SaveBinary(void)
{
    NiBoolInterpController_SaveBinary();
    return;
}
}   // namespace f4m_141c25e50

// @f4 0x141c25e50
// NiVisController::IsEqual   niviscontroller.cpp:105
namespace f4m_141c25e60 {
void NiBoolInterpController_IsEqual();

void NiVisController_IsEqual(void)
{
    NiBoolInterpController_IsEqual();
    return;
}
}   // namespace f4m_141c25e60

// @f4 0x141c25e60
// NiVisController::CreateObject   niviscontroller.cpp:82
namespace f4m_141c25e70 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_142e1e7c8[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiBoolInterpController_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag_141c25e70 {
    uint32_t prev;
    AutoTag_141c25e70(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_141c25e70() {
        etMemContextS = prev;
    }
};

struct CreatedObj_141c25e70 {
    void* vtbl;
};

static inline void* GetMemMgr_141c25e70() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a NiVisController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiVisController_141c25e70()
{
    AutoTag_141c25e70 guard(0x74);
    CreatedObj_141c25e70* obj = (CreatedObj_141c25e70*)MemoryManager_Allocate(GetMemMgr_141c25e70(), 0x50, 0, false);
    if (obj) {
        NiBoolInterpController_ctor(obj);
        obj->vtbl = DAT_142e1e7c8;
        return obj;
    }
    return 0;
}
}   // namespace f4m_141c25e70

// @f4 0x141c25f10
// NiVisController::NiVisController   niviscontroller.cpp:27
namespace f4m_141c25f20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1e7c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiVisController_ctor();
};
// Base class constructor.
void NiBoolInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiVisController_ctor()
{
    NiBoolInterpController_ctor(this);
    vftable = DAT_142e1e7c8;
    return this;
}
}   // namespace f4m_141c25f20

// @f4 0x141c25f40
// NiVisController::Update   niviscontroller.cpp:41
namespace f4m_141c25f50 {
// src: Gamebryo (NiAVObject: slot 45 SetAppCulled; the flags word at +0x108, bit 0 app-culled)
class NiVisTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v45(bool culled);

    uint8_t unk008[0x100];
    uint64_t flags;   // 108
};

// src: Gamebryo (NiInterpolator: slot 45 Update for a bool, slot 57 IsBoolValueSupported)
class NiVisInterpolator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual bool v45(float time, NiVisTarget* target, bool* value);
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
    virtual bool v57();
};

// src: reasoned layout from this function: the update data (the time first, flags at +0x10)
struct NiVisUpdateData {
    float time;          // 00
    uint8_t unk04[0xc];
    uint32_t flags;      // 10 (bit 18: something became visible)
};

// src: RTTI (.?AVNiVisController@@, an NiTimeController); the fields this function uses
struct NiVisControllerView {
    uint8_t unk00[0x10];
    uint16_t flags;                   // 10 (bit 5: use the fixed time)
    uint8_t unk12[0x1e];
    float lastTime;                   // 30
    uint8_t unk34[4];
    NiVisTarget* target;              // 38
    uint8_t unk40[8];
    NiVisInterpolator* interpolator;  // 48

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

extern float NiInterpController_INVALID_TIME;   // the fixed time
bool NiTimeController_DontDoUpdate(NiVisControllerView* controller, float time);   // NiTimeController::DontDoUpdate

// src: RTTI (slot 42 of NiVisController's vtable) and Gamebryo (Update): shows or hides the target from the
// interpolator's value and flags the update data when a hidden target became visible.
void Update(NiVisControllerView* controller, NiVisUpdateData& data)
{
    if (controller->TestFlag(5)) {
        controller->lastTime = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(controller, data.time)) {
        if (!controller->interpolator || !controller->interpolator->v57()) {
            return;
        }
    }
    if (controller->interpolator) {
        bool visible;
        if (controller->interpolator->v45(controller->lastTime, controller->target, &visible)) {
            NiVisTarget* target = controller->target;
            bool wasCulled = target->flags & 1;
            target->v45(!visible);
            if (wasCulled && visible) {
                data.flags |= 0x40000;
            }
        }
    }
}
}   // namespace f4m_141c25f50

// @f4 0x141c26000
// NiVisController::InterpTargetIsCorrectType   niviscontroller.cpp:31
namespace f4m_141c26010 {
// addr: 0x141c26010
// src: reasoned from listing: virtual slot-2 getter, linked-list walk to a static sentinel

struct ChainNode141c26010
{
    void*                field0;   // +0x00
    ChainNode141c26010*  next;     // +0x08
};

extern ChainNode141c26010 NiAVObject_ms_RTTI;

struct QueryObj141c26010
{
    virtual void vf0();
    virtual void vf1();
    virtual ChainNode141c26010* getNode();
};

bool NiVisController_InterpTargetIsCorrectType(void* unused, QueryObj141c26010* p)
{
    if (!p)
        return false;
    ChainNode141c26010* cur = p->getNode();
    if (!cur)
        return false;
    do
    {
        if (cur == &NiAVObject_ms_RTTI)
            return true;
        cur = cur->next;
    } while (cur);
    return false;
}
}   // namespace f4m_141c26010

// @f4 0x141c26050
// NiVisController::GetTargetBoolValue   niviscontroller.cpp:36
namespace f4m_141c26060 {
struct Target_141c26060 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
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
    uint8_t flag;     
};

struct Node_141c26060 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    Target_141c26060* target; 
};

void NiVisController_GetTargetBoolValue(const Node_141c26060* node, uint8_t* out)
{
    *out = ~node->target->flag & 1;
}
}   // namespace f4m_141c26060

// @f4 0x141c26070
// CreateNS_NiVisController::Create   niviscontroller.cpp:82
namespace f4m_141c26080 {
void NiVisController_CreateObject();

void CreateNS_NiVisController_Create(void)
{
    NiVisController_CreateObject();
    return;
}
}   // namespace f4m_141c26080

// @f4 0x141c26080
// NiBoolInterpController::~NiBoolInterpController
namespace f4m_141c26090 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiBoolInterpController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c26090

// @f4 0x141c260b0
// NiVisController::~NiVisController
namespace f4m_141c260c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiTimeController_dtor(void* apThis);

void NiVisController_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x48);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiTimeController_dtor(apThis);
}
}   // namespace f4m_141c260c0

// @f4 0x141c260e0
// NiVisController::`scalar deleting destructor'
namespace f4m_141c260f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiVisControllerMemberRef {
public:
    virtual ~NiVisControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiVisController@@); the reference it holds at +0x48
struct NiVisControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiVisControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiVisController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiVisControllerDtorView* object, unsigned int flags)
{
    NiVisControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c260f0

// @f4 0x141c26150
// NiVisController::GetRTTI   niviscontroller.h:22
namespace f4m_141c26160 {
struct NiRTTI;
extern const NiRTTI NiVisController_ms_RTTI;

class NiVisController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiVisController::GetRTTI() const
{
    return &NiVisController_ms_RTTI;
}
}   // namespace f4m_141c26160

// @f4 0x142af0c40
// `dynamic initializer for 'NiVisController::ms_RTTI''   niviscontroller.cpp:23
namespace f4m_142af0c50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiVisController_ms_RTTI;
extern TypeInfo NiBoolInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiVisController type by name.  src: STRING "NiVisController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiVisController_ms_RTTI, "NiVisController", &NiBoolInterpController_ms_RTTI);
}
}   // namespace f4m_142af0c50
