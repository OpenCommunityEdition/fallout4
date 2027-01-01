#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140ba13a0
// PlayBinkMenu::~PlayBinkMenu   playbinkmenu.cpp:118
namespace f4m_140ba13b0 {
void GameMenuBase_dtor(char*);
void BSFixedString_dtor(char*);
extern char DAT_142d23f10[];
extern char DAT_142d23f28[];
extern char DAT_142d23fd8[];
extern char DAT_142d24028[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PlayBinkMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xF8)) = DAT_142d23f28;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0xE8)) = DAT_142d23fd8;
    *reinterpret_cast<char**>(((arg0 + 0xF8) - 0x18)) = DAT_142d24028;
    BSFixedString_dtor((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d23f10;
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_140ba13b0

// @f4 0x140ba1770
// PlayBinkMenu::ShouldHandleEvent   playbinkmenu.cpp:230
namespace f4m_140ba1780 {
// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct BinkControlName {
    const char* data;
};

// src: reasoned layout: the object at +0x18 of the UI singleton, its count at +0x30
struct BinkMenuStack {
    uint8_t unk00[0x30];
    uint32_t count;  // 30

    bool HasEntries() const
    {
        return count != 0;
    }
};

// src: reasoned layout from this function (a UI singleton)
struct BinkUIView {
    void* unk00;
    void* unk08;
    void* unk10;
    BinkMenuStack* stack;  // 18
    uint8_t unk20[0x21];
    bool unk41;            // 41

    bool HasMenus() const
    {
        return stack ? stack->HasEntries() : false;
    }
};

extern BinkUIView* pMoviePlayer;

// src: modding community (InputEvent: its event type at +0x10; slot 2 gives the user-event name)
class BinkInputEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const BinkControlName* GetUserEvent();  // slot 2

    void* unk08;
    int eventType;  // 10
};

const BinkControlName* UserEvents_QYButton();  // the control name the menu waits for

// src: RTTI (.?AVPlayBinkMenu@@, its BSInputEventUser part); fields from this function
struct PlayBinkMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    uint64_t unkE0;  // E0
    void* unkE8;
    uint32_t flagsF0;  // F0
};

// src: modding community (BSInputEventUser::ShouldHandleEvent, slot 1) and RTTI (PlayBinkMenu). Takes button
// (type 0) and type-3 events while the UI's stack has entries and the menu's flag is set; when the menu has a count
// at +0xE0 only the event whose name is the wanted control.
bool ShouldHandleEvent(PlayBinkMenuInputView* menu, BinkInputEvent* event)
{
    BinkUIView* ui = pMoviePlayer;
    if (ui->HasMenus() && !ui->unk41 && (menu->flagsF0 & 1)) {
        if (event->eventType == 0 || event->eventType == 3) {
            const BinkControlName* name = event->GetUserEvent();
            if (menu->unkE0 > 0 && name->data != UserEvents_QYButton()->data) {
                return false;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ba1780

// @f4 0x140ba18c0
// PlayBinkMenu::ProcessEvent   playbinkmenu.cpp:125
namespace f4m_140ba18d0 {
uint64_t InterfaceStrings_QPlayBinkMenu();
uint64_t UIMessageQueue_AddMessage(uint64_t, uint64_t, uint32_t);
uint64_t SendUIMessage_SetImmediateWhiteFullFade();

extern uint64_t DAT_1458d0ac8;

uint32_t PlayBinkMenu_ProcessEvent(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if ((static_cast<uint8_t>((value1 >> 4)) & 1) == 0) {
        const uint64_t value2 = DAT_1458d0ac8;
        const uint64_t callResult1 = InterfaceStrings_QPlayBinkMenu();
        const uint64_t callResult2 = UIMessageQueue_AddMessage(value2, callResult1, 3);
        return 0;
    }
    const uint64_t callResult1 = SendUIMessage_SetImmediateWhiteFullFade();
    const uint64_t value3 = DAT_1458d0ac8;
    const uint64_t callResult2 = InterfaceStrings_QPlayBinkMenu();
    UIMessageQueue_AddMessage(value3, callResult2, 3);
    return 0;
}
}   // namespace f4m_140ba18d0

// @f4 0x140ba1910
// `anonymous namespace'::GetSuffixForLanguage   playbinkmenu.cpp:50
namespace f4m_140ba1920 {
extern unsigned char BSSysInfoSystemUtility_LanguageStringsA[];
void BSStringT_op_add(void*, void*);
void BSStringT_Set(void*, const char*, int) throw();
__forceinline void Help_1(void* apArg2, int apArg1)
{
    auto t1 = (void**)BSSysInfoSystemUtility_LanguageStringsA;
    BSStringT_op_add(apArg2, ((((t1))))[(__int64)apArg1]);
}

__forceinline void Help_2(void*& apArg2, int& apArg1)
{
    Help_1(apArg2, apArg1);
}

static __forceinline bool Cond_1(int apArg1)
{
    return ((unsigned int)(apArg1 - 1)) > 4;
}

static __forceinline void Help_3(void* apArg2)
{
    BSStringT_Set(apArg2, "_", 0);
}

__forceinline bool Cond_2(int apArg1)
{
    return Cond_1(apArg1);
}

__forceinline void Help_4(void*& apArg2, int& apArg1)
{
    Help_3(apArg2);
    Help_2(apArg2, apArg1);
}

static __forceinline void Help_5(void* apArg2, int apArg1, bool& ret_p2)
{
    ret_p2 = true;
    Help_4(apArg2, apArg1);
}

bool GetSuffixForLanguage_f(int apArg1, void* apArg2)
{
    bool ret_p2;
    if (Cond_2(apArg1))
    {
        Help_5(apArg2, apArg1, ret_p2); goto exit_p2;
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140ba1920

// @f4 0x140ba1970
// nsPlayBinkMenu::GetInitDataFromMessage   playbinkmenu.cpp:96
namespace f4m_140ba1980 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* nsPlayBinkMenu_GetInitDataFromMessage(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[1](arg0);
    return (result2 + 0x18);
}
}   // namespace f4m_140ba1980

// @f4 0x140ba19a0
// <lambda_fb5c2ee65ae4318dea14e1753d95db6c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba19b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fb5c2ee6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba19b0

// @f4 0x140ba1a20
// <lambda_b85ec7461bdaceb3d59fe6abb68d6319>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ba1a30 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b85ec746_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba1a30

// @f4 0x140ba1ab0
// <lambda_23a33e4c44ec12dccd4f238931483ec4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba1ac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_23a33e4c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba1ac0

// @f4 0x140ba1b00
// <lambda_23a33e4c44ec12dccd4f238931483ec4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba1b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_23a33e4c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ba1b10

// @f4 0x140ba1b80
// <lambda_c3dba1ed9ccccd939b96d439b5b77151>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ba1b90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c3dba1ed_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ba1b90

// @f4 0x140ba1ba0
// <lambda_c3dba1ed9ccccd939b96d439b5b77151>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ba1bb0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c3dba1ed(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140ba1bb0

// @f4 0x140ba2160
// TMenuFactory<PlayBinkMenu,&g_pPlayBinkMenuNameA>::TMenuFactory<PlayBinkMenu,&g_pPlayBinkMenuNameA>   tmenufactory.h:39
namespace f4m_140ba2170 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PlayBinkMenu creator with the UI, creating the UI on first use.  src: STRING "PlayBinkMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PlayBinkMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140ba2170

// @f4 0x140ba2220
// nsPlayBinkMenu::InitDataMessage::InitDataMessage   playbinkmenu.cpp:76
namespace f4m_140ba2230 {
// src: RTTI (nsPlayBinkMenu::InitDataMessage : IUIMessageData). Constructor from the menu's init data: the message
// base part (UIMessage_ctor), then the movie name and the play flags.

// src: symbol map (BSFixedString copy constructor is bound)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    const char* data;
};

class IUIMessageData;
void UIMessage_ctor(IUIMessageData* data) throw();   // IUIMessageData::IUIMessageData

// src: RTTI (IUIMessageData)
class __declspec(novtable) IUIMessageData
{
public:
    IUIMessageData() { UIMessage_ctor(this); }
    virtual ~IUIMessageData() throw();

    char unk08[0x18 - 0x08];
};

namespace nsPlayBinkMenu {

struct InitData140ba2230
{
    BSFixedString movieName;   // 00
    uint32_t flags;            // 08
};

// src: RTTI (nsPlayBinkMenu::InitDataMessage)
class InitDataMessage : public IUIMessageData
{
public:
    InitDataMessage(const InitData140ba2230& data);
    virtual ~InitDataMessage() throw();

    InitData140ba2230 data;    // 18
};

InitDataMessage::InitDataMessage(const InitData140ba2230& initData) : data(initData)
{
}

}   // nsPlayBinkMenu
}   // namespace f4m_140ba2230

// @f4 0x140ba23f0
// nsPlayBinkMenu::InitDataMessage::~InitDataMessage
namespace f4m_140ba2400 {
// Stand-in for the IUIMessageData base; its vftable symbol comes from the executable's RTTI.  src: RTTI
class IUIMessageData {
public:
    IUIMessageData() {}
    virtual void messageDataMethod();
    unsigned char reserved[0x10];
};

struct MessageHolder {
    IUIMessageData header;
    unsigned char payload[0x8];
};

void BSFixedString_dtor(void* p);
void* UIMessage_dtor(MessageHolder* p);

// Installs the message-data interface on a holder whose payload has just been constructed.
void* nsPlayBinkMenu_InitDataMessage_dtor(MessageHolder* self)
{
    __assume(self != 0);
    BSFixedString_dtor(&self->payload);
    ::new ((void*)self) IUIMessageData();
    return UIMessage_dtor(self);
}
}   // namespace f4m_140ba2400

// @f4 0x140ba2540
// nsPlayBinkMenu::InitDataMessage::`scalar deleting destructor'
namespace f4m_140ba2550 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c9c110;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* nsPlayBinkMenu_InitDataMessage_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    UIMessage_dtor(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_140ba2550

// @f4 0x140ba25b0
// PlayBinkMenu::`scalar deleting destructor'
namespace f4m_140ba25c0 {
// The primary vtable of PlayBinkMenu.  src: RTTI
extern "C" void* DAT_142d23f28[];

// The BSInputEventUser base vtable.  src: RTTI
extern "C" void* DAT_142d23fd8[];

// The BinkMovieStoppedPlayingEvent sink vtable.  src: RTTI
extern "C" void* DAT_142d24028[];

// The base BSTEventSink vtable restored before the base destructor.  src: RTTI
extern "C" void* DAT_142d23f10[];

// The global allocation manager.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Destroys the base PlayBinkMenu part.  src: traced callee
extern "C" void GameMenuBase_dtor(void* self);

// The engine fixed string, only its destructor is needed.  src: RTTI
struct BSFixedString {
    ~BSFixedString();
};

// The menu being destroyed.  src: RTTI
struct PlayBinkMenu {
    void** vtable;          // 0x000
    uint8_t pad08[0x08];    // 0x008
    void** inputVtable;     // 0x010
    uint8_t pad18[0xc8];    // 0x018
    void** sinkVtable;      // 0x0e0
    uint8_t padE8[0x10];    // 0x0e8
    BSFixedString string;   // 0x0f8
};

// The deleter interface of the global manager.  src: reasoned name
struct ManagerVtable {
    uint8_t pad00[0x60];
    void (*release)(void* manager, void* object);  // 0x60
};

// The global manager object.  src: reasoned name
struct Manager {
    ManagerVtable* vtable;  // 0x00
};

// Scalar deleting destructor of PlayBinkMenu.  src: RTTI
PlayBinkMenu* PlayBinkMenu_Destroy(PlayBinkMenu* self, uint32_t flag)
{
    self->vtable = DAT_142d23f28;
    self->inputVtable = DAT_142d23fd8;
    self->sinkVtable = DAT_142d24028;

    self->string.~BSFixedString();

    self->sinkVtable = DAT_142d23f10;
    GameMenuBase_dtor(self);

    if ((flag & 1) != 0) {
        Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
        manager->vtable->release(manager, self);
    }

    return self;
}
}   // namespace f4m_140ba25c0

// @f4 0x142a89d00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a89d10 {
struct HandleTarget;

struct HandleEntry
{
    uint32_t state;
    HandleTarget* object;
};

const int32_t kHandleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_HandleEntries[kHandleCapacity];

void destroy_HandleEntries();
int atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    HandleEntry* entry = BSPointerHandleManager_HandleEntries;
    int32_t remaining = kHandleCapacity - 1;
    do
    {
        entry->object = 0;
        ++entry;
    }
    while (--remaining >= 0);

    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a89d10

// @f4 0x142a89d30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a89d40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a89d40

// @f4 0x142a89d40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a89d50 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a89d50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a89d50

// @f4 0x142a89d90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a89da0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a89da0

// @f4 0x142a89da0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a89db0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a89db0

// @f4 0x142a89db0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a89dc0 {
struct GlobalObject;

extern GlobalObject EmptyIdentifierSC_f;

void SubgraphIdentifier_ctor(GlobalObject* object, int value);

// Initializes the global object at startup.
void SubgraphDataUtils_init_EmptyIdentifierSC()
{
    SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a89dc0

// @f4 0x142a89dc0
// `dynamic initializer for 'g_PlayBinkMenuFactory''   playbinkmenu.cpp:32
namespace f4m_142a89dd0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_PlayBinkMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "PlayBinkMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a89dd0

// @f4 0x142bcfa40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfa50 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142bcfa50

// @f4 0x142bcfaa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcfab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcfab0

// @f4 0x142bcfab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcfac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcfac0
