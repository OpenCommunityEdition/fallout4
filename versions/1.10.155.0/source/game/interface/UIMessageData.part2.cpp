#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <memory>
#include <intrin.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1412b9400
// SendUIMessage::ShowFaderMenu   uimessagedata.cpp:45
namespace f4m_1412b9410 {
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1 };

extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
    unsigned uiPrevious;
    explicit ScopedMemoryContext(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }
};

class IFadeDoneCallback {
public:
    virtual ~IFadeDoneCallback();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!_InterlockedDecrement(&uiRefCount))
            delete this;
    }
};

struct CallbackPointer {
    IFadeDoneCallback *pObject;
    CallbackPointer(IFadeDoneCallback *apObject) : pObject(apObject) {}
    CallbackPointer &operator=(IFadeDoneCallback *apObject) {
        IFadeDoneCallback *old = pObject;
        if (apObject != old) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class UIMessage {
public:
    void SetMenuAndType(const BSFixedString&, UI_MESSAGE_TYPE);
    virtual ~UIMessage();
protected:
    UIMessage();
public:
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

struct FaderData : public UIMessage {
    FaderData() : spCallback(0), uiDataFlags(0), fMinSeconds(0.0f), fFadeDuration(1.0f),
        cFadeType(6), bFadeIn(true), bBlackFade(true), bRemainVisible(false),
        bReserved(false), bBlockPlayerInput(true) {}
    CallbackPointer spCallback;
    unsigned int uiDataFlags;
    float fMinSeconds;
    float fFadeDuration;
    char cFadeType;
    bool bFadeIn;
    bool bBlackFade;
    bool bRemainVisible;
    bool bReserved;
    bool bBlockPlayerInput;
};

// The queue uses the 512-byte specialization, with the high capacity bit selecting inline storage.
class MessageStorage {
public:
    unsigned capacity;
    union {
        __declspec(align(8)) unsigned char localBuffer[512];
        std::unique_ptr<UIMessage>* heap;
    };
};
typedef BSTSmallArrayHeapAllocator<512> MessageAllocator;
typedef BSTArray<std::unique_ptr<UIMessage>, MessageStorage> MessageQueueArray;
class UIMessageQueue {
public:
    void* singleton;
    MessageQueueArray queue;
    BSSpinLock lock;
};

// UIMessageQueue::AddMessage<FaderData> takes the queue first and releases the incoming message under its lock.
// @f4-second-body 0x1412baa10
void UIMessageQueue_AddMessage(UIMessageQueue* self, const BSFixedString& menu, UI_MESSAGE_TYPE type,
                   std::unique_ptr<FaderData>& message) {
    BSAutoLock<BSSpinLock> guard(self->lock);
    message->SetMenuAndType(menu, type);
    std::unique_ptr<UIMessage> item(message.release());
    MessageQueueArray& queue = self->queue;
    MessageStorage* storage = &queue;
    BSTArrayAllocatorFunctor<MessageAllocator> allocator(reinterpret_cast<MessageAllocator*>(storage));
    unsigned index = queue.AddUninitialized(allocator, queue.capacity & 0x7fffffff, sizeof(std::unique_ptr<UIMessage>));
    std::unique_ptr<UIMessage>* data = (queue.capacity & 0x80000000)
        ? reinterpret_cast<std::unique_ptr<UIMessage>*>(queue.localBuffer) : queue.heap;
    new (data + index) std::unique_ptr<UIMessage>(std::move(item));
}

extern UIMessageQueue *DAT_1458d0ac8;
namespace InterfaceStrings { const BSFixedString& QFaderMenu(); }

namespace SendUIMessage {
// src: PC_PDB_2019 0x1412b9410
void ShowFaderMenu(bool abFadeOut, bool abBlackFade, float afFadeDuration, bool abRemainVisible,
                   float afMinSeconds, IFadeDoneCallback *apCallback, bool abBlockPlayerInput,
                   unsigned int aeDataFlags) {
    ScopedMemoryContext kContext(0x42);
    std::unique_ptr<FaderData> spMessage(new FaderData);
    FaderData *pdata = spMessage.get();
    bool& fadeIn = pdata->bFadeIn;
    bool& blackFade = pdata->bBlackFade;
    bool& remainVisible = pdata->bRemainVisible;
    fadeIn = !abFadeOut;
    blackFade = abBlackFade;
    remainVisible = abRemainVisible;
    pdata->fFadeDuration = afFadeDuration;
    pdata->fMinSeconds = afMinSeconds;
    pdata->spCallback = apCallback;
    pdata->bBlockPlayerInput = abBlockPlayerInput;
    pdata->uiDataFlags = aeDataFlags;
    UIMessageQueue *pQueue = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(pQueue, InterfaceStrings::QFaderMenu(), UI_MESSAGE_TYPE_SHOW, spMessage);
}
}
}   // namespace f4m_1412b9410

// @f4 0x1412b9810
// SendUIMessage::SendInventoryUpdateMessage   uimessagedata.cpp:116
namespace f4m_1412b9820 {
// Record allocations made in this scope under the UI memory context.
class MemoryContextScope
{
public:
    void Enter(uint32_t context) { uiPrevious = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& ahHandle)
    {
        uint32_t uiIndex = ahHandle.iBits & 0x1fffffu;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        if (!(rEntry.uiBits & (1u << 26)) || ((ahHandle.iBits ^ rEntry.uiBits) & (31u << 21)) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

class TESObjectREFR;
class TESBoundObject;
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;

enum UI_MESSAGE_TYPE { kInventoryUpdate = 7 };
class UIMessage
{
public:
    virtual ~UIMessage();
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

class InventoryUpdateData : public UIMessage
{
public:
    ObjectRefHandle hInventoryRef;   // name is a guess
    const TESBoundObject* pUpdateObj;   // name is a guess
};

class UIMessageDataFactory
{
public:
    template <class T> static std::unique_ptr<T> CreateT();
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE, std::unique_ptr<T>&);
};

class UI
{
public:
    bool QItemMenuOpen() const;
};

namespace InterfaceStrings { const BSFixedString& QTopMenu(); }

class InventoryUpdateEvent
{
public:
    ObjectRefHandle hInventoryRef;    // name is a guess
    bool bUpdate;                     // name is a guess
};

// The shared layout does not yet declare the Notify method.
// src: PC_PDB_2019 0x1412bbb70
template<class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, ::BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, ::BSTSingletonSDMOpStaticBuffer>
    {
    public:
        explicit EventSource(KillSDMEventSource*);
        BSTEventSource<T> source;
    };
};

typedef BSTGlobalEvent::EventSource<InventoryUpdateEvent> InventoryEventSource;
extern InventoryEventSource* DAT_145a66380;
extern InventoryEventSource DAT_145a66730;
extern BSTGlobalEvent* DAT_1458cec18;
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;

namespace SendUIMessage
{
    // src: PC_PDB_2019 0x1412b9820
    void SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj)
    {
        MemoryContextScope context;
        context.Enter(0x42);
        if (DAT_1458d0898->QItemMenuOpen() && !InventoryUpdateData_bSuppressInventoryUpdateMessages &&
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(ahInventoryRef))
        {
            std::unique_ptr<InventoryUpdateData> pinvData = UIMessageDataFactory::CreateT<InventoryUpdateData>();
            ObjectRefHandle& ref = pinvData->hInventoryRef;
            const TESBoundObject*& obj = pinvData->pUpdateObj;
            ref = ahInventoryRef;
            obj = apUpdateObj;
            UIMessageQueue& queue = *DAT_1458d0ac8;
            queue.AddMessage(InterfaceStrings::QTopMenu(), kInventoryUpdate, pinvData);

            InventoryUpdateEvent event = { ahInventoryRef, true };
            if (!DAT_145a66380)
                DAT_145a66380 = new (&DAT_145a66730) InventoryEventSource(&DAT_1458cec18->killSDMEventSource);
            DAT_145a66380->source.Notify(event);
        }
        context.Leave();
    }
}
}   // namespace f4m_1412b9820

// @f4 0x1412b9d90
// DialogueMenuUtils::SetLookingAtSpeaker   uimessagedata.cpp:151
namespace f4m_1412b9da0 {
// TLS index  // src: PDB 1.10.155
extern unsigned tls_index;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9da0
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9da0
extern void* DAT_1458d0ac8;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DAT_142d8d4e8[];

struct BSFixedString;
struct UIMessage;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void UIMessage_ctor(UIMessage* aThis);
extern void* MemoryManager_Allocate(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void MemoryManager_UpdateInitState(void* aBuffer, unsigned* aFence);
extern void BSFixedString_ctor(BSFixedString* aThis);
extern void BSFixedString_op_assign(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* InterfaceStrings_QDialogueLookingAtSpeaker();
extern const BSFixedString* InterfaceStrings_QDialogueMenu();
extern void UIMessageQueue_AddMessage_3(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};

// src: PDB 1.10.155
struct UIMessage {
    UIMessage() {}
    virtual ~UIMessage();
    uint64_t pad_08;
    uint64_t pad_10;
};

// src: PDB 1.10.155
struct IUIMessageData : UIMessage {
};

namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~AutoAllocTag() { etMemContextS = saved; }
};

// DialogueMenuUtils::SetLookingAtSpeaker  // src: PC_PDB_2019 0x1412b9da0
namespace DialogueMenuUtils {
void SetLookingAtSpeaker(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false));
    if (rawMsg != nullptr) {
        UIMessage_ctor(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    BSFixedString_op_assign(&rawMsg->strAction, InterfaceStrings_QDialogueLookingAtSpeaker());
    rawMsg->bFlag = aFlag;

    void* queue = DAT_1458d0ac8;
    const BSFixedString* menuName = InterfaceStrings_QDialogueMenu();
    UIMessageQueue_AddMessage_3(queue, menuName, 6, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace f4m_1412b9da0

// @f4 0x1412b9eb0
// DialogueMenuUtils::SetInDialogueCameraMode   uimessagedata.cpp:161
namespace f4m_1412b9ec0 {
// TLS index  // src: PDB 1.10.155
extern unsigned tls_index;

// Thread-local memory context tag at .tls + 0x9c0  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// MemoryManager::Instance static buffer and init fence  // src: PC_PDB_2019 0x1412b9ec0
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// UIMessageQueue singleton pointer  // src: PC_PDB_2019 0x1412b9ec0
extern void* DAT_1458d0ac8;

// DialogueMenuUtils::DialogueMessageData vftable  // src: PDB 1.10.155
extern const void* DAT_142d8d4e8[];

struct BSFixedString;
struct UIMessage;

namespace DialogueMenuUtils {
struct DialogueMessageData;
}

extern void UIMessage_ctor(UIMessage* aThis);
extern void* MemoryManager_Allocate(void* aBuffer, unsigned int aSize, unsigned int aAlign, bool aZeroInit);
extern void MemoryManager_UpdateInitState(void* aBuffer, unsigned* aFence);
extern void BSFixedString_ctor(BSFixedString* aThis);
extern void BSFixedString_op_assign(BSFixedString* aThis, const BSFixedString* aSrc);
extern const BSFixedString* InterfaceStrings_QDialogueInDialogueCamera();
extern const BSFixedString* InterfaceStrings_QDialogueMenu();
extern void UIMessageQueue_AddMessage_3(void* aQueue, const BSFixedString* aMenuName, unsigned int aType,
                          std::unique_ptr<DialogueMenuUtils::DialogueMessageData>* aData);

// src: PDB 1.10.155
struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
};

// src: PDB 1.10.155
struct BSString {
    char* pData;
    uint16_t m_size;
    uint16_t m_bufLen;
    uint32_t pad_0c;
    BSString() : pData(nullptr), m_size(0), m_bufLen(0) {}
};

// src: PDB 1.10.155
struct UIMessage {
    UIMessage() {}
    virtual ~UIMessage();
    uint64_t pad_08;
    uint64_t pad_10;
};

// src: PDB 1.10.155
struct IUIMessageData : UIMessage {
};

namespace DialogueMenuUtils {
// src: PDB 1.10.155
struct DialogueMessageData : IUIMessageData {
    uint8_t byButtonID;
    BSString strInfoText;
    BSFixedString strAction;
    uint8_t byChallengeDifficulty;
    bool bFlag;

    __forceinline DialogueMessageData()
        : byButtonID(0), strInfoText(), strAction(), byChallengeDifficulty(0), bFlag(false) {}
};
}  // namespace DialogueMenuUtils

struct AutoAllocTag {
    int saved;
    AutoAllocTag(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~AutoAllocTag() throw() { etMemContextS = saved; }
};

// DialogueMenuUtils::SetInDialogueCameraMode  // src: PC_PDB_2019 0x1412b9ec0
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag) {
    AutoAllocTag allocTag(0x42);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    DialogueMessageData* rawMsg = static_cast<DialogueMessageData*>(
        MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false));
    if (rawMsg != nullptr) {
        UIMessage_ctor(rawMsg);
        new (rawMsg) DialogueMessageData();
    } else {
        rawMsg = nullptr;
    }

    std::unique_ptr<DialogueMessageData> pdata(rawMsg);
    BSFixedString_op_assign(&rawMsg->strAction, InterfaceStrings_QDialogueInDialogueCamera());
    rawMsg->bFlag = aFlag;

    void* queue = DAT_1458d0ac8;
    const BSFixedString* menuName = InterfaceStrings_QDialogueMenu();
    UIMessageQueue_AddMessage_3(queue, menuName, 6, &pdata);
}
}  // namespace DialogueMenuUtils
}   // namespace f4m_1412b9ec0

// @f4 0x1412b9fd0
// DialogueMenuUtils::SetButtonText   uimessagedata.cpp:175
namespace f4m_1412b9fe0 {
class BSFixedString;
class BSString_140044040;
namespace InterfaceStrings { BSFixedString const & QDialogueMenu(); }
namespace InterfaceStrings { BSFixedString const & QDialogueSetButtonText(); }
void DialogueMenuUtils_SetButtonText(uint8_t a1,uint8_t *a2,uint8_t a3, bool a4);
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};

extern uint8_t * DAT_1458d0ac8;
extern __declspec(thread) uint32_t etMemContextS;

void UIMessageQueue_AddMessage_3(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint8_t * UIMessageDataFactory_CreateT(uint8_t *);
uint8_t * BSFixedString_op_assign(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void DialogueMenuUtils_SetButtonText(uint8_t a1,uint8_t *a2,uint8_t a3, bool a4)
{
    struct { uint8_t *v; } w_self;
    uint64_t *v2;
    uint8_t *v3;
    char *v4;
    uint64_t *s28 [2];

    MemoryContextScope ctx0(0x42);
    if ((a1 < 4) && (a3 < 8)) {
        UIMessageDataFactory_CreateT ((uint8_t *)s28);
        v2 = s28[0];
        v4 = "";
        if (*(char **)a2 != (char *)0x0) {
            v4 = *(char **)a2;
        }
        ((BSString_140044040 *)((uint8_t *)(s28[0] + 4)))->Set((char const *)(v4), 0);
        *(uint8_t *)(v2 + 3) = a1;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueSetButtonText()));
        BSFixedString_op_assign((uint8_t *)(v2 + 6),v3);
        *(uint8_t *)(v2 + 7) = a3;
        *(bool *)((int64_t)v2 + 0x39) = a4;
        w_self.v = DAT_1458d0ac8;
        v3 = ((uint8_t *)&(InterfaceStrings::QDialogueMenu()));
        UIMessageQueue_AddMessage_3 (w_self.v,v3,6, (uint8_t *)s28);
        if (s28[0] != (uint64_t *)0x0) {
            (*(void (**)(uint64_t *, uint64_t))*s28[0])(s28[0],1);
        }
    }
    return;
}
}   // namespace f4m_1412b9fe0

// @f4 0x1412ba300
// DialogueMenuUtils::ShowSpeechChallengeAnim   uimessagedata.cpp:214
namespace f4m_1412ba310 {
// The engine's interned string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The Vault-Boy animation the HUD plays.  src: PC_PDB_2019
struct HUDPerkVaultBoyData {
    HUDPerkVaultBoyData() : pSoundForm(0), VATSCritAppliedAnim(false), VATSCritFilledAnim(false), DialogueSpeechChallengeAnim(false) {}

    BSFixedString SwfName;              // 00
    const void* pSoundForm;             // 08
    bool VATSCritAppliedAnim;           // 10
    bool VATSCritFilledAnim;            // 11
    bool DialogueSpeechChallengeAnim;   // 12
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// The list every global event source registers in.  src: PC_PDB_2019
class BSTGlobalEvent {
public:
    template <class Event>
    class EventSource {
    public:
        EventSource(void* apList);

        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<Event> Source;   // 10
    };

    uint64_t unk00;
    uint64_t unk08;
    char EventSourceList[0x10];   // 10
};

extern BSTGlobalEvent* DAT_1458cec18;                                       // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>* DAT_145a65370;    // the event's source, once made
extern char DAT_145a653a0[];                                                // its storage

namespace DialogueMenuUtils {

// src: PC_PDB_2019 0x1412ba310
void ShowSpeechChallengeAnim()
{
    MemoryContextScope context(0x42);
    HUDPerkVaultBoyData perkVBData;
    perkVBData.DialogueSpeechChallengeAnim = true;
    if (!DAT_145a65370)
        DAT_145a65370 = new (DAT_145a653a0) BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>(DAT_1458cec18->EventSourceList);
    DAT_145a65370->Source.Notify(perkVBData);
}

}
}   // namespace f4m_1412ba310
