#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "TESForm.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140c1ecb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c1ecc0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1ecc0

// @f4 0x140c1ed00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c1ed10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c1ed10

// @f4 0x140c1ed50
// PipboyManager::PipboyManager   pipboymanager.cpp:203
namespace f4m_140c1ed60 {
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSAnimationGraphEvent;

class BSInputEventUser {
public:
  BSInputEventUser() : bInputEventHandlingEnabled(true) {}
  virtual ~BSInputEventUser();
  bool bInputEventHandlingEnabled;
};

class PipboyManager;
extern PipboyManager *DAT_1459d9dd0;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Buffer> class BSTSingletonSDM {
public:
  BSTSingletonSDM() { DAT_1459d9dd0 = static_cast<T *>(this); }
  char pad;
};

class BSSoundHandle {
public:
  BSSoundHandle() : uiID(0xffffffff), bAssumeSuccess(false), eState(0) {}
  unsigned int uiID;
  bool bAssumeSuccess;
  unsigned char eState;
};

extern float BSTPoint2_ZERO, DAT_143845a74;
template <class T> struct BSTPointDefaultOps;
template <class T, class Ops> class BSTPoint2 {
public:
  BSTPoint2() : x(BSTPoint2_ZERO), y(DAT_143845a74) {}
  T x, y;
};

class BSTriShape;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};

class Inventory3DManager {
public:
  Inventory3DManager() throw();
  char data[0x140];
};
class BGSNote;
class BGSTerminal;
class TESBoundObject;
class BSFixedString {
public:
  BSFixedString() throw();
  void *data;
};
class PipboyRadioController {
public:
  PipboyRadioController() throw();
  unsigned int data;
};

extern unsigned int BSUntypedPointerHandle_hNull;
class TESObjectREFR;
template <class T> class BSPointerHandle {
public:
  BSPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  unsigned int uiHandle;
};

extern void InventoryInterface_Handle_ctor(void *self, const void *arOther) throw();
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;
namespace InventoryInterface {
class Handle {
public:
  __forceinline Handle() throw() { InventoryInterface_Handle_ctor(this, &InventoryInterface_Handle_INVALID_HANDLE); }
  unsigned int id;
};
}

template <class T> class BSTValueRequestEvent {};
class IsPipboyActiveEvent;
template <class T> class BSTEventSource;
extern void BSTEventSource_RegisterSink(BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *self, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *pSink) throw();
extern char *DAT_1458cec18;
extern char *DAT_145a65b30;
extern char DAT_145a65d80[];
extern char *BSTGlobalEvent_EventSource_ctor(void *apBuffer, void *apData) throw();

template <class T> class BSTOptional {
public:
  BSTOptional() : value(false), engaged(true) {}
  T value;
  bool engaged;
};

template <class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
  BSTOptional<bool> optionalValue;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } dataLock;
  BSTValueEventSource() throw();
  void BroadcastEvent() throw();
};
template <>
__forceinline BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource() throw() {
  if (!DAT_145a65b30)
    DAT_145a65b30 = BSTGlobalEvent_EventSource_ctor(DAT_145a65d80, DAT_1458cec18 + 16);
  BSTEventSource_RegisterSink(reinterpret_cast<BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *>(DAT_145a65b30 + 16), this);
  BroadcastEvent();
}

class PipboyManager : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser {
public:
  enum LOWER_REASON { NONE = 0 };
  PipboyManager();
  virtual ~PipboyManager();
  BSSoundHandle hPipboyHumSound;
  BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
  BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
  NiPointer<BSTriShape> spDebugModeGeom;
  Inventory3DManager _3DModelManager;
  BGSNote *pHolotapeToLoad;
  BGSTerminal *pTerminalToLoad;
  BSFixedString strMenuToOpen;
  BSFixedString strOpenAnimEvent;
  BSFixedString strCloseAnimEvent;
  LOWER_REASON eLoweringReason;
  PipboyRadioController RadioController;
  TESBoundObject *pItemAnimOnClose;
  BSPointerHandle<TESObjectREFR> FastTravelLocation;
  InventoryInterface::Handle hInspectRequestItem;
  unsigned int InspectRequestStack;
  bool bPipboyExamineMode;
  bool bPipboyExamineDirtyFlag;
  bool bPipboyOpening;
  bool bPipboyClosing;
  BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
  bool bIgnoreOpeningFlag;
  bool bAutoSaveOnClose;
  bool _PipboyMenuCloseQueued;
  bool _PipboyRaising;
  bool _WasMotionBlurActive;
  bool _WasPipboyLightActive;
};

// src: PC_PDB_2019 0x140c1ed60
PipboyManager::PipboyManager()
    : pHolotapeToLoad(0), pTerminalToLoad(0), eLoweringReason(NONE), pItemAnimOnClose(0), InspectRequestStack(0),
      bPipboyExamineMode(false), bPipboyExamineDirtyFlag(false), bPipboyOpening(false), bPipboyClosing(false),
      bIgnoreOpeningFlag(false), bAutoSaveOnClose(false), _PipboyMenuCloseQueued(false), _PipboyRaising(false),
      _WasMotionBlurActive(false), _WasPipboyLightActive(false) {}
}   // namespace f4m_140c1ed60

// @f4 0x140c1eee0
// PipboyManager::~PipboyManager   pipboymanager.cpp:207
namespace f4m_140c1eef0 {
struct BSAnimationGraphEvent; // src: RTTI
class InputEvent;             // src: PC_PDB_2019 0x1409f5280
class ThumbstickEvent;        // src: PC_PDB_2019 0x140c20170
class MouseMoveEvent;         // src: PC_PDB_2019 0x140c20210
class ButtonEvent;            // src: PC_PDB_2019 0x14128bb50
class CharacterEvent;         // src: modding community
class CursorMoveEvent;        // src: modding community
class DeviceConnectEvent;    // src: modding community
class KinectEvent;            // src: modding community

enum BSEventNotifyControl { kContinue, kStop }; // src: reasoned from event dispatch

template <class Event>
class BSTEventSource; // src: PC_PDB_2019 0x140c21820

template <class Event>
class BSTEventSink { // src: RTTI
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) {
        return kContinue;
    }
};

class BSInputEventUser { // src: RTTI
public:
    virtual ~BSInputEventUser() {}
    virtual bool ShouldHandleEvent(const InputEvent*) { return enabled; }
    virtual void HandleEvent(const ButtonEvent*) {}
    virtual void HandleEvent(const CharacterEvent*) {}
    virtual void HandleEvent(const CursorMoveEvent*) {}
    virtual void HandleEvent(const DeviceConnectEvent*) {}
    virtual void HandleEvent(const KinectEvent*) {}
    virtual void HandleEvent(const MouseMoveEvent*) {}
    virtual void HandleEvent(const ThumbstickEvent*) {}

private:
    bool enabled; // src: modding community
};

class PipboyManager; // src: RTTI
extern PipboyManager* DAT_1459d9dd0;

template <class T>
struct BSTSingletonSDMOpStaticBuffer { // src: RTTI
    unsigned char : 8; // The singleton base occupies one byte in the object layout.
};

template <class T, class Policy>
struct BSTSDMTraits : public Policy {}; // src: RTTI

template <class Traits>
struct BSTSingletonSDMBase : public Traits { // src: RTTI
    ~BSTSingletonSDMBase() { DAT_1459d9dd0 = nullptr; }
};

template <class T, template <class> class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {}; // src: RTTI

class BSFixedString { // src: PC_PDB_2019 0x141b41e60
public:
    ~BSFixedString();

private:
    const char* data; // src: modding community
};

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu(); // src: PC_PDB_2019 0x14204bd30
}

namespace Interface3D {
class Renderer { // src: PC_PDB_2019 0x140ae5ca0
public:
    static Renderer* GetByName(const BSFixedString& name); // src: PC_PDB_2019 0x140ae5ca0
    void Release();                                      // src: PC_PDB_2019 0x140ae5ad0
};
}

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: modding community

    void DecRefCount() { // src: modding community
        const long remaining = _InterlockedDecrement(&refCount);
        if (remaining != 0) {
            return;
        }
        DeleteThis();
    }

private:
    long refCount; // src: modding community
};

class BSTriShape : public NiRefObject {}; // src: RTTI

template <class T>
class NiPointer { // src: PC_PDB_2019 0x140c1eef0
public:
    ~NiPointer() {
        if (!pointer) {
            return;
        }
        pointer->DecRefCount();
    }

private:
    T* pointer; // src: reasoned from the referenced object
};

class Inventory3DManager : public BSInputEventUser { // src: PC_PDB_2019 0x14128a280
public:
    virtual ~Inventory3DManager();

private:
    // src: reasoned from the manager's 320-byte extent and its input handler base
    __declspec(align(16)) std::aligned_storage<304, 8>::type modelState;
};

class BGSNote;
class BGSTerminal;
class TESBoundObject;
class TESObjectREFR;

struct BSSoundHandle { // src: PC_PDB_2019 0x140c1eef0
    unsigned int soundID; // src: modding community
    bool assumeSuccess;   // src: modding community
    unsigned char state;  // src: modding community
};

template <class T>
struct BSTPointDefaultOps;

template <class T, class Ops>
struct BSTPoint2 { // src: PC_PDB_2019 0x140c1eef0
    T x;
    T y;
};

class PipboyRadioController { // src: PC_PDB_2019 0x140c1eef0
    float targetFrequency; // src: reasoned from SetRadioStation
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle { // src: PC_PDB_2019 0x140c1eef0
    unsigned int value; // src: modding community
};

template <class T, class Handle>
class BSPointerHandle { // src: PC_PDB_2019 0x140c1eef0
    Handle handle;
};

namespace InventoryInterface {
class Handle { // src: PC_PDB_2019 0x1401a3530
public:
    ~Handle();

private:
    unsigned int value; // src: reasoned from the inventory handle
};
}

class IsPipboyActiveEvent { // src: PC_PDB_2019 0x140c1eef0
public:
    typedef bool ValueType;
};

template <class Event>
class BSTValueRequestEvent; // src: RTTI

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > { // src: PC_PDB_2019 0x140c22540
public:
    virtual ~BSTValueEventSource();

    // src: reasoned from value synchronization
    BSSpinLock& GetValueLock() const { return lock; }

    // The caller holds the value lock.
    typename Event::ValueType GetLockedValue() const { return value; } // src: reasoned from the guarded read

private:
    typename Event::ValueType value; // src: PC_PDB_2019 0x140c23040
    mutable BSSpinLock lock;         // src: reasoned from the locked value read
};

class PipboyManager
    : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSAnimationGraphEvent>,
      public BSInputEventUser { // src: PC_PDB_2019 0x140c1eef0
public:
    virtual ~PipboyManager() throw();

protected:
    void StopAnimationGraphListening(); // src: PC_PDB_2019 0x140c21780
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent&,
                                             BSTEventSource<BSAnimationGraphEvent>*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);

private:
    enum LOWER_REASON { kLowerDefault }; // src: PC_PDB_2019 0x140c1eef0
    // src: PC_PDB_2019 0x140c1eef0
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
    BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    LOWER_REASON eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    bool bIgnoreOpeningFlag;
    bool bAutoSaveOnClose;
    bool _PipboyMenuCloseQueued;
    bool _PipboyRaising;
    bool _WasMotionBlurActive;
    bool _WasPipboyLightActive;
};


static_assert(sizeof(PipboyManager) == 496, "PipboyManager layout");

// src: PC_PDB_2019 0x140c1eef0
PipboyManager::~PipboyManager() throw() {
    const BSFixedString& menuName = InterfaceStrings::QPipboyMenu();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(menuName);
    if (renderer) {
        renderer->Release();
    }

    bool wasActive;
    {
        BSAutoLock<BSSpinLock> guard(bPipboyActive.GetValueLock());
        wasActive = bPipboyActive.GetLockedValue();
    }
    if (wasActive) {
        StopAnimationGraphListening();
    }
}
}   // namespace f4m_140c1eef0

// @f4 0x140c1f000
// PipboyManager::PlayPipboyOpenAnim   pipboymanager.cpp:226
namespace f4m_140c1f010 {
void BSFixedString_ctor(char*, const char*);
void atexit_f(char*);
void BSFixedString_op_assign(char*, char*);
void PlayerCamera_StartPipboyMode(char*, uint32_t);
void PipboyManager_StartAnimationGraphListening(char*);
void TaskQueueInterface_QueueShowPipboy(char*, uint32_t);
extern char PlayPipboyOpenAnim_2_destroy_strpipboyOpened[];
extern char strpipboyOpened_f[];
extern char* DAT_1458ceb28;
extern char* TaskQueueInterface_pInstance;
extern uint32_t DAT_145a69618;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_PlayPipboyOpenAnim(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a69618;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a69618 = value2;
        BSFixedString_ctor(strpipboyOpened_f, "pipboyOpened");
        atexit_f(PlayPipboyOpenAnim_2_destroy_strpipboyOpened);
    }
    uint8_t value6 = *reinterpret_cast<uint8_t*>((arg0 + 0x1C6));
    if (value6 == 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x1C6)) = 1;
        BSFixedString_op_assign((arg0 + 0x190), arg1);
        char* value8 = DAT_1458ceb28;
        PlayerCamera_StartPipboyMode(value8, 0);
        BSFixedString_op_assign((arg0 + 0x198), strpipboyOpened_f);
        PipboyManager_StartAnimationGraphListening(arg0);
        char* value12 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueShowPipboy(value12, 0x7B);
    }
}
}   // namespace f4m_140c1f010

// @f4 0x140c1f0b0
// PipboyManager::PlayPipboyOpenTerminalAnim   pipboymanager.cpp:247
namespace f4m_140c1f0c0 {
// Stand-in for the object that owns the stored slot at offset 0x188.
struct OwnerType {
    void* unused;
};

// Helpers bound by address in the shared symbol map.
void* InterfaceStrings_QTerminalMenu(OwnerType* owner, void* arg);
void* PipboyManager_PlayPipboyOpenAnim(OwnerType* owner, void* value);

// Store the argument in the owner's slot, then chain through the two helpers.
void* PipboyManager_PlayPipboyOpenTerminalAnim(OwnerType* owner, void* arg) {
    *(void**)((char*)owner + 0x188) = arg;
    void* value = InterfaceStrings_QTerminalMenu(owner, arg);
    return PipboyManager_PlayPipboyOpenAnim(owner, value);
}
}   // namespace f4m_140c1f0c0

// @f4 0x140c1f0e0
// PipboyManager::PlayPipboyLoadHolotapeAnim   pipboymanager.cpp:256
namespace f4m_140c1f0f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x180];
    void* m180; // +0x180
    uint8_t pad188[0x8];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x2d];
    unsigned char m1c6; // +0x1c6
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern int DAT_145a69628;
extern unsigned char DAT_142c4bb83[];
extern unsigned char strholotapeLoaded_f[];
extern void* DAT_1458ceb28;
extern void* DAT_1458d0ac8;
extern void* DAT_1458d4170;
extern void* TaskQueueInterface_pInstance;
void* BSstristr(void*, const char*);
void* BSFixedString_QEmptyString();
Object2* BGSNote_GetNoteProgram(void*);
void* BGSNote_GetNoteTerminal(void*);
void* PipboyManager_OnPipboyOpenAnim(void*);
void* PipboyManager_StartAnimationGraphListening(void*);
void TaskQueueInterface_QueueShowPipboy(void*, int);
void* PlayerCamera_StartPipboyMode(void*, int);
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* BSFixedString_QString(Object2*);
void* InterfaceStrings_QPipboyHolotapeMenu();
void* InterfaceStrings_QSitWaitMenu();
void* InterfaceStrings_QTerminalMenu();
void* InterfaceStrings_QVoiceHolotape();
void* UIMessageQueue_AddMessage(void*, void*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();
void PlayPipboyLoadHolotapeAnim_2_destroy_strholotapeLoaded();

void PipboyManager_PlayPipboyLoadHolotapeAnim(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* result;
    void* result2;
    void* result3;
    void* result4;
    Object2* result5;
    Object2* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    void* value17;
    void* result15;
    void* result16;
    void* result17;
    void* result18;
    void* result19;
    void* result20;
    void* result21;
    if ((DAT_145a69628 & 1) == 0)
    {
        DAT_145a69628 = DAT_145a69628 | 1;
        result = BSFixedString_ctor(strholotapeLoaded_f, "holotapeLoaded");
        result2 = atexit_f(PlayPipboyLoadHolotapeAnim_2_destroy_strholotapeLoaded);
    }
    if (apArg1->m1c6 == 0)
    {
        apArg1->m1c6 = (apArg3 == 0);
    }
    apArg1->m180 = apArg2;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        result3 = BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        result4 = atexit_f(QEmptyString_2_destroy_empty);
    }
    result5 = (Object2*)BGSNote_GetNoteProgram(apArg2);
    void* value14;
    if ((void*)result5->m0 != (void*)DAT_1458d4170)
    {
        result6 = (Object2*)BGSNote_GetNoteProgram(apArg2);
        result7 = BSFixedString_QString(result6);
        result8 = BSstristr(result7, ".swf");
        if (result8 == 0)
        {
            goto L_fd;
        }
        result9 = InterfaceStrings_QPipboyHolotapeMenu();
        value14 = result9;
    }
    else
    {
        result10 = BGSNote_GetNoteTerminal(apArg2);
        void* value13;
        if (result10 != 0)
        {
            result11 = InterfaceStrings_QTerminalMenu();
            value13 = result11;
        }
        else
        {
            result12 = InterfaceStrings_QVoiceHolotape();
            value13 = result12;
        }
        value14 = value13;
    }
    result13 = BSFixedString_op_assign(&apArg1->m190, value14);
    L_fd: ;
    result14 = PlayerCamera_StartPipboyMode(DAT_1458ceb28, 0);
    value17 = DAT_1458d0ac8;
    result15 = InterfaceStrings_QSitWaitMenu();
    result16 = UIMessageQueue_AddMessage(value17, result15, 0);
    if (apArg3 == 0)
    {
        result17 = BSFixedString_op_assign(&apArg1->m198, strholotapeLoaded_f);
        result18 = PipboyManager_StartAnimationGraphListening(apArg1);
        TaskQueueInterface_QueueShowPipboy(TaskQueueInterface_pInstance, 0x87);
        return;
    }
    if (apArg1->m1c6 == 0)
    {
        result19 = BSFixedString_QEmptyString();
        result20 = BSFixedString_op_assign(&apArg1->m198, result19);
        result21 = PipboyManager_OnPipboyOpenAnim(apArg1);
    }
}
}   // namespace f4m_140c1f0f0

// @f4 0x140c1f280
// PipboyManager::PlayPipboyGenericOpenAnim   pipboymanager.cpp:307
namespace f4m_140c1f290 {
struct Object_140c1f290
{
    uint8_t unk000[0x190];       
    uint8_t unk190[0x08];        
    uint8_t unk198[0x08];        
    uint8_t unk1A0[0x26];        
    uint8_t initialized;         
};

struct Object2_140c1f290
{
    uint64_t unk00;              
};

struct Dispatch_140c1f290
{
    virtual void unk00() {}              
    virtual void unk08(void* value) {}   
};

struct GlobalState_140c1f290
{
    uint8_t unk000[0x48];        
    Dispatch_140c1f290 unk48;    
};

struct Registry_140c1f290
{
    uint64_t unk00;              
};

extern "C" {

extern Object2_140c1f290 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern Registry_140c1f290 QEmptyString_2_destroy_empty_2;
extern void* DAT_1458ceb28;
extern GlobalState_140c1f290* pPlayer;

bool PowerArmor_QActorInPowerArmor(void* object);
void BSFixedString_op_assign(void* target, void* value);
void BSFixedString_ctor(Object2_140c1f290* string, const char* text);
void atexit_f(Registry_140c1f290* registry);
void PlayerCamera_StartPipboyMode(void* object, int flags);
void PipboyManager_StartAnimationGraphListening(Object_140c1f290* object);
void PipboyManager_OnPipboyOpenAnim(Object_140c1f290* object);

}

void PipboyManager_PlayPipboyGenericOpenAnim(Object_140c1f290* object, void* value, void* arg, bool force)
{
    bool enabled = force || PowerArmor_QActorInPowerArmor(pPlayer) != 0;
    if (object->initialized == 0)
    {
        object->initialized = !enabled;
        BSFixedString_op_assign(&object->unk190, value);

        uint32_t flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }

        BSFixedString_op_assign(&object->unk198, &DAT_1458d4170);
        PlayerCamera_StartPipboyMode(DAT_1458ceb28, 0);
        PipboyManager_StartAnimationGraphListening(object);

        if (!enabled)
            pPlayer->unk48.unk08(arg);

        PipboyManager_OnPipboyOpenAnim(object);
    }
}
}   // namespace f4m_140c1f290

// @f4 0x140c1f380
// PipboyManager::OnPipboyOpenAnim   pipboymanager.cpp:345
namespace f4m_140c1f390 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x190];
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    void* m198; // +0x198
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d0ac8;
extern void* DAT_1458d4170;
void* PipboyManager_OnPipboyOpened(void*);
void* PipboyManager_InitPipboy(void*);
void* BSFixedString_ctor(void*, void*);
Object2* InterfaceStrings_QPipboyMenu();
void* UIMessageQueue_AddMessage(void*, Object3*, int);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* PipboyManager_OnPipboyOpenAnim(Object* apArg1)
{
    PipboyManager_InitPipboy(apArg1);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if ((void*)apArg1->m198 == (void*)DAT_1458d4170)
    {
        PipboyManager_OnPipboyOpened(apArg1);
    }
    Object2* result5 = (Object2*)InterfaceStrings_QPipboyMenu();
    Object3* sub = (Object3*)&apArg1->m190;
    if ((void*)sub->m0 == (void*)result5->m0)
    {
        return UIMessageQueue_AddMessage(DAT_1458d0ac8, sub, 1);
    }
    return result5->m0;
}
}   // namespace f4m_140c1f390

// @f4 0x140c1f410
// PipboyManager::OnPipboyOpenAnimFailed   pipboymanager.cpp:362
namespace f4m_140c1f420 {
// src: PC_PDB_2019 0x140158810 (QEmptyString)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    static const BSFixedString& QEmptyString() throw();

private:
    const char* data;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty_2();

inline const BSFixedString& BSFixedString::QEmptyString() throw() {
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString("");
        atexit(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}

// src: PC_PDB_2019 0x14124a980
class PlayerCamera {
public:
    void StopPipboyMode() throw();
};

extern PlayerCamera* DAT_1458ceb28;

class PipboyManager;

// src: PC_PDB_2019 0x140c220c0
struct PipboyListeningFunctor {
    PipboyManager* manager;
    bool startListening;
    bool firstPerson;
};

// src: PC_PDB_2019 0x141607c90
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();

    void BSAnimationGraphManager_ForEachAnimationGraph(PipboyListeningFunctor& listener) throw();

    long refCount;
};

// src: PC_PDB_2019 0x1400d9800
class AnimationGraphManagerPtr {
public:
    AnimationGraphManagerPtr() throw() : manager(0) {}

    void Release() {
        BSAnimationGraphManager* object = manager;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    BSAnimationGraphManager* manager;
};

struct BSAnimationGraphEvent;
struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSource;

enum class BSEventNotifyControl;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

// src: PC_PDB_2019 0x14081d480
class IAnimationGraphManagerHolder {
public:
    struct Dispatch {
        void (*destroy)(IAnimationGraphManagerHolder*, unsigned int);
        bool (*notifyAnimationGraph)(IAnimationGraphManagerHolder*, const BSFixedString&);
        void (*getAnimationGraphProjectName)(const IAnimationGraphManagerHolder*, BSFixedString&);
        bool (*setAnimationGraphManager)(IAnimationGraphManagerHolder*, const AnimationGraphManagerPtr&);
        bool (*getAnimationGraphManager)(const IAnimationGraphManagerHolder*, AnimationGraphManagerPtr*);
    };

    const Dispatch* vtable;
};

class TESFile;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event> {
public:
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI
class PlayerCharacter : public TESObjectREFR {};

extern PlayerCharacter* pPlayer;

// src: RTTI and PC_PDB_2019 0x140c1f420
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: PC_PDB_2019 0x140c1f420
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
class BSTSingletonSDM : private Storage {
private:
    bool singletonInitialized;
};

// src: PC_PDB_2019 0x140c1f420
struct BSSoundHandle {
    uint32_t soundID;
    uint32_t state;
};

// src: PC_PDB_2019 0x140c1f420
template <class T>
struct BSTPointDefaultOps {};

// src: PC_PDB_2019 0x140c1f420
template <class T, class Ops = BSTPointDefaultOps<T>>
struct BSTPoint2 {
    T x;
    T y;
};

// src: PC_PDB_2019 0x140c1f420
template <class T>
class NiPointer {
private:
    T* object;
};

class BSTriShape;
class BGSNote;
class BGSTerminal;
class TESBoundObject;

// src: PC_PDB_2019 0x140c1f420
struct PipboyRadioController {
    bool enabled;
};

// src: PC_PDB_2019 0x140c1f420
template <unsigned int IndexBits, unsigned int AgeBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};

// src: PC_PDB_2019 0x140c1f420
template <class T, class Handle>
struct BSPointerHandle {
    Handle handle;
};

// src: PC_PDB_2019 0x140c1f420
namespace InventoryInterface {
struct Handle {
    uint32_t handle;
};
}

// src: PC_PDB_2019 0x140c1f420
class PipboyManager : public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser,
                      public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void OnPipboyOpenAnimFailed();

private:
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float> InputVector;
    BSTPoint2<float> NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    std::aligned_storage<0x140, 8>::type _3DModelManager; // src: PC_PDB_2019 0x140c1f420 (member extent)
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    enum LOWER_REASON { kNone } eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
};

// src: PC_PDB_2019 0x140c1f420
void PipboyManager::OnPipboyOpenAnimFailed() {
    DAT_1458ceb28->StopPipboyMode();

    {
        PlayerCharacter& player = *pPlayer;
        AnimationGraphManagerPtr graphManager;
        const IAnimationGraphManagerHolder::Dispatch* dispatch = player.animationGraphHolder.vtable;
        const IAnimationGraphManagerHolder& holder = player.animationGraphHolder;
        PipboyListeningFunctor listener = {this, false, true};
        if (dispatch->getAnimationGraphManager(&holder, &graphManager)) {
            graphManager.manager->BSAnimationGraphManager_ForEachAnimationGraph(listener);
        }
        graphManager.Release();
    }

    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    strMenuToOpen = BSFixedString::QEmptyString();
    strOpenAnimEvent = BSFixedString::QEmptyString();
    strCloseAnimEvent = BSFixedString::QEmptyString();
    bPipboyOpening = bPipboyClosing = false;
}
}   // namespace f4m_140c1f420

// @f4 0x140c1f580
// PipboyManager::OnPipboyOpened   pipboymanager.cpp:448
namespace f4m_140c1f590 {
class BSFixedString {
public:
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
    bool operator!=(const BSFixedString& other) const { return entry != other.entry; }

private:
    const void* entry;
};

namespace InterfaceStrings {
const BSFixedString& QVoiceHolotape();
const BSFixedString& QPipboyMenu();
const BSFixedString& QPipboyHolotapeMenu();
const BSFixedString& QTerminalMenu();
const BSFixedString& QOnPipboyOpening();
}

class BGSNote {
public:
    const BSFixedString& GetNoteProgram() const;
};

class TESObjectREFR;
class BGSTerminal {
public:
    void Show(TESObjectREFR*);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString&);
};

enum UI_MESSAGE_TYPE { kUpdate, kShow };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE);
};

class BSUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote*);
};

class BSGamepadDevice {
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float);
    virtual void Release();
    virtual void Reset();
    virtual void ReadButton();
    virtual void ReadButtonName();
    virtual void ReadButtonID();
    virtual void ReadKeyCode();
    virtual void SetLightState();
    virtual void ProcessEnabledChange();
    virtual bool IsEnabled() const;
};

class BSInputDeviceManager {
public:
    BSGamepadDevice* BSInputDeviceManager_QGamepad();  // QGamepad
};

enum DEFAULT_OBJECT { kActionPipboyOpen = 0x7d };
namespace ActionInput {
enum ACTIONPRIORITY { kActionPriorityTry = 1 };
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern PlayerCharacter* pPlayer;
extern BSInputDeviceManager* DAT_145a5f668;
extern PlayerControls* DAT_1459da218;
extern bool PipboyManager_bPipboyZoomedIn;  // Whether the Pip-Boy opening action was started.
void HolotapeMenu_ShowHolotapeInPipboy(const BSFixedString& program);  // Request the program holotape menu.

class PipboyManager {
public:
    void OnPipboyOpened();
    void PlayPipboyCloseAnim(bool);

private:
    void* managerStorage[0x180 / sizeof(void*)];
    BGSNote* pendingHolotape;
    BGSTerminal* pendingTerminal;
    BSFixedString pendingMenu;
    BSFixedString pendingAnimationEvent;
    unsigned char pendingActionStorage[0x26];
    bool loadingHolotape;
};

// src: PC_PDB_2019 0x140c1f590
void PipboyManager::OnPipboyOpened()
{
    loadingHolotape = false;
    if (pendingMenu == InterfaceStrings::QVoiceHolotape()) {
        UI* const ui = DAT_1458d0898;
        if (!ui->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
            PlayPipboyCloseAnim(false);
        } else if (pendingAnimationEvent == BSFixedString::QEmptyString()) {
            pPlayer->PlayHolotape(pendingHolotape);
        }
    } else if (pendingMenu == InterfaceStrings::QPipboyHolotapeMenu()) {
        HolotapeMenu_ShowHolotapeInPipboy(pendingHolotape->GetNoteProgram());
    } else if (pendingMenu == InterfaceStrings::QTerminalMenu() && pendingTerminal) {
        pendingTerminal->Show(nullptr);
    } else if (pendingMenu != InterfaceStrings::QPipboyMenu()) {
        DAT_1458d0ac8->AddMessage(pendingMenu, kShow);
    } else {
        BSUIMessageData::SendUIStringMessage(pendingMenu, kUpdate, InterfaceStrings::QOnPipboyOpening());
    }

    if (DAT_145a5f668->BSInputDeviceManager_QGamepad() && DAT_145a5f668->BSInputDeviceManager_QGamepad()->IsEnabled() && !PipboyManager_bPipboyZoomedIn) {
        PipboyManager_bPipboyZoomedIn = DAT_1459da218->DoAction(kActionPipboyOpen, ActionInput::kActionPriorityTry) && !PipboyManager_bPipboyZoomedIn;
    }
}
}   // namespace f4m_140c1f590

// @f4 0x140c1f6f0
// PipboyManager::StartExamineMode   pipboymanager.cpp:1019
namespace f4m_140c1f700 {
// An object with two single-byte fields that belong together at +0x1C4, and a count at +0x128.
struct Block
{
    uint8_t pad[0x128];
    unsigned char counter;
    uint8_t gap[0x9B];
    unsigned char low;
    unsigned char high;
};

// PipboyManager_StartExamineMode  // src: unknown
//
// Gives the pair of bytes at +0x1C4 the value one: the byte there is set to one and the byte after it
// cleared, so the pair read together holds 1 rather than one plus whatever the high byte happened to
// hold. Then it counts one more use of whatever that pair qualifies, by raising the byte at +0x128;
// the count is eight bits wide, so it returns to zero after its top value instead of growing. Neither
// the pair nor the count is read back here, and the value is written before the count is raised.
void PipboyManager_StartExamineMode(Block* block)
{
    unsigned char& low = block->low;
    unsigned char& high = block->high;
    low = 1;
    high = 0;
    block->counter++;
}
}   // namespace f4m_140c1f700

// @f4 0x140c1f710
// PipboyManager::StopExamineMode   pipboymanager.cpp:1027
namespace f4m_140c1f720 {
struct Mgr_140c1f720 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual bool Query();
};

extern void* DAT_145a5f668;
extern void* DAT_1459da218;
extern bool PipboyManager_bPipboyZoomedIn;
Mgr_140c1f720* BSInputDeviceManager_QGamepad(void* p);
void PlayerControls_DoAction(void* p, int a, int b);

struct Inventory3DManager_140c1f720 {
    char pad[0xe8];
    unsigned char ucDisableCount;   // 0xe8
    void Enable() { if (ucDisableCount) --ucDisableCount; }
};

struct Obj_140c1f720 {
    char pad[0x40];
    Inventory3DManager_140c1f720 _3DModelManager;   // 0x40
    char pad2[0x1c4 - 0x129];
    bool bPipboyExamineMode;        // 0x1c4
    bool bPipboyExamineDirtyFlag;   // 0x1c5
    void PipboyManager_StopExamineMode();
};

// src: PC_PDB_2019 0x140c1f720 (PipboyManager::StopExamineMode)
void Obj_140c1f720::PipboyManager_StopExamineMode()
{
    if (!bPipboyExamineDirtyFlag) {
        if (!BSInputDeviceManager_QGamepad(DAT_145a5f668) || !BSInputDeviceManager_QGamepad(DAT_145a5f668)->Query()) {
            PlayerControls_DoAction(DAT_1459da218, 0x7d, 2);
            PipboyManager_bPipboyZoomedIn = !PipboyManager_bPipboyZoomedIn;
        }
    }
    bPipboyExamineMode = false;
    bPipboyExamineDirtyFlag = false;
    _3DModelManager.Enable();
}
}   // namespace f4m_140c1f720

// @f4 0x140c1f7a0
// PipboyManager::AddMenuToPipboy   pipboymanager.cpp:1224
namespace f4m_140c1f7b0 {
const BSFixedString& InterfaceStrings_QPipboyMenu();                                // PipboyMenu's MENU_NAME ("PipboyMenu")
void BSFixedString_op_assign(BSFixedString* a_this, const BSFixedString& a_rhs);  // BSFixedString assignment
bool PowerArmor_QActorInPowerArmor(void* a_actor);                                  // state test on the actor below
extern void* pPlayer;                                         // the player character

// The object being pointed at the Pip-Boy menu; only what this function needs.
class PipboyMenuTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void SetSource(const void* a_source);   // slot 18

    char pad08[0x40];
    BSFixedString menuName;                         // 48
};

class PipboyMenuTargetHelper
{
public:
    void Setup(PipboyMenuTarget* a_target, const void* a_source, const void* a_altSource);
};

// src: reasoned name; points the target at the Pip-Boy menu and hands it the source matching the player's state
void PipboyMenuTargetHelper::Setup(PipboyMenuTarget* a_target, const void* a_source, const void* a_altSource)
{
    BSFixedString_op_assign(&a_target->menuName, InterfaceStrings_QPipboyMenu());
    const void* source = PowerArmor_QActorInPowerArmor(pPlayer) ? a_altSource : a_source;
    a_target->SetSource(source);
}
}   // namespace f4m_140c1f7b0

// @f4 0x140c1f800
// PipboyManager::LowerPipboy   pipboymanager.cpp:695
namespace f4m_140c1f810 {
struct PipboyManager;
struct Object2;

struct PipboyManager
{
    uint8_t pad0[0x1a8];
    int eLoweringReason;
    uint8_t pad1ac[0x10];
    unsigned int hInspectRequestItem;
    unsigned int InspectRequestStack;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0xc];
    unsigned int m18;
    unsigned char m1c;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void* DAT_1459da218;
extern "C" void* DAT_145a67210;
extern "C" void* pPlayer;
extern "C" void InventoryInterface_Handle_op_assign(void*, void*);
extern "C" bool PowerArmor_QActorInPowerArmor(void*);
extern "C" Object2* WorkbenchMenuBase_InitParams_ctor(void*);
extern "C" void PipboyManager_ProcessLoweringReason(PipboyManager*);
extern "C" void PipboyManager_UpdateCursorConstraint(PipboyManager*, bool);
extern "C" bool PlayerControls_DoAction(void*, int, int);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void BSUIMessageData_SendUIPtrMessage(void*, int, Object2*);
extern "C" void MenuCursor_ClearConstraints(void*);

void PipboyManager_LowerPipboy(PipboyManager* apThis, int aeReason)
{
    if (apThis->eLoweringReason == 0)
    {
        apThis->eLoweringReason = aeReason;
        MenuCursor_ClearConstraints(DAT_145a67210);
        bool bResult = true;
        if (apThis->eLoweringReason != 2 && !PowerArmor_QActorInPowerArmor(pPlayer))
        {
            bResult = PlayerControls_DoAction(DAT_1459da218, 0x88, 2);
        }
        else
        {
            PipboyManager_ProcessLoweringReason(apThis);
        }
        if (aeReason == 3)
        {
            if (bResult)
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result6 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x28, 0, 0);
                Object2* pParams;
                if (result6 != 0)
                {
                    pParams = WorkbenchMenuBase_InitParams_ctor(result6);
                }
                else
                {
                    pParams = 0;
                }
                InventoryInterface_Handle_op_assign(&pParams->m8, &apThis->hInspectRequestItem);
                unsigned int value13 = apThis->InspectRequestStack;
                pParams->m1c = 1;
                pParams->m18 = value13;
                BSUIMessageData_SendUIPtrMessage(InterfaceStrings_QExamineMenu(), 1, pParams);
            }
            else
            {
                apThis->eLoweringReason = 0;
                PipboyManager_UpdateCursorConstraint(apThis, true);
            }
        }
    }
}
}   // namespace f4m_140c1f810

// @f4 0x140c1f940
// PipboyManager::RaisePipboy   pipboymanager.cpp:735
namespace f4m_140c1f950 {
extern void* DAT_145a5f668;
extern void* pPlayer;
extern void* DAT_145a67210;
extern void* DAT_1459da218;
// Two sets of four integer settings passed to MenuCursor_SetCursorConstraintsRaw.
extern int DAT_143784bb0;
extern int DAT_143784bc8;
extern int DAT_143784be0;
extern int DAT_143784bf8;
extern int DAT_143784b50;
extern int DAT_143784b68;
extern int DAT_143784b80;
extern int DAT_143784b98;

void* InterfaceStrings_QPipboyMenu();
void* Interface3D_Renderer_GetByName(void* owner);
void Interface3D_Renderer_Enable(void* obj, int arg);
bool BSInputDeviceManager_QUsingGamepad(void* obj);
bool PowerArmor_QActorInPowerArmor(void* obj);
void MenuCursor_SetCursorConstraintsRaw(void* obj, int a, int b, int c, int d);
void MenuCursor_ClearConstraints(void* obj);
void PlayerControls_DoAction(void* obj, int id, int arg);

struct Owner140c1f950 {
    char pad0[0x1a8];
    int state;
    char pad1ac[0x1e3 - 0x1ac];
    bool busy;

    void PipboyManager_RaisePipboy();
};

// Finishes a pending state: resets the object from Interface3D_Renderer_GetByName, applies one of two
// setting sets (or the default) to DAT_145a67210, then either clears the state or
// posts message 0x7b.
void Owner140c1f950::PipboyManager_RaisePipboy()
{
    if (state == 0)
        return;
    busy = true;
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj)
        Interface3D_Renderer_Enable(obj, 0);
    if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668)) {
        if (PowerArmor_QActorInPowerArmor(pPlayer))
            MenuCursor_SetCursorConstraintsRaw(DAT_145a67210, DAT_143784bb0, DAT_143784bc8, DAT_143784be0, DAT_143784bf8);
        else
            MenuCursor_SetCursorConstraintsRaw(DAT_145a67210, DAT_143784b50, DAT_143784b68, DAT_143784b80, DAT_143784b98);
    } else {
        MenuCursor_ClearConstraints(DAT_145a67210);
    }
    if (state != 2 && !PowerArmor_QActorInPowerArmor(pPlayer)) {
        PlayerControls_DoAction(DAT_1459da218, 0x7b, 2);
        return;
    }
    state = 0;
    busy = false;
}
}   // namespace f4m_140c1f950

// @f4 0x140c1fa50
// PipboyManager::PlayPipboyCloseAnim   pipboymanager.cpp:504
namespace f4m_140c1fa60 {
extern "C" {
extern const char DAT_142d2b438[];       // "pipboyClosed"
extern unsigned __int64 strpipboyClosed_f;   // the interned "pipboyClosed" handle
extern unsigned DAT_145a69648;           // its one-time-initialization guard
extern unsigned __int64 strForceClose_f;   // "forceClose" handle  // src: PDB 1.10.155
extern unsigned __int64 strPowerArmorClose_f;   // "powerArmorClose" handle  // src: PDB 1.10.155
extern unsigned __int64 pPlayer;   // the player actor
extern unsigned __int64 TaskQueueInterface_pInstance;   // task queue instance

void BSFixedString_ctor(unsigned __int64 self, unsigned __int64 text);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_op_assign(unsigned __int64 dest, unsigned __int64 source); // BSFixedString::operator=  // src: PDB 1.10.155
void atexit_f(unsigned __int64 callback);                     // atexit
void PlayPipboyCloseAnim_2_destroy_strpipboyClosed();                                              // dynamic atexit destructor for "pipboyClosed"  // src: PDB 1.10.155
bool PowerArmor_QActorInPowerArmor(unsigned __int64 player);                       // PowerArmor::QActorInPowerArmor  // src: PDB 1.10.155
bool PipboyManager_QPipboyActive(unsigned __int64 self);                         // PipboyManager::QPipboyActive  // src: PDB 1.10.155
void PipboyManager_OnPipboyCloseAnim(unsigned __int64 self);                         // PipboyManager::OnPipboyCloseAnim  // src: PDB 1.10.155
void TaskQueueInterface_QueueClosePipboy(unsigned __int64 queue);                        // TaskQueueInterface::QueueClosePipboy  // src: PDB 1.10.155
}

// PipboyManager::PlayPipboyCloseAnim  // src: PDB 1.10.155
struct PipboyManager
{
	char pad0[0x1a0];
	unsigned __int64 strCloseAnimEvent;   // 0x1a0
	char pad1[0x1f];
	bool bPipboyClosing;                 // 0x1c7
};

void PipboyManager_PlayPipboyCloseAnim(PipboyManager* self, bool abNoAnim)
{
	if ((DAT_145a69648 & 1) == 0)
	{
		DAT_145a69648 |= 1;
		BSFixedString_ctor((unsigned __int64)&strpipboyClosed_f, (unsigned __int64)DAT_142d2b438);
		atexit_f((unsigned __int64)&PlayPipboyCloseAnim_2_destroy_strpipboyClosed);
	}
	if (!self->bPipboyClosing && PipboyManager_QPipboyActive((unsigned __int64)self))
	{
		self->bPipboyClosing = true;
		if (abNoAnim)
		{
			BSFixedString_op_assign((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&strForceClose_f);
			PipboyManager_OnPipboyCloseAnim((unsigned __int64)self);
		}
		else
		{
			if (PowerArmor_QActorInPowerArmor(pPlayer))
				BSFixedString_op_assign((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&strPowerArmorClose_f);
			else
				BSFixedString_op_assign((unsigned __int64)&self->strCloseAnimEvent, (unsigned __int64)&strpipboyClosed_f);
		}
		TaskQueueInterface_QueueClosePipboy(TaskQueueInterface_pInstance);
	}
}
}   // namespace f4m_140c1fa60

// @f4 0x140c1fb20
// PipboyManager::OnPipboyCloseAnim   pipboymanager.cpp:535
namespace f4m_140c1fb30 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct GlobalAA4388_C1FB30 {
    void** vtbl;
};

struct Sub50_C1FB30 {
    uint64_t pad00;
    uint8_t m08;
};

struct Sub18_C1FB30 {
    uint64_t pad00[0x50 / 8];
    Sub50_C1FB30* m50;
};

struct Global67220E8 {
    uint64_t pad00[3];
    Sub18_C1FB30* m18; // +0x18
    uint64_t pad20[(0x1b0 - 0x20) / 8];
    uint32_t m1b0;     // +0x1b0
};

struct Target0C1FB30 {
    uint64_t pad00[0x40 / 8];
    uint64_t m40[(0x1a0 - 0x40) / 8]; // +0x40
    uint64_t m1a0;      // +0x1a0
    uint64_t pad1a8;
    uint64_t m1b0;      // +0x1b0
    uint32_t m1b8;      // +0x1b8
    uint32_t pad1bc;
    uint64_t pad1c0[2];
    uint8_t m1d0;       // +0x1d0
    uint8_t pad1d1;
    uint16_t pad1d2;
    BSSpinLock lock1d4; // +0x1d4
    uint32_t pad1dc;
    uint8_t pad1e0;
    uint8_t m1e1;       // +0x1e1
    uint8_t m1e2;       // +0x1e2
    uint8_t pad1e3;
    uint8_t m1e4;       // +0x1e4
    uint8_t m1e5;       // +0x1e5
};

extern "C" {
    void* InterfaceStrings_QPipboyMenu();
    bool UI_GetMenuOpen(void* g, void* p);
    void PlayerCharacter_ShowPipboyLight(GlobalAA4388_C1FB30* g, uint8_t b, uint32_t u);
    void MenuCursor_ClearConstraints(void* p);
    void Inventory3DManager_End3D(void* p);
    void IAnimationGraphManagerHolder_SetGraphVariable(void* p1, void* p2, float f);
    void ImageSpaceModifierInstanceForm_Stop(void* p);
    void BSGraphics_RenderTargetManager_SetEnableDynamicResolution(void* p, uint8_t b);
    uint32_t PlayerCharacter_GetDifficultyLevel(GlobalAA4388_C1FB30* g);
    void PipboyManager_OnPipboyClosed(Target0C1FB30* self);
    extern void* DAT_1458d0898;
    extern GlobalAA4388_C1FB30* pPlayer;
    extern void* DAT_145a67210;
    extern uint8_t strPipboyInputMagnitude_f[];
    extern uint8_t strPipboyIMod_f[];
    extern uint8_t BSGraphics_gRenderTargetManager[];
    extern uint8_t ImageSpaceEffectFullScreenBlur_bDisable;
    extern uint8_t ImageSpaceEffectRadialBlur_bDisable;
    extern uint8_t ImageSpaceEffectGetHit_bDisable;
    extern uint32_t ImageSpaceEffectTemporalAA_MaskS;
    extern Global67220E8* ImageSpaceManager_pInstance;
    extern uint8_t DAT_143782610;
    extern uint32_t BSUntypedPointerHandle_hNull;
    extern uint64_t DAT_145b5b6d8;
    extern uint64_t DAT_145a69550;
    extern float DAT_142d2b484;
    extern float DAT_143789d08;
    extern uint64_t strForceClose_f;
    extern uint64_t strPowerArmorClose_f;
}

void match_140c1fb30(Target0C1FB30* self) {
    void* g = DAT_1458d0898;
    if (UI_GetMenuOpen(g, InterfaceStrings_QPipboyMenu())) {
        self->m1e2 = 1;
    }
    uint8_t flag;
    {
        LockGuard guard(&self->lock1d4);
        flag = self->m1d0;
    }
    if (flag) {
        if (self->m1e5) {
            PlayerCharacter_ShowPipboyLight(pPlayer, 1, 0);
            self->m1e5 = 0;
        }
        MenuCursor_ClearConstraints(DAT_145a67210);
        Inventory3DManager_End3D(self->m40);
        IAnimationGraphManagerHolder_SetGraphVariable((char*)pPlayer + 0x48, strPipboyInputMagnitude_f, 0.0f);
        ImageSpaceModifierInstanceForm_Stop(strPipboyIMod_f);
        ImageSpaceEffectFullScreenBlur_bDisable = 0;
        ImageSpaceEffectRadialBlur_bDisable = 0;
        ImageSpaceEffectGetHit_bDisable = 0;
        ImageSpaceEffectTemporalAA_MaskS = 0;
        BSGraphics_RenderTargetManager_SetEnableDynamicResolution(BSGraphics_gRenderTargetManager, 1);
        ImageSpaceManager_pInstance->m1b0--;
        ImageSpaceManager_pInstance->m18->m50->m08 = self->m1e4;
        self->m1e4 = 0;
    }
    typedef bool (*VFn7F0)(GlobalAA4388_C1FB30*);
    if (!((VFn7F0)pPlayer->vtbl[0x7f0 / 8])(pPlayer) &&
        DAT_143782610 != 0 &&
        self->m1b8 == BSUntypedPointerHandle_hNull) {
        uint64_t diff = DAT_145b5b6d8 - DAT_145a69550;
        if ((float)diff * DAT_142d2b484 > DAT_143789d08 && PlayerCharacter_GetDifficultyLevel(pPlayer) != 6) {
            self->m1e1 = 1;
        }
    }
    if (self->m1a0 == strForceClose_f) {
        self->m1e1 = 0;
        self->m1b0 = 0;
        self->m1b8 = BSUntypedPointerHandle_hNull;
        PipboyManager_OnPipboyClosed(self);
    } else if (self->m1a0 == strPowerArmorClose_f) {
        PipboyManager_OnPipboyClosed(self);
    }
}
}   // namespace f4m_140c1fb30

// @f4 0x140c1fec0
// PipboyManager::OnPipboyCloseAnimFailed   pipboymanager.cpp:595
namespace f4m_140c1fed0 {
struct Object;

struct Object
{
    uint8_t pad0[0x180];
    void* m180; // +0x180
    void* m188; // +0x188
    unsigned char m190; // +0x190
    uint8_t pad191[0x7];
    unsigned char m198; // +0x198
    uint8_t pad199[0x7];
    unsigned char m1a0; // +0x1a0
    uint8_t pad1a1[0x25];
    uint8_t m1c6;
    uint8_t m1c6_hi; // +0x1c6
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void PipboyManager_OnPipboyCloseAnimFailed(Object* apArg1)
{
    apArg1->m180 = 0;
    apArg1->m188 = 0;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m190, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m198, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m1a0, DAT_1458d4170);
    apArg1->m1c6 = 0x0; apArg1->m1c6_hi = 0x0;
}
}   // namespace f4m_140c1fed0

// @f4 0x140c1ffc0
// PipboyManager::QPipboyActive   pipboymanager.cpp:607
namespace f4m_140c1ffd0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140c1ffd0 {
    uint8_t unk00[0x1d0];
    bool flag1d0;
    uint8_t unk1d1[3];
    BSSpinLock lock;
};

bool PipboyManager_QPipboyActive(Obj_140c1ffd0* self) {
    LockGuard guard(&self->lock);
    return self->flag1d0;
}
}   // namespace f4m_140c1ffd0

// @f4 0x140c20030
// PipboyManager::PlayItemAnimOnClose   pipboymanager.cpp:677
namespace f4m_140c20040 {
uint8_t AIProcess_FindSpecialIdletoPlay(char*, char*, uint32_t, char*, uint64_t);
void BGSObjectInstance_ctor(void*, char*, uint32_t);
void ActorEquipManager_EquipObject(char*, char*, void*, uint32_t, uint32_t, uint64_t, uint8_t, uint8_t, uint8_t, uint8_t, uint8_t);
extern char* DAT_1459d75c8;
extern char* DAT_1459dcbb0;
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_PlayItemAnimOnClose(char* arg0)
{
    struct Local60 {
        uint64_t f0;
        char* f8;
    };
    Local60 out1;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1B0));
    if (value1 != 0) {
        char* value2 = pPlayer;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
        uint8_t result4 = AIProcess_FindSpecialIdletoPlay(value3, value2, 0x2B, value1, 0x0);
        if (result4 == 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x1B0));
            char* value6 = DAT_1459dcbb0;
            if (value5 != value6) {
                BGSObjectInstance_ctor(&out1, value5, 0);
                char* value8 = pPlayer;
                char* value9 = DAT_1459d75c8;
                ActorEquipManager_EquipObject(value9, value8, &out1, 0, 0x1, 0x0, 0x0, 0x1, 0x1, 0x0, 0x0);
                char* value11 = out1.f8;
                if (value11 != 0) {
                    long value12 = _InterlockedDecrement(reinterpret_cast<long*>((value11 + 0x8)));
                    if (value12 == 0) {
                        char* value13 = *reinterpret_cast<char**>(value11);
                        (*reinterpret_cast<void (***)(char*, uint32_t)>(value11))[0](value11, 1);
                    }
                }
            }
            *reinterpret_cast<char**>((arg0 + 0x1B0)) = 0;
        }
    }
}
}   // namespace f4m_140c20040

// @f4 0x140c20110
// PipboyManager::Get3DRendererName   pipboymanager.cpp:218
namespace f4m_140c20120 {
void InterfaceStrings_QPipboyMenu();

void PipboyManager_Get3DRendererName(void)
{
    InterfaceStrings_QPipboyMenu();
    return;
}
}   // namespace f4m_140c20120

// @f4 0x140c20120
// PipboyManager::ShouldHandleEvent   pipboymanager.cpp:1043
namespace f4m_140c20130 {
// The sub-object's vtable: slot 1 reports readiness.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                       // +0x00
    bool (*slot1)(void* self);           // +0x08
};

// The sub-object at +0x38.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVTable;   // +0x00
};

// The pipboy manager object.  src: RTTI (PipboyManager)
struct PipboyManager {
    uint8_t m_pad00[0x38];
    SubObject m_kSub38;      // +0x38
    uint8_t m_pad40[0x17c];
    uint8_t m_ucField1bc;    // +0x1bc
};

// Tells whether the manager is ready or flagged.  src: RTTI (PipboyManager,
// virtual function slot 1)
//
// Keeping the readiness result in a local bool makes cl branch to the shared
// `mov al, 1` tail and compare the flag byte against al (known zero) with
// `cmp byte [rbx+0x1bc], al`.
bool PipboyManager_ShouldHandleEvent(PipboyManager* self)
{
    SubObject* pSub = &self->m_kSub38;
    bool bReady = pSub->m_pVTable->slot1(pSub);

    if (!bReady && self->m_ucField1bc == 0)
        return false;

    return true;
}
}   // namespace f4m_140c20130

// @f4 0x140c20160
// PipboyManager::HandleEvent   pipboymanager.cpp:1053
namespace f4m_140c20170 {
class Object_140c20170 {
public:
    virtual ~Object_140c20170();
    uint8_t pad08[0x1c];
    mutable int32_t handled;
    uint8_t pad28[0x8];
    int32_t idCode;
    uint8_t pad34[0x4];
};

// src: RTTI
class ThumbstickEvent : public Object_140c20170 {
public:
    float fXValue;
    float fYValue;
    int32_t ePrevDir;
    int32_t eCurrDir;
};

class EventSink_140c20170 {
public:
    virtual ~EventSink_140c20170();
};

class Object2_140c20170 {
public:
    virtual ~Object2_140c20170();
    virtual bool unk00(const Object_140c20170* apEvent);
    virtual void unk08(const void* apEvent);
    virtual void unk10(const void* apEvent);
    // src: PC_PDB_2019 0x14128b8b0
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool bInputEventHandlingEnabled;
};

class Object3_140c20170 : public Object2_140c20170 {
public:
    uint8_t pad10[0x130];
};

struct Point2_140c20170 {
    float x;
    float y;
    Point2_140c20170(float afX, float afY) : x(afX), y(afY) {}
    Point2_140c20170& operator=(const Point2_140c20170& aRhs)
    {
        x = aRhs.x;
        y = aRhs.y;
        return *this;
    }
};

// src: PC_PDB_2019 0x140c21580
class PipboyManager : public EventSink_140c20170, public Object2_140c20170 {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad18[0x14];
    Point2_140c20170 NewInput;
    uint8_t pad34[0xc];
    Object3_140c20170 _3DModelManager;
    uint8_t pad180[0x45];
    bool bPipboyExamineDirtyFlag;

protected:
    void SmoothInput();  // src: PC_PDB_2019 0x140c21580
    void SetInputGraphVariables();  // src: PC_PDB_2019 0x140c20fb0
};

// src: PC_PDB_2019 0x140c20170
void PipboyManager::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (_3DModelManager.unk00(apEvent)) {
        _3DModelManager.HandleEvent(apEvent);
        return;
    }
    if (apEvent->idCode == 12) {
        NewInput = Point2_140c20170(apEvent->fXValue, apEvent->fYValue);
        SmoothInput();
        SetInputGraphVariables();
        bPipboyExamineDirtyFlag = true;
        apEvent->handled = 2;
    }
}
}   // namespace f4m_140c20170

// @f4 0x140c203a0
// PipboyManager::HandleEvent   pipboymanager.cpp:1076
namespace f4m_140c203b0 {
typedef uint64_t (*MemberCallback140c203b0_1d)(uint64_t);
typedef uint64_t (*MemberCallback140c203b0_3e)(uint64_t, uint64_t);

uint64_t PipboyManager_HandleEvent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t callResult291 = (*reinterpret_cast<const MemberCallback140c203b0_1d*>(value151 + 0x8))((arg1 + 0x38));
    if (!(static_cast<uint8_t>(callResult291) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
        return (*reinterpret_cast<const MemberCallback140c203b0_3e*>(value361 + 0x40))(arg1 + 0x38, arg2);
    } else {
        const uint8_t value661 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1bc);
        if (!(value661 == 0)) {
            *reinterpret_cast<uint32_t*>(arg2 + 0x24) = 2;
        }
        return callResult291;
    }
}
}   // namespace f4m_140c203b0

// @f4 0x140c205d0
// PipboyManager::EnableRenderer   pipboymanager.cpp:880
namespace f4m_140c205e0 {
void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void* InterfaceStrings_QPipboyMenu();

void PipboyManager_EnableRenderer(void*, uint8_t value2)
{
    void* result = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (result != 0) {
        if (value2 != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace f4m_140c205e0

// @f4 0x140c20620
// PipboyManager::GetRendererEnabled   pipboymanager.cpp:896
namespace f4m_140c20630 {
uint64_t InterfaceStrings_QPipboyMenu();
uint64_t Interface3D_Renderer_GetByName(uint64_t);

uint64_t PipboyManager_GetRendererEnabled()
{
    const uint64_t callResult1 = InterfaceStrings_QPipboyMenu();
    const uint64_t callResult2 = Interface3D_Renderer_GetByName(callResult1);
    if (!(callResult2 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x4c);
        return static_cast<uint64_t>(static_cast<uint32_t>(value3));
    }
    return callResult2;
}
}   // namespace f4m_140c20630

// @f4 0x140c20650
// PipboyManager::Revert   pipboymanager.cpp:859
namespace f4m_140c20660 {
// addr: 0x140c20660
// src: public symbol PC_PDB_2019 0x140c20660
// PipboyManager::Revert(BGSLoadGameBuffer*)

struct NiPoint2_140c20660
{
    float x;
    float y;

    NiPoint2_140c20660& operator=(const NiPoint2_140c20660& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};

extern NiPoint2_140c20660 BSTPoint2_ZERO;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t InventoryInterface_Handle_INVALID_HANDLE;

struct BGSLoadGameBuffer_140c20660;

// BSTValueEventSource<IsPipboyActiveEvent>::SetValueIfDifferent, InventoryInterface::Handle::operator=
extern bool BSTValueEventSource_SetValueIfDifferent(void* self, const bool& value);
extern void* InventoryInterface_Handle_op_assign(void* self, const uint32_t& value);
class IsPipboyActiveEvent_140c20660;

template <class T>
class BSTValueEventSource_140c20660
{
public:
    bool SetValueIfDifferent(const bool& value)
    {
        return BSTValueEventSource_SetValueIfDifferent(this, value);
    }
    uint8_t pad00[0x18];
};

class InventoryInterface_140c20660
{
public:
    class Handle_140c20660
    {
    public:
        Handle_140c20660& operator=(const uint32_t& value)
        {
            return *static_cast<Handle_140c20660*>(InventoryInterface_Handle_op_assign(this, value));
        }
        uint32_t value;
    };
};

class PipboyManager_140c20660
{
public:
    void PipboyManager_Revert(BGSLoadGameBuffer_140c20660* buffer);

    uint8_t pad00[0x24];
    NiPoint2_140c20660 inputVector;
    NiPoint2_140c20660 newInput;
    uint8_t pad34[0x180 - 0x34];
    uint64_t field180;
    uint64_t field188;
    uint8_t pad190[0x1a8 - 0x190];
    uint32_t field1a8;
    uint8_t pad1ac[4];
    uint64_t field1b0;
    uint32_t field1b8;
    InventoryInterface_140c20660::Handle_140c20660 inspectHandle;
    uint32_t field1c0;
    uint32_t field1c4;
    BSTValueEventSource_140c20660<IsPipboyActiveEvent_140c20660> pipboyActive;
    uint16_t field1e0;
};

void PipboyManager_140c20660::PipboyManager_Revert(BGSLoadGameBuffer_140c20660* __formal)
{
    inputVector = BSTPoint2_ZERO;
    newInput = BSTPoint2_ZERO;
    field180 = 0;
    field188 = 0;
    field1a8 = 0;
    field1c4 = 0;
    bool active = false;
    pipboyActive.SetValueIfDifferent(active);
    field1e0 = 0;
    field1b0 = 0;
    field1b8 = BSUntypedPointerHandle_hNull;
    inspectHandle = InventoryInterface_Handle_INVALID_HANDLE;
    field1c0 = 0;
}
}   // namespace f4m_140c20660

// @f4 0x140c20710
// PipboyManager::TriggerScreenEffect   pipboymanager.cpp:904
namespace f4m_140c20720 {
struct PipBoyScreen;

int BSRandom_Int(int arg0, int arg1);
void PipboyManager_TriggerLargeBurst(PipBoyScreen* screen);
void PipboyManager_TriggerSmallBurst(PipBoyScreen* screen);
void PipboyManager_TriggerShudder(PipBoyScreen* screen);
void PipboyManager_TriggerVHold(PipBoyScreen* screen);
void UIUtils_PlayPipboySound(const char* name);
extern int DAT_143730fb8;
extern int DAT_143730fd0;

void PipboyManager_TriggerScreenEffect(PipBoyScreen* screen, int mode)
{
    int value = BSRandom_Int(0, 100);
    switch (mode) {
    case 0:
        PipboyManager_TriggerVHold(screen);
        break;
    case 1:
        if (value < DAT_143730fb8) {
            PipboyManager_TriggerShudder(screen);
        } else {
            PipboyManager_TriggerSmallBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 2:
        if (value < DAT_143730fd0) {
            PipboyManager_TriggerVHold(screen);
        } else {
            PipboyManager_TriggerLargeBurst(screen);
        }
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case 3:
        if (value < DAT_143730fb8) {
            PipboyManager_TriggerShudder(screen);
        }
        break;
    case 4:
        PipboyManager_TriggerVHold(screen);
        UIUtils_PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    }
}
}   // namespace f4m_140c20720

// @f4 0x140c20830
// PipboyManager::TriggerLargeBurst   pipboymanager.cpp:940
namespace f4m_140c20840 {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);

extern "C" float DAT_1437848f8;
extern "C" float DAT_143784910;

extern "C" void PipboyManager_TriggerLargeBurst()
{
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj != nullptr) {
        float one = DAT_1437848f8;
        float four = DAT_143784910;
        void* result = Interface3D_Renderer_Offscreen_QPipboyEffectControl(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace f4m_140c20840

// @f4 0x140c20890
// PipboyManager::TriggerSmallBurst   pipboymanager.cpp:945
namespace f4m_140c208a0 {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);

extern "C" float DAT_143784928;
extern "C" float DAT_143784940;

extern "C" void PipboyManager_TriggerSmallBurst()
{
    void* obj = Interface3D_Renderer_GetByName(InterfaceStrings_QPipboyMenu());
    if (obj != nullptr) {
        float one = DAT_143784928;
        float four = DAT_143784940;
        void* result = Interface3D_Renderer_Offscreen_QPipboyEffectControl(obj);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x44) = one;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(result) + 0x48) = four;
    }
}
}   // namespace f4m_140c208a0

// @f4 0x140c208f0
// PipboyManager::TriggerShudder   pipboymanager.cpp:950
namespace f4m_140c20900 {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);
extern "C" float DAT_143784a60;
extern "C" float DAT_143784a78;

struct Cls_140c20900 {
    uint8_t unk00[0x4c];
    uint32_t u4c;
    uint8_t unk50[0xc];
    float f5c;
    float f60;
};

extern "C" void PipboyManager_TriggerShudder()
{
    void* a = InterfaceStrings_QPipboyMenu();
    void* b = Interface3D_Renderer_GetByName(a);
    if (b != nullptr) {
        float f6 = DAT_143784a60;
        float f7 = DAT_143784a78;
        Cls_140c20900* c = static_cast<Cls_140c20900*>(Interface3D_Renderer_Offscreen_QPipboyEffectControl(b));
        c->f5c = f6;
        c->f60 = f7;
        c->u4c = 0;
    }
}
}   // namespace f4m_140c20900

// @f4 0x140c20950
// PipboyManager::TriggerVHold   pipboymanager.cpp:955
namespace f4m_140c20960 {
extern "C" void* InterfaceStrings_QPipboyMenu();
extern "C" void* Interface3D_Renderer_GetByName(void* self);
extern "C" void* Interface3D_Renderer_Offscreen_QPipboyEffectControl(void* self);
extern "C" float DAT_143784aa8;
extern "C" float DAT_143784a90;

extern "C" void PipboyManager_TriggerVHold()
{
    void* a = InterfaceStrings_QPipboyMenu();
    void* b = Interface3D_Renderer_GetByName(a);
    if (b != nullptr) {
        float f6 = DAT_143784aa8;
        float f7 = DAT_143784a90;
        void* c = Interface3D_Renderer_Offscreen_QPipboyEffectControl(b);
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x58) = f6;
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(c) + 0x64) = f7;
    }
}
}   // namespace f4m_140c20960

// @f4 0x140c209b0
// PipboyManager::TriggerVScan   pipboymanager.cpp:960
namespace f4m_140c209c0 {
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
char* Interface3D_Renderer_Offscreen_QPipboyEffectControl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_TriggerVScan()
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        char* result3 = Interface3D_Renderer_Offscreen_QPipboyEffectControl(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x50)) = 0;
    }
}
}   // namespace f4m_140c209c0

// @f4 0x140c209e0
// PipboyManager::TriggerFlicker   pipboymanager.cpp:965
namespace f4m_140c209f0 {
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
char* Interface3D_Renderer_Offscreen_QPipboyEffectControl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_TriggerFlicker()
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        char* result3 = Interface3D_Renderer_Offscreen_QPipboyEffectControl(result2);
        *reinterpret_cast<uint32_t*>((result3 + 0x54)) = 0;
    }
}
}   // namespace f4m_140c209f0

// @f4 0x140c211e0
// PipboyManager::GetLoadMenuImmediate   pipboymanager.cpp:331
namespace f4m_140c211f0 {
char* InterfaceStrings_QPipboyMenu();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PipboyManager_GetLoadMenuImmediate(char* arg0, char* arg1)
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* value2 = *reinterpret_cast<char**>(result1);
    char* value3 = *reinterpret_cast<char**>(arg1);
    bool value4 = value3 == value2;
    return value4;
}
}   // namespace f4m_140c211f0

// @f4 0x140c21210
// PipboyManager::GetAnimationsAllowed   pipboymanager.cpp:338
namespace f4m_140c21220 {
extern void* pPlayer;

uint8_t PowerArmor_QActorInPowerArmor(void*);

bool PipboyManager_GetAnimationsAllowed()
{
    return PowerArmor_QActorInPowerArmor(pPlayer) == 0;
}
}   // namespace f4m_140c21220

// @f4 0x140c21230
// PipboyManager::EnablePipboyShader   pipboymanager.cpp:1120
namespace f4m_140c21240 {
struct NiAVObject { // src: PDB 1.10.155
    void* vtable; // +0x00
    char pad08[0x100]; // +0x08 to +0x108
    unsigned __int64 Flags; // +0x108

    bool IsFadeCandidate() const {
        unsigned __int64 flags = Flags;
        return ((flags >> 14) & 1) != 0;
    }
};

struct NiPointerNode { // src: PDB 1.10.155
    NiAVObject* m_pObject; // +0x00
};

struct PlayerCharacter { // src: PDB 1.10.155
    void* vtable; // +0x00
};

struct PowerArmorGeometry { // src: PDB 1.10.155
    char pad0[1];
};

struct EffectControl { // src: PDB 1.10.155
    char pad0[0x40];
    bool bDoScanlines; // +0x40
};

struct Renderer { // src: PDB 1.10.155
    char pad0[0x4E];
    bool bHideScreenWhenDisabled; // +0x4E
    char pad4F[5];
    bool bUseFullPremultAlpha; // +0x54
    char pad55[0x1A3];
    float fMenuDiffuseIntensityPA; // +0x1F8
    float fMenuEmitIntensityPA; // +0x1FC
    float fMenuDiffuseIntensityWA; // +0x200
    float fMenuEmitIntensityWA; // +0x204
};

struct Inventory3DManager { // src: PDB 1.10.155
    char pad0[0xC0];
    BSFixedString str3DRendererName; // +0xC0 (absolute 0x100)
};

class PipboyManager { // src: PC_PDB_2019 0x140c21240
    char pad0[0x40];
    Inventory3DManager _3DModelManager; // +0x40
protected:
    void EnablePipboyShader(); // src: PC_PDB_2019 0x140c21240
};

extern "C" {
extern float DAT_143784898;
extern float DAT_1437848b0;
extern float DAT_1437848c8;
extern float DAT_1437848e0;
extern float DAT_146721be0;
extern PowerArmorGeometry* DAT_145a601b0; // PowerArmorGeometry singleton instance
extern BSFixedString standardScreenGeomName_f; // standardScreenGeomName
extern PlayerCharacter* pPlayer; // player reference handle

bool PowerArmor_QActorInPowerArmor(PlayerCharacter* player); // PowerArmor::QActorInPowerArmor
Renderer* Interface3D_Renderer_Create(const BSFixedString* name, int uidp, double depth, bool enabled); // Renderer::Create
void Interface3D_Renderer_Enable(Renderer* renderer, bool enable); // Renderer::Enable
Renderer* Interface3D_Renderer_GetByName(const BSFixedString* name); // Renderer::GetByName
void Interface3D_Renderer_MainScreen_SetBackgroundMode(Renderer* renderer, int mode); // Renderer::MainScreen_SetBackgroundMode
void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetScreenAttached3D
void Interface3D_Renderer_MainScreen_SetWorldAttached3D(Renderer* renderer, NiAVObject* node); // Renderer::MainScreen_SetWorldAttached3D
void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Renderer* renderer, int mode); // Renderer::Offscreen_SetRenderTargetSize
void Interface3D_Renderer_Offscreen_SetDisplayMode(Renderer* renderer, int mode, const BSFixedString* name, void* unused); // Renderer::Offscreen_SetDisplayMode
void Interface3D_Renderer_Offscreen_SetPostEffect(Renderer* renderer, int effect); // Renderer::Offscreen_SetPostEffect
EffectControl* Interface3D_Renderer_Offscreen_QPipboyEffectControl(Renderer* renderer); // Renderer::Offscreen_QPipboyEffectControl
void PipboyManager_RefreshPipboyRenderSurface(PipboyManager* self); // PipboyManager::RefreshPipboyRenderSurface
void PowerArmorGeometry_ShowPipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::ShowPipboyPAGeometry
void PowerArmorGeometry_HidePipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::HidePipboyPAGeometry
NiPointerNode* PowerArmorGeometry_GetPipboyPAGeometry(PowerArmorGeometry* geometry); // PowerArmorGeometry::GetPipboyPAGeometry
void BSFixedString_op_assign(BSFixedString* destination, const BSFixedString* source); // BSFixedString::operator=
const BSFixedString* BSFixedString_QString(const BSFixedString* source); // BSFixedString::QString
const BSFixedString* InterfaceStrings_QPipboyMenu(); // InterfaceStrings::QPipboyMenu
}

void PipboyManager::EnablePipboyShader() // src: PC_PDB_2019 0x140c21240
{
    bool inPowerArmor = PowerArmor_QActorInPowerArmor(pPlayer);
    const BSFixedString* menuName = InterfaceStrings_QPipboyMenu();
    Renderer* renderer = Interface3D_Renderer_GetByName(menuName);
    if (renderer == nullptr) {
        menuName = InterfaceStrings_QPipboyMenu();
        renderer = Interface3D_Renderer_Create(menuName, 6, 0.0, false);
    }
    BSFixedString_op_assign(&this->_3DModelManager.str3DRendererName, InterfaceStrings_QPipboyMenu());
    Interface3D_Renderer_Enable(renderer, false);
    Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, 0);
    if (inPowerArmor) {
        PowerArmorGeometry* geometry = DAT_145a601b0;
        if (geometry != nullptr) {
            PowerArmorGeometry_ShowPipboyPAGeometry(geometry);
            geometry = DAT_145a601b0;
        }
        NiPointerNode* geometryHandle = PowerArmorGeometry_GetPipboyPAGeometry(geometry);
        if (geometryHandle->m_pObject != nullptr) {
            NiAVObject* node = PowerArmorGeometry_GetPipboyPAGeometry(DAT_145a601b0)->m_pObject;
            NiAVObject* attached;
            if (node->IsFadeCandidate()) {
                attached = ((NiAVObject* (__fastcall*)(NiAVObject*))((void**)node->vtable)[0x30 / 8])(node); // IsFadeNode // src: PDB 1.10.155
            } else {
                attached = nullptr;
            }
            Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, attached);
        }
        renderer->bUseFullPremultAlpha = true;
        Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, 2, BSFixedString_QString(&standardScreenGeomName_f), nullptr);
    } else {
        PipboyManager_RefreshPipboyRenderSurface(this);
        PlayerCharacter* player = pPlayer;
        NiAVObject* player3D = ((NiAVObject* (__fastcall*)(PlayerCharacter*))((void**)player->vtable)[0x460 / 8])(player); // Get3D // src: PDB 1.10.155
        Interface3D_Renderer_MainScreen_SetWorldAttached3D(renderer, player3D);
        PowerArmorGeometry* geometry = DAT_145a601b0;
        if (geometry != nullptr) {
            PowerArmorGeometry_HidePipboyPAGeometry(geometry);
        }
    }
    EffectControl* effect = Interface3D_Renderer_Offscreen_QPipboyEffectControl(renderer);
    effect->bDoScanlines = !inPowerArmor;
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, 0);
    Interface3D_Renderer_Offscreen_SetPostEffect(renderer, 1);
    renderer->bHideScreenWhenDisabled = inPowerArmor;
    Interface3D_Renderer_Enable(renderer, false);
    if (inPowerArmor) {
        float emitIntensity = DAT_1437848e0;
        renderer->fMenuDiffuseIntensityPA = DAT_1437848b0;
        renderer->fMenuEmitIntensityPA = emitIntensity;
        DAT_146721be0 = DAT_1437848e0;
    } else {
        float emitIntensity = DAT_1437848c8;
        renderer->fMenuDiffuseIntensityWA = DAT_143784898;
        renderer->fMenuEmitIntensityWA = emitIntensity;
    }
}
}   // namespace f4m_140c21240

// @f4 0x140c21410
// PipboyManager::DisablePipboyShader   pipboymanager.cpp:1166
namespace f4m_140c21420 {
char* InterfaceStrings_QPipboyMenu();
char* Interface3D_Renderer_GetByName(char*);
void Interface3D_Renderer_Disable(char*);
void Interface3D_Renderer_Release(char*);
void BSFixedString_ctor(char*, char*);
void atexit_f(char*);
void BSFixedString_op_assign(char*, char*);
void PowerArmorGeometry_HidePipboyPAGeometry(char*);
extern char QEmptyString_2_destroy_empty_2[];
extern char DAT_142c4bb83[];
extern char DAT_1458d4170[];
extern char* DAT_145a601b0;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyManager_DisablePipboyShader(char* arg0)
{
    char* result1 = InterfaceStrings_QPipboyMenu();
    char* result2 = Interface3D_Renderer_GetByName(result1);
    if (result2 != 0) {
        Interface3D_Renderer_Disable(result2);
        Interface3D_Renderer_Release(result2);
    }
    uint32_t value6 = DAT_1458d4178;
    if ((value6 & 1) == 0) {
        uint32_t value7 = value6 | 1;
        DAT_1458d4178 = value7;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    BSFixedString_op_assign((arg0 + 0x100), DAT_1458d4170);
    char* value12 = DAT_145a601b0;
    if (value12 != 0) {
        PowerArmorGeometry_HidePipboyPAGeometry(value12);
    }
}
}   // namespace f4m_140c21420

// @f4 0x140c214b0
// PipboyManager::ProcessLoweringReason   pipboymanager.cpp:757
namespace f4m_140c214c0 {
extern void* pPlayer;
extern void* DAT_1458d0ac8;

bool PowerArmor_QActorInPowerArmor(void* value);
void* InterfaceStrings_QPipboyMenu();
void* Interface3D_Renderer_GetByName(void* value);
void Interface3D_Renderer_Disable(void* value);
void* InterfaceStrings_QBookMenu();
void nsLevelUpMenu_ShowMenu(bool flag);
void UIMessageQueue_AddMessage(void* manager, void* data, int count);

struct State_140c214c0
{
    uint8_t unk00[0x1a8]; 
    uint32_t state;       
};

void PipboyManager_ProcessLoweringReason(State_140c214c0* obj)
{
    if ((obj->state != 2 && !PowerArmor_QActorInPowerArmor(pPlayer)) || PowerArmor_QActorInPowerArmor(pPlayer))
    {
        void* created = InterfaceStrings_QPipboyMenu();
        void* entry = Interface3D_Renderer_GetByName(created);
        if (entry)
            Interface3D_Renderer_Disable(entry);
    }

    switch (obj->state)
    {
    case 1:
    {
        void* manager = DAT_1458d0ac8;
        void* data = InterfaceStrings_QBookMenu();
        UIMessageQueue_AddMessage(manager, data, 1);
        break;
    }
    case 2:
        nsLevelUpMenu_ShowMenu(true);
        break;
    default:
        break;
    }
}
}   // namespace f4m_140c214c0

// @f4 0x140c21620
// PipboyManager::UpdateCursorConstraint   pipboymanager.cpp:1235
namespace f4m_140c21630 {
extern unsigned __int64 DAT_145a5f668;
extern unsigned __int64 pPlayer;
extern unsigned __int64 DAT_145a67210;
extern unsigned int DAT_143784bf8;
extern unsigned int DAT_143784be0;
extern unsigned int DAT_143784bc8;
extern unsigned int DAT_143784bb0;
extern unsigned int DAT_143784b98;
extern unsigned int DAT_143784b80;
extern unsigned int DAT_143784b68;
extern unsigned int DAT_143784b50;
unsigned char BSInputDeviceManager_QUsingGamepad(unsigned __int64);
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);
void MenuCursor_SetCursorConstraintsRaw(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
void MenuCursor_ClearConstraints(unsigned __int64);

void PipboyManager_UpdateCursorConstraint(void*, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	unsigned char r0 = BSInputDeviceManager_QUsingGamepad(DAT_145a5f668);
	if ((unsigned char)r0)
	{
	unsigned __int64 v0 = r0;
	unsigned char r1 = PowerArmor_QActorInPowerArmor(pPlayer);
	unsigned __int64 v1 = DAT_145a67210;
	if ((unsigned char)r1)
	{
	unsigned int v2 = DAT_143784bf8;
	MenuCursor_SetCursorConstraintsRaw(v1, DAT_143784bb0, DAT_143784bc8, DAT_143784be0, DAT_143784bf8);
	return;
	}
	unsigned int v3 = DAT_143784b98;
	MenuCursor_SetCursorConstraintsRaw(v1, DAT_143784b50, DAT_143784b68, DAT_143784b80, DAT_143784b98);
	return;
	}
	}
	MenuCursor_ClearConstraints(DAT_145a67210);
}
}   // namespace f4m_140c21630

// @f4 0x140c216c0
// PipboyManager::ShouldAnimateLowering   pipboymanager.cpp:1251
namespace f4m_140c216d0 {
struct Object;

struct Object
{
	char pad00[0x1a8];
	unsigned int u1a8;
};

extern unsigned __int64 pPlayer;
unsigned char PowerArmor_QActorInPowerArmor(unsigned __int64);

unsigned char PipboyManager_ShouldAnimateLowering(Object* apThis)
{
	if (apThis->u1a8 != 2)
	{
	unsigned char r0 = PowerArmor_QActorInPowerArmor(pPlayer);
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140c216d0

// @f4 0x140c21700
// PipboyManager::StartAnimationGraphListening   pipboymanager.cpp:832
namespace f4m_140c21710 {
// addr: 0x140c21710
// src: twin of the stop listening routine; PC_PDB_2019 0x140c21710 (PipboyManager::StartAnimationGraphListening)

class PipboyManager_140c21710;

struct ListeningFunctor_140c21710
{
    PipboyManager_140c21710* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager_140c21710
{
    virtual void DeleteThis(int flags);
    void BSAnimationGraphManager_ForEachAnimationGraph(ListeningFunctor_140c21710& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_140c21710
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_140c21710*& aspOut);
};

struct TESObjectREFR_140c21710
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter_140c21710 : public TESObjectREFR_140c21710, public IAnimationGraphManagerHolder_140c21710
{
};

extern PlayerCharacter_140c21710* pPlayer;

inline void Listen_140c21710(PipboyManager_140c21710* apManager, bool abListen, PlayerCharacter_140c21710* apPlayer, BSAnimationGraphManager_140c21710*& spmanager)
{
    ListeningFunctor_140c21710 hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->BSAnimationGraphManager_ForEachAnimationGraph(hookupFunctor);
}

class PipboyManager_140c21710
{
public:
    void PipboyManager_StartAnimationGraphListening();
};

void PipboyManager_140c21710::PipboyManager_StartAnimationGraphListening()
{
    BSAnimationGraphManager_140c21710* spmanager = 0;
    Listen_140c21710(this, true, pPlayer, spmanager);
    if (BSAnimationGraphManager_140c21710* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace f4m_140c21710

// @f4 0x140c21770
// PipboyManager::StopAnimationGraphListening   pipboymanager.cpp:842
namespace f4m_140c21780 {
// addr: 0x140c21780
// src: reasoned; PC_PDB_2019 0x140c21780 (PipboyManager::StopAnimationGraphListening)

class PipboyManager_140c21780;

struct ListeningFunctor_140c21780
{
    PipboyManager_140c21780* pManager;
    bool bListen;
    bool bFlag;
};

struct BSAnimationGraphManager_140c21780
{
    virtual void DeleteThis(int flags);
    void BSAnimationGraphManager_ForEachAnimationGraph(ListeningFunctor_140c21780& arFunctor);

    volatile long refCount;
};

class IAnimationGraphManagerHolder_140c21780
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager_140c21780*& aspOut);
};

struct TESObjectREFR_140c21780
{
    virtual void R00();
    char pad08[0x40];
};

struct PlayerCharacter_140c21780 : public TESObjectREFR_140c21780, public IAnimationGraphManagerHolder_140c21780
{
};

extern PlayerCharacter_140c21780* pPlayer;

inline void Listen_140c21780(PipboyManager_140c21780* apManager, bool abListen, PlayerCharacter_140c21780* apPlayer, BSAnimationGraphManager_140c21780*& spmanager)
{
    ListeningFunctor_140c21780 hookupFunctor = { apManager, abListen, true };
    if (apPlayer->GetAnimationGraphManagerImpl(spmanager))
        spmanager->BSAnimationGraphManager_ForEachAnimationGraph(hookupFunctor);
}

class PipboyManager_140c21780
{
public:
    void PipboyManager_StopAnimationGraphListening();
};

void PipboyManager_140c21780::PipboyManager_StopAnimationGraphListening()
{
    BSAnimationGraphManager_140c21780* spmanager = 0;
    Listen_140c21780(this, false, pPlayer, spmanager);
    if (BSAnimationGraphManager_140c21780* p = spmanager)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
}
}   // namespace f4m_140c21780

// @f4 0x140c217e0
// PipboyManager::SetPipboyActive   pipboymanager.cpp:853
namespace f4m_140c217f0 {
struct ByteValueList
{
	void BSTValueEventSource_SetValueIfDifferent(const uint8_t& a_value);
};

// src: reasoned - forwards a byte value to the list member at +0x1C8.
struct ByteValueOwner
{
	void PipboyManager_SetPipboyActive(uint8_t a_value);

	uint64_t      unk000;   // 000
	uint64_t      unk008;   // 008
	uint64_t      unk010;   // 010
	uint64_t      unk018;   // 018
	uint64_t      unk020;   // 020
	uint64_t      unk028;   // 028
	uint64_t      unk030;   // 030
	uint64_t      unk038;   // 038
	uint64_t      unk040;   // 040
	uint64_t      unk048;   // 048
	uint64_t      unk050;   // 050
	uint64_t      unk058;   // 058
	uint64_t      unk060;   // 060
	uint64_t      unk068;   // 068
	uint64_t      unk070;   // 070
	uint64_t      unk078;   // 078
	uint64_t      unk080;   // 080
	uint64_t      unk088;   // 088
	uint64_t      unk090;   // 090
	uint64_t      unk098;   // 098
	uint64_t      unk0A0;   // 0A0
	uint64_t      unk0A8;   // 0A8
	uint64_t      unk0B0;   // 0B0
	uint64_t      unk0B8;   // 0B8
	uint64_t      unk0C0;   // 0C0
	uint64_t      unk0C8;   // 0C8
	uint64_t      unk0D0;   // 0D0
	uint64_t      unk0D8;   // 0D8
	uint64_t      unk0E0;   // 0E0
	uint64_t      unk0E8;   // 0E8
	uint64_t      unk0F0;   // 0F0
	uint64_t      unk0F8;   // 0F8
	uint64_t      unk100;   // 100
	uint64_t      unk108;   // 108
	uint64_t      unk110;   // 110
	uint64_t      unk118;   // 118
	uint64_t      unk120;   // 120
	uint64_t      unk128;   // 128
	uint64_t      unk130;   // 130
	uint64_t      unk138;   // 138
	uint64_t      unk140;   // 140
	uint64_t      unk148;   // 148
	uint64_t      unk150;   // 150
	uint64_t      unk158;   // 158
	uint64_t      unk160;   // 160
	uint64_t      unk168;   // 168
	uint64_t      unk170;   // 170
	uint64_t      unk178;   // 178
	uint64_t      unk180;   // 180
	uint64_t      unk188;   // 188
	uint64_t      unk190;   // 190
	uint64_t      unk198;   // 198
	uint64_t      unk1A0;   // 1A0
	uint64_t      unk1A8;   // 1A8
	uint64_t      unk1B0;   // 1B0
	uint64_t      unk1B8;   // 1B8
	uint64_t      unk1C0;   // 1C0
	ByteValueList values;   // 1C8
};

void ByteValueOwner::PipboyManager_SetPipboyActive(uint8_t a_value)
{
	values.BSTValueEventSource_SetValueIfDifferent(a_value);
}
}   // namespace f4m_140c217f0

// @f4 0x140c21810
// PipboyManager::ProcessEvent   pipboymanager.cpp:483
namespace f4m_140c21820 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    int m1a8; // +0x1a8
    uint8_t pad1ac[0x1a];
    unsigned char m1c6; // +0x1c6
    uint8_t pad1c7[0x1c];
    unsigned char m1e3; // +0x1e3
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_145a69638;
extern void* strLowerPipboy_S_f;
void* PipboyManager_OnPipboyOpened(void*);
void* PipboyManager_OnPipboyClosed(void*);
void* PipboyManager_ProcessLoweringReason(void*);
void* BSFixedString_ctor(void*, const char*);
unsigned char op_equals(void*, const char*);
void* atexit_f(void (*)());
void ProcessEvent_2_destroy_strLowerPipboy_S();

int PipboyManager_ProcessEvent(Object* apArg1, Object2* apArg2)
{
    if ((DAT_145a69638 & 1) == 0)
    {
        DAT_145a69638 = DAT_145a69638 | 1;
        BSFixedString_ctor(&strLowerPipboy_S_f, "pipboyLowered");
        atexit_f(ProcessEvent_2_destroy_strLowerPipboy_S);
    }
    if (apArg1->m1c6 != 0 && (void*)apArg2->m8 == (void*)apArg1->m198)
    {
        PipboyManager_OnPipboyOpened(apArg1);
        return 0;
    }
    if ((void*)apArg2->m8 == (void*)apArg1->m1a0)
    {
        PipboyManager_OnPipboyClosed(apArg1);
        return 0;
    }
    if (apArg1->m1a8 != 0 && (void*)apArg2->m8 == (void*)strLowerPipboy_S_f)
    {
        PipboyManager_ProcessLoweringReason(apArg1);
        return 0;
    }
    if (apArg1->m1e3 != 0)
    {
        unsigned char result6 = op_equals(&apArg2->m8, "pipboyExamineStop");
        if (result6 != 0)
        {
            apArg1->m1a8 = 0;
            apArg1->m1e3 = 0;
        }
    }
    return 0;
}
}   // namespace f4m_140c21820

// @f4 0x140c21920
// <lambda_0264c12f872e6501f23346deb25ecef1>::operator()   aiprocess.h:1380
namespace f4m_140c21930 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0264c12f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c21930

// @f4 0x140c21950
// <lambda_3456f9d801b9ba501bb660543b1ed822>::operator()   aiprocess.h:1395
namespace f4m_140c21960 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_3456f9d8_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140c21960

// @f4 0x140c21990
// <lambda_500049ae4eff87bad52c8f353f0948f0>::operator()   pipboymanager.cpp:1189
namespace f4m_140c219a0 {
const char* BSFixedString_QString(const BSFixedString* str);

extern BSFixedString standardScreenGeomName_f;
extern BSFixedString stealthScreenGeomName_f;
extern BSFixedString screenDustGeomName_f;

struct BSShaderProperty {
    void SetFlag(uint32_t flag, bool enable);
};

struct Geometry_140c219a0;

struct GeometryVtable_140c219a0 {
    void* unk00;                               
    void* unk08;                               
    void* unk10;                               
    void* unk18;                               
    void* unk20;                               
    void* unk28;                               
    void* unk30;                               
    void* unk38;                               
    void* unk40;                               
    void* unk48;                               
    void* unk50;                               
    void* unk58;                               
    void* unk60;                               
    void* unk68;                               
    void* unk70;                               
    void* unk78;                               
    void* unk80;                               
    void* unk88;                               
    void* unk90;                               
    void* unk98;                               
    void* unka0;                               
    void* unka8;                               
    void* unkb0;                               
    void* unkb8;                               
    void* unkc0;                               
    void* unkc8;                               
    void* unkd0;                               
    void* unkd8;                               
    void* unke0;                               
    void* unke8;                               
    void* unkf0;                               
    void* unkf8;                               
    void* unk100;                              
    void* unk108;                              
    void* unk110;                              
    void* unk118;                              
    void* unk120;                              
    void* unk128;                              
    void* unk130;                              
    void* unk138;                              
    void* unk140;                              
    void* unk148;                              
    void* unk150;                              
    void* unk158;                              
    void* unk160;                              
    void (*unk168)(Geometry_140c219a0*, bool); 
};

struct Geometry_140c219a0 {
    GeometryVtable_140c219a0* vtable;          
    void* unk08;                               
    BSFixedString name;                        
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
    uint64_t unka0;                            
    uint64_t unka8;                            
    uint64_t unkb0;                            
    uint64_t unkb8;                            
    uint64_t unkc0;                            
    uint64_t unkc8;                            
    uint64_t unkd0;                            
    uint64_t unkd8;                            
    uint64_t unke0;                            
    uint64_t unke8;                            
    uint64_t unkf0;                            
    uint64_t unkf8;                            
    uint64_t unk100;                           
    uint64_t unk108;                           
    uint64_t unk110;                           
    uint64_t unk118;                           
    uint64_t unk120;                           
    uint64_t unk128;                           
    uint64_t unk130;                           
    BSShaderProperty* property;                
};

struct Context_140c219a0 {
    const bool* source;                        
    bool* output;                              
};

uint32_t lambda_500049ae_op_call(Context_140c219a0* context, Geometry_140c219a0* geometry)
{
    {
        const char* name = BSFixedString_QString(&geometry->name);
        const char* match = BSFixedString_QString(&standardScreenGeomName_f);
        if (strcmp(name, match) == 0)
            geometry->vtable->unk168(geometry, *context->source);
    }
    {
        const char* name = BSFixedString_QString(&geometry->name);
        const char* match = BSFixedString_QString(&stealthScreenGeomName_f);
        if (strcmp(name, match) == 0) {
            geometry->vtable->unk168(geometry, *context->source == 0);
            *context->output = true;
        }
    }
    {
        const char* match = BSFixedString_QString(&screenDustGeomName_f);
        const char* name = BSFixedString_QString(&geometry->name);
        if (strcmp(name, match) == 0)
            geometry->property->SetFlag(0x3f, true);
    }
    return 0;
}
}   // namespace f4m_140c219a0

// @f4 0x140c21ac0
// <lambda_a789c17cd49d7ef90c7ceb111ad489ad>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c21ad0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_a789c17c_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c21ad0

// @f4 0x140c21b40
// <lambda_6763a719b63330c5a9897036e5ae4cce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c21b50 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6763a719_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21b50

// @f4 0x140c21bc0
// <lambda_b33b5000971f3d7579bcbdcf15fcb433>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c21bd0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b33b5000_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21bd0

// @f4 0x140c21c40
// <lambda_99c9ba37fddda119230fb07a636c5f0d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c21c50 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_99c9ba37_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21c50

// @f4 0x140c21cc0
// <lambda_134441064a69a2276a8769fa92d3f75e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c21cd0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_13444106_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c21cd0

// @f4 0x140c21d30
// <lambda_1c176fe06b95f1af390914f78ec93ba6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c21d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1c176fe0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21d40

// @f4 0x140c21d80
// <lambda_1c176fe06b95f1af390914f78ec93ba6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c21d90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1c176fe0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21d90

// @f4 0x140c21de0
// <lambda_def6199d76339e7f5190b34b68712858>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c21df0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_def6199d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140c21df0

// @f4 0x140c21e00
// <lambda_def6199d76339e7f5190b34b68712858>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c21e10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_def6199d(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140c21e10

// @f4 0x140c21e30
// <lambda_b21d7a3ca110f472d2712bd9464dc85f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c21e40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_b21d7a3c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140c21e40

// @f4 0x140c21e50
// <lambda_b21d7a3ca110f472d2712bd9464dc85f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c21e60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_b21d7a3c(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140c21e60

// @f4 0x140c21ea0
// <lambda_7749fcd0fa9f1ce99324c610a6fcb478>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c21eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7749fcd0_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21eb0

// @f4 0x140c21ef0
// <lambda_7749fcd0fa9f1ce99324c610a6fcb478>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c21f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7749fcd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c21f00

// @f4 0x140c21f70
// <lambda_89e3078b14a2c88d8ef35048238d5a5b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c21f80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_89e3078b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c21f80

// @f4 0x140c21f90
// <lambda_89e3078b14a2c88d8ef35048238d5a5b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c21fa0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_89e3078b(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c21fa0

// @f4 0x140c22000
// <lambda_df7abedfda2037d2f7c384557d7ce804>::operator()   aiprocess.h:1441
namespace f4m_140c22010 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_df7abedf_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c22010

// @f4 0x140c22040
// <lambda_17de37ab475dc6df72f2e94d975585e0>::operator()   aiprocess.h:1453
namespace f4m_140c22050 {
void BSTArray_Add_2(void* apArg1);

int lambda_17de37ab_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c22050

// @f4 0x140c22080
// <lambda_aa71acff88d8c155213718a685eb3e1f>::operator()   aiprocess.h:1441
namespace f4m_140c22090 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_aa71acff_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c22090

// @f4 0x140c221c0
// BSTGlobalEvent::Notify<IsPipboyActiveEvent>   bstglobalevent.h:86
namespace f4m_140c221d0 {
struct Manager140c221d0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140c221d0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140c221d0* DAT_145a65b28;
extern Source140c221d0* DAT_1458cec18;
extern char DAT_145a65d10[];
Manager140c221d0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140c221d0* manager = DAT_145a65b28;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65d10, DAT_1458cec18->data);
        DAT_145a65b28 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140c221d0

// @f4 0x140c22210
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<IsPipboyActiveEvent> >   bstglobalevent.h:58
namespace f4m_140c22220 {
struct Registry_140c22220
{
    uint8_t unk00[0x10];
    uint8_t items[1]; // 0x10
};

struct Settings_140c22220
{
    uint8_t unk00[0x10];
    uint8_t source[1]; // 0x10
};

struct Factory_140c22220;

extern Registry_140c22220* DAT_145a65b30;
extern Settings_140c22220* DAT_1458cec18;
extern Factory_140c22220   DAT_145a65d80;

Registry_140c22220* BSTGlobalEvent_EventSource_ctor(Factory_140c22220* factory, void* source);
void                BSTEventSource_RegisterSink(void* items, void* item);

// Adds the item to the registry, creating the registry on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Registry_140c22220* registry = DAT_145a65b30;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ctor(&DAT_145a65d80, DAT_1458cec18->source);
        DAT_145a65b30 = registry;
    }
    BSTEventSource_RegisterSink(registry->items, item);
}
}   // namespace f4m_140c22220

// @f4 0x140c22260
// BSVisit::TraverseScenegraphGeometries<<lambda_500049ae4eff87bad52c8f353f0948f0> >   bsnodevisitation.h:165
namespace f4m_140c22270 {
struct Node_140c22270;
struct Leaf_140c22270;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140c22270 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140c22270* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140c22270* AsLeaf();
};

struct Node_140c22270 {
    uint8_t unk00[0x128];
    Object_140c22270** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_500049ae_op_call(void* visitor, Leaf_140c22270* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140c22270* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140c22270* leaf = object->AsLeaf()) {
            result = lambda_500049ae_op_call(visitor, leaf);
        } else if (Node_140c22270* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140c22270* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140c22270

// @f4 0x140c22420
// BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource<IsPipboyActiveEvent>   bstvalueevent.h:332
namespace f4m_140c22430 {
// The event type the source holds.  src: RTTI
class IsPipboyActiveEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b30;
extern char DAT_145a65d80;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor(void* storage, void* key);
void BSTEventSource_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<IsPipboyActiveEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource(const IsPipboyActiveEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b30)
        DAT_145a65b30 = BSTGlobalEvent_EventSource_ctor(&DAT_145a65d80, DAT_1458cec18->key);
    BSTEventSource_RegisterSink(DAT_145a65b30->dispatcher, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140c22430

// @f4 0x140c22530
// BSTValueEventSource<IsPipboyActiveEvent>::~BSTValueEventSource<IsPipboyActiveEvent>   bstvalueevent.h:343
namespace f4m_140c22540 {
extern "C" void* DAT_142d2acb8[];
extern "C" void* DAT_142d2aca0[];
extern "C" uint8_t* DAT_145a65b30;
extern "C" void BSTEventSource_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_140c22540 {
    BSSpinLock* lock;
    AutoSpinLock_140c22540(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140c22540() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140c22540 {
    uint8_t val;
    ~FlagWrap_140c22540() {
        if (val) val = 0;
    }
};

struct EventSink_140c22540 {
    void* vtbl;
    ~EventSink_140c22540() {
        vtbl = DAT_142d2aca0;
    }
};

struct EventSource_140c22540 : EventSink_140c22540 {
    uint8_t pad08[0x1];
    FlagWrap_140c22540 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140c22540();
};

// Unregisters and clears the VIsPipboyActiveEvent value event source under spin-lock.
// src: reasoned name
EventSource_140c22540::~EventSource_140c22540()
{
    vtbl = DAT_142d2acb8;
    if (DAT_145a65b30) {
        BSTEventSource_UnregisterSink(DAT_145a65b30 + 0x10, this);
    }
    {
        AutoSpinLock_140c22540 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_140c22540

// @f4 0x140c22680
// `anonymous namespace'::PipboyListeningFunctor::operator()   pipboymanager.cpp:158
namespace f4m_140c22690 {
void BSTEventSource_RegisterSink_2(void* c, void* v);
void BSTEventSource_UnregisterSink_2(void* c, void* v);
struct SubCollection { char entries[0x18]; };
struct Registration { char prefix[0x68]; SubCollection list; };
struct Update { Registration* registration; };
struct Owner { void* store; bool add; bool pending; };
int PipboyListeningFunctor_op_call(Owner* self, Update* update)
{
    Registration* registration = update->registration;
    if (!registration) { self->pending = false; return 1; }
    if (self->pending) { self->pending = false; return 1; }
    if (self->add) { BSTEventSource_RegisterSink_2(&registration->list, self->store); self->pending = false; return 1; }
    BSTEventSource_UnregisterSink_2(&registration->list, self->store);
    self->pending = false;
    return 1;
}
}   // namespace f4m_140c22690

// @f4 0x140c22720
// BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> >::`scalar deleting destructor'
namespace f4m_140c22730 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VIsPipboyActiveEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c22730

// @f4 0x140c22770
// BSTValueEventSource<IsPipboyActiveEvent>::`scalar deleting destructor'
namespace f4m_140c22780 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IsPipboyActiveEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_dtor(BSTValueEventSource<IsPipboyActiveEvent>* object);  // BSTValueEventSource<IsPipboyActiveEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<IsPipboyActiveEvent>'s vtable, .?AV?$BSTValueEventSource@VIsPipboyActiveEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<IsPipboyActiveEvent>* object, unsigned int flags)
{
    BSTValueEventSource_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c22780

// @f4 0x140c227d0
// PipboyManager::`scalar deleting destructor'
namespace f4m_140c227e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c227e0

// @f4 0x140c22830
// BSTValueEventSource<IsPipboyActiveEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140c22840 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b28;
extern char DAT_145a65d10;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_2(void* table, char* name);
void BSTEventSource_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b28)
            DAT_145a65b28 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65d10, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65b28->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b28)
            DAT_145a65b28 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65d10, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65b28->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140c22840

// @f4 0x140c22a30
// BSTEventSource<IsPipboyActiveEvent>::Notify   bstevent.h:207
namespace f4m_140c22a40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c22a40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140c22a40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140c22a40;
class Unknown140c22a40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140c22a40 {
public:
    virtual ~UnknownSink140c22a40();
    virtual int ProcessEvent(const UnknownEvent140c22a40* event, Unknown140c22a40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140c22a40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140c22a40*> sinks;
    BSTArray<UnknownSink140c22a40*> pendingRegisters;
    BSTArray<UnknownSink140c22a40*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140c22a40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140c22a40::BSTEventSource_Notify(const UnknownEvent140c22a40* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140c22a40

// @f4 0x140c22e40
// BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140c22e50 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c22e50

// @f4 0x140c23180
// BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140c23190 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c23190

// @f4 0x142a8fd00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8fd10 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a8fd10

// @f4 0x142a8fd30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8fd40 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8fd40

// @f4 0x142a8fd40
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8fd50 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8fd50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8fd50

// @f4 0x142a8fd90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8fda0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8fda0

// @f4 0x142a8fda0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8fdb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8fdb0

// @f4 0x142a8fdb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a8fdc0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8fdc0

// @f4 0x142a8fdc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8fdd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a8fdd0

// @f4 0x142a8fdd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8fde0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a8fde0

// @f4 0x142a8fde0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a8fdf0 {
extern char destroy_MaxKeyValue_6;
void atexit_f(void *object);

void init_MaxKeyValue_6() { atexit_f(&destroy_MaxKeyValue_6); }
}   // namespace f4m_142a8fdf0

// @f4 0x142a8fdf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8fe00 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8fe00

// @f4 0x142a8fe10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8fe20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8fe20

// @f4 0x142a8fe30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8fe40 {
extern char EmptyIdentifierSC_f;
void SubgraphIdentifier_ctor(void *object, int value);

void SubgraphDataUtils_init_EmptyIdentifierSC() { SubgraphIdentifier_ctor(&EmptyIdentifierSC_f, 0); }
}   // namespace f4m_142a8fe40

// @f4 0x142a8fea0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8feb0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8feb0

// @f4 0x142a8fec0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8fed0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8fed0

// @f4 0x142a8fee0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a8fef0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a8fef0

// @f4 0x142a90e50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a90e60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a90e60

// @f4 0x142a90e70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a90e80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a90e80

// @f4 0x142a90e90
// `anonymous namespace'::`dynamic initializer for 'screenDustGeomName''   pipboymanager.cpp:136
namespace f4m_142a90ea0 {
class BSFixedString;

extern BSFixedString screenDustGeomName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_screenDustGeomName();
extern int atexit_f(void (*cleanup)());

void init_screenDustGeomName()
{
    BSFixedString_ctor(&screenDustGeomName_f, "ScreenDust:0");
    atexit_f(destroy_screenDustGeomName);
}
}   // namespace f4m_142a90ea0

// @f4 0x142a90ec0
// `anonymous namespace'::`dynamic initializer for 'standardScreenGeomName''   pipboymanager.cpp:134
namespace f4m_142a90ed0 {
class BSFixedString;

extern BSFixedString standardScreenGeomName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_standardScreenGeomName();
extern int atexit_f(void (*cleanup)());

void init_standardScreenGeomName()
{
    BSFixedString_ctor(&standardScreenGeomName_f, "Screen:0");
    atexit_f(destroy_standardScreenGeomName);
}
}   // namespace f4m_142a90ed0

// @f4 0x142a90ef0
// `anonymous namespace'::`dynamic initializer for 'stealthScreenGeomName''   pipboymanager.cpp:135
namespace f4m_142a90f00 {
class BSFixedString;

extern BSFixedString stealthScreenGeomName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_stealthScreenGeomName();
extern int atexit_f(void (*cleanup)());

void init_stealthScreenGeomName()
{
    BSFixedString_ctor(&stealthScreenGeomName_f, "ScreenStealthBoy:0");
    atexit_f(destroy_stealthScreenGeomName);
}
}   // namespace f4m_142a90f00

// @f4 0x142a90f20
// `anonymous namespace'::`dynamic initializer for 'strForceClose''   pipboymanager.cpp:148
namespace f4m_142a90f30 {
class BSFixedString;

extern BSFixedString strForceClose_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strForceClose();

// src: The initializer's string literal supplies the name.
void InitializeForceCloseFixedString()
{
    BSFixedString_ctor(&strForceClose_f, "ForceClose");
    atexit_f(destroy_strForceClose);
}
}   // namespace f4m_142a90f30

// @f4 0x142a90f50
// `anonymous namespace'::`dynamic initializer for 'strPipboyArm''   pipboymanager.cpp:138
namespace f4m_142a90f60 {
class BSFixedString;

extern BSFixedString strPipboyArm_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyArm();

// src: The initializer's string literal supplies the name.
void InitializePipboyArmFixedString()
{
    BSFixedString_ctor(&strPipboyArm_f, "PipboyArm");
    atexit_f(destroy_strPipboyArm);
}
}   // namespace f4m_142a90f60

// @f4 0x142a90f80
// `anonymous namespace'::`dynamic initializer for 'strPipboyIMod''   pipboymanager.cpp:146
namespace f4m_142a90f90 {
class BSFixedString;

extern BSFixedString strPipboyIMod_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyIMod();

// src: The initializer's string literal supplies the name.
void InitializePipboyMenuImodFixedString()
{
    BSFixedString_ctor(&strPipboyIMod_f, "PipboyMenuImod");
    atexit_f(destroy_strPipboyIMod);
}
}   // namespace f4m_142a90f90

// @f4 0x142a90fb0
// `anonymous namespace'::`dynamic initializer for 'strPipboyInputMagnitude''   pipboymanager.cpp:140
namespace f4m_142a90fc0 {
class BSFixedString;

extern BSFixedString strPipboyInputMagnitude_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyInputMagnitude();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputMagnitudeFixedString()
{
    BSFixedString_ctor(&strPipboyInputMagnitude_f, "fPipboyInputMagnitude");
    atexit_f(destroy_strPipboyInputMagnitude);
}
}   // namespace f4m_142a90fc0

// @f4 0x142a90fe0
// `anonymous namespace'::`dynamic initializer for 'strPipboyInputX''   pipboymanager.cpp:141
namespace f4m_142a90ff0 {
class BSFixedString;

extern BSFixedString strPipboyInputX_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyInputX();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputXFixedString()
{
    BSFixedString_ctor(&strPipboyInputX_f, "fPipboyInputX");
    atexit_f(destroy_strPipboyInputX);
}
}   // namespace f4m_142a90ff0

// @f4 0x142a91010
// `anonymous namespace'::`dynamic initializer for 'strPipboyInputXScaled''   pipboymanager.cpp:143
namespace f4m_142a91020 {
class BSFixedString;

extern BSFixedString strPipboyInputXScaled_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyInputXScaled();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputXScaledFixedString()
{
    BSFixedString_ctor(&strPipboyInputXScaled_f, "fPipboyInputXScaled");
    atexit_f(destroy_strPipboyInputXScaled);
}
}   // namespace f4m_142a91020

// @f4 0x142a91040
// `anonymous namespace'::`dynamic initializer for 'strPipboyInputY''   pipboymanager.cpp:142
namespace f4m_142a91050 {
class BSFixedString;

extern BSFixedString strPipboyInputY_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyInputY();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputYFixedString()
{
    BSFixedString_ctor(&strPipboyInputY_f, "fPipboyInputY");
    atexit_f(destroy_strPipboyInputY);
}
}   // namespace f4m_142a91050

// @f4 0x142a91070
// `anonymous namespace'::`dynamic initializer for 'strPipboyInputYScaled''   pipboymanager.cpp:144
namespace f4m_142a91080 {
class BSFixedString;

extern BSFixedString strPipboyInputYScaled_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPipboyInputYScaled();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputYScaledFixedString()
{
    BSFixedString_ctor(&strPipboyInputYScaled_f, "fPipboyInputYScaled");
    atexit_f(destroy_strPipboyInputYScaled);
}
}   // namespace f4m_142a91080

// @f4 0x142a910a0
// `anonymous namespace'::`dynamic initializer for 'strPowerArmorClose''   pipboymanager.cpp:149
namespace f4m_142a910b0 {
class BSFixedString;

extern BSFixedString strPowerArmorClose_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strPowerArmorClose();

// src: The initializer's string literal supplies the name.
void InitializePowerArmorCloseFixedString()
{
    BSFixedString_ctor(&strPowerArmorClose_f, "PowerArmorClose");
    atexit_f(destroy_strPowerArmorClose);
}
}   // namespace f4m_142a910b0

// @f4 0x142a910d0
// `anonymous namespace'::`dynamic initializer for 'strZeroToOneAngle''   pipboymanager.cpp:145
namespace f4m_142a910e0 {
class BSFixedString;

extern BSFixedString strZeroToOneAngle_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strZeroToOneAngle();

// src: The initializer's string literal supplies the name.
void InitializeFZeroToOneAngleFixedString()
{
    BSFixedString_ctor(&strZeroToOneAngle_f, "fZeroToOneAngle");
    atexit_f(destroy_strZeroToOneAngle);
}
}   // namespace f4m_142a910e0

// @f4 0x142a91400
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a91410 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69604;
extern float DAT_145a69608;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a69604 = fBS2HkScaleSC_f;
	DAT_145a69608 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a91410

// @f4 0x142a91430
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a91440 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a695f4;
extern float DAT_145a695f8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a695f4 = fHk2BSScaleSC;
	DAT_145a695f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a91440

// @f4 0x142bd2b50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd2b60 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd2b60() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd2b60

// @f4 0x142bd2bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd2bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd2bc0

// @f4 0x142bd2bc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd2bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd2bd0

// @f4 0x142bd2bd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd2be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd2be0

// @f4 0x142bd2be0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd2bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd2bf0

// @f4 0x142bd2bf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd2c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd2c00

// @f4 0x142bd2c00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd2c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd2c10

// @f4 0x142bd3510
// `anonymous namespace'::`dynamic atexit destructor for 'screenDustGeomName''
namespace f4m_142bd3520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenDustGeomName_f;
void BSFixedString_dtor(void *object);

void destroy_screenDustGeomName() { BSFixedString_dtor(&screenDustGeomName_f); }
}   // namespace f4m_142bd3520

// @f4 0x142bd3520
// `anonymous namespace'::`dynamic atexit destructor for 'standardScreenGeomName''
namespace f4m_142bd3530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char standardScreenGeomName_f;
void BSFixedString_dtor(void *object);

void destroy_standardScreenGeomName() { BSFixedString_dtor(&standardScreenGeomName_f); }
}   // namespace f4m_142bd3530

// @f4 0x142bd3530
// `anonymous namespace'::`dynamic atexit destructor for 'stealthScreenGeomName''
namespace f4m_142bd3540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stealthScreenGeomName_f;
void BSFixedString_dtor(void *object);

void destroy_stealthScreenGeomName() { BSFixedString_dtor(&stealthScreenGeomName_f); }
}   // namespace f4m_142bd3540

// @f4 0x142bd3540
// `anonymous namespace'::`dynamic atexit destructor for 'strForceClose''
namespace f4m_142bd3550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strForceClose_f;
void BSFixedString_dtor(void *object);

void destroy_strForceClose() { BSFixedString_dtor(&strForceClose_f); }
}   // namespace f4m_142bd3550

// @f4 0x142bd3550
// `PipboyManager::ProcessEvent'::`2'::`dynamic atexit destructor for 'strLowerPipboy_S''
namespace f4m_142bd3560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLowerPipboy_S_f;
void BSFixedString_dtor(void *object);

void ProcessEvent_2_destroy_strLowerPipboy_S() { BSFixedString_dtor(&strLowerPipboy_S_f); }
}   // namespace f4m_142bd3560

// @f4 0x142bd3560
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyArm''
namespace f4m_142bd3570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyArm_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyArm() { BSFixedString_dtor(&strPipboyArm_f); }
}   // namespace f4m_142bd3570

// @f4 0x142bd3570
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyIMod''
namespace f4m_142bd3580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyIMod_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyIMod() { BSFixedString_dtor(&strPipboyIMod_f); }
}   // namespace f4m_142bd3580

// @f4 0x142bd3580
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyInputMagnitude''
namespace f4m_142bd3590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputMagnitude_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyInputMagnitude() { BSFixedString_dtor(&strPipboyInputMagnitude_f); }
}   // namespace f4m_142bd3590

// @f4 0x142bd3590
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyInputX''
namespace f4m_142bd35a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputX_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyInputX() { BSFixedString_dtor(&strPipboyInputX_f); }
}   // namespace f4m_142bd35a0

// @f4 0x142bd35a0
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyInputXScaled''
namespace f4m_142bd35b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputXScaled_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyInputXScaled() { BSFixedString_dtor(&strPipboyInputXScaled_f); }
}   // namespace f4m_142bd35b0

// @f4 0x142bd35b0
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyInputY''
namespace f4m_142bd35c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputY_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyInputY() { BSFixedString_dtor(&strPipboyInputY_f); }
}   // namespace f4m_142bd35c0

// @f4 0x142bd35c0
// `anonymous namespace'::`dynamic atexit destructor for 'strPipboyInputYScaled''
namespace f4m_142bd35d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPipboyInputYScaled_f;
void BSFixedString_dtor(void *object);

void destroy_strPipboyInputYScaled() { BSFixedString_dtor(&strPipboyInputYScaled_f); }
}   // namespace f4m_142bd35d0

// @f4 0x142bd35d0
// `anonymous namespace'::`dynamic atexit destructor for 'strPowerArmorClose''
namespace f4m_142bd35e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strPowerArmorClose_f;
void BSFixedString_dtor(void *object);

void destroy_strPowerArmorClose() { BSFixedString_dtor(&strPowerArmorClose_f); }
}   // namespace f4m_142bd35e0

// @f4 0x142bd35e0
// `anonymous namespace'::`dynamic atexit destructor for 'strZeroToOneAngle''
namespace f4m_142bd35f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strZeroToOneAngle_f;
void BSFixedString_dtor(void *object);

void destroy_strZeroToOneAngle() { BSFixedString_dtor(&strZeroToOneAngle_f); }
}   // namespace f4m_142bd35f0

// @f4 0x142bd35f0
// `PipboyManager::PlayPipboyLoadHolotapeAnim'::`2'::`dynamic atexit destructor for 'strholotapeLoaded''
namespace f4m_142bd3600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strholotapeLoaded_f;
void BSFixedString_dtor(void *object);

void PlayPipboyLoadHolotapeAnim_2_destroy_strholotapeLoaded() { BSFixedString_dtor(&strholotapeLoaded_f); }
}   // namespace f4m_142bd3600

// @f4 0x142bd3600
// `PipboyManager::PlayPipboyCloseAnim'::`2'::`dynamic atexit destructor for 'strpipboyClosed''
namespace f4m_142bd3610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strpipboyClosed_f;
void BSFixedString_dtor(void *object);

void PlayPipboyCloseAnim_2_destroy_strpipboyClosed() { BSFixedString_dtor(&strpipboyClosed_f); }
}   // namespace f4m_142bd3610

// @f4 0x142bd3610
// `PipboyManager::PlayPipboyOpenAnim'::`2'::`dynamic atexit destructor for 'strpipboyOpened''
namespace f4m_142bd3620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strpipboyOpened_f;
void BSFixedString_dtor(void *object);

void PlayPipboyOpenAnim_2_destroy_strpipboyOpened_2() { BSFixedString_dtor(&strpipboyOpened_f); }
}   // namespace f4m_142bd3620
