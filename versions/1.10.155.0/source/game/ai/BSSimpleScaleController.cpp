#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140e91990
// BSSimpleScaleController::CreateClone   bssimplescalecontroller.cpp:75
namespace f4m_140e919a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for NiTimeController (src: RTTI); its default constructor is NiTimeController_ctor.
class NiTimeController_FUN_141ba68d0
{
public:
    NiTimeController_FUN_141ba68d0() throw();
    virtual ~NiTimeController_FUN_141ba68d0();

    char pad08[0x8];
    uint16_t flag0 : 1;
    uint16_t flag1 : 2;
    uint16_t flag3 : 1;
    uint16_t rest : 12;
    char pad12[0x48 - 0x12];
};

// src: RTTI (class name)
class BSSimpleScaleController : public NiTimeController_FUN_141ba68d0
{
public:
    BSSimpleScaleController() throw();
    virtual ~BSSimpleScaleController();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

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
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual BSSimpleScaleController* BSSimpleScaleController_CreateClone(void* context);

    uint32_t value48;               // 0x48
    uint32_t value4c;               // 0x4c
    uint32_t value50;               // 0x50
    char pad54[4];
};

void NiTimeController_CopyMembers(BSSimpleScaleController* source, BSSimpleScaleController* clone, void* context);

BSSimpleScaleController::BSSimpleScaleController() throw()
{
    value48 = 0;
    value4c = 0;
    value50 = 0;
    flag0 = 1;
    flag3 = 0;
}

BSSimpleScaleController* BSSimpleScaleController::BSSimpleScaleController_CreateClone(void* context)
{
    BSSimpleScaleController* clone = new BSSimpleScaleController();
    clone->value48 = value48;
    clone->value4c = value4c;
    NiTimeController_CopyMembers(this, clone, context);
    return clone;
}
}   // namespace f4m_140e919a0

// @f4 0x140e91a70
// BSSimpleScaleController::BSSimpleScaleController   bssimplescalecontroller.cpp:30
namespace f4m_140e91a80 {
uint64_t NiTimeController_ctor(uint64_t);

extern unsigned char DAT_142d43088[];

uint64_t BSSimpleScaleController_ctor(uint64_t arg1)
{
    NiTimeController_ctor(arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d43088);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    const uint16_t value381 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7)))) | 1)));
    return arg1;
}
}   // namespace f4m_140e91a80

// @f4 0x140e91b60
// BSSimpleScaleController::TargetIsRequiredType   bssimplescalecontroller.cpp:66
namespace f4m_140e91b70 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSSimpleScaleController_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_140e91b70

// @f4 0x140e91ba0
// BSSimpleScaleController::`scalar deleting destructor'
namespace f4m_140e91bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSSimpleScaleController, vtable slot 0 is its scalar deleting destructor)
class BSSimpleScaleController
{
public:
	virtual ~BSSimpleScaleController() { NiTimeController_dtor(this); }

	void* BSSimpleScaleController_scalar_deleting_destructor(unsigned int flags);
};

void* BSSimpleScaleController::BSSimpleScaleController_scalar_deleting_destructor(unsigned int flags)
{
	this->BSSimpleScaleController::~BSSimpleScaleController();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e91bb0

// @f4 0x140e91c10
// BSSimpleScaleController::GetRTTI   bssimplescalecontroller.h:37
namespace f4m_140e91c20 {
struct NiRTTI;
extern const NiRTTI BSSimpleScaleController_ms_RTTI;

class BSSimpleScaleController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSimpleScaleController::GetRTTI() const
{
    return &BSSimpleScaleController_ms_RTTI;
}
}   // namespace f4m_140e91c20

// @f4 0x140e91c20
// NiTimeController::GetStartTime   nitimecontroller.inl:99
namespace f4m_140e91c30 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    unsigned char pad20;
    unsigned char pad21;
    unsigned char pad22;
    unsigned char pad23;
    float unk24;
};

float NiTimeController_GetStartTime(C* self)
{
    return self->unk24;
}
}   // namespace f4m_140e91c30

// @f4 0x140e91c30
// NiTimeController::SetAnimType   nitimecontroller.inl:16
namespace f4m_140e91c40 {
void NiTimeController_SetAnimType(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) & static_cast<uint16_t>(0xfffe));
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) | static_cast<uint16_t>(arg2));
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) != 0)) {
        *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) | 8);
        return;
    }
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) & static_cast<uint16_t>(0xfff7));
    return;
}
}   // namespace f4m_140e91c40

// @f4 0x140e91c60
// NiTFlags<unsigned short,NiTimeController>::SetField   niflags.h:33
namespace f4m_140e91c70 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_140e91c70
{
public:
    BitFieldMerge_140e91c70* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_140e91c70* BitFieldMerge_140e91c70::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_140e91c70

// @f4 0x140e91c80
// NiTimeController::SetField   nitimecontroller.h:48
namespace f4m_140e91c90 {
struct Object_141bd23d0 {
    char unk00[0x10];
    unsigned short flags;  // 10
};

// src: reasoned; replaces the masked bits of the +0x10 flags with value << shift, returning the object. Name unknown.
Object_141bd23d0* NiTimeController_SetField(Object_141bd23d0* object, unsigned short value, unsigned short mask, unsigned char shift)
{
    object->flags = (value << shift) | (object->flags & ~mask);
    return object;
}
}   // namespace f4m_140e91c90

// @f4 0x142aa9640
// `dynamic initializer for 'BSSimpleScaleController::ms_RTTI''   bssimplescalecontroller.cpp:26
namespace f4m_142aa9650 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSSimpleScaleController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSSimpleScaleController; registers this Gamebryo type.
void RegisterType_BSSimpleScaleController()
{
    NiRTTI_ctor(&BSSimpleScaleController_ms_RTTI, "BSSimpleScaleController", &NiTimeController_ms_RTTI);
}
}   // namespace f4m_142aa9650
