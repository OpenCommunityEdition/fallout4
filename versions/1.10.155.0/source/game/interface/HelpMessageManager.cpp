#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <cstdint>
#include <new>
#include "Setting.h"

// @f4 0x141276ae0
// HelpMessageManager::ResetHelpMessage   helpmessagemanager.cpp:118
namespace f4m_141276af0 {
struct Actor_141276af0;
struct Object_141276af0 {
    int HelpMessageManager_FindDataAndPreventCompletionEvent(int, float, Actor_141276af0*);
    void HelpMessageManager_DeactivateMessageIndex(int);
    void HelpMessageManager_ResetHelpMessage(int, float, Actor_141276af0*);
};
void Object_141276af0::HelpMessageManager_ResetHelpMessage(int arg, float value, Actor_141276af0* actor)
{
    HelpMessageManager_DeactivateMessageIndex(HelpMessageManager_FindDataAndPreventCompletionEvent(arg, value, actor));
}
}   // namespace f4m_141276af0

// @f4 0x141276b10
// HelpMessageManager::DeactivateHelpMessage   helpmessagemanager.cpp:129
namespace f4m_141276b20 {
// The key value passed by address.
struct T
{
    void* p;
};

extern "C" int HelpMessageManager_FindDataAndPreventCompletionEvent_2(void* a, T* key);
extern "C" void __declspec(noalias) HelpMessageManager_DeactivateMessageIndex(void* a, int32_t result);

extern "C" void HelpMessageManager_DeactivateHelpMessage(void* a, T key)
{
    int32_t result = HelpMessageManager_FindDataAndPreventCompletionEvent_2(a, &key);
    HelpMessageManager_DeactivateMessageIndex(a, result);
}
}   // namespace f4m_141276b20

// @f4 0x141276b40
// HelpMessageManager::ClearHelpMessages   helpmessagemanager.cpp:136
namespace f4m_141276b50 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141276b50
{
    explicit BSAutoLock_141276b50(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141276b50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_141276b50
{
    char pad00[0x38];
    uint8_t active;         // 0x38
    uint8_t pending;        // 0x39
    char pad3a[6];
};

struct Owner_141276b50
{
    void HelpMessageManager_ClearHelpMessages() throw();
    void HelpMessageManager_DeactivateMessageIndex(uint32_t index) throw();

    char pad00[0x20];
    Entry_141276b50* entries;   // 0x20
    char pad28[8];
    uint32_t count;             // 0x30
    char pad34[0x40 - 0x34];
    BSSpinLock lock;            // 0x40
};

void Owner_141276b50::HelpMessageManager_ClearHelpMessages() throw()
{
    BSAutoLock_141276b50 guard(&lock);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entries[i].active)
        {
            entries[i].pending = 0;
            HelpMessageManager_DeactivateMessageIndex(i);
        }
    }
}
}   // namespace f4m_141276b50

// @f4 0x141276be0
// HelpMessageManager::UpdateHelpMessages   helpmessagemanager.cpp:182
namespace f4m_141276bf0 {
extern BSFixedString* BSFixedString_ctor(BSFixedString*, const char*) throw();
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern BSFixedString& BSFixedString_op_assign(BSFixedString*, const BSFixedString&) throw();
class BGSMessage {
public:
    unsigned GetConvertedDescription(BSFixedString&) const throw();
};
class TutorialEvent {
public:
    BSFixedString strEvent;
    const BGSMessage* pMessage;
    TutorialEvent(const BSFixedString& event, const BGSMessage* message) {
        BSFixedString_ctor_2(&strEvent, event);
        pMessage = message;
    }
    ~TutorialEvent() { BSFixedString_dtor(&strEvent); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw();
};
struct EventSources {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorial;
};
extern EventSources* DAT_1458d0898;
extern float DAT_145b5b6d4;
template<class T> class BSTOptional {
public:
    T value;
    bool engaged;
    void operator=(const T& text) {
        if (engaged) BSFixedString_op_assign(&value, text);
        else {
            BSFixedString_ctor_2(&value, text);
            engaged = true;
        }
    }
};
struct IteratorCategory { ~IteratorCategory() {} };
template<class T> struct ArrayIterator : IteratorCategory {
    T* current;
    explicit ArrayIterator(T* p) throw() : current(p) {}
    T& operator*() const { return *current; }
    void operator++() { ++current; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    void Remove(unsigned, unsigned) throw();
};
class HelpMessageManager {
public:
    class Data {
    public:
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
        bool IsInContext() const throw();
    };
    char receiverState[32];
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;
    unsigned uiCurrentMessageIndex;
    int iCurrentMessageGroup;
    BSSpinLock HelpMessageArrayLock;
    bool QueueRefreshDescriptions;
protected:
    void ShowHelpMessage(unsigned) throw();
    void EndCurrentShowing() throw();
public:
    void UpdateHelpMessages(BSTOptional<BSFixedString>&) throw();
};

// src: PC_PDB_2019 0x141276bf0
void HelpMessageManager::UpdateHelpMessages(BSTOptional<BSFixedString>& arOutMessage) throw() {
    BSAutoLock<BSSpinLock> guard(HelpMessageArrayLock);
    if (QueueRefreshDescriptions) {
        QueueRefreshDescriptions = false;
        Data* first = 0;
        if ((&ActiveArray.size)[0]) first = static_cast<Data*>(ActiveArray.data);
        ArrayIterator<Data> it(first);
        Data* end = !(&ActiveArray.size)[0] ? 0 : static_cast<Data*>(ActiveArray.data) + ActiveArray.size;
        for (; it.current != end; ++it) {
            Data& message = *it;
            if (message.pMessageForm)
                message.uiMessageConversionFailures = message.pMessageForm->GetConvertedDescription(message.strMsg);
        }
    }
    for (unsigned index = 0; index < ActiveArray.size; ++index) {
        Data& message = ActiveArray[index];
        if (!message.bActive) {
            if (message.bGenerateCompletionEvent) {
                const BGSMessage* form = message.pMessageForm;
                BSFixedString name;
                {
                    TutorialEvent event(*BSFixedString_ctor(&name, "MessageDoneDisplaying"), form);
                    DAT_1458d0898->tutorial.Notify(event);
                }
                BSFixedString_dtor(&name);
            }
            ActiveArray.Remove(index, 1);
            if (index < uiCurrentMessageIndex && uiCurrentMessageIndex <= ActiveArray.size)
                --uiCurrentMessageIndex;
            --index;
        } else if (message.IsInContext()) {
            message.fTimeElapsed += DAT_145b5b6d4;
            if (index == uiCurrentMessageIndex) {
                if (message.fTimeElapsed >= message.fDuration) EndCurrentShowing();
            } else if (message.fTimeElapsed >= message.fInterval) {
                ShowHelpMessage(index);
            }
        } else if (index == uiCurrentMessageIndex) {
            if (message.uiShowingsLeft != ~0u) ++message.uiShowingsLeft;
            EndCurrentShowing();
        }
    }
    if (uiCurrentMessageIndex < ActiveArray.size) {
        arOutMessage = ActiveArray[uiCurrentMessageIndex].strMsg;
        iCurrentMessageGroup = ActiveArray[uiCurrentMessageIndex].iGroup;
    } else {
        iCurrentMessageGroup = 0;
    }
}
}   // namespace f4m_141276bf0

// @f4 0x141276e20
// HelpMessageManager::SaveGame   helpmessagemanager.cpp:309
namespace f4m_141276e30 {
// The save-game buffer written by the serializers below.
void BGSSaveGameBuffer_ExpandBuffer(struct SaveBuffer141276e30* buffer, uint32_t size) throw();

struct SaveBuffer141276e30 {
    // Appends one 32-bit value, growing the buffer first when needed.
    void WriteUInt32(uint32_t value)
    {
        uint32_t end = position + 4;
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *(uint32_t*)(data + position) = value;
        position = end;
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// One 64-byte entry of the list.
struct Entry141276e30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// BSTArray<Entry141276e30>: the heap block, then the count.
struct EntryArray141276e30 : BSTArrayHeapAllocator, BSTArrayBase {
};

struct EntryList141276e30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryArray141276e30 entries;
    uint32_t value38;
    uint32_t value3C;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* owner) throw();

// Holds a spin lock for the life of the scope.
struct SpinLockGuard141276e30 {
    explicit SpinLockGuard141276e30(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard141276e30()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};
void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer141276e30* buffer, uint32_t count) throw();
void HelpMessageManager_Data_SaveGame(Entry141276e30* entry, SaveBuffer141276e30* buffer) throw();

// Writes the entry count, each entry and the two trailing values to the buffer, under the list's lock.
void HelpMessageManager_SaveGame(EntryList141276e30* list, SaveBuffer141276e30* buffer)
{
    SpinLockGuard141276e30 guard(&list->lock);
    EntryArray141276e30* entries = &list->entries;
    uint32_t count = entries ? list->entries.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    for (uint32_t i = 0; i < count; ++i)
        HelpMessageManager_Data_SaveGame(&((Entry141276e30*)entries->data)[i], buffer);

    buffer->WriteUInt32(list->value38);
    buffer->WriteUInt32(list->value3C);
}
}   // namespace f4m_141276e30

// @f4 0x141277110
// HelpMessageManager::FinishLoadGame   helpmessagemanager.cpp:374
namespace f4m_141277120 {
// HelpMessageManager::FinishLoadGame  src: PDB 1.10.155
struct HelpMessageManager {
    char pad[0x30];                      // base classes and the active array header
    uint32_t activeMessageCount;         // ActiveArray.iSize  // src: PDB 1.10.155
    char pad2[0xc];
    BSSpinLock helpMessageArrayLock;     // src: PDB 1.10.155

    void FinishLoadGame(void* aUnused);  // src: PDB 1.10.155
};

// BSSpinLock::Lock  src: PDB 1.10.155
void BSSpinLock_Lock(BSSpinLock* apLock, unsigned int aLockCount);
// BSInputEventQueue::RestartTimeCount  src: PDB 1.10.155
void BSInputEventQueue_RestartTimeCount(unsigned __int64 aQueue, HelpMessageManager* aManager);
extern unsigned __int64 DAT_145a5fa60;

// After a load: locks the help message array, restarts the display timer
// when an active message survives the load, then releases the lock.
void HelpMessageManager::FinishLoadGame(void* aUnused)
{
    BSSpinLock* pHelpMessageArrayLock = &helpMessageArrayLock;
    BSSpinLock_Lock(pHelpMessageArrayLock, 0);

    if (activeMessageCount != 0)
        BSInputEventQueue_RestartTimeCount(DAT_145a5fa60, this);

    if (pHelpMessageArrayLock != nullptr)
    {
        unsigned int uiLockCount = pHelpMessageArrayLock->lockCount;
        unsigned int uiNewCount = uiLockCount - 1;
        if (uiNewCount == 0)
        {
            pHelpMessageArrayLock->owningThread = uiNewCount;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pHelpMessageArrayLock->lockCount, uiNewCount, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pHelpMessageArrayLock->lockCount);
        }
    }
}
}   // namespace f4m_141277120

// @f4 0x141277310
// HelpMessageManager::EndCurrentShowing   helpmessagemanager.cpp:296
namespace f4m_141277320 {
struct HelpMessageData
{
    char pad00[0x2c];
    uint32_t field2c;
    char pad30[8];
    bool field38;
    char pad39[7];
};

class HelpMessageManager
{
public:
    void EndCurrentShowing();

    char pad00[0x20];
    BSTArrayHeapAllocator activeAllocator;      // 0x20
    BSTArrayBase activeArray;                   // 0x30 (size)
    uint32_t pad34;
    uint32_t uiCurrentMessageIndex;             // 0x38
    int iCurrentMessageGroup;                   // 0x3c
    BSSpinLock HelpMessageArrayLock;            // 0x40
    bool QueueRefreshDescriptions;              // 0x48

    HelpMessageData* At(uint32_t i) { return &static_cast<HelpMessageData*>(activeAllocator.data)[i]; }
};

// src: PC_PDB_2019 0x141277320
void HelpMessageManager::EndCurrentShowing()
{
    BSAutoLock<BSSpinLock> guard(HelpMessageArrayLock);
    if (uiCurrentMessageIndex < activeArray.size)
    {
        if (At(uiCurrentMessageIndex)->field2c == 0)
            At(uiCurrentMessageIndex)->field38 = false;
        uiCurrentMessageIndex = 0xffffffff;
    }
}
}   // namespace f4m_141277320

// @f4 0x141277460
// HelpMessageManager::ProcessEvent   helpmessagemanager.cpp:172
namespace f4m_141277470 {
struct UnkObject_141277470 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

// Marks the flag at 0x38 and reports success.
int HelpMessageManager_ProcessEvent(UnkObject_141277470* obj)
{
    obj->unk38 = 1;
    return 0;
}
}   // namespace f4m_141277470

// @f4 0x141277470
// HelpMessageManager::Data::Data   helpmessagemanager.cpp:59
namespace f4m_141277480 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);

    void* pData;
};

class BGSMessage {
public:
    unsigned int GetConvertedDescription(BSFixedString& arText) const;
};

extern const float DAT_142c48d68;   // FLT_MAX

class HelpMessageManager {
public:
    class Data {
    public:
        Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup);

        const BGSMessage* pMessageForm;              // 0x00
        BSFixedString strEvent;                      // 0x08
        BSFixedString strMsg;                        // 0x10
        BSFixedString strContext;                    // 0x18
        float fDuration;                             // 0x20
        float fInterval;                             // 0x24
        float fTimeElapsed;                          // 0x28
        unsigned int uiShowingsLeft;                 // 0x2C
        unsigned int uiMessageConversionFailures;    // 0x30
        int iGroup;                                  // 0x34
        bool bActive;                                // 0x38
        bool bGenerateCompletionEvent;               // 0x39
    };
};

// src: PC_PDB_2019 0x141277480
// A help message entry: a non-positive duration means "until dismissed", a non-positive count means "always".
HelpMessageManager::Data::Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup)
    : pMessageForm(apMsg),
      strEvent(arEvent),
      strMsg(),
      strContext(arContext),
      fDuration(afDuration > 0.0f ? afDuration : DAT_142c48d68),
      fInterval(afInterval),
      fTimeElapsed(0.0f),
      uiShowingsLeft(aiMaxTimes > 0 ? aiMaxTimes : -1),
      uiMessageConversionFailures(0),
      iGroup(aiGroup),
      bActive(true),
      bGenerateCompletionEvent(true)
{
    if (pMessageForm)
        uiMessageConversionFailures = pMessageForm->GetConvertedDescription(strMsg);
}
}   // namespace f4m_141277480

// @f4 0x141277520
// HelpMessageManager::Data::GetConvertedDescriptionFromMessageForm   helpmessagemanager.cpp:65
namespace f4m_141277530 {
uint32_t BGSMessage_GetConvertedDescription(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_GetConvertedDescriptionFromMessageForm(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint32_t result2 = BGSMessage_GetConvertedDescription(value1, (arg0 + 0x10));
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = result2;
    }
}
}   // namespace f4m_141277530

// @f4 0x1412775f0
// HelpMessageManager::Data::SaveGame   helpmessagemanager.cpp:318
namespace f4m_141277600 {
class TESForm;

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

class BGSMessage;

// src: PC_PDB_2019
class HelpMessageManager
{
public:
    // src: PC_PDB_2019
    class Data
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

        const BGSMessage* pMessageForm;         // 00
        BSFixedString strEvent;                 // 08
        BSFixedString strMsg;                   // 10
        BSFixedString strContext;               // 18
        float fDuration;                        // 20
        float fInterval;                        // 24
        float fTimeElapsed;                     // 28
        uint32_t uiShowingsLeft;                // 2c
        uint32_t uiMessageConversionFailures;   // 30
        int32_t iGroup;                         // 34
        bool bActive;                           // 38
        bool bGenerateCompletionEvent;          // 39
    };
};

// src: PC_PDB_2019 0x141277600
void HelpMessageManager::Data::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveString(strEvent.QString(), 0);
    apSaveGameBuffer->SaveString(strMsg.QString(), 0);
    apSaveGameBuffer->Write(fDuration);
    apSaveGameBuffer->Write(fInterval);
    apSaveGameBuffer->Write(uiShowingsLeft);
    apSaveGameBuffer->Write(fTimeElapsed);
    apSaveGameBuffer->SaveString(strContext.QString(), 0);
    apSaveGameBuffer->Write(iGroup);
    apSaveGameBuffer->SaveFormID((const TESForm*)pMessageForm, 0);
    apSaveGameBuffer->Write(bActive);
    apSaveGameBuffer->Write(bGenerateCompletionEvent);
}
}   // namespace f4m_141277600

// @f4 0x141277790
// HelpMessageManager::Data::LoadGame   helpmessagemanager.cpp:348
namespace f4m_1412777a0 {
class BGSMessage:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadStringA(void*);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
BGSMessage* ReadMessage(Buffer*b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<BGSMessage*>(TESForm_GetFormByNumericID(id));}
struct Object{BGSMessage* p0;void*p8;void*p10;void*p18;unsigned f20,f24,f28,f2c,f30,f34;unsigned char f38,f39;void HelpMessageManager_Data_LoadGame(Buffer*);};
void Object::HelpMessageManager_Data_LoadGame(Buffer*b){b->BGSLoadGameBuffer_LoadStringA(&p8);b->BGSLoadGameBuffer_LoadStringA(&p10);b->BGSLoadGameBuffer_LoadDataEndian(&f20,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f28,4,4);b->BGSLoadGameBuffer_LoadStringA(&p18);b->BGSLoadGameBuffer_LoadDataEndian(&f34,4,4);p0=ReadMessage(b);b->BGSLoadGameBuffer_LoadDataEndian(&f38,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f39,1,1);}
}   // namespace f4m_1412777a0

// @f4 0x1412778b0
// <lambda_987a7f71d5cf4f734550bc1179d16fde>::operator()   bgsbasealias.h:166
namespace f4m_1412778c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_987a7f71_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412778c0

// @f4 0x1412778e0
// <lambda_987a7f71d5cf4f734550bc1179d16fde>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412778f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_987a7f71(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412778f0

// @f4 0x141277920
// <lambda_94bd1de932f707d9daa8c4a03bd20401>::operator()   helpmessagemanager.cpp:190
namespace f4m_141277930 {
uint32_t BGSMessage_GetConvertedDescription(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_94bd1de9_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t result2 = BGSMessage_GetConvertedDescription(value1, (arg1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg1 + 0x30)) = result2;
    }
    return 1;
}
}   // namespace f4m_141277930

// @f4 0x141277a00
// Find<HelpMessageManager::Data,ArrayEqualFunctor<HelpMessageManager::Data,BGSMessage const *>,BSTArrayHeapAllocator,BGSMessage const *>   bstarrayalg.h:197
namespace f4m_141277a10 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x38];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t value;
};

int Find_f(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count && result == -1; ++startIndex)
    {
        if (object->entries[startIndex].value == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_141277a10

// @f4 0x141277a50
// Find<HelpMessageManager::Data,ArrayEqualFunctor<HelpMessageManager::Data,BSFixedString>,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:197
namespace f4m_141277a60 {
uint32_t Find_2(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 64ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141277a60

// @f4 0x141277aa0
// Find<HelpMessageManager::Data,BSTArrayHeapAllocator,BGSMessage const *>   bstarrayalg.h:220
namespace f4m_141277ab0 {
struct Element_141277ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Array_141277ab0
{
    Element_141277ab0* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

uint32_t Find_3(Array_141277ab0* array, uint64_t* key)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = array->size;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (array->data[index].unk00 == *key)
            found = index;
    }
    return found;
}
}   // namespace f4m_141277ab0

// @f4 0x141277af0
// Find<HelpMessageManager::Data,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:220
namespace f4m_141277b00 {
struct BSFixedString {
    __int64* pData;
};

// HelpMessageManager::Data is 64 bytes with a BSFixedString member at offset 8
// src: PDB 1.10.155
struct HelpMessageData {
    char pad0[8];
    BSFixedString message;  // +0x08
    char padMessage[52];    // total = 0x40
};

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>  src: PDB 1.10.155
class HelpMessageDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Find<HelpMessageManager::Data, BSTArrayHeapAllocator, BSFixedString>  src: PDB 1.10.155
int Find_4(const HelpMessageDataArray* array, const BSFixedString* value)
{
    unsigned int iSize = array->size;
    int result = -1;
    unsigned int i = 0;
    if (iSize != 0)
    {
        unsigned __int64 byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            if (((HelpMessageData*)((char*)array->data + byteOffset))->message.pData == value->pData)
                result = i;
            ++i;
            byteOffset += 64;
        }
        while (i < iSize);
    }
    return result;
}
}   // namespace f4m_141277b00

// @f4 0x141277b40
// HelpMessageManager::FindDataAndPreventCompletionEvent<BGSMessage const *>   helpmessagemanager.h:119
namespace f4m_141277b50 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


uint32_t HelpMessageManager_FindDataAndPreventCompletionEvent_2(int64_t argument1,int64_t *argument2)
{
  uint32_t *value1;
  uint32_t value2;
  int64_t value3;
  uint32_t value4;
  uint32_t value5;

  value1 = (uint32_t *)(argument1 + 0x40);
  SpinLockGuard guard((BSSpinLock *)(value1));
  value2 = *(uint32_t *)(argument1 + 0x30);
  value4 = 0xffffffff;
  value5 = 0;
  if (value2 != 0) {
    value3 = 0;
    do {
      if (value4 != 0xffffffff) break;
      if (*(int64_t *)(value3 + *(int64_t *)(argument1 + 0x20)) == *argument2) {
        value4 = value5;
      }
      value5 = value5 + 1;
      value3 = value3 + 0x40;
    } while (value5 < value2);
  }
  if (value4 < value2) {
    *(uint8_t *)((uint64_t)value4 * 0x40 + 0x39 + *(int64_t *)(argument1 + 0x20)) = 0;
  }

  return value4;
}
}   // namespace f4m_141277b50

// @f4 0x141277c00
// HelpMessageManager::FindDataAndPreventCompletionEvent<BSFixedString>   helpmessagemanager.h:119
namespace f4m_141277c10 {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return this->size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();

    uint32_t uiData08;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class ControlsRemappedEvent;

class HelpMessageManager : public BSInputEventReceiver, public BSTEventSink<ControlsRemappedEvent> {
public:
    class Data {
    public:

        uint64_t uiData00;
        BSFixedString kMessage;  // +0x08
        uint8_t auiData10[0x29];
        bool bSendCompletionEvent;  // +0x39
        uint8_t auiData3A[6];
    };

    template <class T>
    uint32_t FindDataAndPreventCompletionEvent(const T& aTargetValue);

    uint64_t uiSingleton18;  // +0x18: BSTSingletonSDM base
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;  // +0x20
    uint32_t uiCurrentMessageIndex;  // +0x38
    int32_t iCurrentMessageGroup;  // +0x3C
    BSSpinLock HelpMessageArrayLock;  // +0x40
    bool QueueRefreshDescriptions;  // +0x48
};

// src: PC_PDB_2019 0x141277c10
template <>
uint32_t HelpMessageManager::FindDataAndPreventCompletionEvent<BSFixedString>(const BSFixedString& aTargetValue)
{
    BSAutoLock<BSSpinLock> kAutoLock(HelpMessageArrayLock);
    uint32_t uiFound = (uint32_t)-1;
    BSTArray<Data, BSTArrayHeapAllocator>& rActiveArray = ActiveArray;
    for (uint32_t uiIndex = 0; uiIndex < rActiveArray.GetSize() && uiFound == (uint32_t)-1; ++uiIndex) {
        if (ActiveArray[uiIndex].kMessage == aTargetValue)
            uiFound = uiIndex;
    }
    if (uiFound < rActiveArray.GetSize())
        ActiveArray[uiFound].bSendCompletionEvent = false;
    return uiFound;
}
}   // namespace f4m_141277c10

// @f4 0x141277cc0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::ForEach<<lambda_94bd1de932f707d9daa8c4a03bd20401> >   bstarray.h:676
namespace f4m_141277cd0 {
struct Element
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint8_t unknown010[0x20];
    uint32_t unknown030;
    uint8_t unknown034[0xC];
};

struct Container
{
    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

extern "C" uint32_t BGSMessage_GetConvertedDescription(void* object, uint8_t* buffer);

uint32_t BSTArray_ForEach(Container* container)
{
    Element* begin = container->count == 0 ? 0 : container->data;
    Element* end = container->count == 0 ? 0 : container->data + container->count;
    for (Element* element = begin; element != end; ++element)
    {
        if (element->unknown000)
            element->unknown030 = BGSMessage_GetConvertedDescription(element->unknown000, element->unknown010);
    }
    return 1;
}
}   // namespace f4m_141277cd0

// @f4 0x141277d20
// BGSLoadGameBuffer::LoadFormID<BGSMessage const >   bgsloadgamebuffer.h:123
namespace f4m_141277d30 {
// src: RTTI
class BGSMessage : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMessage; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSMessage** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMessage*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_141277d30

// @f4 0x141277da0
// HelpMessageManager::Data::Data
namespace f4m_141277db0 {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* HelpMessageManager_Data_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    BSFixedString_ctor_2((arg0 + 0x8), (arg1 + 0x8));
    BSFixedString_ctor_2((arg0 + 0x10), (arg1 + 0x10));
    BSFixedString_ctor_2((arg0 + 0x18), (arg1 + 0x18));
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = value10;
    uint8_t value11 = *reinterpret_cast<uint8_t*>((arg1 + 0x38));
    *reinterpret_cast<uint8_t*>((arg0 + 0x38)) = value11;
    uint8_t value12 = *reinterpret_cast<uint8_t*>((arg1 + 0x39));
    *reinterpret_cast<uint8_t*>((arg0 + 0x39)) = value12;
    return arg0;
}
}   // namespace f4m_141277db0

// @f4 0x141277e20
// HelpMessageManager::Data::Data   helpmessagemanager.h:73
namespace f4m_141277e30 {
struct BoundsRecord_141277e30 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    float minValue;              
    float maxValue;              
    float unk28;                 
    int32_t unk2c;               
    int32_t unk30;               
    int32_t unk34;               
    uint8_t flagA;               
    uint8_t flagB;               
};

void BSFixedString_ctor_3(void* object);

BoundsRecord_141277e30* HelpMessageManager_Data_ctor_2(BoundsRecord_141277e30* record)
{
    record->unk00 = 0;
    BSFixedString_ctor_3(&record->unk08);
    BSFixedString_ctor_3(&record->unk10);
    BSFixedString_ctor_3(&record->unk18);
    record->minValue = 3.402823466e+38f;
    record->maxValue = 3.402823466e+38f;
    record->unk28 = 0.0f;
    record->unk2c = -1;
    record->unk34 = 0;
    record->flagA = 1;
    record->flagB = 1;
    return record;
}
}   // namespace f4m_141277e30

// @f4 0x141277f30
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141277f40 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40_141277f40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_141277f40

// @f4 0x141277fa0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141277fb0 {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HelpMessageManager_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace f4m_141277fb0

// @f4 0x141277fe0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141277ff0 {
struct BSFixedString_FUN_141b41ca0
{
	const char* data;
};

void BSFixedString_ctor_3(BSFixedString_FUN_141b41ca0* self) throw();

struct Element_141277ff0
{
	Element_141277ff0() throw()
		: unk00(0)
	{
		BSFixedString_ctor_3(&name1);
		BSFixedString_ctor_3(&name2);
		BSFixedString_ctor_3(&name3);
		unk20 = 3.402823466e+38f;
		unk24 = 3.402823466e+38f;
		unk28 = 0.0f;
		unk2c = -1;
		unk34 = 0;
		flagA = true;
		flagB = true;
	}

	void* unk00;                            // 0x00
	BSFixedString_FUN_141b41ca0 name1;      // 0x08
	BSFixedString_FUN_141b41ca0 name2;      // 0x10
	BSFixedString_FUN_141b41ca0 name3;      // 0x18
	float unk20;                            // 0x20
	float unk24;                            // 0x24
	float unk28;                            // 0x28
	int32_t unk2c;                          // 0x2c
	uint32_t unk30;                         // 0x30
	uint32_t unk34;                         // 0x34
	bool flagA;                             // 0x38
	bool flagB;                             // 0x39
	char pad3a[6];
};

struct ElementArray_141277ff0
{
	void BSTArray_ConstructDefaultItems(uint32_t first, uint32_t count) throw();

	Element_141277ff0* data;
};

void ElementArray_141277ff0::BSTArray_ConstructDefaultItems(uint32_t first, uint32_t count) throw()
{
	Element_141277ff0* e = data + first;
	for (uint32_t i = 0; i < count; ++i, ++e)
		new (e) Element_141277ff0();
}
}   // namespace f4m_141277ff0

// @f4 0x141278070
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141278080 {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HelpMessageManager_DataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace f4m_141278080

// @f4 0x1412780b0
// BSTArray<HelpMessageManager::Data,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1412780c0 {
class BGSMessage;
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
};
class HelpMessageManager {
public:
    class Data {
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412780c0
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef HelpMessageManager::Data Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412780c0

// @f4 0x142ac8c20
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142ac8c30 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac8c30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac8c30
