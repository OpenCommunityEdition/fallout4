#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x14220ac30
// Scaleform::GFx::MouseState::MouseState   gfx_input.cpp:28
namespace f4m_14220ac40 {
struct Object_14220ac40
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint32_t unk40;             
    uint32_t unk44;             
    uint32_t unk48;             
    uint8_t unk4c;              
};

Object_14220ac40* GFx_MouseState_ctor(Object_14220ac40* object)
{
    memset(object, 0, 0x30);
    object->unk4c &= 0xe0;
    object->unk44 = 0;
    object->unk48 = 0;
    object->unk30 = 0;
    object->unk38 = 0;
    object->unk40 = 0xffffffff;
    return object;
}
}   // namespace f4m_14220ac40

// @f4 0x14220ac80
// Scaleform::GFx::InputEventsQueue::AddAccelerometerEvent   gfx_input.cpp:273
namespace f4m_14220ac90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { class InputEventsQueue; } }

void GFx_InputEventsQueue_AddAccelerometerEvent(Scaleform::GFx::InputEventsQueue* object, int type, double first, double second, double third, double fourth);

namespace Scaleform { namespace GFx {

class InputEventsQueueEntry
{
public:
    uint32_t unknown000;
    uint8_t unknown004[4];
    int unknown008;
    double unknown010;
    double unknown018;
    double unknown020;
    double unknown028;
};

class InputEventsQueue
{
    friend void f4m_14220ac90::GFx_InputEventsQueue_AddAccelerometerEvent(InputEventsQueue* object, int type, double first, double second, double third, double fourth);
protected:
    InputEventsQueueEntry* AddEmptyQueueEntry();
};

} }

void GFx_InputEventsQueue_AddAccelerometerEvent(Scaleform::GFx::InputEventsQueue* object, int type, double first, double second, double third, double fourth)
{
    Scaleform::GFx::InputEventsQueueEntry* entry = object->AddEmptyQueueEntry();
    entry->unknown000 = 5;
    entry->unknown008 = type;
    entry->unknown010 = first;
    entry->unknown018 = second;
    entry->unknown020 = third;
    entry->unknown028 = fourth;
}
}   // namespace f4m_14220ac90

// @f4 0x14220ace0
// Scaleform::GFx::InputEventsQueue::AddEmptyQueueEntry   gfx_input.cpp:141
namespace f4m_14220acf0 {
struct RingBuffer_14220acf0
{
    uint8_t unk00[0x1f40];
    uint64_t head;      
    uint64_t tail;      
};

uint8_t* GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer_14220acf0* buffer)
{
    if (buffer->tail == 0x64)
    {
        ++buffer->head;
        uint64_t next = buffer->head;
        buffer->tail = 0x63;
        if (next == 0x64)
            next = 0;
        buffer->head = next;
    }

    uint64_t tail = buffer->tail;
    uint64_t index = buffer->head + tail;
    if (index >= 0x64)
        index -= 0x64;

    buffer->tail = tail + 1;

    return (uint8_t*)buffer + index * 0x50;
}
}   // namespace f4m_14220acf0

// @f4 0x14220ada0
// Scaleform::GFx::InputEventsQueue::AddGeolocationEvent   gfx_input.cpp:285
namespace f4m_14220adb0 {
struct RingBuffer_14220acf0;

struct Node_14220adb0 {
    int type;              
    int unk04;             
    int value;             
    int unk0c;             
    double a;              
    double b;              
    double c;              
    double d;              
    double e;              
    double f;              
    double g;              
    double h;              
};
uint8_t* GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer_14220acf0*);

Node_14220adb0* GFx_InputEventsQueue_AddGeolocationEvent(void* context, int value, double a, double b,
                              double c, double d, double e, double f, double g, double h)
{
    Node_14220adb0* node = reinterpret_cast<Node_14220adb0*>(GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer_14220acf0*>(context)));
    node->type = 6;
    node->value = value;
    node->a = a;
    node->b = b;
    node->c = c;
    node->d = d;
    node->e = e;
    node->f = f;
    node->g = g;
    node->h = h;
    return node;
}
}   // namespace f4m_14220adb0

// @f4 0x14220ae30
// Scaleform::GFx::InputEventsQueue::AddKeyEvent   gfx_input.cpp:208
namespace f4m_14220ae40 {
struct KeyModifiers_14220ae40
{
    unsigned char States;
};

struct InputEventsQueueEntry_14220ae40
{
    unsigned long EventType;
    unsigned long m_4;
    unsigned long WcharCode;
    unsigned long Code;
    unsigned char Ascii;
    unsigned char SpecialKeysState;
    unsigned char KeyboardIndex;
    unsigned char IsKeyDown;
};

struct InputEventsQueue_14220ae40
{
    char Queue[0x1F40];
    unsigned __int64 StartPos;
    unsigned __int64 UsedEntries;
    char LastMousePos[0x20];
    unsigned long LastMousePosMask;

    void GFx_InputEventsQueue_AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers_14220ae40 specialKeysState, unsigned char keyboardIndex);
};

extern InputEventsQueueEntry_14220ae40* GFx_InputEventsQueue_AddEmptyQueueEntry(InputEventsQueue_14220ae40* queue);

// src: PC_PDB_2019 0x14220ae40
void InputEventsQueue_14220ae40::GFx_InputEventsQueue_AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers_14220ae40 specialKeysState, unsigned char keyboardIndex)
{
    InputEventsQueueEntry_14220ae40* entry = GFx_InputEventsQueue_AddEmptyQueueEntry(this);
    entry->EventType = 1;
    (&entry->Code)[0] = code;
    entry->Ascii = ascii;
    entry->WcharCode = wcharCode;
    entry->SpecialKeysState = specialKeysState.States;
    entry->KeyboardIndex = keyboardIndex;
    entry->IsKeyDown = isKeyDown;
}
}   // namespace f4m_14220ae40

// @f4 0x14220ae90
// Scaleform::GFx::InputEventsQueue::AddMouseButtonEvent   gfx_input.cpp:173
namespace f4m_14220aea0 {
struct RingBuffer_14220acf0;

struct Object_14220aea0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct Owner_14220aea0 {
    uint8_t unk00[0x1f58];
    uint32_t mask;
};

extern float DAT_142c9bdc0;
uint8_t* GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer_14220acf0*);

Object_14220aea0* GFx_InputEventsQueue_AddMouseButtonEvent(Owner_14220aea0* owner, int index, float* pos, int arg3, uint8_t arg4)
{
    float x = pos[0];
    if (x != DAT_142c9bdc0)
        owner->mask &= ~(1 << index);

    Object_14220aea0* entry = reinterpret_cast<Object_14220aea0*>(GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer_14220acf0*>(owner)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)index;
    entry->unk08 = *(uint32_t*)pos;
    entry->unk0c = *(uint32_t*)((uint8_t*)pos + 4);
    entry->unk10 = (uint16_t)arg3;
    entry->unk13 = arg4;
    return entry;
}
}   // namespace f4m_14220aea0

// @f4 0x14220af10
// Scaleform::GFx::InputEventsQueue::AddMouseMove   gfx_input.cpp:161
namespace f4m_14220af20 {
struct Slot_14220af20
{
    uint32_t x;   
    uint32_t y;   
};

struct Container_14220af20
{
    uint8_t unk00[0x1f50];        
    Slot_14220af20 slots[1];      
    uint32_t mask;                
};

void GFx_InputEventsQueue_AddMouseMove(Container_14220af20* container, uint32_t index, const Slot_14220af20* value)
{
    if (index < 1)
    {
        container->mask |= 1u << index;
        container->slots[index].x = value->x;
        container->slots[index].y = value->y;
    }
}
}   // namespace f4m_14220af20

// @f4 0x14220af50
// Scaleform::GFx::InputEventsQueue::AddMouseWheel   gfx_input.cpp:189
namespace f4m_14220af60 {
struct RingBuffer_14220acf0;

extern float DAT_142c9bdc0;

struct Object_14220af60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t  unk12;
    uint8_t  unk13;
    uint8_t  unk14;
};

struct Owner_14220af60 {
    uint8_t unk00[0x1f58];
    uint32_t mask;
};
uint8_t* GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer_14220acf0*);

Object_14220af60* GFx_InputEventsQueue_AddMouseWheel(Owner_14220af60* owner, int index, const float* value, int flags)
{
    float v = value[0];
    if (v != DAT_142c9bdc0)
        owner->mask &= ~(1u << index);

    Object_14220af60* entry = reinterpret_cast<Object_14220af60*>(GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer_14220acf0*>(owner)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)index;
    entry->unk08 = *(const uint32_t*)value;
    entry->unk0c = *(const uint32_t*)((const uint8_t*)value + 4);
    entry->unk12 = (uint8_t)flags;
    entry->unk10 = 0;
    entry->unk13 = 0x20;
    return entry;
}
}   // namespace f4m_14220af60

// @f4 0x14220afd0
// Scaleform::GFx::InputEventsQueue::AddStatusEvent   gfx_input.cpp:301
namespace f4m_14220afe0 {
namespace Scaleform
{
	class String;

	namespace GFx
	{
		class InputEventsQueueEntry
		{
		public:
			uint32_t type;
			uint32_t pad04;
			String* code;
			String* level;
			String* extensionId;
			String* contextId;
		};

		class InputEventsQueue
		{
		public:
			void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);
		};

		extern InputEventsQueueEntry* GFx_InputEventsQueue_AddEmptyQueueEntry(InputEventsQueue* queue);

		// src: PC_PDB_2019 0x14220afe0
		void InputEventsQueue::AddStatusEvent(String* code, String* level, String* extensionId, String* contextId)
		{
			InputEventsQueueEntry* entry = GFx_InputEventsQueue_AddEmptyQueueEntry(this);
			entry->type = 7;
			(&entry->code)[0] = code;
			entry->level = level;
			entry->extensionId = extensionId;
			entry->contextId = contextId;
		}
	}
}
}   // namespace f4m_14220afe0

// @f4 0x14220b0e0
// Scaleform::GFx::EventId::ConvertToButtonKeyCode   gfx_input.cpp:412
namespace f4m_14220b0f0 {
struct EventId_14220b0f0 {
    unsigned long long unk00;
    unsigned int keyCode;
    unsigned char asciiCode;
};

// src: PC_PDB_2019 0x14220b0f0
int fn_14220b0f0(const EventId_14220b0f0* ev) {
    int res = 0;
    switch (ev->keyCode) {
    case 37: res = 1; break;
    case 39: res = 2; break;
    case 36: res = 3; break;
    case 35: res = 4; break;
    case 45: res = 5; break;
    case 46: res = 6; break;
    case 8:  res = 8; break;
    case 13: res = 13; break;
    case 38: res = 14; break;
    case 40: res = 15; break;
    case 33: res = 16; break;
    case 34: res = 17; break;
    case 9:  res = 18; break;
    case 27: res = 19; break;
    default:
        if (ev->asciiCode >= 0x20) {
            res = ev->asciiCode;
        }
        break;
    }
    return res;
}
}   // namespace f4m_14220b0f0

// @f4 0x14220b250
// Scaleform::GFx::InputEventsQueue::GetEntry   gfx_input.cpp:312
namespace f4m_14220b260 {
namespace Scaleform
{
    namespace Render
    {
        template <typename T>
        struct Point
        {
            T x;
            T y;
        };
    }

    namespace GFx
    {
        class InputEventsQueueEntry
        {
        public:
            enum QueueEntryType
            {
                QE_Mouse = 0
            };

            struct MouseEntry
            {
                float PosX;
                float PosY;
                uint16_t ButtonsState;
                int8_t WheelScrollDelta;
                uint8_t Flags;
                uint8_t MouseIndex;
            };

            union Entry
            {
                MouseEntry mouseEntry;
                uint64_t raw[9];
            };

            QueueEntryType t;
            Entry u;
        };

        class InputEventsQueue
        {
        public:
            enum { Queue_Length = 100 };

            InputEventsQueueEntry Queue[Queue_Length];
            size_t StartPos;
            size_t UsedEntries;
            Render::Point<float> LastMousePos[1];
            uint32_t LastMousePosMask;

            const InputEventsQueueEntry* GetEntry();
        };

        // src: PC_PDB_2019 0x14220b260
        const InputEventsQueueEntry* InputEventsQueue::GetEntry()
        {
            if (UsedEntries == 0)
            {
                if ((LastMousePosMask & 1) != 0)
                {
                    size_t idx = StartPos;
                    if (idx >= Queue_Length)
                        idx -= Queue_Length;
                    UsedEntries = 1;
                    InputEventsQueueEntry* pe = &Queue[idx];
                    pe->t = InputEventsQueueEntry::QE_Mouse;
                    pe->u.mouseEntry.MouseIndex = 0;
                    pe->u.mouseEntry.PosX = LastMousePos[0].x;
                    uint32_t yBits = *(const uint32_t*)&LastMousePos[0].y;
                    pe->u.mouseEntry.ButtonsState = 0;
                    *(uint32_t*)&pe->u.mouseEntry.PosY = yBits;
                    pe->u.mouseEntry.Flags = 0x40;
                    LastMousePosMask &= ~1u;
                }
                if (UsedEntries == 0)
                    return nullptr;
            }

            size_t pos = StartPos;
            size_t next = pos + 1;
            --UsedEntries;
            if (next == Queue_Length)
                next = 0;
            StartPos = next;
            return &Queue[pos];
        }
    }
}
}   // namespace f4m_14220b260

// @f4 0x142b1b0f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b1b100 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1b100
