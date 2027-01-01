#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>

// @f4 0x1427d38a0
// BSLeafAnimNode::CreateClone   bsleafanimnode.cpp:152
namespace f4m_1427d38b0 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSLeafAnimNode@@); the fields this function copies
struct BSLeafAnimNodeCloneView {
    uint8_t unk00[8];
};

void* BSLeafAnimNode_ctor(void* memory);   // the constructor; returns the object
void BSFadeNode_CopyMembers(BSLeafAnimNodeCloneView* object, BSLeafAnimNodeCloneView* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSLeafAnimNode's vtable) and Gamebryo (CreateClone): a new BSLeafAnimNode on the engine heap (0x1e0 bytes, 16-byte aligned) with the base members copied.
BSLeafAnimNodeCloneView* CreateClone(BSLeafAnimNodeCloneView* object, NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1e0, 0x10, true);
    BSLeafAnimNodeCloneView* clone = memory ? static_cast<BSLeafAnimNodeCloneView*>(BSLeafAnimNode_ctor(memory)) : 0;
    BSFadeNode_CopyMembers(object, clone, process);
    return clone;
}
}   // namespace f4m_1427d38b0

// @f4 0x1427d3930
// BSLeafAnimNode::CopyMembers   bsleafanimnode.cpp:163
namespace f4m_1427d3940 {
void BSFadeNode_CopyMembers();

void BSLeafAnimNode_CopyMembers(void)
{
    BSFadeNode_CopyMembers();
    return;
}
}   // namespace f4m_1427d3940

// @f4 0x1427d3940
// BSLeafAnimNode::LoadBinary   bsleafanimnode.cpp:72
namespace f4m_1427d3950 {
void NiNode_LoadBinary();

void BSLeafAnimNode_LoadBinary(void)
{
    NiNode_LoadBinary();
    return;
}
}   // namespace f4m_1427d3950

// @f4 0x1427d3950
// BSLeafAnimNode::LinkObject   bsleafanimnode.cpp:81
namespace f4m_1427d3960 {
void NiNode_LinkObject();

void BSLeafAnimNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace f4m_1427d3960

// @f4 0x1427d3960
// BSLeafAnimNode::RegisterStreamables   bsleafanimnode.cpp:93
namespace f4m_1427d3970 {
unsigned char NiNode_RegisterStreamables();

bool BSLeafAnimNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}
}   // namespace f4m_1427d3970

// @f4 0x1427d3980
// BSLeafAnimNode::SaveBinary   bsleafanimnode.cpp:105
namespace f4m_1427d3990 {
void NiNode_SaveBinary();

void BSLeafAnimNode_SaveBinary(void)
{
    NiNode_SaveBinary();
    return;
}
}   // namespace f4m_1427d3990

// @f4 0x1427d3990
// BSLeafAnimNode::IsEqual   bsleafanimnode.cpp:116
namespace f4m_1427d39a0 {
void NiNode_IsEqual();

void BSLeafAnimNode_IsEqual(void)
{
    NiNode_IsEqual();
    return;
}
}   // namespace f4m_1427d39a0

// @f4 0x1427d39a0
// BSLeafAnimNode::CreateObject   bsleafanimnode.cpp:62
namespace f4m_1427d39b0 {
struct MemoryManager;
class BSLeafAnimNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSLeafAnimNode* BSLeafAnimNode_ctor(BSLeafAnimNode* node);

BSLeafAnimNode* BSLeafAnimNode_CreateObject()
{
    const size_t nodeSize = 0x1e0;
    const uint32_t nodeAlignment = 16;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    BSLeafAnimNode* node = static_cast<BSLeafAnimNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, nodeSize, nodeAlignment, true));
    if (node)
        node = BSLeafAnimNode_ctor(node);
    return node;
}
}   // namespace f4m_1427d39b0

// @f4 0x1427d3a00
// BSLeafAnimNode::BSLeafAnimNode   bsleafanimnode.cpp:32
namespace f4m_1427d3a10 {
extern "C" void BSFadeNode_ctor(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* DAT_143086328;
extern "C" float DAT_1438c4fe0;
extern "C" float DAT_1438c4ff8;

struct BSLeafAnimNode_1427d3a10 {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode_1427d3a10* BSLeafAnimNode_ctor(BSLeafAnimNode_1427d3a10* self)
{
    BSFadeNode_ctor(self);
    self->vtable = &DAT_143086328;
    self->unk1c0 = 0;
    self->f1c4 = DAT_1438c4fe0;
    self->f1c8 = DAT_1438c4ff8;
    self->unk1d0 = 0;
    float f = BSRandom_FloatTwoPi();
    self->f1cc = f;
    return self;
}
}   // namespace f4m_1427d3a10

// @f4 0x1427d3a70
// BSLeafAnimNode::BSLeafAnimNode   bsleafanimnode.cpp:49
namespace f4m_1427d3a80 {
extern "C" void BSFadeNode_ctor_2(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* DAT_143086328;
extern "C" float DAT_1438c4fe0;
extern "C" float DAT_1438c4ff8;

struct BSLeafAnimNode_1427d3a10 {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t unk1c0;
    float f1c4;
    float f1c8;
    float f1cc;
    uint32_t unk1d0;
};

extern "C" BSLeafAnimNode_1427d3a10* BSLeafAnimNode_ctor_2(BSLeafAnimNode_1427d3a10* self)
{
    BSFadeNode_ctor_2(self);
    self->vtable = &DAT_143086328;
    self->unk1c0 = 0;
    self->f1c4 = DAT_1438c4fe0;
    self->f1c8 = DAT_1438c4ff8;
    self->unk1d0 = 0;
    float f = BSRandom_FloatTwoPi();
    self->f1cc = f;
    return self;
}
}   // namespace f4m_1427d3a80

// @f4 0x1427d3ae0
// BSLeafAnimNode::~BSLeafAnimNode   bsleafanimnode.cpp:54
namespace f4m_1427d3af0 {
struct DispatchObject1427d3af0 { const void* dispatch; };
extern const char DAT_143086328[];
void BSFadeNode_dtor(DispatchObject1427d3af0* self);

void BSLeafAnimNode_dtor(DispatchObject1427d3af0* self)
{
    self->dispatch = DAT_143086328;
    BSFadeNode_dtor(self);
}
}   // namespace f4m_1427d3af0

// @f4 0x1427d3b00
// BSLeafAnimNode::OnVisible   bsleafanimnode.cpp:126
namespace f4m_1427d3b10 {
// src: modding community (NiPoint3, NiBound: center and radius)
struct LeafAnimPoint3 {
    float x;
    float y;
    float z;
};

struct LeafAnimBound {
    LeafAnimPoint3 center;
    float radius;
};

// src: reasoned layout from this function: the camera (world position at +0xA0, a radius at +0x194)
struct LeafAnimCamera {
    uint8_t unk000[0xa0];
    LeafAnimPoint3 worldPosition;  // A0
    uint8_t unk0AC[0x194 - 0xac];
    float radius;  // 194
};

// src: modding community (NiUpdateData-style argument: its camera at +0x18, a flag at +0x11C)
struct LeafAnimUpdateData {
    uint8_t unk000[0x18];
    LeafAnimCamera* camera;  // 18
    uint8_t unk020[0x11c - 0x20];
    bool animate;            // 11C
};

extern bool BSFadeNode_bFadeEnabled;  // leaf animation enabled
extern int BSFadeNode_iFadeCounter;   // the value the node takes after an update

// src: RTTI (.?AVBSLeafAnimNode@@, a NiNode); fields from this function
struct LeafAnimNodeView {
    uint8_t unk000[0x1b0];
    int unk1B0;  // 1B0
};

void BSFadeNode_ComputeFadeAmount(LeafAnimNodeView* node, const LeafAnimBound* bound, float* amount);  // how strongly the camera affects the node
void BSFadeNode_DetermineMeshLODLevel(LeafAnimNodeView* node, float amount);                             // applies it
void BSFadeNode_OnVisible(LeafAnimNodeView* node, LeafAnimUpdateData* data);         // the base class's version of this slot

// src: RTTI (slot 57 of BSLeafAnimNode's vtable); the function's name is not known. When leaf animation is on and
// the update asks for it, feeds the camera's position and radius to the node's animation, then runs the base slot.
void BSLeafAnimNode_OnVisible(LeafAnimNodeView* node, LeafAnimUpdateData* data)
{
    if (BSFadeNode_bFadeEnabled && data->animate) {
        LeafAnimCamera* camera = data->camera;
        float amount = 0.0f;
        LeafAnimBound bound;
        bound.center = camera->worldPosition;
        bound.radius = camera->radius;
        BSFadeNode_ComputeFadeAmount(node, &bound, &amount);
        BSFadeNode_DetermineMeshLODLevel(node, amount);
        node->unk1B0 = BSFadeNode_iFadeCounter;
    }
    BSFadeNode_OnVisible(node, data);
}
}   // namespace f4m_1427d3b10

// @f4 0x1427d3bb0
// BSLeafAnimNode::GetAdjustedAmplitude   bsleafanimnode.cpp:168
namespace f4m_1427d3bc0 {
extern float BSLeafAnimNode_fWindNoise;
struct Object_1427d3bc0 {
    char pad00[0x1c4];
    float value;  // 1C4
};

// The value at +0x1c4 scaled by the global at 0x1438c4fd0.
float BSLeafAnimNode_GetAdjustedAmplitude(Object_1427d3bc0* object)
{
    return BSLeafAnimNode_fWindNoise * object->value;
}
}   // namespace f4m_1427d3bc0

// @f4 0x1427d3bd0
// CreateNS_BSLeafAnimNode::Create   bsleafanimnode.cpp:65
namespace f4m_1427d3be0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void BSLeafAnimNode_ctor(void* object);

void CreateNS_BSLeafAnimNode_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = DAT_1438cc980.Allocate(0x1e0, 0x10, true);
    if (slot != NULL)
        BSLeafAnimNode_ctor(slot);
}
}   // namespace f4m_1427d3be0

// @f4 0x1427d3c20
// BSLeafAnimNode::`scalar deleting destructor'
namespace f4m_1427d3c30 {
extern const void* const DAT_143086328[];
void BSFadeNode_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSLeafAnimNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSLeafAnimNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143086328;
    BSFadeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_1427d3c30

// @f4 0x1427d3c80
// BSLeafAnimNode::GetRTTI   bsleafanimnode.h:27
namespace f4m_1427d3c90 {
struct NiRTTI;
extern const NiRTTI BSLeafAnimNode_ms_RTTI;

class BSLeafAnimNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLeafAnimNode::GetRTTI() const
{
    return &BSLeafAnimNode_ms_RTTI;
}
}   // namespace f4m_1427d3c90

// @f4 0x1427d3c90
// BSLeafAnimNode::IsLeafAnimNode   bsleafanimnode.h:40
namespace f4m_1427d3ca0 {
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace f4m_1427d3ca0

// @f4 0x1427d3ca0
// BSLeafAnimNode::IsLeafAnimNode   bsleafanimnode.h:39
namespace f4m_1427d3cb0 {
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode_2(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace f4m_1427d3cb0

// @f4 0x142b4ab70
// `dynamic initializer for 'BSLeafAnimNode::ms_RTTI''   bsleafanimnode.cpp:18
namespace f4m_142b4ab80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLeafAnimNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLeafAnimNode type by name.  src: STRING "BSLeafAnimNode"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSLeafAnimNode_ms_RTTI, "BSLeafAnimNode", &NiNode_ms_RTTI);
}
}   // namespace f4m_142b4ab80
