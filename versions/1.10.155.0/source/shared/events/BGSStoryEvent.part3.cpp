#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407ec4d0
// BGSStoryEvent::BGSStoryEvent   bgsstoryevent.cpp:29
namespace f4m_1407ec4e0 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};


Object* BGSStoryEvent_ctor(Object* apThis)
{
	apThis->u0 = 0xffffffffffffffff;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1407ec4e0

// @f4 0x1407ec500
// BGSStoryEvent::BGSStoryEvent   bgsstoryevent.cpp:42
namespace f4m_1407ec510 {
struct Base {
  uint32_t first;
  uint32_t second;
};

struct Record : Base {
  uint8_t data[0x30];
};

Record *BGSStoryEvent_ctor_2(Record *output, const Record *input) {
  static_cast<Base *>(output)->first = static_cast<const Base *>(input)->first;
  static_cast<Base *>(output)->second =
      static_cast<const Base *>(input)->second;
  output->first = input->first;
  output->second = input->second;
  memcpy_s(output->data, sizeof(output->data), input->data,
           sizeof(input->data));
  return output;
}
}   // namespace f4m_1407ec510

// @f4 0x1407ec680
// BGSStoryEvent::operator=   bgsstoryevent.cpp:135
namespace f4m_1407ec690 {
uint64_t BGSStoryEvent_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((arg1 + 8)), static_cast<size_t>(0x30), reinterpret_cast<const void*>(arg2 + 0x8), static_cast<size_t>(0x30)));
    return arg1;
}
}   // namespace f4m_1407ec690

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

// @f4 0x1407ec6e0
// BGSStoryEvent::QForm   bgsstoryevent.cpp:172
namespace f4m_1407ec6f0 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec6f0
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* BGSStoryEvent_QForm(PointerTable_1407ec6f0* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec6f0

// @f4 0x1407ec6f0
// BGSStoryEvent::QLocation   bgsstoryevent.cpp:181
namespace f4m_1407ec700 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec700
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* BGSStoryEvent_QLocation(PointerTable_1407ec700* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec700

// @f4 0x1407ec700
// BGSStoryEvent::QValue   bgsstoryevent.cpp:190
namespace f4m_1407ec710 {
struct Record_1407ec710
{
    unsigned int value;
    unsigned int unk04;
};
unsigned int BGSStoryEvent_QValue(const Record_1407ec710* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 1].value;
}
}   // namespace f4m_1407ec710

// @f4 0x1407ec710
// BGSStoryEvent::QKeyword   bgsstoryevent.cpp:199
namespace f4m_1407ec720 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec720
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* BGSStoryEvent_QKeyword(PointerTable_1407ec720* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec720

// @f4 0x1407ec720
// BGSStoryEvent::QBaseForm   bgsstoryevent.cpp:208
namespace f4m_1407ec730 {
// src: unknown; returns the entry at an index of a pointer table stored after an 8-byte header.
struct PointerTable_1407ec730
{
    uint64_t header;     // +0x00
    void*    entries[1]; // +0x08
};

void* BGSStoryEvent_QBaseForm(PointerTable_1407ec730* table, uint32_t index)
{
    return table->entries[index];
}
}   // namespace f4m_1407ec730

// @f4 0x1407ec730
// BGSStoryEvent::AssignNextID   bgsstoryevent.cpp:152
namespace f4m_1407ec740 {
extern volatile long BGSStoryEvent_uiNextID; // the last id handed out

// Reasoned: an id assigned on first use.
struct FUN_1407ec740_Id
{
    int32_t BGSStoryEvent_AssignNextID();
    int32_t value;
};

int32_t FUN_1407ec740_Id::BGSStoryEvent_AssignNextID()
{
    if (value == -1)
        value = _InterlockedIncrement(&BGSStoryEvent_uiNextID);
    return value;
}
}   // namespace f4m_1407ec740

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

// @f4 0x1407ecc00
// <lambda_28310e12b60a7a0b13dc800affd79bb0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ecc10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_28310e12_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ecc10

// @f4 0x1407ecc80
// <lambda_6b3a5d6976fe54059946485a65b9e196>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ecc90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6b3a5d69_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ecc90

// @f4 0x1407ecd10
// <lambda_1f1a354c8337c145500ed40a567185ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ecd20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ecd20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ecd20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ecd20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1407ecd20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_1f1a354c_op_call(void* context, Entry1407ecd20** item)
{
    EntryManager1407ecd20* manager = DAT_1438ccfd0;
    Entry1407ecd20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ecd20

// @f4 0x1407ecd60
// <lambda_1f1a354c8337c145500ed40a567185ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ecd70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1f1a354c(ManagedObject* const& object)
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
}   // namespace f4m_1407ecd70

// @f4 0x1407ecde0
// <lambda_b7632754eb7625753eafc226fb3cef51>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ecdf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b7632754_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ecdf0

// @f4 0x1407ece00
// <lambda_b7632754eb7625753eafc226fb3cef51>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ece10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b7632754(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ece10

// @f4 0x142a6af10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6af20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6af20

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
