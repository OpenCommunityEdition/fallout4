#include "f4_common.h"
#include <string.h>

// @f4 0x142050210
// UIMessage::UIMessage   uimessage.cpp:32
namespace f4m_142050220 {
extern "C" void* DAT_142eaeea0;
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct UIMessage_142050220 {
    void* vtable;
    void* unk08;
    uint32_t unk10;
};

extern "C" UIMessage_142050220* UIMessage_ctor(UIMessage_142050220* self, const void* other, uint32_t value)
{
    self->vtable = &DAT_142eaeea0;
    BSFixedString_ctor(&self->unk08, other);
    self->unk10 = value;
    return self;
}
}   // namespace f4m_142050220

// @f4 0x142050250
// UIMessage::~UIMessage   uimessage.cpp:37
namespace f4m_142050260 {
extern void* DAT_142eaeea0[]; // ??_7UIMessage@@6B@

// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

// src: RTTI
class UIMessage
{
public:
    void UIMessage_dtor(); // destructor

    void**        vtable; // 0x00
    BSFixedString menu;   // 0x08
};

void UIMessage::UIMessage_dtor()
{
    vtable = DAT_142eaeea0;
    menu.~BSFixedString();
}
}   // namespace f4m_142050260

// @f4 0x142050270
// UIMessage::SetMenuAndType   uimessage.cpp:47
namespace f4m_142050280 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u10;
};

unsigned __int64 BSFixedString_op_assign(void*);

void UIMessage_SetMenuAndType(Object* apThis, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = BSFixedString_op_assign(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u10 = (unsigned int)auiArg2;
}
}   // namespace f4m_142050280

// @f4 0x1420502a0
// UIMessage::UIMessage   uimessage.cpp:27
namespace f4m_1420502b0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* DAT_142eaeea0[];
void BSFixedString_ctor_2(void* apThis);

Object* UIMessage_ctor_2(Object* apThis)
{
	apThis->pVtable = DAT_142eaeea0;
	BSFixedString_ctor_2(&apThis->k8);
	apThis->u10 = 0xd;
	return apThis;
}
}   // namespace f4m_1420502b0

// @f4 0x1420502d0
// UIMessage::`scalar deleting destructor'
namespace f4m_1420502e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142eaeea0[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* UIMessage_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142eaeea0;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1420502e0

// @f4 0x142050340
// UIMessage::QData   uimessage.h:47
namespace f4m_142050350 {
class UIMessage;

int UIMessage_QData(const UIMessage*)
{
    return 0;
}
}   // namespace f4m_142050350

// @f4 0x142050350
// UIMessage::QData   uimessage.h:48
namespace f4m_142050360 {
class UIMessage;

int UIMessage_QData_2(const UIMessage*)
{
    return 0;
}
}   // namespace f4m_142050360
