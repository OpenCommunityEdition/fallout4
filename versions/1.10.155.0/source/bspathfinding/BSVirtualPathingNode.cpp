#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fb4b0
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:30
namespace f4m_1424fb4c0 {
void BSPathingLocation_ctor(void* object);

// Runs BSPathingLocation_ctor on the object, then clears its pointer at +0x30 and its flags byte at +0x2B; returns the object.
char* BSVirtualPathingNode_ctor(char* object)
{
    BSPathingLocation_ctor(object);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = 0;
    return object;
}
}   // namespace f4m_1424fb4c0

// @f4 0x1424fb4e0
// BSVirtualPathingNode::~BSVirtualPathingNode   bsvirtualpathingnode.cpp:196
namespace f4m_1424fb4f0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSVirtualPathingNode_dtor();
};

void BSPathingLocation_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSVirtualPathingNode_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSPathingLocation_dtor(this);
}
}   // namespace f4m_1424fb4f0

// @f4 0x1424fb520
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:40
namespace f4m_1424fb530 {
struct Counted_1424fb530 {
    void* vtable;
    volatile long refCount;
};

void BSPathingLocation_ctor_2(void* object, const void* source);

// Copies the common part (BSPathingLocation_ctor_2) and the reference-counted pointer at +0x30, adding a reference; returns the
// object.
char* BSVirtualPathingNode_ctor_2(char* object, const char* source)
{
    BSPathingLocation_ctor_2(object, source);
    *reinterpret_cast<Counted_1424fb530**>(object + 0x30) = *reinterpret_cast<Counted_1424fb530* const*>(source + 0x30);
    if (*reinterpret_cast<Counted_1424fb530* const*>(source + 0x30)) {
        _InterlockedIncrement(&(*reinterpret_cast<Counted_1424fb530* const*>(source + 0x30))->refCount);
    }
    return object;
}
}   // namespace f4m_1424fb530

// @f4 0x1424fb560
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:48
namespace f4m_1424fb570 {
extern "C" void BSPathingLocation_ctor_2(void* self);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(void* self);

extern "C" void* BSVirtualPathingNode_ctor_3(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_ctor_2(p);
    *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
    uint8_t value = 2;
    bool result = BSPathingLocation_ResolveNavMeshInfo(p);
    if (result) {
        value = 3;
    }
    p[0x2b] = value;
    return self;
}
}   // namespace f4m_1424fb570

// @f4 0x1424fb5b0
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:79
namespace f4m_1424fb5c0 {
extern "C" void BSPathingLocation_ctor(void* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(void* self, void* src);

struct Cls_1424fb5c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[0x1f];
    uint8_t unk2b;
    uint8_t unk2c[0x4];
    void* unk30;
};

extern "C" Cls_1424fb5c0* BSVirtualPathingNode_ctor_4(Cls_1424fb5c0* self, void* src)
{
    BSPathingLocation_ctor(self);
    self->unk30 = nullptr;
    if (src != nullptr) {
        self->unk2b = 1;
        BSPathingLocation_SetNavMeshInfo(self, src);
        self->unk00 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 4);
        self->unk04 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
        self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0xc);
    }
    return self;
}
}   // namespace f4m_1424fb5c0

// @f4 0x1424fb610
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:65
namespace f4m_1424fb620 {
extern "C" {
void BSPathingLocation_ctor_2(void* object, const void* location, const void* door);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, uint64_t size, uint32_t flags, bool clear);
bool BSPathingLocation_ResolveNavMeshInfo(void* object);
void* MovementMessageActivateDoor_ctor(void* block, const void* door);
}

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

class BSPathingDoor;

template<class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint8_t pad00[40];
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

class MovementMessage;

class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    uint8_t pad30[8];
    BSTSmartPointer<MovementMessage, int> spActionAtNode;

    BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor);
};

// src: PC_PDB_2019 0x1424fb620
BSVirtualPathingNode::BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor)
{
    BSPathingLocation_ctor_2(this, &arLocation, &aspDoor);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* block = MemoryManager_Allocate(DAT_1438cc980, 0x20, 0, false);
    if (block)
        block = MovementMessageActivateDoor_ctor(block, &aspDoor);
    *(void**)((uint8_t*)this + 0x30) = block;
    if (block)
        _InterlockedIncrement((long*)((uint8_t*)block + 8));
    bool resolved = BSPathingLocation_ResolveNavMeshInfo(this);
    uint8_t flags = 6;
    if (resolved)
        flags = 7;
    Location.uiClientData = flags;
}
}   // namespace f4m_1424fb620

// @f4 0x1424fb6b0
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:104
namespace f4m_1424fb6c0 {
struct MemoryManager;
struct Door;
struct DoorHandle;

struct DoorMessage
{
    const void* dispatchTable;
    volatile long references;
    void* door;
    const char* command;
};

struct Position
{
    float x;
    float y;
    float z;

    void CopyFrom(const Position& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct DoorRequest
{
    Position position;
    Door* target;
    void* targetNode;
    void* targetReference;
    uint16_t targetIndex;
    uint8_t flags;
    uint8_t mode;
    DoorMessage* message;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
DoorMessage* MovementMessageActivateDoor_ctor(void* storage, const DoorHandle* handle);
DoorRequest* BSPathingLocation_ctor(DoorRequest* request);
void BSPathingLocation_SetNavMeshInfo(DoorRequest* request, Door* target);

inline void* AllocateDoorMessage()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, sizeof(DoorMessage), 0, false);
}

DoorRequest* BSVirtualPathingNode_ctor_5(DoorRequest* request, Door* target,
                           const Position* position, const DoorHandle* handle)
{
    BSPathingLocation_ctor(request);
    void* storage = AllocateDoorMessage();
    DoorMessage* message = storage ? MovementMessageActivateDoor_ctor(storage, handle) : 0;
    request->message = message;
    if (message)
        _InterlockedIncrement(&message->references);

    uint8_t mode = 6;
    if (target)
    {
        mode = 7;
        BSPathingLocation_SetNavMeshInfo(request, target);
    }
    request->position.CopyFrom(*position);
    request->mode = mode;
    return request;
}
}   // namespace f4m_1424fb6c0

// @f4 0x1424fb770
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:131
namespace f4m_1424fb780 {
// A position in the world.  src: reasoned name
struct Vec3 {
    int32_t x;  // +0x00
    int32_t y;  // +0x04
    int32_t z;  // +0x08
};

// An entry that keeps a position, a state code and an optional link.  src: reasoned name
struct Entry {
    Vec3 position;          // +0x00
    char pad0c[0x2b - 0x0c];
    volatile uint8_t state; // +0x2b
    char pad2c[0x30 - 0x2c];
    void* link;             // +0x30
};

extern "C" void BSPathingLocation_ctor(Entry* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(Entry* self, void* target);

// Builds an entry from a position and an optional link.  src: reasoned name
Entry* BSVirtualPathingNode_ctor_6(Entry* self, const Vec3* position, void* target)
{
    BSPathingLocation_ctor(self);

    self->link = NULL;

    uint8_t state = 2;
    if (target != NULL) {
        state = 3;
        BSPathingLocation_SetNavMeshInfo(self, target);
    }

    self->position.x = position->x;
    self->position.y = position->y;
    self->position.z = position->z;
    self->state = state;

    return self;
}
}   // namespace f4m_1424fb780

// @f4 0x1424fb7f0
// BSVirtualPathingNode::BSVirtualPathingNode   bsvirtualpathingnode.cpp:157
namespace f4m_1424fb800 {
void BSPathingLocation_ctor_2(void* object, const void* source);

// Copies the common part from the source with BSPathingLocation_ctor_2, clears the pointer at +0x30 and stores the flags byte at
// +0x2B; returns the object.
char* BSVirtualPathingNode_ctor_7(char* object, const void* source, char flags)
{
    BSPathingLocation_ctor_2(object, source);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = flags;
    return object;
}
}   // namespace f4m_1424fb800

// @f4 0x1424fb830
// BSVirtualPathingNode::Read   bsvirtualpathingnode.cpp:256
namespace f4m_1424fb840 {
void BSPathingLocation_Read(void* object, void* target);
void BSTPathingFactoryManager_Read(void* target, void* member);

// Runs BSPathingLocation_Read for the object and the target, then BSTPathingFactoryManager_Read on the target with the object's member at +0x30.
void BSVirtualPathingNode_Read(char* object, void* target)
{
    BSPathingLocation_Read(object, target);
    BSTPathingFactoryManager_Read(target, object + 0x30);
}
}   // namespace f4m_1424fb840

// @f4 0x1424fb870
// BSVirtualPathingNode::Write   bsvirtualpathingnode.cpp:267
namespace f4m_1424fb880 {
// Runs the setup step shared by both paths.  src: reasoned name
extern "C" void BSPathingLocation_Write(void* self, void* object);

// The table of the object being configured.  src: reasoned name
struct ObjectVTable {
    void* unknown[4];
    void (*SetValue)(void* object, int32_t value);  // 0x20
};

// The object being configured.  src: reasoned name
struct ConfigObject {
    ObjectVTable* vtable;  // 0x00
};

// The optional helper object.  src: reasoned name
struct HelperVTable {
    void* unknown[2];
    int32_t (*GetValue)(void* helper);          // 0x10
    void (*Apply)(void* helper, void* object);  // 0x18
};

// The helper object.  src: reasoned name
struct Helper {
    HelperVTable* vtable;  // 0x00
};

// The owner of the optional helper.  src: reasoned name
struct Owner {
    uint8_t pad00[0x30];
    Helper* helper;  // 0x30
};

// Configures the object from the helper when one is present.
// src: reasoned name
void Owner_Configure(Owner* self, ConfigObject* object)
{
    BSPathingLocation_Write(self, object);

    if (self->helper != NULL) {
        int32_t value = self->helper->vtable->GetValue(self->helper);
        object->vtable->SetValue(object, value);
        self->helper->vtable->Apply(self->helper, object);
    } else {
        object->vtable->SetValue(object, 0);
    }
}
}   // namespace f4m_1424fb880

// @f4 0x1424fb8e0
// BSVirtualPathingNode::Copy   bsvirtualpathingnode.cpp:203
namespace f4m_1424fb8f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object3
{
    uint8_t pad0[0x8];
    int refCount;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_ctor_2(Object2*, Object*);
__forceinline void Help_1(Object2*& result2, Object3*& action)
{
    (&result2->spActionAtNode)[0] = action;
    if (0 != action)
    {
        _InterlockedIncrement((long*)&action->refCount);
    }
}

Object2* BSVirtualPathingNode_Copy(Object* apArg1)
{
    Object2* ret_p2;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result2 = (Object2*)MemoryManager_Allocate(DAT_1438cc980, 0x38, 0, false);
    if (result2 != 0)
    {
        BSPathingLocation_ctor_2(result2, apArg1);
        Help_1(result2, ((&apArg1->spActionAtNode)[0]));
        { ret_p2 = result2; goto exit_p2;
        }
        return result2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1424fb8f0

// @f4 0x1424fb980
// BSVirtualPathingNode::SetLocation   bsvirtualpathingnode.cpp:175
namespace f4m_1424fb990 {
void BSPathingLocation_op_assign(void* object);
bool BSPathingLocation_ResolveNavMeshInfo(void* object);

// Runs BSPathingLocation_op_assign, then rebuilds the flags byte at +0x2B: bit 1 always, bit 0 when BSPathingLocation_ResolveNavMeshInfo answers true.
void BSVirtualPathingNode_SetLocation(char* object)
{
    char flags = object[0x2B];
    BSPathingLocation_op_assign(object);
    flags |= 2;
    if (BSPathingLocation_ResolveNavMeshInfo(object)) {
        flags |= 1;
    }
    object[0x2B] = flags;
}
}   // namespace f4m_1424fb990

// @f4 0x1424fb9c0
// BSVirtualPathingNode::UpdateNode   bsvirtualpathingnode.cpp:163
namespace f4m_1424fb9d0 {
bool BSPathingLocation_ResolveNavMeshInfo(void* object);

// Sets bit 0 of the byte at +0x2B once BSPathingLocation_ResolveNavMeshInfo answers true for the object; skips the test when it is set.
void BSVirtualPathingNode_UpdateNode(char* object)
{
    if (!(object[0x2B] & 1) && BSPathingLocation_ResolveNavMeshInfo(object)) {
        object[0x2B] |= 1;
    }
}
}   // namespace f4m_1424fb9d0

// @f4 0x1424fb9f0
// BSVirtualPathingNode::IsVirtualTeleportDoorNode   bsvirtualpathingnode.cpp:279
namespace f4m_1424fba00 {
struct Source_1424fba00 {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t MovementMessageActivateDoor_GetClassType();

// Answers whether the source held at +0x30 reports the same id as MovementMessageActivateDoor_GetClassType.
bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(char* object)
{
    Source_1424fba00* source = *reinterpret_cast<Source_1424fba00**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == MovementMessageActivateDoor_GetClassType()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424fba00

// @f4 0x1424fba30
// BSVirtualPathingNode::GetActionAtNode   bsvirtualpathingnode.cpp:213
namespace f4m_1424fba40 {
struct Counted_1424fba40 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x30: assigns it to *out (a reference taken, the old one released)
// and answers true; answers false when there is none.
bool BSVirtualPathingNode_GetActionAtNode(char* object, Counted_1424fba40** out)
{
    Counted_1424fba40* held = *reinterpret_cast<Counted_1424fba40**>(object + 0x30);
    if (held) {
        Counted_1424fba40* old = *out;
        if (held != old) {
            _InterlockedIncrement(&held->refCount);
            *out = held;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                old->DeletingDestructor(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424fba40
