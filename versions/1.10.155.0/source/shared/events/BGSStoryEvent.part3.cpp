#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407ec6c0
// BGSStoryEvent::QRef   bgsstoryevent.cpp:163
namespace f4m_1407ec6d0 {
uint64_t BGSStoryEvent_QRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8) + 0x8);
    *reinterpret_cast<uint32_t*>(arg2) = value1;
    return arg2;
}
}   // namespace f4m_1407ec6d0

// @f4 0x1407ec750
// BGSStoryEvent::SaveGame   bgsstoryevent.cpp:233
namespace f4m_1407ec760 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSRegisteredStoryEvent); only the fields used here
class BGSRegisteredStoryEvent
{
public:
    // src: reasoned name (kind of value held by one event member: 0 reference handle, 1/2/4 form, 3 value)
    enum MEMBER_TYPE
    {
    };

    // src: reasoned name (one member slot description of the event)
    struct Member
    {
        MEMBER_TYPE eType;      // 00
        uint8_t pad04[0x18 - 0x04];
    };

    uint32_t uiUniqueID;                // 00
    BSTArray<Member>* pMembers;         // 08
};

class BGSStoryEventManager;

// src: symbol map (BSTSingletonImplicit<BGSStoryEventManager>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

// src: PC_PDB_2019 (BGSStoryEvent)
class BGSStoryEvent
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiID;              // 00
    uint32_t uiIndex;           // 04
    uint64_t MemberArray[6];    // 08
};

// src: PC_PDB_2019 0x1407ec760
void BGSStoryEvent::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    const BGSRegisteredStoryEvent* event = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    apSaveGameBuffer->Write(uiID);
    uint32_t uiuniqueID = event->uiUniqueID;
    apSaveGameBuffer->Write(uiuniqueID);
    uint32_t uimemberCount = event->pMembers->size;
    apSaveGameBuffer->Write(uimemberCount);
    const uint32_t& count = uimemberCount;
    for (uint32_t i = 0; i < count; ++i) {
        BGSRegisteredStoryEvent::MEMBER_TYPE etype = (*event->pMembers)[i].eType;
        apSaveGameBuffer->SaveDataEndian(&etype, 4, 4, 0);
        switch (etype) {
        case 0: {
            ObjectRefHandle handle;
            handle.m_handle = (uint32_t)MemberArray[i];
            RefPointer ref = LookupRef(handle);
            apSaveGameBuffer->SaveFormID(ref.m_pointer, 0);
            if (ref.m_pointer)
                ref.m_pointer->DecRefHandle();
            break;
        }
        case 1:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 2:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        case 3: {
            uint32_t uivalue = (uint32_t)MemberArray[i];
            apSaveGameBuffer->Write(uivalue);
            break;
        }
        case 4:
            apSaveGameBuffer->SaveFormID((const TESForm*)MemberArray[i], 0);
            break;
        }
    }
}
}   // namespace f4m_1407ec760

// @f4 0x1407ec930
// BGSStoryEvent::LoadGame   bgsstoryevent.cpp:264
namespace f4m_1407ec940 {
class BGSLoadGameBuffer
{
public:
	void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
	bool LoadFormID(uint32_t& formID);
};

class TESForm
{
public:
	virtual ~TESForm();
	static TESForm* GetFormByNumericID(uint32_t formID);

	void* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};

class BGSKeyword : public TESForm
{
};

class BGSLocation : public TESForm
{
};

class NiRefObject
{
public:
	virtual ~NiRefObject();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

extern uint32_t BSUntypedPointerHandle_hNull;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = BSUntypedPointerHandle_hNull; }

	Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

enum STORY_EVENT_MEMBER_TYPE
{
	SEM_REF = 0,
	SEM_FORM = 1,
	SEM_LOCATION = 2,
	SEM_VALUE = 3,
	SEM_KEYWORD = 4,
	SEM_NONE = 5
};

struct BGSStoryEventMember
{
	STORY_EVENT_MEMBER_TYPE type;
	uint32_t pad04;
	uint64_t data08;
	uint64_t data10;
};

class BGSRegisteredStoryEvent
{
public:
	uint32_t eventType;
	BSTArray<BGSStoryEventMember>* members;
};

template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
	uint32_t GetEventIndex(uint32_t eventType) const;
	const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const;
};

class BGSStoryEvent
{
public:
	void LoadGame(BGSLoadGameBuffer* buffer);

	uint32_t eventID;
	uint32_t eventIndex;
	uint64_t memberData[8];
};

// src: PC_PDB_2019 0x1407ec940
void BGSStoryEvent::LoadGame(BGSLoadGameBuffer* buffer)
{
	buffer->LoadDataEndian(&eventID, 4, 4);
	uint32_t eventType = 0;
	buffer->LoadDataEndian(&eventType, 4, 4);
	uint32_t index = BGSStoryEventManager::QInstance().GetEventIndex(eventType);
	eventIndex = index;
	const BGSRegisteredStoryEvent* registered = BGSStoryEventManager::QInstance().GetEventData(index);
	uint32_t memberCount = 0;
	buffer->LoadDataEndian(&memberCount, 4, 4);
	for (uint32_t i = 0; i < memberCount; ++i)
	{
		STORY_EVENT_MEMBER_TYPE memberType = SEM_NONE;
		buffer->LoadDataEndian(&memberType, 4, 4);
		switch (memberType)
		{
		case 0:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(formID));
				BSPointerHandle<TESObjectREFR> handle = BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref);
				memberData[i] = handle.handle.handle;
			}
			break;
		case 1:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(TESForm::GetFormByNumericID(formID));
			}
			break;
		case 2:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSLocation*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		case 3:
			{
				uint32_t value = 0;
				buffer->LoadDataEndian(&value, 4, 4);
				memberData[i] = value;
			}
			break;
		case 4:
			{
				uint32_t formID = 0;
				buffer->LoadFormID(formID);
				memberData[i] = reinterpret_cast<uint64_t>(dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(formID)));
			}
			break;
		}
		if (i >= registered->members->size || memberType != (*registered->members)[i].type)
		{
			memberData[i] = 0;
		}
	}
}
}   // namespace f4m_1407ec940

// @f4 0x1407ecb60
// BGSStoryEvent::CheckMemberType   bgsstoryevent.cpp:221
namespace f4m_1407ecb70 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" void* BGSStoryEventManager_GetEventMemberArray(void* self, uint32_t index);

struct Cls_1407ecb70 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry_1407ecb70 {
    uint32_t unk00;
    uint8_t unk04[0x14];
};

struct Table_1407ecb70 {
    Entry_1407ecb70* data;
    uint8_t unk08[8];
    uint32_t count;
    uint32_t unk14;
};

extern "C" bool BGSStoryEvent_CheckMemberType(Cls_1407ecb70* self, uint32_t index, uint32_t value)
{
    void* rax = BSTSingletonImplicit_QInstance(self);
    Table_1407ecb70* table = static_cast<Table_1407ecb70*>(BGSStoryEventManager_GetEventMemberArray(rax, self->unk04));
    if (table == nullptr || table->count < index) {
        return false;
    }
    return table->data[index].unk00 == value;
}
}   // namespace f4m_1407ecb70

// @f4 0x142bc1e30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc1e40 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc1e40
