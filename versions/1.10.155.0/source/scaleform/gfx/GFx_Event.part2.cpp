#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1421acf80
// Scaleform::GFx::KeyboardState::KeyQueue::KeyQueue   gfx_event.cpp:25
namespace f4m_1421acf90 {
// src: PC_PDB_2019 0x1421acf90
namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        struct KeyRecord
        {
            unsigned int  KeyCode;
            unsigned int  CharCode;
            unsigned int  Modifiers;
            unsigned char Flags;
            bool          Down;
            unsigned short Sequence;
        };

        enum { QueueSize = 100 };

        KeyRecord    Buffer[QueueSize];
        unsigned int PutIdx;
        unsigned int GetIdx;
        unsigned int Count;

        KeyQueue();
    };
};

KeyboardState::KeyQueue::KeyQueue()
{
    KeyRecord *p = Buffer;
    for (int i = QueueSize - 1; i >= 0; i--)
        (p++)->Down = false;

    PutIdx = GetIdx = 0;
    Count = 0;

    memset(Buffer, 0, sizeof(Buffer));
}

}}
}   // namespace f4m_1421acf90

// @f4 0x1421acfe0
// Scaleform::GFx::KeyboardState::KeyboardState   gfx_event.cpp:70
namespace f4m_1421acff0 {
extern void* DAT_142ec3dc0;

namespace Scaleform {

class RefCountImplCore {
public:
	RefCountImplCore() : RefCount(1) {}
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
	RefCountImpl() { *reinterpret_cast<void**>(this) = &DAT_142ec3dc0; }
};

template <class C, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImpl {
public:
	RefCountBase() {}
};

namespace GFx {

class KeyModifiers {
public:
	unsigned char States;
	KeyModifiers() : States(0) {}
};

class __declspec(novtable) KeyboardState : public RefCountBase<KeyboardState, 2> {
public:
	class IListener;
	struct KeyRecord {
		unsigned int wcharCode;
		unsigned int code;
		unsigned int event;
		unsigned char ascii;
		KeyModifiers specialKeysState;
		unsigned char keyboardIndex;
	};
	class KeyQueue {
	public:
		enum { KeyQueueSize = 100 };
		KeyRecord Buffer[KeyQueueSize];
		unsigned PutIdx;
		unsigned GetIdx;
		unsigned Count;
		KeyQueue() { ResetState(); }
		void ResetState() { PutIdx = 0; GetIdx = 0; Count = 0; memset(Buffer, 0, sizeof(Buffer)); }
	};

	KeyboardState();
	void ResetState() { memset(Keymap, 0, sizeof(Keymap)); memset(Toggled, 0, sizeof(Toggled)); }

	IListener* pListener;
	KeyQueue KeyQueue;
	unsigned char KeyboardIndex;
	unsigned char Keymap[29];
	bool Toggled[3];
};

// src: PC_PDB_2019 0x1421acff0
KeyboardState::KeyboardState()
{
	pListener = 0;
	KeyboardIndex = 0;
	ResetState();
}

}
}
}   // namespace f4m_1421acff0

// @f4 0x1421ad0d0
// Scaleform::GFx::KeyboardState::`scalar deleting destructor'
namespace f4m_1421ad0e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* GFx_KeyboardState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ad0e0

// @f4 0x1421ad120
// Scaleform::GFx::KeyboardState::KeyQueue::Get   gfx_event.cpp:52
namespace f4m_1421ad130 {
// src: PC_PDB_2019 0x1421ad130

struct Entry
{
    unsigned int ui0;       // +0
    unsigned short us4;     // +4
    char cPad0[2];
    unsigned int ui8;       // +8
    unsigned char ucC;      // +0xC
    unsigned char ucD;      // +0xD
    char cPad1[2];
};

class Reader
{
public:
    Entry m_aEntries[0x64];    // 0x0
    char cPad0[4];             // 0x640
    unsigned int uiIndex;      // 0x644
    unsigned int uiCount;      // 0x648

    bool ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                   unsigned int* puiVal8, unsigned char* pucValD);
};

bool Reader::ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                       unsigned int* puiVal8, unsigned char* pucValD)
{
    if (this->uiCount > 0)
    {
    *pusVal4 = this->m_aEntries[this->uiIndex].us4;
    *pucValC = this->m_aEntries[this->uiIndex].ucC;
    *puiVal0 = this->m_aEntries[this->uiIndex].ui0;
    *puiVal8 = this->m_aEntries[this->uiIndex].ui8;

    if (pucValD)
        *pucValD = this->m_aEntries[this->uiIndex].ucD;

    this->uiIndex++;
    this->uiIndex = (this->uiIndex >= 0x64) ? 0 : this->uiIndex;
    this->uiCount--;

    return true;
    }

    return false;
}
}   // namespace f4m_1421ad130

// @f4 0x1421ad2e0
// Scaleform::GFx::KeyboardState::KeyQueue::Put   gfx_event.cpp:38
namespace f4m_1421ad2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x640];
    unsigned int m640; // +0x640
    uint8_t pad644[0x4];
    unsigned int m648; // +0x648
};


void KeyboardState_KeyQueue_Put(Object* apArg1, unsigned short apArg2, unsigned char apArg3, int apArg4, int apArg5, unsigned char apArg6)
{
    if (apArg1->m648 < 0x64)
    {
        (*(unsigned short*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0x4)) = apArg2;
        (*(unsigned char*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0xc)) = apArg3;
        (*(int*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8)) = apArg4;
        (*(int*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0x8)) = apArg5;
        (*(unsigned char*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg1->m640) + ((unsigned __int64)(unsigned int)apArg1->m640)) * 8 + 0xd)) = apArg6;
        ++apArg1->m640;
        int value2 = (apArg1->m640 >= 0x64 ? 0 : apArg1->m640);
        ++apArg1->m648;
        apArg1->m640 = value2;
    }
}
}   // namespace f4m_1421ad2f0

// @f4 0x1421ad390
// Scaleform::GFx::KeyboardState::ResetState   gfx_event.cpp:78
namespace f4m_1421ad3a0 {
namespace Scaleform
{

// Intrusive reference-counted base: vfptr at 0x00, the count at 0x08.
class RefCountBase
{
public:
    virtual ~RefCountBase();

    unsigned int RefCount;      // 08
};

struct KeyModifiers
{
    unsigned char States;
};

namespace GFx
{

class EventId;
class InteractiveObject;

class KeyboardState : public RefCountBase
{
public:
    class IListener
    {
    public:
        virtual ~IListener();

        virtual void OnKeyDown(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void OnKeyUp(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void Update(const EventId& eventId) = 0;
    };

    // Ring buffer of the key strokes that the movie has not consumed yet.
    struct KeyQueue
    {
        enum { KeyQueueSize = 100 };

        struct KeyRecord
        {
            unsigned int wcharCode;     // 00
            short code;                 // 04
            int event;                  // 08  Event::EventType
            unsigned char ascii;        // 0c
            KeyModifiers keyMods;       // 0d
        };

        void ResetState()
        {
            PutIdx = 0;
            GetIdx = 0;
            Count = 0;
            memset(Buffer, 0, sizeof(Buffer));
        }

        KeyRecord Buffer[KeyQueueSize];     // 000
        unsigned int PutIdx;                // 640
        unsigned int GetIdx;                // 644
        unsigned int Count;                 // 648
    };

    void ResetState();

    IListener* pListener;           // 10
    KeyQueue KeyQueue;              // 18
    unsigned char KeyboardIndex;    // 664
    unsigned char Keymap[29];       // 665, one bit per key code
    bool Toggled[3];                // 682
};

// src: PC_PDB_2019 0x1421ad3a0
void KeyboardState::ResetState()
{
    KeyQueue.ResetState();
    memset(Keymap, 0, sizeof(Keymap));
    memset(Toggled, 0, sizeof(Toggled));
}

}
}
}   // namespace f4m_1421ad3a0

// @f4 0x142b19a60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b19a70 {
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
}   // namespace f4m_142b19a70
