#include "f4_common.h"
#include "Setting.h"
#include <stdarg.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

// @f4 0x140caab90
// BGSMessageBox::BGSMessageBox   bgsmessagebox.cpp:41
namespace f4m_140caaba0 {
// src: Windows SDK (winuser.h)
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, unsigned int uType);

// The game's clock.  src: PC_PDB_2019 (class name)
class BSTimer {
public:
    // src: PC_PDB_2019 (bound names)
    void Disable();
    void Enable();
};
// src: PC_PDB_2019 (class name)
class IMessageBoxCallback;
// src: PC_PDB_2019 (enum name)
enum WARNING_TYPES { WARNING_NONE = 0 };
// Shows the game's own message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void Create(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                const char* apButton1, const char* apButton2, const char* apButton3, const char* apButton4, bool abFlag);
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> pYesToAllText;
// The game clock.  src: reasoned
extern BSTimer appTimer;
// The message menu manager.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;
// Whether the game's message menu may be used (false while one is being made).  src: reasoned
extern bool DAT_143788c48;
// Set to hide Windows message boxes.  src: reasoned
extern bool DAT_14384fc58;
// The interface; the game's message menu needs it.  src: reasoned
extern void* DAT_145a5f668;

// src: PC_PDB_2019 (namespace name)
namespace BGSMessageBox {
    // src: PC_PDB_2019 (bound name)
    int BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...);
}

int BGSMessageBox::BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...)
{
    int iResult = 1;
    va_list args;
    va_start(args, apCaption);
    appTimer.Disable();
    char cType = uiType & 0xf;
    if (DAT_143788c48 && DAT_145a5f668) {
        DAT_143788c48 = false;
        const char* pButton1 = 0;
        const char* pButton2 = 0;
        const char* pButton3 = 0;
        switch (cType) {
        case 3:
            pButton3 = pYesToAllText.uValue.str;
        case 4:
            pButton1 = sYes.uValue.str;
            pButton2 = sNo.uValue.str;
            break;
        }
        if (cType != 0 && cType != 2) {
            DAT_1458d0ae8->Create("", apText, 0, WARNING_NONE, pButton1, pButton2, pButton3, 0, false);
        } else if (!DAT_14384fc58) {
            iResult = MessageBoxA(0, apText, apCaption, uiType);
        }
        DAT_143788c48 = true;
    } else if (!DAT_14384fc58) {
        iResult = MessageBoxA(0, apText, apCaption, uiType);
    }
    appTimer.Enable();
    va_end(args);
    return iResult;
}
}   // namespace f4m_140caaba0

// @f4 0x140caad40
// BSTEventSink<BSCoreMessage::Event>::`scalar deleting destructor'
namespace f4m_140caad50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSCoreMessage::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSCoreMessage::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140caad50

// @f4 0x140caad90
// BGSGameWarningsHandler::GameWarningsSink::`scalar deleting destructor'
namespace f4m_140caada0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVGameWarningsSink@BGSGameWarningsHandler@@)
namespace BGSGameWarningsHandler {
    class GameWarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    public:
        virtual ~GameWarningsSink() {}
    };
}

// src: RTTI (slot 0 of BGSGameWarningsHandler::GameWarningsSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSGameWarningsHandler::GameWarningsSink* object, unsigned int flags)
{
    object->BGSGameWarningsHandler::GameWarningsSink::~GameWarningsSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140caada0

// @f4 0x140caadf0
// BGSGameWarningsHandler::GameWarningsSink::ProcessEvent   bgsmessagebox.cpp:137
namespace f4m_140caae00 {
void BGSMessageBox_ctor(uint32_t, char*, const char*);
extern uint8_t DAT_14378f248;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameWarningsHandler_GameWarningsSink_ProcessEvent(char* arg0, char* arg1)
{
    uint8_t value1 = DAT_14378f248;
    if (value1 == 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
        if (value2 != 0) {
            if (value2 == 8) {
                char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
                BGSMessageBox_ctor(4, value3, "ERROR");
            }
            return 0;
        }
        char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
        BGSMessageBox_ctor(4, value6, "ASSERT");
    }
    return 0;
}
}   // namespace f4m_140caae00

// @f4 0x142a9b030
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a9b040 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9b040()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a9b040

// @f4 0x142a9b080
// BGSGameWarningsHandler::`dynamic initializer for 'GWSInstance''   bgsmessagebox.cpp:161
namespace f4m_142a9b090 {
void BGSGameWarningsHandler_destroy_GWSInstance();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object BGSGameWarningsHandler_GWSInstance is statically initialised with the BGSGameWarningsHandler::GameWarningsSink vtable)
// Registers the exit-time destructor of that BGSGameWarningsHandler::GameWarningsSink object.
int RegisterExitDestructor_BGSGameWarningsHandler_GameWarningsSink()
{
    return atexit_f(BGSGameWarningsHandler_destroy_GWSInstance);
}
}   // namespace f4m_142a9b090

// @f4 0x142bd7530
// BGSGameWarningsHandler::`dynamic atexit destructor for 'GWSInstance''
namespace f4m_142bd7540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d34a38;
extern void* BGSGameWarningsHandler_GWSInstance;

void BGSGameWarningsHandler_destroy_GWSInstance_2()
{
    BGSGameWarningsHandler_GWSInstance = &DAT_142d34a38;
}
}   // namespace f4m_142bd7540
