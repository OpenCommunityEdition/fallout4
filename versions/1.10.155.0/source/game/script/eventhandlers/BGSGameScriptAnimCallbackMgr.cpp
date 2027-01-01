#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <stddef.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x1412c8d70
// GameScript::Internal::LatentAnimationCallback::Load   bgsgamescriptanimcallbackmgr.cpp:274
namespace f4m_1412c8d80 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
	{
		T* newPtr = a_rhs.ptr;
		T* old = ptr;
		if (newPtr != old) {
			if (newPtr)
				newPtr->IncRef();
			ptr = newPtr;
			if (old)
				old->DecRef();
		}
		return *this;
	}

	T* ptr;
};

class IStorage
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);  // 20
};

struct GlobalData
{
	uint8_t                         unk00;
	uint8_t                         unk01[0xAF];
	BSTSmartPointer<RefCountedBase> unkB0;  // B0
};

extern GlobalData* DAT_1458d3308;

class Loader
{
public:
	bool Internal_LatentAnimationCallback_Load(IStorage* a_storage);

	uint32_t                        unk00;  // 00
	uint32_t                        unk04;  // 04
	uint32_t                        unk08;  // 08
	BSTSmartPointer<RefCountedBase> unk10;  // 10
};

bool Loader::Internal_LatentAnimationCallback_Load(IStorage* a_storage)
{
	bool result;
	uint32_t first;
	if (a_storage->Read(4, &first) == 0) {
		unk04 = first;
		uint32_t second;
		if (a_storage->Read(4, &second) == 0) {
			unk08 = second;
			result = true;
		} else {
			result = false;
		}
	} else {
		result = false;
	}
	unk10 = DAT_1458d3308->unkB0;
	return result;
}
}   // namespace f4m_1412c8d80

// @f4 0x1412c90f0
// GameScript::Internal::AnimationEventCallback::Save   bgsgamescriptanimcallbackmgr.cpp:318
namespace f4m_1412c9100 {
struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
        void* data;
    };
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess = 0 };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        template <class T>
        void Write(const T& value)
        {
            memcpy(current, &value, sizeof(T));
            current += sizeof(T);
        }

    private:
        size_t capacity;
        MemoryManager::AutoScrapBuffer buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result;
        if (useStreamBuffer && streamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess)
                streamBuffer->Write(value);
        } else {
            result = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> streamBuffer;
    bool useStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return ptr; }
private:
    T* ptr;
};

namespace BSScript
{
    class Object;
    struct IHandleReaderWriter;

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage&, const IHandleReaderWriter&, bool) = 0;
        virtual bool LoadGame(const BSStorage&, const IHandleReaderWriter&, bool&, bool&) = 0;
        virtual void SaveVersionMismatch(BSStorage&) = 0;
        virtual unsigned short GetLoadVersion() const = 0;
        virtual void CleanupSave() = 0;
        virtual void CleanupLoad() = 0;
        virtual void DropAllRunningData() = 0;
        virtual uint64_t GetSaveHandleForObject(const Object*) const = 0;
    };
}

namespace GameScript
{
    namespace Internal
    {
        class AnimationEventCallback : public BSIntrusiveRefCounted
        {
        public:
            bool Save(const BSScript::IVMSaveLoadInterface& vm, BSStorage& storage) const;
        private:
            BSTSmartPointer<BSScript::Object> object;
        };

        // src: PC_PDB_2019 0x1412c9100
        bool AnimationEventCallback::Save(const BSScript::IVMSaveLoadInterface& vm, BSStorage& storage) const
        {
            return storage.Write(vm.GetSaveHandleForObject(object.get())) == BSStorageDefs::kSuccess;
        }
    }
}
}   // namespace f4m_1412c9100

// @f4 0x1412c92c0
// GameScript::Internal::AnimationEventCallback::DumpEventInformationToLog   bgsgamescriptanimcallbackmgr.cpp:352
namespace f4m_1412c92d0 {
// The object that owns the cached script error.  src: reasoned name
struct ScriptOwner {
    char pad00[8];   // 0x00
    void* state;     // 0x08
};

// The two values captured by the cached error's message callback.  src: reasoned name
struct ErrorCapture {
    void* request;       // 0x00
    ScriptOwner* owner;  // 0x08
};

// The cached error message object: a vtable, the captured values and the text.  src: RTTI
struct CachedErrorMessage {
    void* vtable;           // 0x00
    ErrorCapture* capture;  // 0x08
    void* text;             // 0x10
};

extern "C" void* BSScript_Object_GetHandle(void* state);
extern "C" int BSFixedString_QLength(void* value);
extern "C" bool BSScript_IsTypeOrParentType(void* left, void* right);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSFixedString_ctor(void* text);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* sink, void* message, uint32_t flags);
extern "C" void BSFixedString_dtor(void* object);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" char DAT_142d8e108[];

// Emits a cached script error for the request when the owner's state belongs to
// the expected object.  src: reasoned name
void Internal_AnimationEventCallback_DumpEventInformationToLog(ScriptOwner* self, void* request, void* expected, void* value, void* sink)
{
    if (self->state == NULL)
        return;

    if (BSScript_Object_GetHandle(self->state) != expected)
        return;

    if (BSFixedString_QLength(value) != 0) {
        if (!BSScript_IsTypeOrParentType(value, self->state))
            return;
    }

    ErrorCapture capture;
    capture.request = request;
    capture.owner = self;

    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = DAT_142d8e108;
    message.capture = &capture;
    BSFixedString_ctor(&message.text);

    BSScript_ErrorLogger_PostCachedError(sink, &message, 0);

    BSFixedString_dtor(&message.text);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412c92d0

// @f4 0x1412c9760
// GameScript::Internal::CallbackList::Save   bgsgamescriptanimcallbackmgr.cpp:404
namespace f4m_1412c9770 {
// src: PC_PDB_2019 0x141b41fe0 (BSFixedString::QString)
const char* BSFixedString_QString(const BSFixedString* string);

// src: PC_PDB_2019 (base of BSStorage and CallbackList)
class BSIntrusiveRefCounted {
    unsigned int refCount; // src: reasoned from the intrusive reference count
};

namespace BSStorageDefs {
    // src: PC_PDB_2019 (BSStorage::PrepareStreamBuffer)
    enum ErrorCode {
        kSuccess = 0 // src: reasoned from the success checks
    };

    enum SeekMode : int; // src: PC_PDB_2019 (BSMemStorage::Seek)

    // src: PC_PDB_2019 (BSStorage::upStreamBuffer)
    class StreamBuffer {
    public:
        // src: reasoned from the stream buffer's byte copy
        void WriteBytes(const char* bytes, unsigned int length)
        {
            if (length != 0) {
                memcpy_s(cursor, capacity - (cursor - buffer), bytes, length);
                cursor += length;
            }
        }

        // src: reasoned from the buffer's typed writes
        template <class T>
        void Write(T value)
        {
            *reinterpret_cast<T*>(cursor) = value;
            cursor += sizeof(T);
        }

    private:
        // src: reasoned from the buffer bounds and write position
        unsigned char* buffer;
        size_t capacity;
        unsigned char* cursor;
    };
}

// src: PC_PDB_2019 (CallbackList::Save storage parameter)
class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const; // src: PC_PDB_2019 (BSSystemFileStorage::GetSize)
    virtual size_t GetPosition() const; // src: reasoned from the storage interface
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const; // src: PC_PDB_2019 (BSMemStorage::Seek)
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* destination) const; // src: PC_PDB_2019 (BSMemStorage::Read)
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* source); // src: PC_PDB_2019 (BSMemStorage::Write)

    template <class T>
    BSStorageDefs::ErrorCode Write(T value); // src: PC_PDB_2019 0x1404447e0

    // src: reasoned from the storage's optional stream buffer
    bool HasStreamBuffer() const { return UseStreamBuffer && upStreamBuffer.get(); }
    BSStorageDefs::StreamBuffer& GetStreamBuffer() { return *upStreamBuffer; }

    BSStorageDefs::ErrorCode ReserveStreamBuffer(size_t size) { return PrepareStreamBuffer(size); }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size); // src: PC_PDB_2019 0x140466520

private:
    // src: PC_PDB_2019 (BSStorage layout)
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
    class IVMSaveLoadInterface; // src: PC_PDB_2019 (CallbackList::Save interface parameter)
}

namespace GameScript {
namespace Internal {
    // src: PC_PDB_2019 0x1412c8c60
    class LatentAnimationCallback {
    public:
        bool Save(BSStorage& arkStorage) const;
    };
}
}

// src: PC_PDB_2019 (CallbackList::kLatentCallbacks element type)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    bool operator!() const { return pointer == 0; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned from the stored callback pointer
};

// src: PC_PDB_2019 (CallbackList::kLatentCallbacks)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; } // src: reasoned from the element count
    const T* GetData() const { return static_cast<const T*>(data); }
};

namespace GameScript {
    // src: PC_PDB_2019 (event-map traversal at 0x1412ce090)
    struct SaveMapFunctor {
        bool succeeded;
        BSStorage& storage;
        const BSScript::IVMSaveLoadInterface& saveLoadInterface;
    };

    // src: reasoned from the event callback table's count and traversal
    struct EventCallbackTable {
        unsigned int GetSize() const { return capacity - freeCount; }

        unsigned int lastFree;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int availableIndex;
        const void* sentinel;
        void* allocatorData;
        void* entries;
    };

    // src: PC_PDB_2019 0x1412ce090 (BSTScatterTableBase::ForEachImpl)
    void BSTScatterTableBase_ForEachImpl(const EventCallbackTable* table, SaveMapFunctor& callback);

namespace Internal {
    // src: PC_PDB_2019 (CallbackList layout)
    class CallbackList : public BSIntrusiveRefCounted {
    public:
        bool Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    private:
        unsigned int uiSenderFormID;
        BSFixedString sEventName;
        typedef BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> LatentCallbackPtr;
        BSTArray<LatentCallbackPtr, BSTArrayHeapAllocator> kLatentCallbacks;

        // src: reasoned from the offset of the scatter table within kEventCallbacks
        struct EventCallbackMap {
            void* entryStorage;
            EventCallbackTable table;
        } kEventCallbacks;
    };
}
}

// src: PC_PDB_2019 0x1412c9770
bool GameScript::Internal::CallbackList::Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    {
        const char* eventName = BSFixedString_QString(&sEventName);
        const unsigned int eventNameLength = eventName ? static_cast<unsigned int>(strlen(eventName)) : 0;
        if (arkStorage.HasStreamBuffer()) {
            if (arkStorage.ReserveStreamBuffer(sizeof(eventNameLength) + eventNameLength) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            BSStorageDefs::StreamBuffer& streamBuffer = arkStorage.GetStreamBuffer();
            const unsigned int length = eventName ? static_cast<unsigned int>(strlen(eventName)) : 0;
            streamBuffer.Write(length);
            streamBuffer.WriteBytes(eventName, length);
        } else {
            if (arkStorage.Write(eventNameLength) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            if (eventNameLength != 0 &&
                arkStorage.Write(eventNameLength, reinterpret_cast<const unsigned char*>(eventName)) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
        }

        const unsigned int latentCount = kLatentCallbacks.GetSize();
        if (arkStorage.HasStreamBuffer()) {
            if (arkStorage.ReserveStreamBuffer(sizeof(latentCount)) != BSStorageDefs::kSuccess) {
                goto writeFailed;
            }
            arkStorage.GetStreamBuffer().Write(latentCount);
        } else if (arkStorage.Write(sizeof(latentCount), reinterpret_cast<const unsigned char*>(&latentCount)) != BSStorageDefs::kSuccess) {
            goto writeFailed;
        }

        const unsigned int callbackCount = kLatentCallbacks.GetSize();
        const LatentCallbackPtr* first = nullptr;
        if (callbackCount != 0) {
            first = kLatentCallbacks.GetData();
        }

        const LatentCallbackPtr* end = nullptr;
        if (callbackCount != 0) {
            end = kLatentCallbacks.GetData() + callbackCount;
        }
        for (const LatentCallbackPtr* callback = first; callback != end; ++callback) {
            if (!*callback || !(*callback)->Save(arkStorage)) {
                goto writeFailed;
            }
        }

        if (arkStorage.Write(kEventCallbacks.table.GetSize()) != BSStorageDefs::kSuccess) {
            goto writeFailed;
        }

        SaveMapFunctor callbackSaveFunctor = {true, arkStorage, akSaveLoadInterface};
        BSTScatterTableBase_ForEachImpl(&kEventCallbacks.table, callbackSaveFunctor);
        return callbackSaveFunctor.succeeded;
    }

// Q14: Keep a shared failure exit for buffered writes, direct writes, and callback saves.
writeFailed:
    return false;
}
}   // namespace f4m_1412c9770

// @f4 0x1412c9ec0
// GameScript::Internal::CallbackList::DumpEventInformationToLog   bgsgamescriptanimcallbackmgr.cpp:469
namespace f4m_1412c9ed0 {
uint64_t BSTScatterTableBase_ForEachImpl_2(uint64_t, uint64_t);

uint64_t Internal_CallbackList_DumpEventInformationToLog(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = BSTScatterTableBase_ForEachImpl_2((arg1 + 0x30), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_1412c9ed0

// @f4 0x1412ca0f0
// GameScript::Internal::AnimationCallbacks::ProcessEvent   bgsgamescriptanimcallbackmgr.cpp:513
namespace f4m_1412ca100 {
struct AnimationCallback {
    virtual ~AnimationCallback() throw();
    volatile long references;
};

struct CallbackName {
    char reserved[8];
    const void* name;
};

struct AnimationCallbackManager;
extern AnimationCallbackManager* DAT_145adc8f8;

void GameScript_AnimCallbackMgr_ProcessAnimationEvent(AnimationCallbackManager* manager, AnimationCallback* const* callback, const void* const* name) throw();

int Internal_AnimationCallbacks_ProcessEvent(AnimationCallback* callback, const CallbackName* registration) {
    AnimationCallback* const retained = callback;
    if (callback)
        _InterlockedIncrement(&callback->references);
    GameScript_AnimCallbackMgr_ProcessAnimationEvent(DAT_145adc8f8, &retained, &registration->name);
    if (callback) {
        if (_InterlockedDecrement(&callback->references) == 0)
            delete callback;
    }
    return 0;
}
}   // namespace f4m_1412ca100

// @f4 0x1412ca660
// GameScript::Internal::AnimationCallbacks::RemoveAllEvents   bgsgamescriptanimcallbackmgr.cpp:569
namespace f4m_1412ca670 {
// A script object smart pointer; the intrusive pointer is its first field.  // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// The callback scatter table begins at offset 0x18.  // src: PDB 1.10.155
struct AnimationCallbacks {
    char pad0[0x18];
    char kCallbackList;
};

void BSScript_Object_IncRef(void* pObject);                       // BSScript::Object::IncRef  // src: PDB 1.10.155
unsigned int BSScript_Object_DecRef(void* pObject);               // BSScript::Object::DecRef  // src: PDB 1.10.155
void BSScript_Object_dtor(void* pObject);                       // BSScript::Object::~Object  // src: PDB 1.10.155
void BSTScatterTableBase_ConditionalRemoveImpl(void* table, const void* functor);     // ConditionalRemoveImpl  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// GameScript::Internal::AnimationCallbacks::RemoveAllEvents  // src: PDB 1.10.155
void Internal_AnimationCallbacks_RemoveAllEvents(AnimationCallbacks* thisPtr, const ObjectSmartPointer* aspTargetObj)
{
    void* pPtr = aspTargetObj->pPtr;
    void* cleanupFunctor = pPtr;

    if (pPtr != nullptr)
        BSScript_Object_IncRef(pPtr);

    BSTScatterTableBase_ConditionalRemoveImpl(&thisPtr->kCallbackList, &cleanupFunctor);

    if (pPtr != nullptr && BSScript_Object_DecRef(pPtr) == 0)
    {
        BSScript_Object_dtor(pPtr);

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, pPtr, false);
    }
}
}   // namespace f4m_1412ca670

// @f4 0x1412caa40
// GameScript::Internal::AnimationCallbacks::Save   bgsgamescriptanimcallbackmgr.cpp:613
namespace f4m_1412caa50 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_1412caa50
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer_1412caa50* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_1412caa50* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript { class IVMSaveLoadInterface; }

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);

namespace Internal {

struct SaveMapFunctor_1412caa50
{
    bool bSuccess;                                  // 0x00
    BSStorage* pStorage;                            // 0x08
    const BSScript::IVMSaveLoadInterface* pInterface;   // 0x10
};

// BSTScatterTableBase<...BSFixedString, BSTSmartPointer<CallbackList>...>
struct CallbackTableBase_1412caa50
{
    uint32_t pad00;
    uint32_t uiCapacity;                            // 0x04
    uint32_t uiFreeCount;                           // 0x08
    uint32_t pad0c;
    void* pSentinel;                                // 0x10
    uint64_t pad18;
    void* pEntries;                                 // 0x20

    uint32_t size() const { return uiCapacity - uiFreeCount; }
    void ForEach(SaveMapFunctor_1412caa50& arFunctor) const { BSTScatterTableBase_ForEachImpl_3(arFunctor); }
    // ForEachImpl<GameScript::`anonymous namespace'::SaveMapFunctor<...> >
    void BSTScatterTableBase_ForEachImpl_3(SaveMapFunctor_1412caa50& arFunctor) const;
};

struct CallbackMapHead_1412caa50 { uint64_t pad; };

// BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable>
struct CallbackMap_1412caa50 : CallbackMapHead_1412caa50, CallbackTableBase_1412caa50
{
};

class AnimationCallbacks
{
public:
    bool Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    char pad00[0xc];
    unsigned int uiFormID;                          // 0x0c
    CallbackMap_1412caa50 kCallbackList;            // 0x10
};

// src: PC_PDB_2019 0x1412caa50
bool AnimationCallbacks::Save(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    if (WriteFormIDToSave(arkStorage, uiFormID))
    {
        uint32_t count = kCallbackList.size();
        if (arkStorage.Write(count) == BSStorageDefs::kNone)
        {
            SaveMapFunctor_1412caa50 kfunctor;
            kfunctor.bSuccess = true;
            kfunctor.pStorage = &arkStorage;
            kfunctor.pInterface = &akSaveLoadInterface;
            kCallbackList.ForEach(kfunctor);
            return kfunctor.bSuccess;
        }
    }
    return false;
}

}
}
}   // namespace f4m_1412caa50

// @f4 0x1412caee0
// GameScript::Internal::AnimationCallbacks::DumpEventInformationToLog   bgsgamescriptanimcallbackmgr.cpp:682
namespace f4m_1412caef0 {
uint64_t BSTScatterTableBase_ForEachImpl_4(uint64_t, uint64_t);

uint64_t Internal_AnimationCallbacks_DumpEventInformationToLog(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = BSTScatterTableBase_ForEachImpl_4((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_1412caef0

// @f4 0x1412cbbe0
// GameScript::AnimCallbackMgr::DumpEventInformationToLog   bgsgamescriptanimcallbackmgr.cpp:860
namespace f4m_1412cbbf0 {
struct BSString_1412cbbf0 {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor_1412cbbf0 {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args_1412cbbf0 {
    BSString_1412cbbf0* str;
    uint64_t a3;
    uint64_t a4;
    void* a5;
};

extern "C" {
extern void* DAT_142d8e0e0;
extern void* DAT_142d8e120;
void __fastcall BSStringT_SPrintF(BSString_1412cbbf0* s, void* fmt, void* a2);
void __fastcall BSScript_ICachedErrorMessage_ctor(Functor_1412cbbf0* fn);
void __fastcall BSFixedString_ctor(uint64_t* s);
void __fastcall BSScript_ErrorLogger_PostCachedError(void* a5, Functor_1412cbbf0* fn, uint32_t z);
void __fastcall BSFixedString_dtor(uint64_t* s);
void __fastcall BSScript_ICachedErrorMessage_dtor(Functor_1412cbbf0* fn);
void __fastcall BSTScatterTableBase_ForEachImpl_5(void* map, Args_1412cbbf0* args);
}

class AnimCallbackMgr_1412cbbf0 {
public:
    uint32_t f00;
    BSSpinLock lock;
    uint32_t f0c;
    uint64_t f10;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x1412cbbf0
void __fastcall AnimCallbackMgr_1412cbbf0::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString_1412cbbf0 str;
    str.data = 0;
    str.size = 0;
    BSStringT_SPrintF(&str, &DAT_142d8e0e0, a2);
    {
        void* argCopy = a2;
        Functor_1412cbbf0 fn;
        BSScript_ICachedErrorMessage_ctor(&fn);
        fn.vft = &DAT_142d8e120;
        fn.pArg = &argCopy;
        BSFixedString_ctor(&fn.f10);
        BSScript_ErrorLogger_PostCachedError(a5, &fn, 0);
        BSFixedString_dtor(&fn.f10);
        BSScript_ICachedErrorMessage_dtor(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args_1412cbbf0 args;
    args.str = &str;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    BSTScatterTableBase_ForEachImpl_5(map, &args);
}
}   // namespace f4m_1412cbbf0

// @f4 0x1412cc120
// GameScript::`anonymous namespace'::GetEventSources   bgsgamescriptanimcallbackmgr.cpp:81
namespace f4m_1412cc130 {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void AnimationSystemUtils_GetEventSourcePointersFromGraph(void* self, void* arg);

struct Cls_1412cc130 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

extern "C" void GameScript_GetEventSources(uint32_t id, Cls_1412cc130* self)
{
    if (self->unk08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    void* obj = TESForm_GetFormByNumericID(id);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x198 / 8])(obj);
        if (r != nullptr) {
            AnimationSystemUtils_GetEventSourcePointersFromGraph(obj, self);
        }
    }
}
}   // namespace f4m_1412cc130

// @f4 0x1412cc190
// GameScript::`anonymous namespace'::SendEventFunctor   bgsgamescriptanimcallbackmgr.cpp:158
namespace f4m_1412cc1a0 {
void Internal_AnimationEventCallback_Send(void* ptr);

int32_t GameScript_SendEventFunctor(void* unused, const void** value)
{
    if (*value != nullptr)
        Internal_AnimationEventCallback_Send(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_1412cc1a0

// @f4 0x1412cc1c0
// GameScript::`anonymous namespace'::GraphDeadFunctor   bgsgamescriptanimcallbackmgr.cpp:169
namespace f4m_1412cc1d0 {
void Internal_AnimationEventCallback_SendGraphDead(void* ptr);

int32_t GameScript_GraphDeadFunctor(void* unused, const void** value)
{
    if (*value != nullptr)
        Internal_AnimationEventCallback_SendGraphDead(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_1412cc1d0

// @f4 0x1412cc210
// <lambda_3dbd811ff149bd5578ab6a4d127170a7>::operator()   bgsgamescriptanimcallbackmgr.cpp:358
namespace f4m_1412cc220 {
// src: PC_PDB_2019 0x1412cc220
// <lambda>::operator()(BSFixedString& arMessage) from Game/Script/EventHandlers/BGSGameScriptAnimCallbackMgr.cpp:
// builds the "is registered for animation event" debug line for one script registration.

extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142d8e0a0[];   // "%s%s is registered for animation event %s coming from %s (%08X)"

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    const char* pData;
};

namespace BSScript
{
class Object
{
public:
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abQuoteStrings) const;
};
}

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;
};

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol, the in-place buffer allocation policy)
class FixedLengthMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>): fixed buffer, then the string fields
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T Buffer[N];        // 000
    T* pString;         // 400
    uint16_t sLen;      // 408
    uint16_t sMaxLen;   // 40a
};

// The script object registered for an animation event of a form.
struct AnimEventRegistration
{
    void* pOwner;                       // 00
    BSScript::Object* pObject;          // 08
    unsigned int uiFormID;              // 10
    BSFixedString strEventName;         // 18
};

// The lambda's captures: the line prefix by value, the registration by reference.
struct AnimEventRegistrationPrinter
{
    const char* pPrefix;                        // 00
    const AnimEventRegistration* pRegistration; // 08

    void operator()(BSFixedString& arMessage) const;
};

// src: PC_PDB_2019 0x1412cc220
void AnimEventRegistrationPrinter::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    pRegistration->pObject->CastToString(buffer, 1024, false);
    TESForm* pForm = TESForm::GetFormByNumericID(pRegistration->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> message;
    const char* pobjName = pForm ? pForm->GetFormEditorID() : "<null form>";
    const char* pEventName = pRegistration->strEventName.QString();
    message.SPrintF(DAT_142d8e0a0, pPrefix, buffer, pEventName,
                    pobjName, pRegistration->uiFormID);
    arMessage = message.c_str();
}
}   // namespace f4m_1412cc220

// @f4 0x1412cc330
// <lambda_ef3d62ce8aeebf55b75de341adafabcb>::operator()   bgsgamescriptanimcallbackmgr.cpp:471
namespace f4m_1412cc340 {
void Internal_AnimationEventCallback_DumpEventInformationToLog(char*, char*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ef3d62ce_op_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value5 = *reinterpret_cast<char**>(arg0);
        Internal_AnimationEventCallback_DumpEventInformationToLog(value1, value5, value4, value3, value2);
    }
    return 1;
}
}   // namespace f4m_1412cc340

// @f4 0x1412cc380
// <lambda_8a637895bd8ca3a5c3284d54d80c541b>::operator()   bgsgamescriptanimcallbackmgr.cpp:487
namespace f4m_1412cc390 {
void BSTEventSource_RegisterSink(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_8a637895_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        BSTEventSource_RegisterSink(arg1, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc390

// @f4 0x1412cc3c0
// <lambda_b2911cc295ca863163c73f740cbc7158>::operator()   bgsgamescriptanimcallbackmgr.cpp:501
namespace f4m_1412cc3d0 {
void BSTEventSource_UnregisterSink(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_b2911cc2_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        BSTEventSource_UnregisterSink(arg1, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc3d0

// @f4 0x1412cc410
// <lambda_5a78c15443ddf9d8e1f58125a5c5f127>::operator()   bgsgamescriptanimcallbackmgr.cpp:657
namespace f4m_1412cc420 {
// Applies the operation to the argument.  src: reasoned name
extern "C" void BSTEventSource_RegisterSink(void* a1, void* a2);

// The operation's arguments.  src: reasoned name
struct Args
{
    unsigned char* m_p0;  // 0x00
    void* m_p8;           // 0x08
};

// Runs the operation when an argument is present.
// src: reasoned name
int lambda_5a78c154_op_call(Args* a1, void* a2)
{
    if (a2 != NULL)
    {
        *a1->m_p0 = 1;
        BSTEventSource_RegisterSink(a2, a1->m_p8);
    }
    return 1;
}
}   // namespace f4m_1412cc420

// @f4 0x1412cc470
// <lambda_29f1d85294e4071ffad3221158c6a7e6>::operator()   bgsgamescriptanimcallbackmgr.cpp:684
namespace f4m_1412cc480 {
void BSTScatterTableBase_ForEachImpl_2(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_29f1d852_op_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f0 = value2;
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value3;
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value5;
        BSTScatterTableBase_ForEachImpl_2((value1 + 0x30), &out1);
    }
    return 1;
}
}   // namespace f4m_1412cc480

// @f4 0x1412cc4d0
// <lambda_ebcbc74021748f8cba1e257c1db08402>::operator()   bgsgamescriptanimcallbackmgr.cpp:846
namespace f4m_1412cc4e0 {
char* BSTObjectArena_Reserve(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ebcbc740_op_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = BSTObjectArena_Reserve(value1);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(result2) = value3;
        char* value4 = *reinterpret_cast<char**>(arg2);
        if (value4 != 0) {
            long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value4 + 0x8)));
        }
    }
    return 1;
}
}   // namespace f4m_1412cc4e0

// @f4 0x1412cc520
// <lambda_845510b31e7011c8184d72d6539c2786>::operator()   bgsgamescriptanimcallbackmgr.cpp:866
namespace f4m_1412cc530 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_845510b3_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sAnimation Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_1412cc530

// @f4 0x1412cc5b0
// <lambda_c20c7763b0f0b00dcc7e8f7b85bb9b9a>::operator()   bgsgamescriptanimcallbackmgr.cpp:874
namespace f4m_1412cc5c0 {
void BSTScatterTableBase_ForEachImpl_4(char*, void*, char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c20c7763_op_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : DAT_142c4bb83;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f8 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f10 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f18 = value7;
        BSTScatterTableBase_ForEachImpl_4((value1 + 0x18), &out1, arg2, value1);
    }
    return 1;
}
}   // namespace f4m_1412cc5c0

// @f4 0x1412cc650
// <lambda_af847409908eb0c00274e4428f8b0168>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412cc660 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_af847409_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412cc660

// @f4 0x1412cc6d0
// <lambda_164938026ceddcc2921dc6a09dfe7c08>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412cc6e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_16493802_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412cc6e0

// @f4 0x1412cc990
// <lambda_cdb2ef706f698becf2a1ec504a92de0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412cc9a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cdb2ef70_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412cc9a0

// @f4 0x1412cc9e0
// <lambda_cdb2ef706f698becf2a1ec504a92de0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412cc9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cdb2ef70(ManagedObject* const& object)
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
}   // namespace f4m_1412cc9f0

// @f4 0x1412cca60
// <lambda_7188bea6db62a8fe55b43b204050e284>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412cca70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7188bea6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412cca70

// @f4 0x1412cca80
// <lambda_7188bea6db62a8fe55b43b204050e284>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412cca90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_7188bea6(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1412cca90

// @f4 0x1412ccab0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_1412ccac0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1412ccac0

// @f4 0x1412ccb80
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412ccb90 {
void BSFixedString_ctor_2(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_2((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412ccb90

// @f4 0x1412ccbd0
// std::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0><GameScript::`anonymous namespace'::Anima   xrefwrap:317
namespace f4m_1412ccbe0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_2(uint64_t* destination, uint64_t* source);

Object* std_Callable_base_ctor(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSFixedString_ctor_2(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace f4m_1412ccbe0

// @f4 0x1412ccc10
// std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0><GameScript::`anonymous namespace'::Animati   xrefwrap:415
namespace f4m_1412ccc20 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_ctor
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_ctor(const std_Callable_obj_ctor& aOther);
};

std_Callable_obj_ctor::std_Callable_obj_ctor(const std_Callable_obj_ctor& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412ccc20

// @f4 0x1412ccc50
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412ccc60 {
void BSFixedString_ctor_2(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor_2(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_2((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412ccc60

// @f4 0x1412ccca0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412cccb0 {
void BSFixedString_ctor_2(char*, char*);
extern char DAT_142d8e138[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* std_Func_impl_ctor_3(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8e138;
    char* v1 = *reinterpret_cast<char**>(p1);
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x8)) = v1;
    BSFixedString_ctor_2((p0 + 0x10), (p1 + 0x8));
    char* v3 = *reinterpret_cast<char**>((p1 + 0x10));
    *reinterpret_cast<char**>((p0 + 0x18)) = v3;
    return p0;
}
}   // namespace f4m_1412cccb0

// @f4 0x1412cccf0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::AnimationEventArgu   bstscrapfunction.h:74
namespace f4m_1412ccd00 {
void BSCore_CreateThreadScrapFunction(void* apThis);

void* BSTThreadScrapFunction_ctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction(apThis);
	return apThis;
}
}   // namespace f4m_1412ccd00

// @f4 0x1412ccd10
// std::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0><GameScript::`anonymous namespace'::Anima   xrefwrap:317
namespace f4m_1412ccd20 {
// Copy constructor of a 24-byte record: a pointer, a fixed string and a second pointer.
// src: reasoned name unknown; kept as the placeholder.

struct FixedString1412ccd20 {
    const char* data;
};

struct Record1412ccd20 {
    void* unk00;
    FixedString1412ccd20 name;
    void* unk10;
};

void BSFixedString_ctor_2(FixedString1412ccd20* string, const FixedString1412ccd20* other);   // fixed-string copy

Record1412ccd20* std_Callable_base_ctor_2(Record1412ccd20* record, const Record1412ccd20* other)
{
    record->unk00 = other->unk00;
    BSFixedString_ctor_2(&record->name, &other->name);
    record->unk10 = other->unk10;
    return record;
}
}   // namespace f4m_1412ccd20

// @f4 0x1412ccd50
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::`anonymous namespace'::AnimationEventArguments,BSTThreadScrapSTL   functional:618
namespace f4m_1412ccd60 {
void std_Func_class_Do_alloc(char*, char*, uint64_t*);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    std_Func_class_Do_alloc(arg0, arg3, &out1);
    BSFixedString_dtor((arg3 + 0x8));
    return arg0;
}
}   // namespace f4m_1412ccd60

// @f4 0x1412ccdb0
// BSCRC32::CRC<BSScript::Object *>   bscrc32.h:107
namespace f4m_1412ccdc0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1412ccdc0

// @f4 0x1412ccdd0
// BSCRC32::CRC<BSScript::Object *>   bscrc32.h:96
namespace f4m_1412ccde0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1412ccde0

// @f4 0x1412cce10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:606
namespace f4m_1412cce20 {
struct RefObj_1412cce20 {
    virtual ~RefObj_1412cce20();
    volatile long refCount;
};

struct SmartPtr_1412cce20 {
    RefObj_1412cce20* ptr;
    __forceinline ~SmartPtr_1412cce20() {
        RefObj_1412cce20* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_1412cce20 {
    uint32_t key;
    SmartPtr_1412cce20 value;
    ScatterEntry_1412cce20* next;
    __forceinline ~ScatterEntry_1412cce20() { next = 0; }
};

struct AlwaysMatch_1412cce20 {};

struct ScatterTable_1412cce20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412cce20* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_1412cce20* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1412cce20* pred);
};

// src: PC_PDB_2019 0x1412cce20
bool ScatterTable_1412cce20::ConditionalRemoveAt(ScatterEntry_1412cce20* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_1412cce20* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1412cce20* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1412cce20* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1412cce20* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_1412cce20();
                    } else {
                        cur->~ScatterEntry_1412cce20();
                        memcpy_s(cur, sizeof(ScatterEntry_1412cce20), next, sizeof(ScatterEntry_1412cce20));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412cce20

// @f4 0x1412ccf30
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:606
namespace f4m_1412ccf40 {
extern "C" {
void* __fastcall BSTScatterTableEntry_scalar_deleting_destructor(void*, uint32_t);
}

struct RmEntry {
    uint64_t key;
    uint8_t val[8];
    RmEntry* next;
    __forceinline void DestroyEntry() {
        BSTScatterTableEntry_scalar_deleting_destructor(this, 0);
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1412ccf40
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint64_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint64_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412ccf40

// @f4 0x1412cd150
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1200
namespace f4m_1412cd160 {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct BSAnimationGraphEvent;
class ScrapHeap;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr) { if (apPtr) _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); return apPtr; }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            RefManager<T>::Acquire(aOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* const& source = aRhs.pPtr;
        T* pNew = source;
        T* pOld = pPtr;
        if (source != pOld)
        {
            if (pNew) RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    ScrapHeap* uiUnknown00;   // meaning unknown
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        char uiUnknown00[sizeof(T) * N];   // meaning unknown. Storage for N objects constructed by Add
        Page* uiUnknown100;   // meaning unknown
    };

    unsigned int Add(const T& aItem)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(aItem);
        return Size - 1;
    }

private:
    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->uiUnknown00 + sizeof(pCurr->uiUnknown00))
        {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->uiUnknown100;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->uiUnknown100 = 0;
                *ppTail = pPage;
                ppTail = &pPage->uiUnknown100;
            }
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        ++Size;
        char* pSlot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pSlot;
    }

    Page* pHead;           // +08
    Page** ppTail;         // +10
    Page* pCurr;           // +18
    Page* pAvail;          // +20
    char* pCurrAddPos;     // +28
    char* pCurrHeadPos;    // +30
    unsigned int Size;     // +38
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    bool empty() const { return uiSize == uiFree; }
    unsigned int size() const { return uiSize - uiFree; }
    unsigned int QSize() const { return uiSize; }

    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    entry_type* pTerminator;                   // +10
};

namespace GameScript { namespace { class CleanupCallbacksFunctor; } }

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct Iterator
    {
        static bool IsEmptySlot(const entry_type* apEntry, const entry_type* apLast) { return apEntry < apLast && !apEntry->pNext; }
        Iterator() : uiUnknown00(0), uiUnknown08(0) {}
        Iterator(entry_type* apTable, unsigned int auiSize)
        {
            entry_type* pFirst = 0;
            entry_type* pLast = 0;
            if (apTable)
            {
                pLast = apTable + auiSize;
                pFirst = apTable;
                while (IsEmptySlot(pFirst, pLast))
                    ++pFirst;
            }
            uiUnknown00 = pFirst;
            uiUnknown08 = pLast;
        }
        Iterator& operator=(const Iterator& aRhs)
        {
            if (this != &aRhs)
            {
                uiUnknown00 = aRhs.uiUnknown00;
                uiUnknown08 = aRhs.uiUnknown08;
            }
            return *this;
        }
        Iterator& operator++()
        {
            while (++uiUnknown00 < uiUnknown08 && !uiUnknown00->pNext)
            {
            }
            return *this;
        }
        bool operator!=(const Iterator& aRhs) const { return uiUnknown00 != aRhs.uiUnknown00; }
        entry_type* operator->() const { return uiUnknown00; }

        entry_type* uiUnknown00;   // meaning unknown
        entry_type* uiUnknown08;   // meaning unknown
    };

protected:
    Iterator RemoveAtImpl(const Iterator& curr)
    {
        entry_type* pEntry = curr.uiUnknown00;
        entry_type* pNextPos = pEntry;
        if (pEntry)
        {
            entry_type* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pTerminator)
                {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->Key, 0);
                    entry_type* pPrev = &pTable[uiHash & (this->uiSize - 1)];
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = this->pTerminator;
                    }
                    pNext = pEntry;
                    ++pNextPos;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pNextPos;
                }
                pNext->~entry_type();
                ++this->uiFree;
            }
            while (Iterator::IsEmptySlot(pNextPos, curr.uiUnknown08))
                ++pNextPos;
        }
        Iterator result;
        result.uiUnknown00 = pNextPos;
        result.uiUnknown08 = curr.uiUnknown08;
        return result;
    }

    friend class GameScript::CleanupCallbacksFunctor;
    template <class Functor> void ConditionalRemoveImpl(Functor& aFunctor);
    template <class Functor> void ConditionalRemoveImpl(const Functor& aFunctor);

    entry_type* pTable;                        // +20
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();

        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        void IncRef();
        unsigned int DecRef();
    };
}

namespace BSContainer { enum ForEachResult : int; }

namespace GameScript
{
    namespace Internal
    {
        class CallbackList;

        class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
        {
        public:
            virtual ~AnimationCallbacks();
            unsigned int uiFormID;

            BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kCallbackList;
        };
    }

    namespace
    {
        class CleanupListFunctor
        {
        public:
            BSScript::Object* uiUnknown00;   // meaning unknown
        };
    }
}

// Defined elsewhere in this unit.
template <>
template <>
void BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >::BSTScatterTableBase::ConditionalRemoveImpl<
    GameScript::CleanupListFunctor>(const GameScript::CleanupListFunctor& aFunctor);

namespace GameScript
{
    namespace
    {
        class CleanupCallbacksFunctor
        {
        public:
            BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks>& rValue, bool& bRemove)
            {
                const auto pCallbacks = rValue.pPtr;
                {
                    const auto pObject = uiUnknown40.pPtr;
                    const CleanupListFunctor kListFunctor = { pObject };
                    if (pObject)
                        pObject->IncRef();
                    pCallbacks->kCallbackList.ConditionalRemoveImpl(kListFunctor);
                    if (pObject && !pObject->DecRef())
                        delete pObject;
                }
                const auto& rTable = rValue.pPtr->kCallbackList;
                if (rTable.size() == 0)
                {
                    uiUnknown00.Add(rValue);
                    bRemove = true;
                }
                else
                {
                    bRemove = false;
                }
                return static_cast<BSContainer::ForEachResult>(1);
            }

            BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32> uiUnknown00;   // meaning unknown
            BSTSmartPointer<BSScript::Object> uiUnknown40;   // meaning unknown
        };
    }
}

typedef BSTScatterTableEntry<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage> CallbacksEntry;
typedef BSTScatterTableTraits<unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<CallbacksEntry>, 8> CallbacksTraits;

// src: PC_PDB_2019 0x1412cd160
template <>
template <>
void BSTScatterTableBase<CallbacksTraits>::ConditionalRemoveImpl(GameScript::CleanupCallbacksFunctor& aFunctor)
{
    Iterator curr(pTable, uiSize);
    Iterator last;
    last.uiUnknown00 = pTable ? pTable + uiSize : 0;
    last.uiUnknown08 = last.uiUnknown00;
    while (curr != last)
    {
        bool bRemove = false;
        aFunctor(curr->Key, curr->Value, bRemove);
        if (bRemove)
        {
            curr = RemoveAtImpl(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_1412cd160

// @f4 0x1412cd440
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1181
namespace f4m_1412cd450 {
namespace GameScript {
namespace Internal {
struct CallbackList {
    volatile long uiRefCount;
    char pad04[0x1c];
    long kLatentCallbacks_iSize;
    char pad24[0x10];
    unsigned int kEventCallbacks_uiSize;
    unsigned int kEventCallbacks_uiFree;
};
}
}

using GameScript::Internal::CallbackList;

void Internal_CallbackList_RemoveEvent(CallbackList* list, const void* targetObj);
void BSCRC32_GenerateCRC(unsigned int& hash, const void* data, unsigned int seed);
void* Internal_CallbackList_scalar_deleting_destructor(CallbackList* list, unsigned int flags);
void BSFixedString_dtor(BSFixedString* str);
void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);

struct CallbackPtr {
    CallbackList* pObject;

    CallbackPtr& operator=(const CallbackPtr& rhs) {
        CallbackList* pNew = rhs.pObject;
        CallbackList* pOld = pObject;
        if (pNew != pOld) {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                Internal_CallbackList_scalar_deleting_destructor(pOld, 1);
        }
        return *this;
    }

    void Release() {
        CallbackList* pOld = pObject;
        if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
            Internal_CallbackList_scalar_deleting_destructor(pOld, 1);
    }
};

struct CleanupListFunctor {
    void* spTargetObj;

    unsigned int operator()(const BSFixedString&, CallbackPtr& value, bool& bShouldDelete) const {
        Internal_CallbackList_RemoveEvent(value.pObject, &spTargetObj);
        CallbackList* list = value.pObject;
        if (list->kLatentCallbacks_iSize == 0 && (list->kEventCallbacks_uiSize - list->kEventCallbacks_uiFree) == 0)
            bShouldDelete = true;
        return 1;
    }
};

struct CallbackEntry {
    BSFixedString key;
    CallbackPtr value;
    CallbackEntry* next;
};

struct ScatterCursor {
    CallbackEntry* p;
    CallbackEntry* limit;
    ScatterCursor() : p(0), limit(0) {}
};

static inline bool IsEmpty(CallbackEntry* p, CallbackEntry* end) {
    return p < end && !p->next;
}

static inline CallbackEntry* Seek(CallbackEntry* p, CallbackEntry* end) {
    while (IsEmpty(p, end))
        ++p;
    return p;
}

struct CallbackScatterTable {
    unsigned int policy;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    CallbackEntry* sentinel;
    void* allocator;
    CallbackEntry* pTable;

    void BSTScatterTableBase_ConditionalRemoveImpl(const CleanupListFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412cd450
void CallbackScatterTable::BSTScatterTableBase_ConditionalRemoveImpl(const CleanupListFunctor& aFunctor) {
    CallbackEntry* first = 0;
    CallbackEntry* bound = 0;
    if (pTable) {
        bound = pTable + capacity;
        first = Seek(pTable, bound);
    }
    ScatterCursor iter;
    iter.p = first;
    iter.limit = bound;
    CallbackEntry*& curr = iter.p;
    CallbackEntry* limit = iter.limit;
    CallbackEntry* end = pTable ? pTable + capacity : 0;

    while (curr != end) {
        bool bShouldDelete = false;
        aFunctor(curr->key, curr->value, bShouldDelete);
        if (bShouldDelete) {
            CallbackEntry* following = curr;
            if (curr) {
                CallbackEntry* next = curr->next;
                if (next) {
                    CallbackEntry* removed;
                    if (next == sentinel) {
                        unsigned int hash;
                        BSCRC32_GenerateCRC(hash, curr->key.pData, 0);
                        CallbackEntry* chain = pTable + (hash & (capacity - 1));
                        if (chain != curr) {
                            while (chain->next != curr)
                                chain = chain->next;
                            chain->next = sentinel;
                        }
                        removed = curr;
                    } else {
                        BSFixedString_op_assign(&curr->key, &next->key);
                        curr->value = next->value;
                        curr->next = next->next;
                        removed = next;
                        if (next >= curr)
                            goto clearEntry;
                    }
                    ++following;
                clearEntry:
                    removed->next = 0;
                    removed->value.Release();
                    BSFixedString_dtor(&removed->key);
                    ++freeCount;
                }
                following = Seek(following, limit);
            }
            curr = following;
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace f4m_1412cd450

// @f4 0x1412cd640
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::ConstructItems<GameScript::AnimCallbackMgr::AnimEvent const &>   bstarray.inl:1352
namespace f4m_1412cd650 {
// A one-pointer string value whose copy constructor is out of line.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    void* data;
};

// One array element: a 32-bit value and a string.  src: reasoned name
struct ArrayElement {
    ArrayElement(const ArrayElement& other) : value(other.value), text(other.text) {}

    uint32_t value;       // +0x00
    char pad04[4];        // +0x04
    BSFixedString text;   // +0x08
};

// The array that receives the elements.  src: reasoned name
struct ElementArray {
    ArrayElement* data;  // +0x00
};

// Fills count elements from the given value.  src: reasoned name
void FillElements(ElementArray* self, uint32_t index, uint32_t count, const ArrayElement* value)
{
    ArrayElement* dest = &self->data[index];
    if (count == 0)
        return;

    uint64_t remaining = count;
    do {
        if (dest != NULL)
            new (dest) ArrayElement(*value);
        ++dest;
    } while (--remaining != 0);
}
}   // namespace f4m_1412cd650

// @f4 0x1412cd6e0
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::`anonymous namespace'::AnimationEventArguments>   bstscrapfunction.h:51
namespace f4m_1412cd6f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8e138[];

void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void BSFixedString_ctor_2(void*, void*);
void* ScrapHeap_Allocate(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct AnimationEventArguments {
    void* pSender;
    void* sEventName;
    void* rVM;
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

struct Object3 {
    virtual void vf0();
    virtual void* vf1(ReturnedFunction*);
    virtual void vf2();
    virtual void* vf3();
    virtual void vf4(void*);
};

static inline Object3* ConstructImpl(Object3* impl, AnimationEventArguments* tmp)
{
    ((void**)impl)[0] = (void*)DAT_142d8e138;
    ((void**)impl)[1] = tmp->pSender;
    BSFixedString_ctor_2((uint8_t*)impl + 0x10, &tmp->sEventName);
    ((void**)impl)[3] = tmp->rVM;
    return impl;
}

ReturnedFunction BSCore_CreateThreadScrapFunction(AnimationEventArguments&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    AnimationEventArguments tmp;
    FunctionStorage storage;

    zero.value = 0;

    tmp.pSender = arFunctor.pSender;
    BSFixedString_ctor_2(&tmp.sEventName, &arFunctor.sEventName);
    tmp.rVM = arFunctor.rVM;

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    Object3* mem = (Object3*)ScrapHeap_Allocate(heap, 0x28, 8);
    Object3* impl = mem ? ConstructImpl(mem, &tmp) : 0;

    BSFixedString_dtor(&tmp.sEventName);

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (Object3*)&storage) {
        void* moved = impl->vf1(&result);
        result.p18 = (__int64)moved;
        impl->vf4(0);
        return result;
    }

    result.p18 = (__int64)impl;
    return result;
}
}   // namespace f4m_1412cd6f0

// @f4 0x1412cd870
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::ForEach<<lambda_5a78c15443ddf9d8e1f58125a5c5f127> >   bstarray.h:700
namespace f4m_1412cd880 {
// For every non-null element of the array: records that one was seen and calls BSTEventSource_RegisterSink with the captured
// argument. Returns 1. Real name unknown.

struct Element1412cd880;
void BSTEventSource_RegisterSink(Element1412cd880* element, void* argument);

struct ScrapArray1412cd880
{
    Element1412cd880** begin() { Element1412cd880** p = 0; if (size) p = data; return p; }
    Element1412cd880** end() { Element1412cd880** p = 0; if (size) p = data + size; return p; }

    void* heap;                  // 00
    Element1412cd880** data;     // 08
    uint32_t capacity;           // 10
    uint32_t unk14;              // 14
    uint32_t size;               // 18
};

struct Captures1412cd880
{
    bool* found;
    void* argument;
};

int BSTArray_ForEach(ScrapArray1412cd880& elements, const Captures1412cd880& captures)
{
    for (Element1412cd880** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        Element1412cd880* element = *it;
        if (element) {
            *captures.found = true;
            BSTEventSource_RegisterSink(element, captures.argument);
        }
    }
    return 1;
}
}   // namespace f4m_1412cd880

// @f4 0x1412cd8e0
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::ForEach<<lambda_8a637895bd8ca3a5c3284d54d80c541b> >   bstarray.h:712
namespace f4m_1412cd8f0 {
class Visitor;

extern "C" void BSTEventSource_RegisterSink(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_2(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            BSTEventSource_RegisterSink(item, visitor);
    }
    return 1;
}
}   // namespace f4m_1412cd8f0

// @f4 0x1412cd940
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::ForEach<<lambda_b2911cc295ca863163c73f740cbc7158> >   bstarray.h:700
namespace f4m_1412cd950 {
class Visitor;

extern "C" void BSTEventSource_UnregisterSink(void* element, Visitor* visitor);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_3(Visitor* const& visitor);

    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_3(Visitor* const& visitor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            BSTEventSource_UnregisterSink(item, visitor);
    }
    return 1;
}
}   // namespace f4m_1412cd950

// @f4 0x1412cd9d0
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::SaveArrayFunctor<BSTSmartPoi   bstarray.h:688
namespace f4m_1412cd9e0 {
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback>,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::SaveArrayFunctor<...> >
// src: PC_PDB_2019 0x1412cd9e0
class BSStorage;
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

namespace GameScript {
namespace Internal {
class LatentAnimationCallback
{
public:
    bool Save(BSStorage& arStorage) const;
};
}

template <class T> class SaveArrayFunctor_1412cd9e0
{
public:
    bool bSuccess;
    BSStorage* pStorage;
    BSContainer::ForEachResult operator()(const T& akItem)
    {
        bSuccess = bSuccess && akItem && akItem->Save(*pStorage);
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback> CallbackPtr_1412cd9e0;

struct CallbackArray_1412cd9e0
{
    CallbackPtr_1412cd9e0* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    const CallbackPtr_1412cd9e0* begin() const { return uiSize == 0 ? NULL : pData; }
    const CallbackPtr_1412cd9e0* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_ForEach_4(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr_1412cd9e0>& functor) const;
};

BSContainer::ForEachResult CallbackArray_1412cd9e0::BSTArray_ForEach_4(GameScript::SaveArrayFunctor_1412cd9e0<CallbackPtr_1412cd9e0>& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const CallbackPtr_1412cd9e0* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1412cd9e0

// @f4 0x1412cdaa0
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_1412cdab0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
}

namespace GameScript {
namespace Internal {
// A script's animation event callback.  src: RTTI
class AnimationEventCallback;
}
}

// A hash table: script objects to animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimEventTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_6(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimEventTable::BSTScatterTableBase_ForEachImpl_6<BSContainer::ForEachResult(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&)>(BSContainer::ForEachResult (&functor)(BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>&))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdab0

// @f4 0x1412cdb40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1505
namespace f4m_1412cdb50 {
// One slot of a scatter table: key, value and the chain link (null when the slot is free).
template <class Value>
struct ScatterEntry_1412cdb50 {
    uint64_t key;
    Value* value;
    ScatterEntry_1412cdb50* next;
};

// Walks the occupied slots of a scatter table.
template <class Value>
struct ScatterIterator_1412cdb50 {
    typedef ScatterEntry_1412cdb50<Value> Entry;

    ScatterIterator_1412cdb50(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    ScatterIterator_1412cdb50& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }
    Entry* operator->() const { return current; }

    Entry* current;
    Entry* end;
};

template <class Value>
struct ScatterTable_1412cdb50 {
    typedef ScatterEntry_1412cdb50<Value> Entry;
    typedef ScatterIterator_1412cdb50<Value> Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Item_1412cdb50;

// The four values handed to every item.
struct Visitor_1412cdb50 {
    uint64_t arg0;
    uint64_t arg1;
    uint64_t arg2;
    uint64_t arg3;
};

void Internal_AnimationEventCallback_DumpEventInformationToLog(Item_1412cdb50* item, uint64_t arg0, uint64_t arg1, uint64_t arg2, uint64_t arg3);

struct Group_1412cdb50 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterTable_1412cdb50<Item_1412cdb50> items;
};

// Calls Internal_AnimationEventCallback_DumpEventInformationToLog on every item of every group in the table.
void BSTScatterTableBase_ForEachImpl_4(ScatterTable_1412cdb50<Group_1412cdb50>* groups, Visitor_1412cdb50 visitor)
{
    ScatterTable_1412cdb50<Group_1412cdb50>::Iterator group = groups->begin();
    ScatterEntry_1412cdb50<Group_1412cdb50>* lastGroup = groups->end();
    for (; group != lastGroup; ++group) {
        if (group->value) {
            Visitor_1412cdb50 copy = visitor;
            ScatterTable_1412cdb50<Item_1412cdb50>& items = group->value->items;
            ScatterTable_1412cdb50<Item_1412cdb50>::Iterator item = items.begin();
            ScatterEntry_1412cdb50<Item_1412cdb50>* lastItem = items.end();
            for (; item != lastItem; ++item) {
                if (item->value) {
                    Internal_AnimationEventCallback_DumpEventInformationToLog(item->value, copy.arg0, copy.arg1, copy.arg2, copy.arg3);
                }
            }
        }
    }
}
}   // namespace f4m_1412cdb50

// @f4 0x1412cdce0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1505
namespace f4m_1412cdcf0 {
extern "C" {
extern const unsigned char DAT_142c4bb83[];
void BSTScatterTableBase_ForEachImpl_4(void* aTable, void* aFunctor);
}

struct AnimCallbackEntry;

struct AnimationCallbacks {
    char pad[0x18];
    void* kCallbackList;
};

struct AnimCallbackEntry {
    unsigned int key;
    AnimationCallbacks* value;
    AnimCallbackEntry* next;
};

struct ScatterTable {
    char pad0[4];
    unsigned int uiSize;
    char pad8[0x18];
    AnimCallbackEntry* pTable;
};

struct IndentPrefix {
    char pad[0x40];
    const char* pString;
};

struct OuterFunctor {
    IndentPrefix* indentedPrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

struct InnerFunctor {
    const char* apLinePrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;
};

static unsigned int GetSize(const volatile ScatterTable* table) {
    return table->uiSize;
}

static AnimCallbackEntry* TableEnd(const volatile ScatterTable* table, AnimCallbackEntry* pTable) {
    return &pTable[GetSize(table)];
}

__forceinline const char* DefaultPrefix() {
    return "";
}

static bool IsEmpty(const AnimCallbackEntry* entry, const AnimCallbackEntry* stop) {
    return entry < stop && entry->next == nullptr;
}

void BSTScatterTableBase_ForEachImpl_5(const ScatterTable* aTable, const OuterFunctor* aFunctor) // src: PC_PDB_2019 0x1412cdcf0
{
    AnimCallbackEntry* pTable = aTable->pTable;
    AnimCallbackEntry* end = nullptr;
    AnimCallbackEntry* entry = end;
    AnimCallbackEntry* stop = end;

    if (aTable->pTable != nullptr) {
        entry = pTable;
        unsigned int count = aTable->uiSize;
        stop = &pTable[count];
        while (IsEmpty(entry, stop))
            ++entry;
    }
    if (pTable != nullptr) {
        unsigned int count = aTable->uiSize;
        end = &pTable[count];
    }

    while (entry != end) {
        AnimationCallbacks* callbacks = entry->value;
        if (callbacks != nullptr) {
            const char* prefix = DefaultPrefix();
            const char* customPrefix = aFunctor->indentedPrefix->pString;
            if (customPrefix != nullptr)
                prefix = customPrefix;

            InnerFunctor inner;
            inner.apLinePrefix = prefix;
            inner.aObject = aFunctor->aObject;
            inner.aScriptName = aFunctor->aScriptName;
            inner.arLogger = aFunctor->arLogger;
            BSTScatterTableBase_ForEachImpl_4(&callbacks->kCallbackList, &inner);
        }
        do {
            ++entry;
        } while (entry < stop && entry->next == nullptr);
    }
}
}   // namespace f4m_1412cdcf0

// @f4 0x1412cddc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1505
namespace f4m_1412cddd0 {
// BSTScatterTableBase<...>::ForEachImpl  // src: PC_PDB_2019 0x1412cddd0
// Walks the occupied slots of the table and appends every stored animation callback pointer to a scrap
// arena in the functor, bumping each callback's reference count. Nested in
// GameScript::AnimCallbackMgr::DropAllRunningData.

// src: PDB 1.10.155
struct AnimationCallbacks
{
    char cPad[8];
    long refCount;
};

// A counted pointer to an animation callbacks object.  src: PDB 1.10.155
struct BSTSmartPointer
{
    AnimationCallbacks* pPtr;
};

// One hash slot: the value is the callback pointer, pNext links the occupied slots.  src: PDB 1.10.155
struct BSTScatterTableEntry
{
    uint32_t uiPad0;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;
};

// A page of slot pointers handed out by the scrap allocator.  src: PDB 1.10.155
struct BSTArenaPage
{
    BSTSmartPointer Slots[32];
    BSTArenaPage* pNext;
};

// src: PDB 1.10.155
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

// src: PDB 1.10.155
struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    BSTArenaPage* pHead;
    BSTArenaPage** ppTail;
    BSTArenaPage* pCurr;
    BSTArenaPage* pAvail;
    BSTSmartPointer* pCurrAddPos;
    BSTSmartPointer* pCurrHeadPos;
    uint32_t Size;
};

// The lambda that receives each callback.  src: PDB 1.10.155
struct DropAllRunningDataFunctor
{
    BSTObjectArena* objsToDestruct;
};

// The counted, tagged base of the table.  src: PDB 1.10.155
struct BSTScatterTableKernel
{
    uint32_t uiPad0;
    uint32_t uiSize;
    char cPad[0x18];
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
    BSTScatterTableKernel kernel;
    BSTScatterTableEntry* pTable;

    void ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const;
};

// Hands a fresh 0x108-byte page off the scrap heap.
void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc* allocator, unsigned int uiPageSize);

void BSTScatterTableBase::ForEachImpl(const DropAllRunningDataFunctor* aFunctor) const
{
    BSTScatterTableEntry* pEntry = nullptr;
    BSTScatterTableEntry* pScanEnd = nullptr;
    BSTScatterTableEntry* pEnd;
    BSTScatterTableEntry* pTable = this->pTable;

    if (pTable != nullptr)
    {
        pEntry = pTable;
        pScanEnd = &pTable[this->kernel.uiSize];
        while (pEntry < pScanEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    if (this->pTable != nullptr)
        pEnd = &this->pTable[this->kernel.uiSize];
    else
        pEnd = nullptr;

    while (pEntry != pEnd)
    {
        BSTObjectArena* objsToDestruct = aFunctor->objsToDestruct;
        BSTArenaPage* pCurr = objsToDestruct->pCurr;
        if (pCurr == nullptr || objsToDestruct->pCurrAddPos == (BSTSmartPointer*)&pCurr->pNext)
        {
            BSTArenaPage* pAvail = objsToDestruct->pAvail;
            if (pAvail != nullptr)
                objsToDestruct->pAvail = pAvail->pNext;
            else
                pAvail = (BSTArenaPage*)BSTObjectArenaScrapAlloc_Allocate(objsToDestruct, 0x108);
            if (pAvail != nullptr)
            {
                pAvail->pNext = nullptr;
                *objsToDestruct->ppTail = pAvail;
                objsToDestruct->ppTail = &pAvail->pNext;
            }
            else
            {
                pAvail = nullptr;
            }
            objsToDestruct->pCurr = pAvail;
            objsToDestruct->pCurrAddPos = (BSTSmartPointer*)pAvail;
            if (objsToDestruct->pCurrHeadPos == nullptr)
                objsToDestruct->pCurrHeadPos = (BSTSmartPointer*)pAvail;
        }

        BSTSmartPointer* pSlot = objsToDestruct->pCurrAddPos;
        ++objsToDestruct->Size;
        objsToDestruct->pCurrAddPos = pSlot + 1;
        if (pSlot != nullptr)
        {
            pSlot->pPtr = pEntry->Value.pPtr;
            if (pEntry->Value.pPtr != nullptr)
                _InterlockedIncrement(&pEntry->Value.pPtr->refCount);
        }

        do
            ++pEntry;
        while (pEntry < pScanEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace f4m_1412cddd0

// @f4 0x1412cdf00
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1505
namespace f4m_1412cdf10 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// A script object.  src: RTTI
class Object;
// Writes script errors to the log.  src: RTTI
class ErrorLogger;
}

namespace GameScript {
namespace Internal {
// A script callback that waits for an animation event.  src: RTTI
class AnimationEventCallback {
public:
    // GameScript::Internal::AnimationEventCallback::DumpEventInformationToLog  // src: modding community (Buffout 4 PDB)
    void Internal_AnimationEventCallback_DumpEventInformationToLog(char* buffer, uint64_t bufferSize, BSFixedString& name, BSScript::ErrorLogger& logger);
};
}
}

// A hash table: script objects to their animation event callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSScript::Object* key;
        BSTSmartPointer<GameScript::Internal::AnimationEventCallback> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ef3d62ce8aeebf55b75de341adafabcb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ef3d62ce8aeebf55b75de341adafabcb_: writes each callback's event to the log (its type has no name in C++).
struct DumpCallbacks {
    BSContainer::ForEachResult operator()(BSScript::Object*& object, BSTSmartPointer<GameScript::Internal::AnimationEventCallback>& callback)
    {
        if (callback) {
            callback->Internal_AnimationEventCallback_DumpEventInformationToLog(buffer, bufferSize, name, logger);
        }
        return BSContainer::kContinue;
    }

    char* buffer;
    uint64_t bufferSize;
    BSFixedString& name;
    BSScript::ErrorLogger& logger;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_2<DumpCallbacks>(DumpCallbacks& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdf10

// @f4 0x1412cdfb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1520
namespace f4m_1412cdfc0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class AnimationCallbacks {
public:
    // GameScript::Internal::AnimationCallbacks::Save  // src: modding community (Buffout 4 PDB)
    bool Internal_AnimationCallbacks_Save(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<GameScript::Internal::AnimationCallbacks> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<uint,BSTSmartPointer<GameScr  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->Internal_AnimationCallbacks_Save(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_7<GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >>(GameScript::SaveMapFunctor<uint32_t, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> >& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412cdfc0

// @f4 0x1412ce080
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1520
namespace f4m_1412ce090 {
extern "C" {
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, size_t size);
}

struct WriteBuf_1412ce090 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_1412ce090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(size_t size, const void* data);
    uint64_t f08;
    WriteBuf_1412ce090* buf;
    bool buffered;

    bool WriteU64(uint64_t v) {
        if (buffered && buf) {
            if (BSStorage_PrepareStreamBuffer(this, 8) != 0) {
                return false;
            }
            WriteBuf_1412ce090* b = buf;
            *reinterpret_cast<uint64_t*>(b->cur) = v;
            b->cur += 8;
            return true;
        }
        return WriteRaw(8, &v) == 0;
    }
};

struct Mapper_1412ce090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint64_t Map(uint64_t id);
};

struct ValObj_1412ce090 {
    uint64_t f00;
    uint64_t id;
};

struct Ctx_1412ce090 {
    bool ok;
    uint8_t pad[7];
    Stream_1412ce090* stream;
    Mapper_1412ce090* mapper;
};

struct Entry_1412ce090 {
    uint64_t key;
    ValObj_1412ce090* val;
    Entry_1412ce090* next;
};

struct Table_1412ce090 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_1412ce090* entries;

    void ForEachSave(Ctx_1412ce090* ctx);
};

static __forceinline bool WriteMapped_1412ce090(Stream_1412ce090* s, Mapper_1412ce090* m, ValObj_1412ce090* v) {
    uint64_t mapped = m->Map(v->id);
    return s->WriteU64(mapped);
}

// Iterates occupied hash-table entries and writes each mapped entry identifier to the output stream.
// src: PC_PDB_2019 0x1412ce090
void Table_1412ce090::ForEachSave(Ctx_1412ce090* ctx) {
    Entry_1412ce090* cur = 0;
    Entry_1412ce090* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1412ce090* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        ctx->ok = ctx->ok && cur->val != 0 && WriteMapped_1412ce090(ctx->stream, ctx->mapper, cur->val);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1412ce090

// @f4 0x1412ce1b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1520
namespace f4m_1412ce1c0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class CallbackList {
public:
    // GameScript::Internal::CallbackList::Save  // src: modding community (Buffout 4 PDB)
    bool Internal_CallbackList_Save(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<GameScript::Internal::CallbackList> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<BSFixedString,BSTSmartPointe  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->Internal_CallbackList_Save(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::BSTScatterTableBase_ForEachImpl_3<GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >>(GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412ce1c0

// @f4 0x1412ce280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:342
namespace f4m_1412ce290 {
struct Object_1412ce290
{
    virtual void unk00(int flags) = 0;

    long refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct HashBucket_1412ce290
{
    uint32_t key;
    uint32_t unk04;
    Object_1412ce290* value;
    HashBucket_1412ce290* next;
};

struct HashTable_1412ce290
{
    uint32_t unk00;
    uint32_t mask;
    HashBucket_1412ce290* buckets;
    HashBucket_1412ce290* end;
};

bool BSTScatterTableKernel_GetAt(HashTable_1412ce290* table, HashBucket_1412ce290* buckets, uint32_t hash, uint32_t* key, Object_1412ce290** out)
{
    HashBucket_1412ce290* found = 0;

    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashBucket_1412ce290* bucket = &buckets[index];
        if (bucket != 0 && bucket->next != 0)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        Object_1412ce290* incoming = found->value;
        Object_1412ce290* previous = *out;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *out = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
    }

    return result;
}
}   // namespace f4m_1412ce290

// @f4 0x1412ce320
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:342
namespace f4m_1412ce330 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_2(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412ce330

// @f4 0x1412ce390
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:342
namespace f4m_1412ce3a0 {
struct RefCounted
{
    long refCount;
};

void Internal_CallbackList_scalar_deleting_destructor(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::BSTScatterTableKernel_GetAt_3(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                Internal_CallbackList_scalar_deleting_destructor(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace f4m_1412ce3a0

// @f4 0x1412ce4b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:962
namespace f4m_1412ce4c0 {
// Clears the hash table: for every occupied entry calls a_callback(entry, &entry->value), marks it free and releases
// its counted value; frees the entry storage when a_freeMemory is set; resets the free count and grow threshold.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct HashEntry1412ce4c0
{
	uint64_t key;          // 00
	RefCounted* value;     // 08
	HashEntry1412ce4c0* next;  // 10
};

typedef void (*EntryCallback)(HashEntry1412ce4c0* a_entry, RefCounted** a_value);

struct HashTable1412ce4c0
{
	uint32_t BSTScatterTableBase_KillTable(EntryCallback a_callback, bool a_freeMemory);

	uint32_t unk00;              // 00
	uint32_t capacity;           // 04
	uint32_t freeCount;          // 08
	uint32_t growThreshold;      // 0C
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	HashEntry1412ce4c0* entries; // 20
};

uint32_t HashTable1412ce4c0::BSTScatterTableBase_KillTable(EntryCallback a_callback, bool a_freeMemory)
{
	HashEntry1412ce4c0* entry = entries;
	if (entry) {
		for (uint32_t remaining = capacity; remaining;) {
			--remaining;
			if (entry->next) {
				a_callback(entry, &entry->value);
				RefCounted* value = entry->value;
				entry->next = 0;
				if (value && _InterlockedDecrement(&value->refCount) == 0)
					value->DeleteThis(1);
			}
			++entry;
		}
		if (a_freeMemory) {
			HashEntry1412ce4c0* storage = entries;
			if (DAT_1438cce00 != 2)
				DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
			DAT_1438cc980.MemoryManager_Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	growThreshold = capacity;
	return capacity;
}
}   // namespace f4m_1412ce4c0

// @f4 0x1412ce5a0
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:962
namespace f4m_1412ce5b0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void Internal_AnimationEventCallback_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        Internal_AnimationEventCallback_dtor(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_1412ce5b0

// @f4 0x1412ce6b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:962
namespace f4m_1412ce6c0 {
struct ObjectPool;

struct RefTableEntry_1412ce6c0;
struct Object2_1412ce6c0;

typedef void (*EntryReleaseCallback_1412ce6c0)(RefTableEntry_1412ce6c0* entry, Object2_1412ce6c0** object);

void Internal_CallbackList_scalar_deleting_destructor(Object2_1412ce6c0* object, int flags);
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void MemoryManager_Deallocate(ObjectPool*,void*,uint32_t);
void BSFixedString_dtor(void* str);

extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefTable_1412ce6c0 {
    uint32_t unk00;                     
    uint32_t count;                     
    uint32_t unk08;                     
    uint32_t unk0c;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    RefTableEntry_1412ce6c0* entries;   
};

struct Object2_1412ce6c0 {
    long refCount;                      
};

struct RefTableEntry_1412ce6c0 {
    void* slot;                         
    Object2_1412ce6c0* object; 
    int64_t unk10;                      
};

int BSTScatterTableBase_KillTable_3(RefTable_1412ce6c0* self, EntryReleaseCallback_1412ce6c0 release, bool freeAll)
{
    RefTableEntry_1412ce6c0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                release(entry, &entry->object);
                Object2_1412ce6c0* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                    Internal_CallbackList_scalar_deleting_destructor(object, 1);
                BSFixedString_dtor(&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry_1412ce6c0* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            }
            MemoryManager_Deallocate((ObjectPool*)&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1412ce6c0

// @f4 0x1412ce7a0
// BSScript::ErrorLogger::PostError<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >   bsscripterrorlogger.h:236
namespace f4m_1412ce7b0 {
extern char DAT_142d8e108;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8e108;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412ce7b0

// @f4 0x1412ce820
// BSScript::ErrorLogger::PostError<<lambda_845510b31e7011c8184d72d6539c2786> >   bsscripterrorlogger.h:236
namespace f4m_1412ce830 {
extern char DAT_142d8e120;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8e120;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412ce830

// @f4 0x1412ce8a0
// BSScript::IVirtualMachine::PostErrorToLogger<char [1024]>   bsscriptivirtualmachine.h:537
namespace f4m_1412ce8b0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dfc8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dfc8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1412ce8b0

// @f4 0x1412ce920
// BSStorage::Read<unsigned __int64>   bsstorage.h:177
namespace f4m_1412ce930 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read(char* arg0, char* arg1)
{
    char* out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, char**)>(arg0))[4](arg0, 8, &out1);
    if (result2 == 0) {
        char* value3 = out1;
        *reinterpret_cast<char**>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1412ce930

// @f4 0x1412ce950
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:438
namespace f4m_1412ce960 {
struct RefObj_1412ce960 {
    virtual ~RefObj_1412ce960();
    volatile long refCount;
};

struct Ptr_1412ce960 {
    RefObj_1412ce960* ptr;

    __forceinline Ptr_1412ce960& operator=(const Ptr_1412ce960& other) {
        RefObj_1412ce960* old = ptr;
        RefObj_1412ce960* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_1412ce960(const Ptr_1412ce960& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1412ce960 {
    uint32_t key;
    Ptr_1412ce960 value;
    ScatterEntry_1412ce960* next;
    ScatterEntry_1412ce960(const uint32_t& newKey, const Ptr_1412ce960& newValue, ScatterEntry_1412ce960* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ce960;
extern ScatterEntry_1412ce960* BSTScatterTableKernel_GetNewEntry(ScatterTable_1412ce960* table, ScatterEntry_1412ce960* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1412ce960 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ce960* sentinel;
    bool SetAt(ScatterEntry_1412ce960* entries, uint32_t hash, const uint32_t* key, const Ptr_1412ce960* value);
};

// src: PC_PDB_2019 0x1412ce960
bool ScatterTable_1412ce960::SetAt(ScatterEntry_1412ce960* entries, uint32_t hash, const uint32_t* key, const Ptr_1412ce960* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ce960* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ce960(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ce960* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412ce960* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1412ce960* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412ce960(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ce960), entry, sizeof(ScatterEntry_1412ce960));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412ce960(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ce960

// @f4 0x1412ceb10
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:438
namespace f4m_1412ceb20 {
struct RefObj_1412ceb20 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void Internal_AnimationEventCallback_dtor(RefObj_1412ceb20* obj);
}

struct SmartPtr_1412ceb20 {
    RefObj_1412ceb20* ptr;

    __forceinline SmartPtr_1412ceb20& operator=(const SmartPtr_1412ceb20& other) {
        RefObj_1412ceb20* old = ptr;
        RefObj_1412ceb20* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                Internal_AnimationEventCallback_dtor(old);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412ceb20(const SmartPtr_1412ceb20& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412ceb20 {
    uint64_t key;
    SmartPtr_1412ceb20 value;
    ScatterEntry_1412ceb20* next;

    ScatterEntry_1412ceb20(const uint64_t& newKey, const SmartPtr_1412ceb20& newValue, ScatterEntry_1412ceb20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ceb20;
extern ScatterEntry_1412ceb20* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1412ceb20* table, ScatterEntry_1412ceb20* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1412ceb20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ceb20* sentinel;

    bool SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value);
};

// src: PC_PDB_2019 0x1412ceb20
bool ScatterTable_1412ceb20::SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ceb20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ceb20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1412ceb20* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1412ceb20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412ceb20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ceb20), entry, sizeof(ScatterEntry_1412ceb20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ceb20

// @f4 0x1412ced00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:438
namespace f4m_1412ced10 {
struct FixedStr_1412ced10;
extern "C" void BSFixedString_ctor_2(FixedStr_1412ced10* dst, const FixedStr_1412ced10* src);

struct FixedStr_1412ced10 {
    void* pData;
    __forceinline FixedStr_1412ced10(const FixedStr_1412ced10& o) { BSFixedString_ctor_2(this, &o); }
};

struct RefObj_1412ced10 {
    volatile long refCount;
};

extern "C" {
void Internal_CallbackList_scalar_deleting_destructor(RefObj_1412ced10* obj, uint32_t flags);
}

struct SmartPtr_1412ced10 {
    RefObj_1412ced10* ptr;

    __forceinline SmartPtr_1412ced10& operator=(const SmartPtr_1412ced10& other) {
        RefObj_1412ced10* old = ptr;
        RefObj_1412ced10* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                Internal_CallbackList_scalar_deleting_destructor(old, 1);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_1412ced10(const SmartPtr_1412ced10& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412ced10;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1412ced10* dst, ScatterEntry_1412ced10* next, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value);

struct ScatterEntry_1412ced10 {
    FixedStr_1412ced10 key;
    SmartPtr_1412ced10 value;
    ScatterEntry_1412ced10* next;

    __forceinline ScatterEntry_1412ced10(ScatterEntry_1412ced10* nextEntry, const FixedStr_1412ced10& newKey, const SmartPtr_1412ced10& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ced10;
extern ScatterEntry_1412ced10* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1412ced10* table, ScatterEntry_1412ced10* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1412ced10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ced10* sentinel;
    bool SetAt(ScatterEntry_1412ced10* entries, uint32_t hash, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value);
};

// src: PC_PDB_2019 0x1412ced10
bool ScatterTable_1412ced10::SetAt(ScatterEntry_1412ced10* entries, uint32_t hash, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ced10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ced10(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ced10* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412ced10* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1412ced10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ced10), entry, sizeof(ScatterEntry_1412ced10));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ced10

// @f4 0x1412ceeb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1058
namespace f4m_1412ceec0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1412ceec0

// @f4 0x1412cef40
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1058
namespace f4m_1412cef50 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1412cef50

// @f4 0x1412cefd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1058
namespace f4m_1412cefe0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1412cefe0

// @f4 0x1412cf060
// BSStorage::Write<unsigned __int64>   bsstorage.h:244
namespace f4m_1412cf070 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_1412cf070
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_1412cf070* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

// src: PC_PDB_2019 0x1412cf070
template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint64_t>(uint64_t akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode error = PrepareStreamBuffer(8);
        if (error == BSStorageDefs::kNone)
        {
            StreamBuffer_1412cf070* b = upStreamBuffer;
            *b->cursor = akValue;
            b->cursor += 1;
        }
        return error;
    }
    return Write(8, &akValue);
}
}   // namespace f4m_1412cf070

// @f4 0x1412cf200
// BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>::BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>   bsscraparray.inl:23
namespace f4m_1412cf210 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf210

// @f4 0x1412cf230
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1412cf240 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf240

// @f4 0x1412cf260
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412cf270 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412cf270

// @f4 0x1412cf280
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,   bstarray.inl:43
namespace f4m_1412cf290 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412cf290

// @f4 0x1412cf370
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCa   bstobjectarena.h:145
namespace f4m_1412cf380 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1412cf380

// @f4 0x1412cf480
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<Game   bstscattertable.h:1611
namespace f4m_1412cf490 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_2(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1412cf490

// @f4 0x1412cf500
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmartPoi   bstscattertable.h:70
namespace f4m_1412cf510 {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    BSFixedString_ctor_2(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_1412cf510

// @f4 0x1412cf6d0
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:126
namespace f4m_1412cf6e0 {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSTSmartPointer_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace f4m_1412cf6e0

// @f4 0x1412cf720
// BSScript::Internal::CachedErrorMessageImpl<char *>::CachedErrorMessageImpl<char *>   bsscripterrorlogger.h:185
namespace f4m_1412cf730 {
extern char DAT_142d8dfc8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8dfc8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf730

// @f4 0x1412cf760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >::CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >   bsscripterrorlogger.h:159
namespace f4m_1412cf770 {
extern char DAT_142d8e108;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e108;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf770

// @f4 0x1412cf7a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >::CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >   bsscripterrorlogger.h:159
namespace f4m_1412cf7b0 {
extern char DAT_142d8e120;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d8e120;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1412cf7b0

// @f4 0x1412cf820
// std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>   xrefwrap:409
namespace f4m_1412cf830 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_ctor_2
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_ctor_2(const std_Callable_obj_ctor_2& aOther);
};

std_Callable_obj_ctor_2::std_Callable_obj_ctor_2(const std_Callable_obj_ctor_2& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf830

// @f4 0x1412cf860
// std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>   xrefwrap:404
namespace f4m_1412cf870 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct std_Callable_obj_ctor_3
{
	void* pA;
	BSFixedString kName;
	void* pC;
	std_Callable_obj_ctor_3(const std_Callable_obj_ctor_3& aOther);
};

std_Callable_obj_ctor_3::std_Callable_obj_ctor_3(const std_Callable_obj_ctor_3& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf870

// @f4 0x1412cf8a0
// std::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::function<bool __cdecl(BSScrapArray<BSScript::Variable> &)>   functional:661
namespace f4m_1412cf8b0 {
void std_Func_class_Resetm(void* apThis);

void* std_function_ctor_2(void* apThis)
{
	std_Func_class_Resetm(apThis);
	return apThis;
}
}   // namespace f4m_1412cf8b0

// @f4 0x1412cf8c0
// GameScript::AnimCallbackMgr::AnimEvent::AnimEvent   bgsgamescriptanimcallbackmgr.h:216
namespace f4m_1412cf8d0 {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AnimCallbackMgr_AnimEvent_ctor(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>(p0) = v1;
    BSFixedString_ctor_2((p0 + 0x8), (p1 + 0x8));
    return p0;
}
}   // namespace f4m_1412cf8d0

// @f4 0x1412cf920
// GameScript::`anonymous namespace'::AnimationEventArguments::AnimationEventArguments   bgsgamescriptanimcallbackmgr.cpp:51
namespace f4m_1412cf930 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct GameScript_AnimationEventArguments_ctor
{
	void* pA;
	BSFixedString kName;
	void* pC;
	GameScript_AnimationEventArguments_ctor(const GameScript_AnimationEventArguments_ctor& aOther);
};

GameScript_AnimationEventArguments_ctor::GameScript_AnimationEventArguments_ctor(const GameScript_AnimationEventArguments_ctor& aOther) :
	pA(aOther.pA),
	kName(aOther.kName),
	pC(aOther.pC)
{
}
}   // namespace f4m_1412cf930

// @f4 0x1412cf960
// GameScript::`anonymous namespace'::AnimationEventArguments::AnimationEventArguments   bgsgamescriptanimcallbackmgr.cpp:41
namespace f4m_1412cf970 {
// Adds a reference to the object held by the source slot and stores it in the destination slot.
void BSFixedString_ctor_2(void** destination, void** source);

struct FnStruct {
    void* field0;
    void* field8;
    void* field10;
};

FnStruct* GameScript_AnimationEventArguments_ctor_2(FnStruct* self, void* value, void** source, void* owner) {
    self->field0 = value;
    BSFixedString_ctor_2(&self->field8, source);
    self->field10 = owner;
    return self;
}
}   // namespace f4m_1412cf970

// @f4 0x1412cf9a0
// GameScript::Internal::AnimationEventCallback::AnimationEventCallback   bgsgamescriptanimcallbackmgr.h:60
namespace f4m_1412cf9b0 {
void BSScript_Object_IncRef(char*);
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Internal_AnimationEventCallback_ctor(char* arg0, char* arg1, uint32_t arg2, char* arg3)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = arg2;
    BSFixedString_ctor_2((arg0 + 0x18), arg3);
    return arg0;
}
}   // namespace f4m_1412cf9b0

// @f4 0x1412cfa00
// GameScript::Internal::AnimationEventCallback::AnimationEventCallback   bgsgamescriptanimcallbackmgr.h:57
namespace f4m_1412cfa10 {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void BSFixedString_ctor_2(void* pDest, const void* pSource);

// The record built by the constructor.  src: reasoned name
struct Record {
    uint32_t m_uField00;     // +0x00
    uint32_t m_pad04;
    void* m_pField08;        // +0x08
    uint32_t m_uField10;     // +0x10
    uint32_t m_pad14;
    uint8_t m_kName18[8];    // +0x18
};

// Constructs a record from an id and a name.  src: reasoned name
Record* Internal_AnimationEventCallback_ctor_2(Record* self, uint32_t uId, const void* pName)
{
    char* pDest = (char*)self + 0x18;
    uint32_t* pId = (uint32_t*)(pDest - 8);

    *(uint32_t*)(pDest - 0x18) = 0;
    *(void**)(pDest - 0x10) = NULL;
    *pId = uId;

    BSFixedString_ctor_2(pDest, pName);

    return self;
}
}   // namespace f4m_1412cfa10

// @f4 0x1412cfa30
// GameScript::Internal::CallbackList::CallbackList   bgsgamescriptanimcallbackmgr.h:88
namespace f4m_1412cfa40 {
// src: PC_PDB_2019 0x1412cfa40
// GameScript::Internal::CallbackList::CallbackList: an empty callback list for the sender form.

class BSFixedString
{
public:
    BSFixedString();

    const char* pData;
};

// The constructors of the array bases are not declared in BSTArray.h yet; they are called by placeholder.
struct BSTArrayHeapAllocatorInit : BSTArrayHeapAllocator
{
    void BSTArrayHeapAllocator_ctor();  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
};

struct BSTArrayBaseInit : BSTArrayBase
{
    void BSTArrayBase_ctor();  // BSTArrayBase::BSTArrayBase
};

template <class T>
class BSTArray : public BSTArrayHeapAllocatorInit, public BSTArrayBaseInit
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocatorInit::BSTArrayHeapAllocator_ctor();
        BSTArrayBaseInit::BSTArrayBase_ctor();
    }
};

extern const uint32_t DAT_14380af40;  // deadbeef sentinel

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380af40), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    void* pEntries;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace GameScript
{
namespace Internal
{
class CallbackList : public BSIntrusiveRefCounted
{
public:
    CallbackList(unsigned int auiSenderFormID);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<void*> kLatentCallbacks;
    BSTHashMap<void*, void*> kEventCallbacks;
};

CallbackList::CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID)
{
}
}
}
}   // namespace f4m_1412cfa40

// @f4 0x1412cfa90
// GameScript::Internal::CallbackList::CallbackList   bgsgamescriptanimcallbackmgr.h:89
namespace f4m_1412cfaa0 {
extern unsigned char DAT_14380af40[];

void BSFixedString_ctor_2(void* dest, const void* src);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BSFixedString;  // src: PDB 1.10.155

struct LatentCallbacks {  // src: PDB 1.10.155
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    LatentCallbacks() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~LatentCallbacks();
};

#pragma pack(push, 4)
struct CallbackList {  // src: PDB 1.10.155
    uint32_t uiRefCount;
    uint32_t uiSenderFormID;
    BSFixedString* sEventName;
    LatentCallbacks callbacks;
    uint8_t pad24[0x0c];
    uint64_t uiLastFree;
    uint32_t uiFree;
    void* pTerminator;
    uint8_t pad48[8];
    void* pTable;
};
#pragma pack(pop)

// GameScript::Internal::CallbackList::CallbackList  // src: PDB 1.10.155
CallbackList* Internal_CallbackList_ctor(CallbackList* self, uint32_t senderFormID, const BSFixedString* eventName) {
    self->uiSenderFormID = senderFormID;
    self->uiRefCount = 0;
    BSFixedString_ctor_2(&self->sEventName, eventName);
    self->callbacks.LatentCallbacks::LatentCallbacks();
    self->uiLastFree = 0;
    self->uiFree = 0;
    self->pTerminator = &DAT_14380af40[0];
    self->pTable = nullptr;
    return self;
}
}   // namespace f4m_1412cfaa0

// @f4 0x1412cfaf0
// GameScript::`anonymous namespace'::CleanupCallbacksFunctor::CleanupCallbacksFunctor   bgsgamescriptanimcallbackmgr.cpp:211
namespace f4m_1412cfb00 {
void BSTObjectArenaScrapAllocBase_ctor();
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_CleanupCallbacksFunctor_ctor(char* arg0, char* arg1)
{
    BSTObjectArenaScrapAllocBase_ctor();
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x10)) = (arg0 + 0x8);
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0;
    char* value2 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>((arg0 + 0x40)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg1);
    if (value3 != 0) {
        BSScript_Object_IncRef(value3);
    }
    return arg0;
}
}   // namespace f4m_1412cfb00

// @f4 0x1412cfb50
// GameScript::`anonymous namespace'::CleanupListFunctor::CleanupListFunctor   bgsgamescriptanimcallbackmgr.cpp:183
namespace f4m_1412cfb60 {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr_1412cfb60 {
    void* pointee;
};

RefPtr_1412cfb60* GameScript_CleanupListFunctor_ctor(RefPtr_1412cfb60* self, const RefPtr_1412cfb60* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace f4m_1412cfb60

// @f4 0x1412cfc60
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::~BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412cfc70 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class GameScript
{
public:
    class AnimCallbackMgr
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct AnimEvent
        {
            uint64_t unk00;
            BSFixedString unk08;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1412cfc70
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1412cfc70

// @f4 0x1412cfcd0
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback   bstarray.inl:155
namespace f4m_1412cfce0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_1412cfce0

// @f4 0x1412cfdb0
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationC   bstobjectarena.h:149
namespace f4m_1412cfdc0 {
class RefCountedItem_1412cfdc0
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue_1412cfdc0;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue_1412cfdc0* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue_1412cfdc0* queue);

class ItemQueue_1412cfdc0
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor();
};

void ItemQueue_1412cfdc0::BSTObjectArena_dtor()
{
    while (count != 0) {
        RefCountedItem_1412cfdc0* item = static_cast<RefCountedItem_1412cfdc0*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1412cfdc0

// @f4 0x1412cff50
// BSTScatterTableDefaultKVStorage<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSScript::Object *
namespace f4m_1412cff60 {
// Holds an object shared between owners: the count at +0 is the reference count.  src: reasoned name
struct SharedObjectHolder {
    volatile long refCount;  // 0x00
};

// Drops the last reference to the holder's shared object.  src: reasoned name
extern "C" void Internal_AnimationEventCallback_dtor(SharedObjectHolder* holder);

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// An owner whose shared object lives at +0x08.  src: reasoned name
struct SharedObjectOwner {
    uint8_t pad000[0x08];
    SharedObjectHolder* holder;  // 0x08
};

// Releases the owner's reference and frees the holder when it was the last one.  src: reasoned name
void BSTScatterTableDefaultKVStorage_dtor(SharedObjectOwner* self)
{
    SharedObjectHolder* holder = self->holder;
    if (holder != NULL && _InterlockedDecrement(&holder->refCount) == 0) {
        Internal_AnimationEventCallback_dtor(holder);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(holder, false);
    }
}
}   // namespace f4m_1412cff60

// @f4 0x1412cffb0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<Gam
namespace f4m_1412cffc0 {
void Internal_CallbackList_scalar_deleting_destructor(char*, uint32_t);
void BSFixedString_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            Internal_CallbackList_scalar_deleting_destructor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace f4m_1412cffc0

// @f4 0x1412d0010
// BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSScript:   bstscattertable.h:73
namespace f4m_1412d0020 {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    uint8_t unknown000[8];
    RefCounted* object;
    uint64_t unknown010;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" long _InterlockedDecrement(long* addend);

void Internal_AnimationEventCallback_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(unsigned char* manager, int* state);
void MemoryManager_Deallocate(unsigned char* manager, void* object, int flags);

void BSTScatterTableEntry_dtor(Reference* reference)
{
    RefCounted* object = reference->object;
    reference->unknown010 = 0;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            Internal_AnimationEventCallback_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1412d0020

// @f4 0x1412d0070
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmartPo   bstscattertable.h:73
namespace f4m_1412d0080 {
void Internal_CallbackList_scalar_deleting_destructor(char*, uint32_t);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_2(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            Internal_CallbackList_scalar_deleting_destructor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace f4m_1412d0080

// @f4 0x1412d0110
// BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412d0120 {
// BSTSmartPointer_dtor: releases a handle to a shared object holder. The last reference releases the
// holder's contents and returns the holder to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedObjectHolder
{
    volatile long refCount;
};

void ReleaseSharedObjectHolder(SharedObjectHolder* a_holder);

struct SharedObjectHolderHandle
{
    void BSTSmartPointer_dtor();

    SharedObjectHolder* holder;
};

void SharedObjectHolderHandle::BSTSmartPointer_dtor()
{
    SharedObjectHolder* counted = holder;
    if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
        ReleaseSharedObjectHolder(counted);
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, counted, 0);
    }
}
}   // namespace f4m_1412d0120

// @f4 0x1412d0190
// BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1412d01a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_2(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>((value1 + 0x10));
            if (value3 != 0) {
                long value4 = _InterlockedDecrement(reinterpret_cast<long*>((value3 + 0x8)));
                if (value4 == 0) {
                    char* value5 = *reinterpret_cast<char**>(value3);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[0](value3, 1);
                }
            }
            int value7 = DAT_1438cce00;
            if (value7 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412d01a0

// @f4 0x1412d0210
// BSScript::Internal::CachedErrorMessageImpl<char *>::~CachedErrorMessageImpl<char *>
namespace f4m_1412d0220 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1412d0220

// @f4 0x1412d0230
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >::~CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >
namespace f4m_1412d0240 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1412d0240

// @f4 0x1412d0250
// BSScript::Internal::CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >::~CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >
namespace f4m_1412d0260 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1412d0260

// @f4 0x1412d0290
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d02a0 {
void BSFixedString_dtor(void* member);
extern char DAT_142d8e138[];
extern char DAT_142ca2068[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d8e138, destroys the member at offset 0x10
// with BSFixedString_dtor, then restores the base vtable DAT_142ca2068).
void std_Func_impl_dtor(void** object)
{
    object[0] = DAT_142d8e138;
    BSFixedString_dtor(reinterpret_cast<char*>(object) + 0x10);
    object[0] = DAT_142ca2068;
}
}   // namespace f4m_1412d02a0

// @f4 0x1412d02e0
// GameScript::Internal::AnimationEventCallback::~AnimationEventCallback
namespace f4m_1412d02f0 {
struct PooledSharedObject;

struct SharedObjectHolder {
    uint8_t unknown00[8];
    PooledSharedObject* object;
    uint8_t unknown10[8];
    void* name;
};

extern uint32_t DAT_1438cce00; // pool init state
extern uint8_t DAT_1438cc980[]; // pool
void BSFixedString_dtor(void** name);
int BSScript_Object_DecRef(PooledSharedObject* object);
void BSScript_Object_dtor(PooledSharedObject* object);
void MemoryManager_UpdateInitState(void* pool, uint32_t* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: reasoned name (releases the name, then drops the shared object and returns it to the pool when unreferenced)
void ReleaseSharedObjectHolder(SharedObjectHolder* holder)
{
    BSFixedString_dtor(&holder->name);
    PooledSharedObject* object = holder->object;
    if (object && BSScript_Object_DecRef(object) == 0) {
        BSScript_Object_dtor(object);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_1412d02f0

// @f4 0x1412d0350
// GameScript::Internal::CallbackList::~CallbackList
namespace f4m_1412d0360 {
uint64_t BSTScatterTableBase_KillTable_2(uint64_t, uint64_t, uint8_t);
uint64_t BSTArray_Clear(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char BSTScatterTableKernel_NoOpFunctor[];

uint64_t Internal_CallbackList_dtor(uint64_t arg1)
{
    BSTScatterTableBase_KillTable_2((arg1 + 0x30), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor), 1);
    BSTArray_Clear(arg1 + 0x10, 1);
    BSTArrayBase_dtor(arg1 + 0x20);
    BSTArrayHeapAllocator_dtor(arg1 + 0x10);
    return BSFixedString_dtor(arg1 + 0x8);
}
}   // namespace f4m_1412d0360

// @f4 0x1412d03a0
// GameScript::`anonymous namespace'::CleanupCallbacksFunctor::~CleanupCallbacksFunctor
namespace f4m_1412d03b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void BSTObjectArena_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_CleanupCallbacksFunctor_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value1 != 0) {
        uint32_t result2 = BSScript_Object_DecRef(value1);
        if (result2 == 0) {
            BSScript_Object_dtor(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
    }
    BSTObjectArena_dtor(arg0);
}
}   // namespace f4m_1412d03b0

// @f4 0x1412d0410
// GameScript::`anonymous namespace'::CleanupListFunctor::~CleanupListFunctor
namespace f4m_1412d0420 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1412d0420_Struct
{
    void* unk00;
};

extern "C" void GameScript_CleanupListFunctor_dtor(FUN_1412d0420_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1412d0420

// @f4 0x1412d04e0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1412d04f0 {
struct SharedRefTarget {
    void* dispatch;
    long refCount;
};

struct SharedRefPayload {
    virtual void unk00(int flags) = 0;
};

struct SharedRefBlock {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

struct SharedRefSource {
    uint32_t key;
    uint32_t unk04;
    SharedRefTarget* target;
    uint64_t unk10;
};

SharedRefBlock* BSTScatterTableEntry_op_assign(SharedRefBlock* dest, const SharedRefSource* source)
{
    dest->key = source->key;

    SharedRefTarget* incoming = source->target;
    SharedRefTarget* previous = dest->target;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        dest->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        {
            SharedRefPayload* payload = (SharedRefPayload*)previous;
            payload->unk00(1);
        }
    }

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace f4m_1412d04f0

// @f4 0x1412d0540
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_1412d0550 {
extern "C" void BSFixedString_op_assign(void* self);
extern "C" void Internal_CallbackList_scalar_deleting_destructor(void* self, int32_t flag);

struct RefCounted_1412d0550 {
    volatile long refCount;
};

struct Obj_1412d0550 {
    uint64_t unk00;
    RefCounted_1412d0550* ptr08;
    uint64_t unk10;
};

extern "C" Obj_1412d0550* BSTScatterTableEntry_op_assign_2(Obj_1412d0550* self, Obj_1412d0550* other)
{
    BSFixedString_op_assign(self);

    RefCounted_1412d0550* src = other->ptr08;
    RefCounted_1412d0550* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                Internal_CallbackList_scalar_deleting_destructor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace f4m_1412d0550

// @f4 0x1412d05a0
// BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412d05b0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1412d05b0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1412d05b0 {
    RefCounted1412d05b0* object;

    SmartPointer1412d05b0* BSTSmartPointer_op_assign_2(const SmartPointer1412d05b0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1412d05b0* SmartPointer1412d05b0::BSTSmartPointer_op_assign_2(const SmartPointer1412d05b0& other)
{
    RefCounted1412d05b0* newObject = other.object;
    RefCounted1412d05b0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1412d05b0

// @f4 0x1412d05e0
// BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412d05f0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_3(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_3(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1412d05f0

// @f4 0x1412d0620
// BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412d0630 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void Internal_AnimationEventCallback_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            Internal_AnimationEventCallback_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1412d0630

// @f4 0x1412d06a0
// BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412d06b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void Internal_AnimationEventCallback_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_4(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            Internal_AnimationEventCallback_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1412d06b0

// @f4 0x1412d0710
// BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412d0720 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void Internal_CallbackList_scalar_deleting_destructor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_op_assign_5(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                Internal_CallbackList_scalar_deleting_destructor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_1412d0720

// @f4 0x1412d0750
// BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412d0760 {
void Internal_CallbackList_scalar_deleting_destructor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_op_assign_6(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                Internal_CallbackList_scalar_deleting_destructor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1412d0760

// @f4 0x1412d0790
// BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412d07a0 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefObject* object);

RefPtr* BSTSmartPointer_op_assign_7(RefPtr* self, RefObject* source)
{
    RefObject* previous = self->object;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->object = source;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
    return self;
}
}   // namespace f4m_1412d07a0

// @f4 0x1412d07c0
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412d07d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSScript_Object_IncRef(char*);
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_op_assign_8(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != value2) {
        if (value1 != 0) {
            BSScript_Object_IncRef(value1);
        }
        *reinterpret_cast<char**>(arg0) = value1;
        if (value2 != 0) {
            uint32_t result4 = BSScript_Object_DecRef(value2);
            if (result4 == 0) {
                BSScript_Object_dtor(value2);
                int value6 = DAT_1438cce00;
                if (value6 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(value2, false);
            }
        }
    }
    return arg0;
}
}   // namespace f4m_1412d07d0

// @f4 0x1412d0b60
// GameScript::`anonymous namespace'::SaveArrayFunctor<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptanimcallbackmgr.cpp:139
namespace f4m_1412d0b70 {
struct BSStorage;

namespace GameScript
{
namespace Internal
{
struct LatentAnimationCallback
{
    bool Save(BSStorage& storage) const;
};
}
}

struct SmartPtr
{
    GameScript::Internal::LatentAnimationCallback* pPtr;
};

struct SaveFunctor
{
    bool bSuccess;
    char pad[7];
    BSStorage* rkStorage;
};

enum ForEachResult
{
    kContinue = 0,
    kStop = 1
};

bool Internal_LatentAnimationCallback_Save(GameScript::Internal::LatentAnimationCallback const* self, BSStorage* storage);

// src: PC_PDB_2019 0x1412d0b70
ForEachResult GameScript_SaveArrayFunctor_op_call(SaveFunctor* functor, const SmartPtr& akValue)
{
    functor->bSuccess = functor->bSuccess && akValue.pPtr != nullptr && Internal_LatentAnimationCallback_Save(akValue.pPtr, functor->rkStorage);
    return functor->bSuccess ? kStop : kContinue;
}
}   // namespace f4m_1412d0b70

// @f4 0x1412d0bb0
// GameScript::`anonymous namespace'::SaveMapFunctor<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptanimcallbackmgr.cpp:109
namespace f4m_1412d0bc0 {
class SaveEntry;
class SaveStream;

bool Internal_AnimationCallbacks_Save(SaveEntry* entry, void* context, SaveStream* stream);

enum VisitResult {
    kStop = 0,
    kContinue = 1
};

struct SaveEntryVisitor {
    bool succeeded;
    SaveStream* stream;
    void* context;

    VisitResult GameScript_SaveMapFunctor_op_call(const void* key, SaveEntry* const& entry);
};

// Writes each entry to the stream while every write so far has succeeded; stops at the first failure.
VisitResult SaveEntryVisitor::GameScript_SaveMapFunctor_op_call(const void* key, SaveEntry* const& entry)
{
    succeeded = succeeded && entry && Internal_AnimationCallbacks_Save(entry, context, stream);
    return succeeded ? kContinue : kStop;
}
}   // namespace f4m_1412d0bc0

// @f4 0x1412d0c00
// GameScript::`anonymous namespace'::SaveMapFunctor<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptanimcallbackmgr.cpp:109
namespace f4m_1412d0c10 {
// GameScript_SaveMapFunctor_op_call_2: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// Internal_AnimationEventCallback_Save with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool Internal_AnimationEventCallback_Save(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t GameScript_SaveMapFunctor_op_call_2(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::GameScript_SaveMapFunctor_op_call_2(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && Internal_AnimationEventCallback_Save(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace f4m_1412d0c10

// @f4 0x1412d0c50
// GameScript::`anonymous namespace'::SaveMapFunctor<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::operator()   bgsgamescriptanimcallbackmgr.cpp:109
namespace f4m_1412d0c60 {
// GameScript_SaveMapFunctor_op_call_3: a visitor's step for one item: while all earlier steps succeeded, the item (when there is one) goes to
// Internal_CallbackList_Save with the two values the visitor carries; the visitor keeps whether this step succeeded too and answers
// 1 (go on) while it has, else 0. The key argument is not used. The visitor and the item are private stand-ins in own
// words.

struct VisitedItem;
struct FirstValue;
struct SecondValue;

bool Internal_CallbackList_Save(VisitedItem* item, SecondValue* second, FirstValue* first);

struct AllVisitor
{
    uint32_t GameScript_SaveMapFunctor_op_call_3(void* key, VisitedItem* const& item);

    bool succeeded;
    FirstValue* first;
    SecondValue* second;
};

uint32_t AllVisitor::GameScript_SaveMapFunctor_op_call_3(void* key, VisitedItem* const& item)
{
    succeeded = succeeded && item && Internal_CallbackList_Save(item, second, first);
    return succeeded ? 1 : 0;
}
}   // namespace f4m_1412d0c60

// @f4 0x1412d0cd0
// GameScript::`anonymous namespace'::AnimationEventArguments::operator()   bgsgamescriptanimcallbackmgr.cpp:59
namespace f4m_1412d0ce0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Variable_FromString(void* var, const void* str);
}

struct MemCtx_1412d0ce0 {
    uint32_t saved;
    MemCtx_1412d0ce0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_1412d0ce0() { etMemContextS = saved; }
};

struct TypeInfo_1412d0ce0 {
    uint64_t raw;
    TypeInfo_1412d0ce0() {}
    TypeInfo_1412d0ce0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_1412d0ce0 {
    TypeInfo_1412d0ce0 type;
    uint64_t value;
    Variable_1412d0ce0() {}
    Variable_1412d0ce0(TypeInfo_1412d0ce0 ty) : type(ty), value(0) {}
    ~Variable_1412d0ce0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_1412d0ce0& other) {
        TypeInfo_1412d0ce0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_1412d0ce0 {
    uint64_t pad;
    Variable_1412d0ce0* data;
};

struct Src_1412d0ce0 {
    const void* p0;
    uint64_t str8;
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412d0ce0
bool PackStruct_1412d0ce0(const Src_1412d0ce0& src, VarArray_1412d0ce0& outArr) {
    MemCtx_1412d0ce0 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_1412d0ce0 tmp;
        BSScript_Internal_CreateVarFromValue(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_1412d0ce0 tmp(TypeInfo_1412d0ce0(2));
        BSScript_Variable_FromString(&tmp, &src.str8);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_1412d0ce0

// @f4 0x1412d0de0
// GameScript::`anonymous namespace'::CleanupCallbacksFunctor::operator()   bgsgamescriptanimcallbackmgr.cpp:219
namespace f4m_1412d0df0 {
// src: PC_PDB_2019 0x1412d0df0 GameScript::`anonymous namespace'::CleanupCallbacksFunctor::operator()
// (unsigned int, BSTSmartPointer<GameScript::Internal::AnimationCallbacks> const& aspWaitingObjects, bool& arRemove).
// The class is in an anonymous namespace, so the placeholder name stays.

// src: PC_PDB_2019 GameScript::Internal::AnimationCallbacks::RemoveAllEvents
void Internal_AnimationCallbacks_RemoveAllEvents(uint8_t*, uint8_t*);
// src: PC_PDB_2019 BSTObjectArena<BSTSmartPointer<AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32>::Reserve
uint8_t* BSTObjectArena_Reserve(uint8_t*);

// The two counts compared at +0x1c and +0x20 of AnimationCallbacks. The game loads the first into a register and
// compares it with the second in memory: the first is read as a volatile member.
struct Counts1412d0df0
{
    uint8_t pad0[0x1c];
    volatile uint32_t a;
    uint32_t b;
};

uint32_t GameScript_CleanupCallbacksFunctor_op_call(uint8_t* self, uint64_t, uint8_t** aspWaitingObjects, uint8_t* arRemove)
{
    Internal_AnimationCallbacks_RemoveAllEvents(*aspWaitingObjects, self + 0x40);
    Counts1412d0df0* s = (Counts1412d0df0*)*aspWaitingObjects;
    if (s->a == s->b) {
        uint8_t** p = (uint8_t**)BSTObjectArena_Reserve(self);
        if (p) {
            *p = *aspWaitingObjects;
            uint8_t* o = *aspWaitingObjects;
            if (o) {
                _InterlockedIncrement((long*)(o + 0x8));
            }
        }
        *arRemove = 1;
    } else {
        *arRemove = 0;
    }
    return 1;
}
}   // namespace f4m_1412d0df0

// @f4 0x1412d0e50
// GameScript::`anonymous namespace'::CleanupListFunctor::operator()   bgsgamescriptanimcallbackmgr.cpp:191
namespace f4m_1412d0e60 {
extern void Internal_CallbackList_RemoveEvent(void* a, void* b, void** c, unsigned char* d);

int GameScript_CleanupListFunctor_op_call(void* a, void* unused, void** b, unsigned char* out) {
    Internal_CallbackList_RemoveEvent(*b, a, b, out);
    char* o = (char*)*b;
    if (*(int*)(o + 0x20) == 0 && *(int*)(o + 0x34) - *(int*)(o + 0x38) == 0) {
        *out = 1;
    } else {
        *out = 0;
    }
    return 1;
}
}   // namespace f4m_1412d0e60

// @f4 0x1412d0eb0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412d0ec0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* BSTScatterTableEntry_scalar_deleting_destructor_2(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1412d0ec0

// @f4 0x1412d0f30
// BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412d0f40 {
class MemoryManager;

struct SharedScriptStorage1412d0f40 {
    volatile long referenceCount;
};

struct SharedScriptStorageOwner1412d0f40 {
    void* unknown00;
    SharedScriptStorage1412d0f40* storage;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void Internal_AnimationEventCallback_dtor(SharedScriptStorage1412d0f40* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: reasoned name from dropping shared script storage and optionally freeing its owner.
SharedScriptStorageOwner1412d0f40* DestroySharedScriptStorageOwner_1412d0f40(SharedScriptStorageOwner1412d0f40* owner, uint32_t flags)
{
    SharedScriptStorage1412d0f40* storage = owner->storage;
    owner->value = nullptr;
    if (storage && _InterlockedDecrement(&storage->referenceCount) == 0) {
        Internal_AnimationEventCallback_dtor(storage);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_1412d0f40

// @f4 0x1412d0fe0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412d0ff0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* Internal_CallbackList_scalar_deleting_destructor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m0) == 0)
        {
            Internal_CallbackList_scalar_deleting_destructor(value, 1);
        }
    }
    BSFixedString_dtor(apArg1);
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
}   // namespace f4m_1412d0ff0

// @f4 0x1412d1060
// BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1412d1070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412d1070

// @f4 0x1412d10d0
// BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_1412d10e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTSmartPointer_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTSmartPointer_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTSmartPointer_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_1412d10e0

// @f4 0x1412d1130
// BSScript::Internal::CachedErrorMessageImpl<char *>::`scalar deleting destructor'
namespace f4m_1412d1140 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1140 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1140* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d1140* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1140* CachedErrorMessageImpl1412d1140::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412d1140

// @f4 0x1412d11a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >::`scalar deleting destructor'
namespace f4m_1412d11b0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d11b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d11b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d11b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d11b0* CachedErrorMessageImpl1412d11b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412d11b0

// @f4 0x1412d1210
// BSScript::Internal::CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >::`scalar deleting destructor'
namespace f4m_1412d1220 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl1412d1220 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl1412d1220* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl1412d1220* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl1412d1220* CachedErrorMessageImpl1412d1220::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412d1220

// @f4 0x1412d1280
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,
namespace f4m_1412d1290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142ca2068[];
extern unsigned char DAT_142d8e138[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* std_Func_impl_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d8e138;
    BSFixedString_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = DAT_142ca2068;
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
}   // namespace f4m_1412d1290

// @f4 0x1412d12f0
// GameScript::AnimCallbackMgr::AnimEvent::`scalar deleting destructor'
namespace f4m_1412d1300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* AnimCallbackMgr_AnimEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1412d1300

// @f4 0x1412d1350
// GameScript::Internal::AnimationCallbacks::`scalar deleting destructor'
namespace f4m_1412d1360 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Internal_AnimationCallbacks_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Internal_AnimationCallbacks_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Internal_AnimationCallbacks_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412d1360

// @f4 0x1412d13b0
// GameScript::Internal::AnimationEventCallback::`scalar deleting destructor'
namespace f4m_1412d13c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Internal_AnimationEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Internal_AnimationEventCallback_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Internal_AnimationEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412d13c0

// @f4 0x1412d1410
// GameScript::Internal::CallbackList::`scalar deleting destructor'
namespace f4m_1412d1420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_KillTable_2(void*, void (*)(), unsigned char);
void* BSTArray_Clear(void*, unsigned char);
void BSTScatterTableKernel_NoOpFunctor_2();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);

void* Internal_CallbackList_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_2(&apArg1->m30, BSTScatterTableKernel_NoOpFunctor_2, 1);
    BSTArray_Clear(&apArg1->m10, 1);
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_1412d1420

// @f4 0x1412d14b0
// GameScript::Internal::LatentAnimationCallback::`scalar deleting destructor'
namespace f4m_1412d14c0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* Internal_LatentAnimationCallback_scalar_deleting_destructor(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1412d14c0

// @f4 0x1412d1560
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412d1570 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSFixedString_ctor_2(void*, void*);

struct Functor_1412d1570 {
    void* vftable;
    void* allocator;
};

struct Elem_1412d1570 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
};

struct Obj_1412d1570 {
    Elem_1412d1570* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint8_t m_o10[1];
};

uint32_t BSTArray_Add(Obj_1412d1570* self, Elem_1412d1570* src) {
    Functor_1412d1570 functor;
    functor.vftable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o10, &functor, self->m_o8, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_1412d1570* elem = self->m_o0 + idx;
        if (elem) {
            elem->m_o0 = src->m_o0;
            BSFixedString_ctor_2(&elem->m_o8, &src->m_o8);
        }
    }
    return idx;
}
}   // namespace f4m_1412d1570

// @f4 0x1412d15f0
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412d1600 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class LatentAnimationCallback : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_LatentAnimationCallbackPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_LatentAnimationCallbackPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_LatentAnimationCallbackPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_LatentAnimationCallbackPtrArray::Add(const GameScript_Internal_LatentAnimationCallbackPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_LatentAnimationCallbackPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_LatentAnimationCallbackPtr*>(data)[index]) GameScript_Internal_LatentAnimationCallbackPtr(item);
    }
    return index;
}
}   // namespace f4m_1412d1600

// @f4 0x1412d1660
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1412d1670 {
char* BSTObjectArena_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_1412d1670

// @f4 0x1412d19e0
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412d19f0 {
struct GameScript_AnimCallbackMgr_AnimEvent;  // GameScript::AnimCallbackMgr::AnimEvent

// BSTArray<GameScript::AnimCallbackMgr::AnimEvent, BSTArrayHeapAllocator>
struct GameScript_AnimCallbackMgr_AnimEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_AnimCallbackMgr_AnimEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::AnimCallbackMgr::AnimEvent) */);
}
}   // namespace f4m_1412d19f0

// @f4 0x1412d1a20
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412d1a30 {
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_LatentAnimationCallbackBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412d1a30

// @f4 0x1412d1a60
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412d1a70 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1a70

// @f4 0x1412d1ab0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::   bstscattertable.h:1665
namespace f4m_1412d1ac0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1ac0

// @f4 0x1412d1b00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412d1b10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1412d1b10

// @f4 0x1412d1cd0
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412d1ce0 {
extern "C" void BSFixedString_dtor(void* member);

struct _1412d1ce0_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~_1412d1ce0_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_1412d1ce0 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_1412d1ce0_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_1412d1ce0_Elem();
            ++p;
        }
    }

    void ClearElements_1412d1ce0(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_1412d1ce0::ClearElements_1412d1ce0(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_1412d1ce0_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412d1ce0

// @f4 0x1412d1d40
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412d1d50 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Node { long refs; char pad[0xc]; RefObj* obj; };
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager DAT_1438cc980;
extern PoolState DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
struct NodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    void BSTArray_Clear(bool freeMemory);
};
void NodeArray::BSTArray_Clear(bool freeMemory) {
    Node** items = (Node**)alloc.data;
    if (items) {
        unsigned int n = base.size;
        if (n) {
            unsigned __int64 count = n;
            do {
                Node* node = *items;
                if (node && _InterlockedDecrement(&node->refs) == 0) {
                    RefObj* o = node->obj;
                    if (o && _InterlockedDecrement(&o->refs) == 0) o->Delete(1);
                    if (DAT_1438cce00.state != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(node, false);
                }
                ++items;
            } while (--count);
        }
        if (freeMemory) alloc.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412d1d50

// @f4 0x1412d1e50
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1412d1e60 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_1412d1e60 {
    virtual ~RefObj_1412d1e60();
    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct Item_1412d1e60 {
    RefObj_1412d1e60* ptr;

    ~Item_1412d1e60() {
        RefObj_1412d1e60* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1412d1e60 {
    Item_1412d1e60 items[32];
    Page_1412d1e60* next;
};

struct ChunkQueue_1412d1e60 {
    uint64_t unk00;
    Page_1412d1e60* head;
    Page_1412d1e60** tailNext;
    Page_1412d1e60* tail;
    Page_1412d1e60* freeList;
    Item_1412d1e60* headPtr;
    Item_1412d1e60* curItem;
    uint32_t count;

    void PopFrontPage(Page_1412d1e60* cur, Page_1412d1e60* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1412d1e60::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1412d1e60();
        Page_1412d1e60* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1412d1e60* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1412d1e60

// @f4 0x1412d1fb0
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1412d1fc0 {
// src: reasoned name. A counted object (count at +8), deleted through its virtual destructor at zero.
class StackedCounted0 {
public:
    virtual ~StackedCounted0();
    long refCount;  // 08
};

// src: reasoned name. A stack of counted pointers kept in 0x100-byte blocks: the block at +8, the top at +0x30 and
// the count at +0x38.
struct CountedPointerStack0 {
    void* unk00;                  // 00
    char* block;                  // 08
    char unk10[0x20];
    StackedCounted0** top;  // 30
    uint32_t count;               // 38
};

void BSTObjectArena_RemoveHeadPage(CountedPointerStack0* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Drops the top pointer's reference, steps past it (moving to
// the next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront(CountedPointerStack0* stack, bool flag)
{
    StackedCounted0* object = *stack->top;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x100) {
        BSTObjectArena_RemoveHeadPage(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_1412d1fc0

// @f4 0x1412d2090
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:209
namespace f4m_1412d20a0 {
struct Base_1412d20a0 { char b[8]; };
void BSFixedString_ctor_2(Base_1412d20a0* self, void* name) throw();

struct Obj_1412d20a0 : Base_1412d20a0 {
    long* ref;
    void* extra;
};

void BSTScatterTableKernel_ConstructEntry(Obj_1412d20a0* self, void* extra, void* name, long** src) {
    if (self) {
        BSFixedString_ctor_2(self, name);
        self->ref = *src;
        if (*src)
            _InterlockedIncrement(*src);
        self->extra = extra;
    }
}
}   // namespace f4m_1412d20a0

// @f4 0x1412d20e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412d20f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d20f0

// @f4 0x1412d2120
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::   bstscattertable.h:1666
namespace f4m_1412d2130 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d2130

// @f4 0x1412d2160
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412d2170 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d2170

// @f4 0x1412d21e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:211
namespace f4m_1412d21f0 {
void Internal_CallbackList_scalar_deleting_destructor(char*, uint32_t);
void BSFixedString_dtor(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            Internal_CallbackList_scalar_deleting_destructor(value1, 1);
        }
    }
    BSFixedString_dtor(arg0);
}
}   // namespace f4m_1412d21f0

// @f4 0x1412d2220
// BSTArray<GameScript::AnimCallbackMgr::AnimEvent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412d2230 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_1412d2230 { void* key; BSFixedString value; };
struct KeyedStringArray_1412d2230 { KeyedString_1412d2230* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_1412d2230::DestroyRange(uint32_t index, uint32_t count) { KeyedString_1412d2230* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString_1412d2230(); }
}   // namespace f4m_1412d2230

// @f4 0x1412d2260
// BSTArray<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1412d2270 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void*, bool) throw();
    void MemoryManager_UpdateInitState(int*) throw();
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

struct BSIntrusiveRefCounted { long refCount; };
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine() throw();
};
}
namespace GameScript { namespace Internal {
class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    unsigned uiRemainingEvents;
    unsigned uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    static void operator delete(void* memory) throw() {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
        DAT_1438cc980.MemoryManager_Deallocate(memory, false);
    }
};
} }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> CallbackPtr;

template<>
// src: PC_PDB_2019 0x1412d2270
void BSTArray<CallbackPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    CallbackPtr* next = static_cast<CallbackPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CallbackPtr();
}
}   // namespace f4m_1412d2270

// @f4 0x1412d2420
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript::   bsthashmap.h:211
namespace f4m_1412d2430 {
struct Table_1412d2430
{
    char pad000[0x20];
    void* entries;                  // 0x20
};

struct Owner_1412d2430
{
    char pad000[8];
    Table_1412d2430 table;          // 0x08
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void* BSTScatterTableKernel_GetAt(Table_1412d2430* table, void* entries, uint32_t hash, const uint32_t* key, void* out);

void* BSTHashMapBase_GetAt(Owner_1412d2430* self, const uint32_t* key, void* out)
{
    Table_1412d2430* table = &self->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt(table, table->entries, hash, key, out);
}
}   // namespace f4m_1412d2430

// @f4 0x1412d2490
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::Inte   bsthashmap.h:211
namespace f4m_1412d24a0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1412d24a0

// @f4 0x1412d24f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:301
namespace f4m_1412d2500 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d2500

// @f4 0x1412d2550
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:301
namespace f4m_1412d2560 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d2560

// @f4 0x1412d25b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:301
namespace f4m_1412d25c0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d25c0

// @f4 0x1412d2610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1133
namespace f4m_1412d2620 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1412d2620
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_1412d2620::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_1412d2620* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1412d2620

// @f4 0x1412d2660
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1133
namespace f4m_1412d2670 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_1412d2670

// @f4 0x1412d2700
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1133
namespace f4m_1412d2710 {
struct Obj_1412d2710;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t key, uint32_t flag);

struct Table_1412ce3a0 {
    void BSTScatterTableKernel_GetAt_3(void* bucket, uint32_t hash, void* key, void* extra);
};

struct Obj_1412d2710 {
    char pad[0x20];
    void* bucket;
    void BSTScatterTableBase_GetAtImpl_3(uint64_t* key, void* extra);
};

void BSTScatterTableKernel_GetAt_3(Obj_1412d2710* self, void* bucket, uint32_t hash, uint64_t* key, void* extra);

void Obj_1412d2710::BSTScatterTableBase_GetAtImpl_3(uint64_t* key, void* extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_GetAt_3(this, bucket, hash, key, extra);
}
}   // namespace f4m_1412d2710

// @f4 0x1412d2760
// BSScript::Internal::CachedErrorMessageImpl<char *>::GetErrorMsg   bsscripterrorlogger.h:190
namespace f4m_1412d2770 {
void BSFixedString_ctor_3(char**, char*);
void atexit_f(char*);
void BSFixedString_op_shift_left(char*, char*);
void BSFixedString_op_assign(char*, char*);
extern char QEmptyString_2_destroy_empty[];
extern char DAT_142c4bb83[];
extern char* DAT_1458d4170;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Internal_CachedErrorMessageImpl_GetErrorMsg(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1458d4178;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_1458d4178 = value2;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        BSFixedString_op_shift_left((arg0 + 0x10), value8);
    }
    BSFixedString_op_assign(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1412d2770

// @f4 0x1412d27e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_3dbd811ff149bd5578ab6a4d127170a7> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1412d27f0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_3dbd811f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_3dbd811f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1412d27f0

// @f4 0x1412d2860
// BSScript::Internal::CachedErrorMessageImpl<<lambda_845510b31e7011c8184d72d6539c2786> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1412d2870 {
struct BSFixedString_1412d2870 {
    const char* data;
    bool operator==(const BSFixedString_1412d2870& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1412d2870 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e0e8[];
    void QEmptyString_2_destroy_empty_2();
    int atexit(void (*fn)());
    BSFixedString_1412d2870* BSFixedString_ctor_3(BSFixedString_1412d2870* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_1412d2870* BSFixedString_op_shift_left(BSFixedString_1412d2870* self, const char* s);
    BSFixedString_1412d2870* BSFixedString_op_assign(BSFixedString_1412d2870* self, const BSFixedString_1412d2870& rhs);
}

struct BSStringT_1412d2870 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1412d2870() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_1412d2870 {
    void* vtbl;
    const char** pStr;
    BSFixedString_1412d2870 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1412d2870
    void GetErrorMsg(BSFixedString_1412d2870* arMessage) const;
};

void CachedErrorMessageImpl_1412d2870::GetErrorMsg(BSFixedString_1412d2870* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty_2);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_1412d2870 b;
            BSStringT_SPrintF_2(&b, DAT_142d8e0e8, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_1412d2870*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_1412d2870

// @f4 0x1412d2930
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:236
namespace f4m_1412d2940 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412d2940

// @f4 0x1412d2990
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:236
namespace f4m_1412d29a0 {
// BSTScatterTableEntry<BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSScript::Object* and values BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412d29a0

// @f4 0x1412d29f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:236
namespace f4m_1412d2a00 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412d2a00

// @f4 0x1412d2b50
// BSTScatterTableDefaultHashPolicy<BSScript::Object *>::Hash   bstscattertable.h:1634
namespace f4m_1412d2b60 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1412d2b60

// @f4 0x1412d2cc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:148
namespace f4m_1412d2cd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1412d2cd0

// @f4 0x1412d2cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:148
namespace f4m_1412d2ce0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1412d2ce0

// @f4 0x1412d2ce0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:148
namespace f4m_1412d2cf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1412d2cf0

// @f4 0x1412d2cf0
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1412d2d00 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1412d2d00

// @f4 0x1412d2d00
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1412d2d10 {
struct Self1412d2d10 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x38 is zero
bool BSTObjectArena_QEmpty(Self1412d2d10* self)
{
    return !self->value;
}
}   // namespace f4m_1412d2d10

// @f4 0x1412d2d10
// GameScript::Internal::AnimationCallbacks::QEmpty   bgsgamescriptanimcallbackmgr.h:168
namespace f4m_1412d2d20 {
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter_1412d2d20
{
	void* unk00;   // 00
	void* unk08;   // 08
	void* unk10;   // 10
	int unk18;     // 18
	int m_used;    // 1C
	int m_total;   // 20

	bool Internal_AnimationCallbacks_QEmpty() const;
};

// True when the two values are equal.
bool Counter_1412d2d20::Internal_AnimationCallbacks_QEmpty() const
{
	return m_used - m_total == 0;
}
}   // namespace f4m_1412d2d20

// @f4 0x1412d2d20
// GameScript::Internal::CallbackList::QEmpty   bgsgamescriptanimcallbackmgr.h:127
namespace f4m_1412d2d30 {
// Reasoned: whether nothing is pending (0x20) and the two counters (0x34, 0x38) agree.
struct FUN_1412d2d30_Object
{
    bool Internal_CallbackList_QEmpty() const;

    uint8_t  unk00[0x20];
    uint32_t pending; // 0x20
    uint8_t  unk24[0x10];
    int32_t  issued;  // 0x34
    int32_t  done;    // 0x38
};

bool FUN_1412d2d30_Object::Internal_CallbackList_QEmpty() const
{
    if (pending == 0 && issued - done == 0)
        return true;
    return false;
}
}   // namespace f4m_1412d2d30

// @f4 0x1412d2d40
// GameScript::Internal::CallbackList::QEventName   bgsgamescriptanimcallbackmgr.h:131
namespace f4m_1412d2d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* Internal_CallbackList_QEventName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2d50

// @f4 0x1412d2d50
// GameScript::Internal::AnimationCallbacks::QFormID   bgsgamescriptanimcallbackmgr.h:164
namespace f4m_1412d2d60 {
// The object whose state word at 0x0C this reads (src: reasoned name).
struct UnkObject_1412d2d60
{
    uint8_t unknown00[0x0C];
    uint32_t state0C;
};

uint32_t Internal_AnimationCallbacks_QFormID(UnkObject_1412d2d60* object)
{
    return object->state0C;
}
}   // namespace f4m_1412d2d60

// @f4 0x1412d2d60
// BSTSingletonSDM<GameScript::AnimCallbackMgr,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1412d2d70 {
extern void* DAT_145adc8f8;

void* BSTSingletonSDM_QInstance()
{
    return DAT_145adc8f8;
}
}   // namespace f4m_1412d2d70

// @f4 0x1412d2d70
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr> > >::QInstance   bstsingleton.h:138
namespace f4m_1412d2d80 {
extern void* DAT_145adc8f8;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_145adc8f8;
}
}   // namespace f4m_1412d2d80

// @f4 0x1412d2d80
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr,BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1412d2d90 {
extern char DAT_145adc8f8;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr() const
{
    return &DAT_145adc8f8;
}
}   // namespace f4m_1412d2d90

// @f4 0x1412d2d90
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1412d2da0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1412d2da0

// @f4 0x1412d2da0
// BSTScatterTableDefaultKVStorage<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1412d2db0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1412d2db0

// @f4 0x1412d2db0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::QKey   bstscattertable.h:1615
namespace f4m_1412d2dc0 {
void* BSTScatterTableDefaultKVStorage_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_1412d2dc0

// @f4 0x1412d2dc0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1412d2dd0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1412d2dd0

// @f4 0x1412d2dd0
// BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1412d2de0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1412d2de0

// @f4 0x1412d2de0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1412d2df0 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_1412d2df0

// @f4 0x1412d2df0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript::   bsthashmap.h:309
namespace f4m_1412d2e00 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412d2e00

// @f4 0x1412d2e00
// BSTHashMapBase<BSTHashMapTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSScript::Object *,BSTSmartPoin   bsthashmap.h:309
namespace f4m_1412d2e10 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_2(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412d2e10

// @f4 0x1412d2e10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::Inte   bsthashmap.h:309
namespace f4m_1412d2e20 {
struct ObjectWithCounts {
  void *unk00;
  uint32_t unk08;
  uint32_t value0c;
  uint32_t value10;
};

int BSTHashMapBase_QSize_3(const ObjectWithCounts *object) {
  return object->value0c - object->value10;
}
}   // namespace f4m_1412d2e20

// @f4 0x1412d2e20
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_1412d2e30 {
// Stand-in view of the object whose dword at 0x38 this reads.
struct ObjectFields38
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t value38;
};

// Reads the value at 0x38.
int32_t BSTObjectArena_QSize(const ObjectFields38* holder)
{
    return holder->value38;
}
}   // namespace f4m_1412d2e30

// @f4 0x1412d2e30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1243
namespace f4m_1412d2e40 {
struct Record_1412d2e40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1412d2e40* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e40

// @f4 0x1412d2e40
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1243
namespace f4m_1412d2e50 {
struct Record_1412d2e50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_2(const Record_1412d2e50* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e50

// @f4 0x1412d2e50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1243
namespace f4m_1412d2e60 {
struct Record_1412d2e60
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_3(const Record_1412d2e60* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e60

// @f4 0x1412d2e60
// GameScript::`anonymous namespace'::SaveArrayFunctor<BSTSmartPointer<GameScript::Internal::LatentAnimationCallback,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptanimcallbackmgr.cpp:133
namespace f4m_1412d2e70 {
unsigned char GameScript_SaveArrayFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e70

// @f4 0x1412d2e70
// GameScript::`anonymous namespace'::SaveMapFunctor<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptanimcallbackmgr.cpp:102
namespace f4m_1412d2e80 {
unsigned char GameScript_SaveMapFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e80

// @f4 0x1412d2e80
// GameScript::`anonymous namespace'::SaveMapFunctor<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptanimcallbackmgr.cpp:102
namespace f4m_1412d2e90 {
unsigned char GameScript_SaveMapFunctor_QSuccess_2(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e90

// @f4 0x1412d2e90
// GameScript::`anonymous namespace'::SaveMapFunctor<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::QSuccess   bgsgamescriptanimcallbackmgr.cpp:102
namespace f4m_1412d2ea0 {
unsigned char GameScript_SaveMapFunctor_QSuccess_3(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2ea0

// @f4 0x1412d2ea0
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:163
namespace f4m_1412d2eb0 {
extern char DAT_14380af40;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14380af40;
}
}   // namespace f4m_1412d2eb0

// @f4 0x1412d2eb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:163
namespace f4m_1412d2ec0 {
extern char DAT_14380af44;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14380af44;
}
}   // namespace f4m_1412d2ec0

// @f4 0x1412d2ec0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1412d2ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ed0

// @f4 0x1412d2ed0
// BSTScatterTableDefaultKVStorage<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1412d2ee0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ee0

// @f4 0x1412d2ee0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_1412d2ef0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ef0

// @f4 0x1412d2ef0
// BSTScatterTableEntry<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1412d2f00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f00

// @f4 0x1412d2f00
// BSTScatterTableEntry<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1412d2f10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f10

// @f4 0x1412d2f10
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1412d2f20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f20

// @f4 0x1412d2f20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:916
namespace f4m_1412d2f30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412d2f30

// @f4 0x1412d3030
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:916
namespace f4m_1412d3040 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412d3040

// @f4 0x1412d3140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:916
namespace f4m_1412d3150 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_3(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_6(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412d3150

// @f4 0x1412d3270
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::AnimationEventCallback>::Release   bstsmartpointer.h:428
namespace f4m_1412d3280 {

struct ReferencedResourceStorage1412d3280 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void Internal_AnimationEventCallback_dtor(ReferencedResourceStorage1412d3280* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412d3280(ReferencedResourceStorage1412d3280* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        Internal_AnimationEventCallback_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412d3280

// @f4 0x1412d32e0
// BSTSmartPointerIntrusiveRefCount<GameScript::Internal::LatentAnimationCallback>::Release   bstsmartpointer.h:428
namespace f4m_1412d32f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
            if (value2 != 0) {
                long value3 = _InterlockedDecrement(reinterpret_cast<long*>((value2 + 0x8)));
                if (value3 == 0) {
                    char* value4 = *reinterpret_cast<char**>(value2);
                    (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
                }
            }
            int value6 = DAT_1438cce00;
            if (value6 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_1412d32f0

// @f4 0x1412d3340
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<GameScript::   bsthashmap.h:238
namespace f4m_1412d3350 {
struct UnkMap_1412d3350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412d3350
{
    uint64_t unk00;
    UnkMap_1412d3350 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1412d3350* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1412d3350* a_this, const uint32_t* a_key)
{
    UnkMap_1412d3350* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d3350

// @f4 0x1412d3390
// BSTHashMapBase<BSTHashMapTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSScript::Object *,BSTSmartPoin   bsthashmap.h:238
namespace f4m_1412d33a0 {
struct UnkTable_1412d33a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412d33a0
{
    uint64_t unk00;
    UnkTable_1412d33a0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_1412d33a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1412d33a0* owner, uint64_t* key)
{
    UnkTable_1412d33a0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412d33a0

// @f4 0x1412d33e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::Inte   bsthashmap.h:238
namespace f4m_1412d33f0 {
struct UnkTable_1412d33f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412d33f0
{
    uint64_t unk00;
    UnkTable_1412d33f0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_1412d33f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_1412d33f0* owner, uint64_t* key)
{
    UnkTable_1412d33f0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412d33f0

// @f4 0x1412d3430
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:691
namespace f4m_1412d3440 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3440

// @f4 0x1412d3450
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:691
namespace f4m_1412d3460 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_2(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3460

// @f4 0x1412d3470
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:691
namespace f4m_1412d3480 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_3(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(table, entries, count, key, &removed);
}
}   // namespace f4m_1412d3480

// @f4 0x1412d3490
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<GameScript::Inte   bsthashmap.h:410
namespace f4m_1412d34a0 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1412d34a0

// @f4 0x1412d34b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1442
namespace f4m_1412d34c0 {
// src: PC_PDB_2019 0x1412d34c0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at:
// unlink it from its hash chain (or move the following entry down into its slot),
// release the entry's value, then step the iterator forward over the free slots.

struct Entry
{
    unsigned int key;   // 0x00
    unsigned int pad;   // 0x04
    void* value;        // 0x08  BSTSmartPointer<AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>
    Entry* next;        // 0x10  next entry in the hash chain, null when the slot is free
};

struct AnimationCallbacks
{
    virtual ~AnimationCallbacks();  // vtable slot 0, the deleting destructor

    long refCount;                  // 0x08  intrusive reference count
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtFree() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator RemoveAtImpl(const Iterator& where);
};

void BSTScatterTableEntry_op_assign(Entry* dst, const Entry* src);
void BSCRC32_GenerateCRC_2(unsigned int& crc, unsigned int value, unsigned int init);

Iterator Table::RemoveAtImpl(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC_2(crc, entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                BSTScatterTableEntry_op_assign(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            AnimationCallbacks* value = (AnimationCallbacks*)removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                delete value;
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtFree())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace f4m_1412d34c0

// @f4 0x1412d35b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1442
namespace f4m_1412d35c0 {
// One slot of a chained scatter table: key, value and the chain link.
// The link is null for a free slot and points at a sentinel for a chain tail.
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

// Position in the table: the current slot and the one-past-end limit.
struct Iterator {
    Entry* entry;
    Entry* end;
    Iterator(Entry* e, Entry* l) : entry(e), end(l) {}
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t& out, uint64_t key, uint32_t init);
void BSTScatterTableEntry_op_assign_2(Entry* dst, const Entry* src);
void* Internal_CallbackList_scalar_deleting_destructor(void* object, unsigned int flags);
void BSFixedString_dtor(Entry* object);
}

struct Table {
    uint32_t field0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t fieldC;
    void* sentinel;
    uint64_t field18;
    Entry* entries;

    // src: reasoned name; remove the slot at aWhere and return the next occupied slot.
    Iterator BSTScatterTableBase_RemoveAtImpl(const Iterator& aWhere);
};

Iterator Table::BSTScatterTableBase_RemoveAtImpl(const Iterator& aWhere)
{
    Entry* entry = aWhere.entry;
    if (entry)
    {
        Entry* freed = entry->next;
        if (freed)
        {
            if (freed == this->sentinel)
            {
                uint32_t crc;
                BSCRC32_GenerateCRC(crc, (uint64_t)entry->key, 0);
                Entry* slot = &this->entries[crc & (this->capacity - 1)];
                if (slot != entry)
                {
                    Entry* node = slot;
                    while (node->next != entry)
                        node = node->next;
                    node->next = (Entry*)this->sentinel;
                }
                freed = entry;
                ++entry;
            }
            else
            {
                BSTScatterTableEntry_op_assign_2(entry, freed);
                if (freed < entry)
                    ++entry;
            }

            void* value = freed->value;
            freed->next = 0;
            if (value)
            {
                if (_InterlockedDecrement((long*)value) == 0)
                    Internal_CallbackList_scalar_deleting_destructor(value, 1);
            }
            BSFixedString_dtor(freed);
            ++this->freeCount;
        }

        while (true)
        {
            bool stop = entry >= aWhere.end || entry->next != 0;
            if (stop)
                break;
            ++entry;
        }
    }
    return Iterator(entry, aWhere.end);
}
}   // namespace f4m_1412d35c0

// @f4 0x1412d37d0
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1412d37e0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1412d37e0

// @f4 0x1412d3850
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1159
namespace f4m_1412d3860 {
struct UnkMap_1412d3860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1412d3860* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1412d3860* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412d3860

// @f4 0x1412d38a0
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1159
namespace f4m_1412d38b0 {
struct HashMap_1412d38b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_1412d38b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1412d38b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d38b0

// @f4 0x1412d38f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1159
namespace f4m_1412d3900 {
struct HashMap_1412d3900
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_1412d3900* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_1412d3900* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412d3900

// @f4 0x1412d3940
// BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1412d3950 {
struct PoolBlock_1412d3950
{
    void* items[32];
    PoolBlock_1412d3950* next;
};

struct BlockPool_1412d3950
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1412d3950** tailLink;
    PoolBlock_1412d3950* current;
    PoolBlock_1412d3950* freeList;
    void** cursor;
    PoolBlock_1412d3950* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1412d3950* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1412d3950* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1412d3950* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1412d3950*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1412d3950));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1412d3950

// @f4 0x1412d3a50
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_1412d3a60 {
extern "C" void BSFixedString_op_assign(void* self);
extern "C" void Internal_CallbackList_scalar_deleting_destructor(void* self, int flags);

struct FUN_1412d3a60_Struct
{
    uint64_t unk00;
    long* refCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_Set(FUN_1412d3a60_Struct* self, FUN_1412d3a60_Struct* other)
{
    BSFixedString_op_assign(self);

    long* newRef = other->refCount;
    long* oldRef = self->refCount;

    if (newRef != oldRef)
    {
        if (newRef != nullptr)
        {
            _InterlockedIncrement(newRef);
        }
        self->refCount = newRef;
        if (oldRef != nullptr)
        {
            if (_InterlockedDecrement(oldRef) == 0)
            {
                Internal_CallbackList_scalar_deleting_destructor(oldRef, 1);
            }
        }
    }
}
}   // namespace f4m_1412d3a60

// @f4 0x1412d3aa0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_1412d3ab0 {
struct RefCounted
{
    long refCount;
};

struct SourceSlot
{
    RefCounted* pointer;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    RefCounted* pointer;
};

void BSFixedString_op_assign(TargetObject* object, uint32_t count, SourceSlot* source);
void Internal_CallbackList_scalar_deleting_destructor(RefCounted* object, int flags);

void BSTScatterTableDefaultKVStorage_Set_2(TargetObject* object, uint32_t count, SourceSlot* source)
{
    BSFixedString_op_assign(object, count, source);
    RefCounted* next = source->pointer;
    RefCounted* previous = object->pointer;
    if (next != previous)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        object->pointer = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                Internal_CallbackList_scalar_deleting_destructor(previous, 1);
        }
    }
}
}   // namespace f4m_1412d3ab0

// @f4 0x1412d3b20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefau   bstscattertable.h:370
namespace f4m_1412d3b30 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412d3b30

// @f4 0x1412d3c70
// BSTScatterTableKernel<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatter   bstscattertable.h:370
namespace f4m_1412d3c80 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412d3c80

// @f4 0x1412d3dc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:370
namespace f4m_1412d3dd0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412d3dd0

// @f4 0x1412d3f10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:1077
namespace f4m_1412d3f20 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412d3f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412d3f20* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1412d3f20* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_1412d3f20* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1412d3f20

// @f4 0x1412d3fa0
// BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object *,BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:1077
namespace f4m_1412d3fb0 {
// BSTScatterTableBase_SetAtImpl_5: inserts a_value under a pointer key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_2(PointerKeyMap* a_map, void* a_entries, unsigned int a_hash, void** a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_2(PointerKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_5(PointerKeyMap* a_map, void** a_key, void* a_value)
{
    HashCode hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        BSTScatterTableBase_Rehash_2(a_map);
    }
}
}   // namespace f4m_1412d3fb0

// @f4 0x1412d4030
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashP   bstscattertable.h:1077
namespace f4m_1412d4040 {
struct HashMap_1412d4040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1412d4040* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_1412d4040* map);

void BSTScatterTableBase_SetAtImpl_6(HashMap_1412d4040* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_1412d4040

// @f4 0x1412d4210
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d4220 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
void BSFixedString_ctor_2(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8e138;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* std_Func_impl_Copy(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8e138;
        copy->callable.handle = self->callable.handle;
        BSFixedString_ctor_2(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace f4m_1412d4220

// @f4 0x1412d42b0
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d42c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct AnimationEventArgumentsFuncImpl
{
    virtual AnimationEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual AnimationEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~AnimationEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void AnimationEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1412d42c0

// @f4 0x1412d4310
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d4320 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_AnimationEventArguments_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    GameScript_AnimationEventArguments_op_call(&apArg1->m8);
}
}   // namespace f4m_1412d4320

// @f4 0x1412d4320
// std::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Get   xrefwrap:326
namespace f4m_1412d4330 {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_Get(void* object)
{
    return object;
}
}   // namespace f4m_1412d4330

// @f4 0x1412d4330
// std::_Callable_base<GameScript::`anonymous namespace'::AnimationEventArguments,0>::_Get   xrefwrap:321
namespace f4m_1412d4340 {
// Returns the object it was given (src: reasoned name).
void* std_Callable_base_Get_2(void* object)
{
    return object;
}
}   // namespace f4m_1412d4340

// @f4 0x1412d4340
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d4350 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d4350

// @f4 0x1412d4350
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d4360 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
void BSFixedString_ctor_2(void* string, const void* source);

// The thread scrap-heap STL allocator the function object is built with.
struct AnimEventScrapAllocator {
    AnimEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142d8e138;

// GameScript::AnimationEventArguments, the callable the function object holds.
struct AnimationEventArguments {
    void* handle;
    void* eventName;
    void* scriptObject;
};

struct AnimationEventFuncImpl {
    const void* vtable;
    AnimationEventArguments callable;
    AnimEventScrapAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::AnimationEventArguments>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
AnimationEventFuncImpl* std_Func_impl_Move(const AnimationEventFuncImpl* self, void* where)
{
    AnimEventScrapAllocator allocator;
    AnimationEventFuncImpl* copy = static_cast<AnimationEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<AnimationEventFuncImpl*>(allocator.allocate(sizeof(AnimationEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8e138;
        copy->callable.handle = self->callable.handle;
        BSFixedString_ctor_2(&copy->callable.eventName, &self->callable.eventName);
        copy->callable.scriptObject = self->callable.scriptObject;
    }
    return copy;
}
}   // namespace f4m_1412d4360

// @f4 0x1412d43f0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:515
namespace f4m_1412d4400 {
struct Node
{
    virtual void unknown000() = 0;
    virtual Node* unknownVirtual008(Node* object) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(bool flag) = 0;
    uint8_t unknown008[0x10];
    Node* pointer;
};

void std_Func_class_Resetm(Node* object, Node* source)
{
    Node* ptr = source->pointer;
    if (ptr == NULL)
    {
        object->pointer = ptr;
        return;
    }
    if (ptr == source)
    {
        object->pointer = ptr->unknownVirtual008(object);
        ptr = source->pointer;
        if (ptr != NULL)
        {
            ptr->unknown020(ptr != source);
            source->pointer = NULL;
        }
        return;
    }
    object->pointer = ptr;
    source->pointer = NULL;
}
}   // namespace f4m_1412d4400

// @f4 0x1412d4470
// std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_1412d4480 {
// src: reasoned name

extern unsigned char DAT_14380af50[];

void* std_Func_impl_Target_type()
{
    return DAT_14380af50;
}
}   // namespace f4m_1412d4480

// @f4 0x1412d4480
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std   bstscrapstlallocator.h:105
namespace f4m_1412d4490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1412d4490

// @f4 0x1412d4510
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::`anonymous namespace'::AnimationEventArguments,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std   bstscrapstlallocator.h:114
namespace f4m_1412d4520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1412d4520

// @f4 0x142ad2340
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad2350 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad2350

// @f4 0x142ad2350
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad2360 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad2360

// @f4 0x142ad2380
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2390 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad2390

// @f4 0x142ad23b0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnAnimationEventC''   bgsgamescriptanimcallbackmgr.cpp:26
namespace f4m_142ad23c0 {
struct BSFixedString;
extern BSFixedString sOnAnimationEventC_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void GameScript_destroy_sOnAnimationEventC();
int atexit_f(void (*function)());

// Builds the global "OnAnimationEvent" string and schedules its release.  src: STRING "OnAnimationEvent"
int GameScript_init_sOnAnimationEventC()
{
    BSFixedString_ctor_3(&sOnAnimationEventC_f, "OnAnimationEvent");
    return atexit_f(GameScript_destroy_sOnAnimationEventC);
}
}   // namespace f4m_142ad23c0

// @f4 0x142ad23e0
// GameScript::`anonymous namespace'::`dynamic initializer for 'sOnAnimationEventUnregisteredC''   bgsgamescriptanimcallbackmgr.cpp:27
namespace f4m_142ad23f0 {
struct BSFixedString;
extern BSFixedString sOnAnimationEventUnregisteredC_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void GameScript_destroy_sOnAnimationEventUnregisteredC();
int atexit_f(void (*function)());

// Builds the global "OnAnimationEventUnregistered" string and schedules its release.  src: STRING "OnAnimationEventUnregistered"
int GameScript_init_sOnAnimationEventUnregisteredC()
{
    BSFixedString_ctor_3(&sOnAnimationEventUnregisteredC_f, "OnAnimationEventUnregistered");
    return atexit_f(GameScript_destroy_sOnAnimationEventUnregisteredC);
}
}   // namespace f4m_142ad23f0

// @f4 0x142ad2410
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2420 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad2420

// @f4 0x142ad2440
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2450 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad2450

// @f4 0x142ad2470
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad2480 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad2480

// @f4 0x142ad24a0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad24b0 {
struct BSFixedString;
extern BSFixedString sUserFlagConditional_f;
void BSFixedString_ctor_3(BSFixedString* string, const char* text);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*function)());

// Builds the global "conditional" string and schedules its release.  src: STRING "conditional"
int ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_3(&sUserFlagConditional_f, "conditional");
    return atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad24b0

// @f4 0x142bf6e00
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6e10

// @f4 0x142bf6e10
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6e20

// @f4 0x142bf6e20
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnAnimationEventC''
namespace f4m_142bf6e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAnimationEventC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnAnimationEventC() { BSFixedString_dtor(&sOnAnimationEventC_f); }
}   // namespace f4m_142bf6e30

// @f4 0x142bf6e30
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sOnAnimationEventUnregisteredC''
namespace f4m_142bf6e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAnimationEventUnregisteredC_f;
void BSFixedString_dtor(void *object);

void GameScript_destroy_sOnAnimationEventUnregisteredC() { BSFixedString_dtor(&sOnAnimationEventUnregisteredC_f); }
}   // namespace f4m_142bf6e40

// @f4 0x142bf6e40
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6e50

// @f4 0x142bf6e50
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6e60

// @f4 0x142bf6e60
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6e70

// @f4 0x142bf6e70
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf6e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf6e80
