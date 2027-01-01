#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14253f0f0
// MovementPathManagerAgentLoadedAreaMonitor::MovementPathManagerAgentLoadedAreaMonitor   movementpathmanageragentloadedareamonitor.cpp:36
namespace f4m_14253f100 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* DAT_143033a18[];
void MovementPathManagerAgent_ctor(Object* apThis);
extern void* DAT_143033a98[];

Object* MovementPathManagerAgentLoadedAreaMonitor_ctor(Object* apThis)
{
	MovementPathManagerAgent_ctor(apThis);
	apThis->pVtable = DAT_143033a18;
	apThis->pVtable18 = DAT_143033a98;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14253f100

// @f4 0x14253f130
// MovementPathManagerAgentLoadedAreaMonitor::~MovementPathManagerAgentLoadedAreaMonitor   movementpathmanageragentloadedareamonitor.cpp:42
namespace f4m_14253f140 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void MovementPathManagerAgent_dtor(void* self);
extern "C" void* DAT_143033a18;
extern "C" void* DAT_143033a98;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14253f140 {
    void* vtbl0;
    uint8_t unk08[0x10];
    void* vtbl18;
    uint8_t unk20[8];
    void* unk28;
    void* unk30;
};

struct RefCounted_14253f140 {
    volatile long refCount;
};

struct RefCounted2_14253f140 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MovementPathManagerAgentLoadedAreaMonitor_dtor(Cls_14253f140* self)
{
    void* rdi = self->unk30;
    self->vtbl0 = &DAT_143033a18;
    self->vtbl18 = &DAT_143033a98;
    if (rdi != nullptr) {
        RefCounted_14253f140* rc = static_cast<RefCounted_14253f140*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* p = self->unk28;
    if (p != nullptr) {
        RefCounted2_14253f140* rc2 = static_cast<RefCounted2_14253f140*>(p);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
        }
    }
    MovementPathManagerAgent_dtor(self);
}
}   // namespace f4m_14253f140

// @f4 0x14253f1e0
// MovementPathManagerAgentLoadedAreaMonitor::Activate   movementpathmanageragentloadedareamonitor.cpp:51
namespace f4m_14253f1f0 {
class MovementPathManagerAgentLoadedAreaMonitor;

struct Source_14253f1f0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentLoadedAreaMonitor's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x20.
void MovementPathManagerAgentLoadedAreaMonitor_Activate(MovementPathManagerAgentLoadedAreaMonitor* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x20) = (*reinterpret_cast<Source_14253f1f0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14253f1f0

// @f4 0x14253f210
// MovementPathManagerAgentLoadedAreaMonitor::GetAgentType   movementpathmanageragentloadedareamonitor.cpp:60
namespace f4m_14253f220 {
extern int DAT_146594cb0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPathManagerAgentLoadedAreaMonitor_GetAgentType()
{
    if ((DAT_146594cb0 & 1) == 0)
    {
        DAT_146594cb0 = DAT_146594cb0 | 1;
        BSFixedString_ctor(typeString_f, "Loaded Area Monitor");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14253f220

// @f4 0x14253f270
// MovementPathManagerAgentLoadedAreaMonitor::QClassAgentType   movementpathmanageragentloadedareamonitor.cpp:68
namespace f4m_14253f280 {
extern int DAT_146594cb0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType()
{
    if ((DAT_146594cb0 & 1) == 0)
    {
        DAT_146594cb0 = DAT_146594cb0 | 1;
        BSFixedString_ctor(typeString_f, "Loaded Area Monitor");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14253f280

// @f4 0x14253f2d0
// MovementPathManagerAgentLoadedAreaMonitor::GetAgentSaveType   movementpathmanageragentloadedareamonitor.cpp:77
namespace f4m_14253f2e0 {
// Virtual slot 2: the loaded-area monitor's stage index.
unsigned char MovementPathManagerAgentLoadedAreaMonitor_GetAgentSaveType()
{
    return 0x11;
}
}   // namespace f4m_14253f2e0

// @f4 0x14253f2e0
// MovementPathManagerAgentLoadedAreaMonitor::QClassAgentSaveType   movementpathmanageragentloadedareamonitor.cpp:85
namespace f4m_14253f2f0 {
// Returns a small constant stage index.
unsigned char MovementPathManagerAgentLoadedAreaMonitor_QClassAgentSaveType()
{
    return 0x11;
}
}   // namespace f4m_14253f2f0

// @f4 0x14253f2f0
// MovementPathManagerAgentLoadedAreaMonitor::SetNewPath   movementpathmanageragentloadedareamonitor.cpp:97
namespace f4m_14253f300 {
extern "C" void BSTSmartPointer_op_assign(void* self, void* ptr);

struct RefCounted_14253f300 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Cls_14253f300 {
    uint8_t unk00[0x10];
    RefCounted_14253f300* ptr10;
    uint8_t unk18[0x8];
};

extern "C" void MovementPathManagerAgentLoadedAreaMonitor_SetNewPath(Cls_14253f300* self, RefCounted_14253f300** src, void* arg)
{
    RefCounted_14253f300* incoming = *src;
    RefCounted_14253f300* current = self->ptr10;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr10 = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    BSTSmartPointer_op_assign(&self->unk18, arg);
}
}   // namespace f4m_14253f300

// @f4 0x14253f6a0
// MovementPathManagerAgentLoadedAreaMonitor::ClearPath   movementpathmanageragentloadedareamonitor.cpp:224
namespace f4m_14253f6b0 {
struct Object;
class Type1_10;
struct Type2_18;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Type2_18* p18;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type2_18
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void BSPathingSolution_dtor(Type2_18*);
void MemoryManager_UpdateInitState(void*, void*);

void MovementPathManagerAgentLoadedAreaMonitor_ClearPath(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	apThis->p10 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	Type2_18* v1 = apThis->p18;
	if (v1)
	{
	apThis->p18 = 0;
	if (!_InterlockedDecrement(&v1->u0))
	{
	BSPathingSolution_dtor(v1);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
}
}   // namespace f4m_14253f6b0

// @f4 0x14253f740
// MovementPathManagerAgentLoadedAreaMonitor::SaveGame   movementpathmanageragentloadedareamonitor.cpp:233
namespace f4m_14253f750 {
// Saves or loads the monitor's two stored values through the stream (virtual function slot 11).

class SaveStream
{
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
	virtual void Serialize12(void* a_value);
	virtual void Serialize13(void* a_value);
};

class MovementPathManagerAgentLoadedAreaMonitor  // src: RTTI
{
public:
	void MovementPathManagerAgentLoadedAreaMonitor_SaveGame(SaveStream* a_stream);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
};

void MovementPathManagerAgentLoadedAreaMonitor::MovementPathManagerAgentLoadedAreaMonitor_SaveGame(SaveStream* a_stream)
{
	a_stream->Serialize12(&unk28);
	a_stream->Serialize13(&unk30);
}
}   // namespace f4m_14253f750

// @f4 0x14253f780
// MovementPathManagerAgentLoadedAreaMonitor::LoadGame   movementpathmanageragentloadedareamonitor.cpp:242
namespace f4m_14253f790 {
// A pathing stream (load); slot 13 reads a float, slot 14 reads a value, slot 19 is the stream version.
struct PathingStream14253f790 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void ReadFloat(float* value);       // 13
    virtual void ReadValue(void* value);        // 14
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual uint32_t GetVersion();              // 19
};

// Stand-in for MovementPathManagerAgentLoadedAreaMonitor.
struct LoadedAreaMonitor14253f790 {
    char pad00[0x28];
    float radius;     // 28
    char pad2c[4];
    char area[8];     // 30

    void MovementPathManagerAgentLoadedAreaMonitor_LoadGame(PathingStream14253f790* stream);
};

// src: RTTI - MovementPathManagerAgentLoadedAreaMonitor, virtual function slot 12: load (the radius exists from
// stream version 11).
void LoadedAreaMonitor14253f790::MovementPathManagerAgentLoadedAreaMonitor_LoadGame(PathingStream14253f790* stream)
{
    if (stream->GetVersion() >= 11)
    {
        stream->ReadFloat(&radius);
    }
    stream->ReadValue(area);
}
}   // namespace f4m_14253f790

// @f4 0x14253fa80
// MovementPathManagerAgentLoadedAreaMonitor::`scalar deleting destructor'
namespace f4m_14253fa90 {
struct MemoryManager14253fa90;
struct LoadedAreaMonitor14253fa90;

extern MemoryManager14253fa90 DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MovementPathManagerAgentLoadedAreaMonitor_dtor(LoadedAreaMonitor14253fa90* monitor);
void MemoryManager_UpdateInitState(MemoryManager14253fa90* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager14253fa90* manager, void* memory, bool aligned);

// Destroys the monitor and, when asked to, frees its memory.
LoadedAreaMonitor14253fa90* MovementPathManagerAgentLoadedAreaMonitor_scalar_deleting_destructor(LoadedAreaMonitor14253fa90* monitor, uint32_t flags)
{
    MovementPathManagerAgentLoadedAreaMonitor_dtor(monitor);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, monitor, false);
    }
    return monitor;
}
}   // namespace f4m_14253fa90

// @f4 0x14253fae0
// BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_14253faf0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6B@
extern const void* const DAT_143033a18[];
// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6BIMovementPathManagerAgent@@@
extern const void* const DAT_143033a98[];

// MovementPathManagerAgentLoadedAreaMonitor (src: RTTI), 0x38 bytes
struct MovementPathManagerAgentLoadedAreaMonitor {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint64_t field30;
};

// base class constructor
void MovementPathManagerAgent_ctor(MovementPathManagerAgentLoadedAreaMonitor* object);

// src: RTTI (allocates and constructs a MovementPathManagerAgentLoadedAreaMonitor)
MovementPathManagerAgentLoadedAreaMonitor* CreateMovementPathManagerAgentLoadedAreaMonitor()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MovementPathManagerAgentLoadedAreaMonitor* object = static_cast<MovementPathManagerAgentLoadedAreaMonitor*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(MovementPathManagerAgentLoadedAreaMonitor), 0, false));
    if (object) {
        MovementPathManagerAgent_ctor(object);
        object->vtable = DAT_143033a18;
        object->vtableIMovementPathManagerAgent = DAT_143033a98;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_14253faf0

// @f4 0x142b3d090
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3d0a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3d0a0

// @f4 0x142b3d0b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3d0c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3d0c0

// @f4 0x142b3d0d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3d0e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3d0e0

// @f4 0x142c03410
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPathManagerAgentLoadedAreaMonitor''
namespace f4m_142c03420 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ca0;

void destroy_autoRegisterMovementPathManagerAgentLoadedAreaMonitor()
{
    DAT_146594ca0 = &DAT_142c69048;
}
}   // namespace f4m_142c03420

// @f4 0x142c03420
// `MovementPathManagerAgentLoadedAreaMonitor::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03430
