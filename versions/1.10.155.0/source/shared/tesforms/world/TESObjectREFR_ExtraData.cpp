#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>

// @f4 0x14047ba20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14047ba30 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14047ba30

// @f4 0x14047ba70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14047ba80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14047ba80

// @f4 0x14047bae0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14047baf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14047baf0

// @f4 0x14047bb40
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14047bb50 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14047bb50;

class Checker_14047bb50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14047bb50* a_item);  // 20
};

struct Callback_14047bb50 {
    bool*              result;   // 00
    Checker_14047bb50* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_14047bb50* a_item);
};

uint32_t Callback_14047bb50::lambda_8070c6ed_op_call(void* a_key, Item_14047bb50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14047bb50

// @f4 0x14047bb80
// TESObjectREFR::QIsUpright   tesobjectrefr_extradata.cpp:141
namespace f4m_14047bb90 {
struct Buffer {
  uint64_t first;
  uint64_t second;
  uint64_t third;
  uint64_t fourth;
  uint64_t fifth;
  float value;
};

void TESObjectREFR_GetOrientation(void *object, Buffer *buffer);
float InteractionUtils_QUprightAngleCosine();

bool TESObjectREFR_QIsUpright(void *object) {
  Buffer buffer;
  TESObjectREFR_GetOrientation(object, &buffer);
  float value = buffer.value;
  float limit = InteractionUtils_QUprightAngleCosine();
  return value >= limit;
}
}   // namespace f4m_14047bb90

// @f4 0x14047c3e0
// TESObjectREFR::HasFreeMarker   tesobjectrefr_extradata.cpp:379
namespace f4m_14047c3f0 {
struct Object;
int TESObjectREFR_GetFirstFreeMarkerIndex(Object* object, int start, bool flag);

// True when the search finds something.
bool TESObjectREFR_HasFreeMarker(Object* object, bool flag)
{
    return TESObjectREFR_GetFirstFreeMarkerIndex(object, 0, flag) != -1;
}
}   // namespace f4m_14047c3f0

// @f4 0x14047c770
// TESObjectREFR::AllMarkerUsersInteracting   tesobjectrefr_extradata.cpp:605
namespace f4m_14047c780 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void TESFurniture_ForEachEnabledMarkerIndex(void* self, void* arg);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct Cls_14047c780 {
    uint8_t unk00[0xe0];
    void* unk_e0;
    uint8_t unk_e8[0x18];
    void* unk_100;
};

struct Arg_14047c780 {
    void* ptr;
    uint8_t flag;
};

extern "C" uint8_t TESObjectREFR_AllMarkerUsersInteracting(Cls_14047c780* self)
{
    void* rbx = static_cast<uint8_t*>(self->unk_100) + 0x20;
    BSReadWriteLock_LockForRead(rbx);
    void* rcx = self->unk_e0;
    uint8_t dil = 0;
    if (rcx != nullptr) {
        uint8_t al = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rcx) + 0x1a);
        if (al == 0x2a || al == 0x37) {
            Arg_14047c780 arg;
            arg.ptr = self;
            arg.flag = 1;
            TESFurniture_ForEachEnabledMarkerIndex(rcx, &arg);
            dil = arg.flag;
        }
    }
    if (rbx != nullptr) {
        BSReadWriteLock_UnlockRead(rbx);
    }
    return dil;
}
}   // namespace f4m_14047c780

// @f4 0x14047c7f0
// TESObjectREFR::HasUsersOtherThan   tesobjectrefr_extradata.cpp:560
namespace f4m_14047c800 {
// addr: 0x14047c800
// src: public symbol name, PC_PDB_2019 0x14047c800
// TESObjectREFR::HasUsersOtherThan(apOtherThanThis, abIgnoreReservations)

struct BSExtraData_14047c800;
struct Actor_14047c800;
struct TESFurniture_14047c800;

// BSReadWriteLock
struct BSReadWriteLock_14047c800 { char pad[0x20]; };

// BSReadWriteLock::LockForRead
void BSReadWriteLock_LockForRead(BSReadWriteLock_14047c800* lock);
// BSReadWriteLock::UnlockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock_14047c800* lock);

// scoped read lock holder
struct ReadGuard_14047c800 { BSReadWriteLock_14047c800* pLock; };

// BaseExtraList
struct BaseExtraList_14047c800 { char pad[0x18]; };

// BaseExtraList::GetExtraData
BSExtraData_14047c800* BaseExtraList_GetExtraData(const BaseExtraList_14047c800* list, unsigned char type);

// ExtraDataList
struct ExtraDataList_14047c800
{
  char pad00[0x08];
  BaseExtraList_14047c800 base;
  BSReadWriteLock_14047c800 lock;
};

// TESBoundObject
struct TESBoundObject_14047c800 { char pad[0x1a]; unsigned char formType; };

// TESObjectREFR
struct TESObjectREFR_14047c800
{
  char pad00[0xe0];
  TESBoundObject_14047c800* pObjectReference;
  char pad01[0x18];
  ExtraDataList_14047c800* spExtraList;
};

// captured state for the furniture user walk
struct UsersFunctor_14047c800
{
  const TESObjectREFR_14047c800* self;
  Actor_14047c800** other;
  bool* result;
  BSExtraData_14047c800** reservation;
};

// furniture user walk
void TESFurniture_ForEachEnabledMarkerIndex_2(TESFurniture_14047c800* furniture, UsersFunctor_14047c800* functor);

bool TESObjectREFR_HasUsersOtherThan(const TESObjectREFR_14047c800* self, Actor_14047c800* apOtherThanThis, bool abIgnoreReservations)
{
  bool bResult = false;
  const TESBoundObject_14047c800* object = self->pObjectReference;
  if (object && (object->formType == 0x2a || object->formType == 0x37)) {
    ReadGuard_14047c800 preserved = { &self->spExtraList->lock };
    BSReadWriteLock_LockForRead(preserved.pLock);
    TESFurniture_14047c800* furniture = (TESFurniture_14047c800*)self->pObjectReference;
    BSExtraData_14047c800* reservation;
    if (abIgnoreReservations) {
      reservation = 0;
    } else {
      ExtraDataList_14047c800* list = self->spExtraList;
      ReadGuard_14047c800 guard = { &list->lock };
      BSReadWriteLock_LockForRead(guard.pLock);
      BSExtraData_14047c800* extra = BaseExtraList_GetExtraData(&list->base, 0x7e);
      if (guard.pLock)
        BSReadWriteLock_UnlockRead(guard.pLock);
      reservation = extra;
    }
    UsersFunctor_14047c800 functor = { self, &apOtherThanThis, &bResult, &reservation };
    TESFurniture_ForEachEnabledMarkerIndex_2(furniture, &functor);
    if (preserved.pLock)
      BSReadWriteLock_UnlockRead(preserved.pLock);
  }
  return bResult;
}
}   // namespace f4m_14047c800

// @f4 0x14047c900
// TESObjectREFR::FreeUpAllMarkers   tesobjectrefr_extradata.cpp:625
namespace f4m_14047c910 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct SubE0_14047c910 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Sub100_14047c910 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x18];
    BSReadWriteLock lock;
};

struct GlobalFlag_14047c910 {
    uint8_t unk00[0x360];
    uint32_t flags;
    bool IsBit1() const {
        return (flags >> 1) & 1;
    }
};

extern GlobalFlag_14047c910* pSaveLoadGame;
extern "C" void TESFurniture_ForEachEnabledMarkerIndex_3(SubE0_14047c910* s, void** selfPtr);
extern "C" void BaseExtraList_RemoveExtra(void* target, uint8_t val);

struct Target_14047c910 {
    uint8_t unk00[0xe0];
    SubE0_14047c910* sube0;
    uint8_t unke8[0x18];
    Sub100_14047c910* sub100;

    void Fn();
};

void Target_14047c910::Fn() {
    SubE0_14047c910* e0 = sube0;
    if (e0 && (e0->type == 0x2a || e0->type == 0x37)) {
        GlobalFlag_14047c910* g = pSaveLoadGame;
        if (!g || !g->IsBit1()) {
            void* self = this;
            TESFurniture_ForEachEnabledMarkerIndex_3(e0, &self);
        }
        Sub100_14047c910* s = sub100;
        AutoWriteLock guard(&s->lock);
        BaseExtraList_RemoveExtra(s->unk08, 0x12);
    }
}
}   // namespace f4m_14047c910

// @f4 0x14047c990
// TESObjectREFR::IsFurniture   tesobjectrefr_extradata.cpp:660
namespace f4m_14047c9a0 {
struct Node_14047c9a0 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Container_14047c9a0 {
    uint8_t unk00[0xe0];
    Node_14047c9a0* node;
};

extern "C" bool TESObjectREFR_IsFurniture(Container_14047c9a0* self)
{
    Node_14047c9a0* node = self->node;
    if (node != nullptr)
    {
        uint8_t type = node->type;
        if (type == 0x2A || type == 0x37)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14047c9a0

// @f4 0x14047c9c0
// TESObjectREFR::IsPerch   tesobjectrefr_extradata.cpp:666
namespace f4m_14047c9d0 {
struct Target
{
    uint8_t unknown000[0x1a];
    uint8_t type;
    uint8_t unknown01b[0x161];
    uint32_t flags;
};

struct Object
{
    uint8_t unknown000[0xe0];
    Target* target;
};

uint8_t TESObjectREFR_IsPerch(Object* object)
{
    uint8_t result = 0;
    Target* target = object->target;
    if (target != NULL)
    {
        uint8_t type = target->type;
        if (type == 0x2a || type == 0x37)
            result = (target->flags >> 0x1a) & 1;
    }
    return result;
}
}   // namespace f4m_14047c9d0

// @f4 0x14047cb40
// TESObjectREFR::GetRadioStation   tesobjectrefr_extradata.cpp:696
namespace f4m_14047cb50 {
// Returns the value (+0x18) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by BaseExtraList_GetExtraData), or the default (DAT_142c4b1f0) when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock14047cb50
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock14047cb50* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock14047cb50* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock14047cb50
{
    BSAutoWriteLock14047cb50(BSReadWriteLock14047cb50* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoWriteLock14047cb50()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock14047cb50* lock;
};

extern const float DAT_142c4b1f0;   // default value

struct BSExtraData14047cb50
{
    char unk00[0x18];
    float value;   // 18
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList14047cb50
{
    BSExtraData14047cb50* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList14047cb50
{
    BSExtraData14047cb50* GetByType(uint8_t type)
    {
        BSAutoWriteLock14047cb50 locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList14047cb50 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock14047cb50 lock;       // 20
};

struct Reference14047cb50
{
    float GetExtraValue();

    char unk000[0x100];
    ExtraDataList14047cb50* extraList;   // 100
};

float Reference14047cb50::GetExtraValue()
{
    BSExtraData14047cb50* extra = extraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return DAT_142c4b1f0;
}
}   // namespace f4m_14047cb50

// @f4 0x14047cbb0
// TESObjectREFR::SetRadioIgnoreDistance   tesobjectrefr_extradata.cpp:740
namespace f4m_14047cbc0 {
// Sets the bool at +0x24 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	void* unk00;
	union
	{
		void* unk08;
		struct
		{
			uint32_t unk08lo;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void BaseExtraList_AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.BaseExtraList_AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void TESObjectREFR_SetRadioIgnoreDistance(bool a_active);
};

void RadioOwner::TESObjectREFR_SetRadioIgnoreDistance(bool a_active)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.active = a_active;
}
}   // namespace f4m_14047cbc0

// @f4 0x14047ccc0
// TESObjectREFR::GetRadioIgnoreDistance   tesobjectrefr_extradata.cpp:729
namespace f4m_14047ccd0 {
// Returns the value (+0x24) of the reference's extra data of type 0x64 (ExtraDataList at +0x100, looked up under its
// lock by BaseExtraList_GetExtraData), or null when there is none. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock14047ccd0
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock14047ccd0* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock14047ccd0* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock14047ccd0
{
    BSAutoWriteLock14047ccd0(BSReadWriteLock14047ccd0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoWriteLock14047ccd0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock14047ccd0* lock;
};

struct BSExtraData14047ccd0
{
    char unk00[0x24];
    uint8_t value;   // 24
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList14047ccd0
{
    BSExtraData14047ccd0* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList14047ccd0
{
    BSExtraData14047ccd0* GetByType(uint8_t type)
    {
        BSAutoWriteLock14047ccd0 locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList14047ccd0 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock14047ccd0 lock;       // 20
};

struct Reference14047ccd0
{
    uint8_t GetExtraValue();

    char unk000[0x100];
    ExtraDataList14047ccd0* extraList;   // 100
};

uint8_t Reference14047ccd0::GetExtraValue()
{
    BSExtraData14047ccd0* extra = extraList->GetByType(0x64);
    if (extra)
        return extra->value;
    return 0;
}
}   // namespace f4m_14047ccd0

// @f4 0x14047cd20
// TESObjectREFR::SetRadioMinWeakSignalDistance   tesobjectrefr_extradata.cpp:764
namespace f4m_14047cd30 {
// Sets the float at +0x1C of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t unk00lo;
			float frequency;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			uint32_t unk08lo;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void BaseExtraList_AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.BaseExtraList_AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void TESObjectREFR_SetRadioMinWeakSignalDistance(float a_frequency);
};

void RadioOwner::TESObjectREFR_SetRadioMinWeakSignalDistance(float a_frequency)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.frequency = a_frequency;
}
}   // namespace f4m_14047cd30

// @f4 0x14047cea0
// TESObjectREFR::SetRadioMaxWeakSignalDistance   tesobjectrefr_extradata.cpp:790
namespace f4m_14047ceb0 {
// Sets the float at +0x20 of the owner's radio extra data (type 0x64),
// adding a new ExtraRadioData to the extra list first when there is none.
// The list calls are declared throw(): the game was built without exception
// unwinding, so the lock guards need no unwind state.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);

class BSExtraData
{
public:
	BSExtraData(uint8_t a_type) : next(0), flags(0), type(a_type) {}
	virtual ~BSExtraData();

	BSExtraData* next;
	uint16_t flags;
	uint8_t type;
};

struct RadioInfo
{
	RadioInfo() : unk00(0), unk08(0) {}
	union
	{
		void* unk00;
		struct
		{
			uint32_t unk00lo;
			float unk1c;
		};
	};
	union
	{
		void* unk08;
		struct
		{
			float value;
			bool active;
		};
	};
};

class ExtraRadioData : public BSExtraData
{
public:
	ExtraRadioData() : BSExtraData(0x64) {}
	virtual ~ExtraRadioData();

	RadioInfo info;
};

struct BaseExtraList
{
	BSExtraData* head;
	BSExtraData* BaseExtraList_GetExtraData(uint8_t a_type) throw();
	void BaseExtraList_AddExtra(BSExtraData* a_data) throw();
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct WriteLocker
{
	WriteLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
	~WriteLocker() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
	void* lock;
};

struct ExtraDataList
{
	BSExtraData* GetByType(uint8_t a_type)
	{
		ReadLocker locker(lock);
		return list.BaseExtraList_GetExtraData(a_type);
	}

	void Add(BSExtraData* a_data)
	{
		WriteLocker locker(lock);
		list.BaseExtraList_AddExtra(a_data);
	}

	void* unk00;
	BaseExtraList list;
	char pad10[0x10];
	char lock[8];
};

struct RadioOwner
{
	char pad000[0x100];
	ExtraDataList* extraList;

	void TESObjectREFR_SetRadioMaxWeakSignalDistance(float a_value);
};

void RadioOwner::TESObjectREFR_SetRadioMaxWeakSignalDistance(float a_value)
{
	ExtraRadioData* data = static_cast<ExtraRadioData*>(extraList->GetByType(0x64));
	if (!data) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		ExtraRadioData* memory = (ExtraRadioData*)MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraRadioData), 0, false);
		if (memory)
			data = new (memory) ExtraRadioData();
		else
			data = memory;
		extraList->Add(data);
	}
	data->info.value = a_value;
}
}   // namespace f4m_14047ceb0

// @f4 0x14047cfb0
// TESObjectREFR::GetRadioMaxWeakSignalDistance   tesobjectrefr_extradata.cpp:777
namespace f4m_14047cfc0 {
// The locked container owned by the target.  src: reasoned name
struct LockedHolder {
    char pad00[8];
    char field08;      // +0x08
    char pad09[0x17];
    BSSpinLock lock;   // +0x20
};

// The owner of the locked container.  src: reasoned name
struct LockedOwner {
    char pad00[0x100];
    LockedHolder* holder;  // +0x100
};

// Takes the spin lock.  src: BSSpinLock
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the spin lock.  src: BSSpinLock
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Reads the value under the lock.  src: reasoned name
extern "C" void* BaseExtraList_GetExtraData(void* slot, uint8_t flag);

// The value used when the lookup finds nothing.  src: reasoned name
extern "C" float DAT_142c4b1f0;

// A scoped spin lock: takes it on construction and releases it on destruction.
// src: reasoned name
struct LockGuard {
    BSSpinLock* m_pLock;  // +0x00

    LockGuard(BSSpinLock* pLock) : m_pLock(pLock)
    {
        BSReadWriteLock_LockForRead(pLock);
    }

    ~LockGuard()
    {
        if (m_pLock != NULL)
            BSReadWriteLock_UnlockRead(m_pLock);
    }
};

// Reads the holder's float value while holding its lock.
// src: reasoned name
float TESObjectREFR_GetRadioMaxWeakSignalDistance(LockedOwner* self)
{
    LockedHolder* holder = self->holder;
    void* result;
    {
        LockGuard guard(&holder->lock);
        result = BaseExtraList_GetExtraData(&holder->field08, 0x64);
    }

    if (result != NULL)
        return *(float*)((char*)result + 0x20);
    return DAT_142c4b1f0;
}
}   // namespace f4m_14047cfc0

// @f4 0x14047d490
// TESObjectREFR::GetBaseReceiverData   tesobjectrefr_extradata.cpp:863
namespace f4m_14047d4a0 {
struct Target_14047d4a0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x125];
    uint16_t flags;
    bool IsBit4() const { return (flags >> 4) & 1; }
};

void TESObjectACTI_QReceiverData(Target_14047d4a0* target);

struct Owner_14047d4a0
{
    char pad00[0xe0];
    Target_14047d4a0* target;   // 0xe0

    bool TESObjectREFR_GetBaseReceiverData();
};

bool Owner_14047d4a0::TESObjectREFR_GetBaseReceiverData()
{
    Target_14047d4a0* t = target;
    if (t && t->type == 0x1b && t->IsBit4())
    {
        TESObjectACTI_QReceiverData(t);
        return true;
    }
    return false;
}
}   // namespace f4m_14047d4a0

// @f4 0x14047d980
// TESObjectREFR::GetReceiverActive   tesobjectrefr_extradata.cpp:952
namespace f4m_14047d990 {
extern const float DAT_142c48d60;
struct UnitRangeQuery {
  void *result;
  float minimum;
  float maximum;
  bool accepted;
  bool alternate;
};
extern bool TESObjectREFR_GetCurrentReceiverData(void *owner, UnitRangeQuery *query);
// src: reasoned — returns the query's acceptance flag after a successful
// unit-range query.
bool QueryUnitRangeAcceptance(void *owner) {
  bool result = false;
  UnitRangeQuery query = {0, 0.0f, DAT_142c48d60, true, false};
  if (TESObjectREFR_GetCurrentReceiverData(owner, &query))
    result = query.accepted;
  return result;
}
}   // namespace f4m_14047d990

// @f4 0x14047dc40
// TESObjectREFR::GetReceiverFrequency   tesobjectrefr_extradata.cpp:1002
namespace f4m_14047dc50 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14047dc50 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
bool TESObjectREFR_GetCurrentReceiverData(uint8_t*, uint8_t*);
float RadioManager_QInvalidStation();

float TESObjectREFR_GetReceiverFrequency(uint8_t* self)
{
    uint64_t l38[3];
    float r0;
    float t1;
    bool r2;
    r0 = RadioManager_QInvalidStation();
    t1 = DAT_142c48d60;
    *(uint64_t*)((uint8_t*)l38) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l38 + 0x10) = (uint8_t)0x1; *(uint8_t*)(((uint8_t*)l38 + 0x10) + 1) = (uint8_t)0x0;
    *(float*)((uint8_t*)l38 + 0x8) = 0.0f;
    *(float*)((uint8_t*)l38 + 0xc) = t1;
    r2 = TESObjectREFR_GetCurrentReceiverData(self, ((uint8_t*)l38));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        return *(float*)((uint8_t*)l38 + 0x8);
    } else {
        return r0;
    }
}
}   // namespace f4m_14047dc50

// @f4 0x14047df20
// TESObjectREFR::GetReceiverVolume   tesobjectrefr_extradata.cpp:1052
namespace f4m_14047df30 {
class BGSSoundOutput;

namespace TESObjectACTIDefs {
// src: PC_PDB_2019 0x14047df30
struct RadioReceiverData {
    RadioReceiverData() : pOutputOverride(NULL), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}

    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}

// src: PC_PDB_2019 0x14047df30
class TESObjectREFR {
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    float GetReceiverVolume();
};

float TESObjectREFR::GetReceiverVolume()
{
    TESObjectACTIDefs::RadioReceiverData data;
    if (GetCurrentReceiverData(data))
        return data.fVolume;
    return 0.0f;
}
}   // namespace f4m_14047df30

// @f4 0x14047e1d0
// TESObjectREFR::RemoveAnimSound   tesobjectrefr_extradata.cpp:1128
namespace f4m_14047e1e0 {
// addr: 0x14047e1e0
// src: reasoned

extern void BSReadWriteLock_LockForRead(void* lock);
extern void BSReadWriteLock_UnlockRead(void* lock);
extern void* BaseExtraList_GetExtraData(void* list, uint8_t type);
extern void BSCRC32_GenerateCRC(uint32_t* crc, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* entries, uint32_t crc, const uint64_t* key, void* out);
extern bool ExtraDataList_RemoveExtra(void* list, uint8_t type);

struct ReadGuard_14047e1e0
{
    void* lock;
};

struct ExtraSet_14047e1e0
{
    char pad00[0x20];
    uint32_t unk20;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad2C;
    uint64_t unk30;
    uint64_t unk38;
    void* entries;
};

struct ExtraList_14047e1e0
{
    uint64_t unk00;
    char extras[0x18];
    char lock[0x8];
};

struct Owner_14047e1e0
{
    char pad000[0x100];
    ExtraList_14047e1e0* extraList;
};

void TESObjectREFR_RemoveAnimSound(Owner_14047e1e0* owner, const uint64_t* key)
{
    ExtraSet_14047e1e0* extra;
    {
        ExtraList_14047e1e0* list = owner->extraList;
        ReadGuard_14047e1e0 guard;
        guard.lock = list->lock;
        BSReadWriteLock_LockForRead(guard.lock);
        extra = (ExtraSet_14047e1e0*)BaseExtraList_GetExtraData(list->extras, 0xcf);
        if (guard.lock)
            BSReadWriteLock_UnlockRead(guard.lock);
    }
    if (extra)
    {
        uint32_t crc;
        bool out;
        BSCRC32_GenerateCRC(&crc, *key, 0);
        if (BSTScatterTableKernel_ConditionalRemoveAt((char*)extra + 0x20, extra->entries, crc, key, &out))
        {
            if (extra->capacity - extra->freeCount == 0)
                ExtraDataList_RemoveExtra(owner->extraList, 0xcf);
        }
    }
}
}   // namespace f4m_14047e1e0

// @f4 0x14047e370
// TESObjectREFR::PlayWeaponFireSounds   tesobjectrefr_extradata.cpp:1191
namespace f4m_14047e380 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;
class NiAVObject;
class BGSSoundKeywordMapping;

// src: PC_PDB_2019 (BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned char ucState;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (ExtraRefWeaponSounds: the sound mapping at 0x18, the two fire sound handles at 0x20 and 0x28)
class ExtraRefWeaponSounds
{
public:
    char cExtraData[0x18];
    const BGSSoundKeywordMapping* pSoundMapping;   // 0x18
    BSSoundHandle kFireSound;                      // 0x20
    BSSoundHandle kFireSound2D;                    // 0x28
};

enum
{
    EXTRA_REF_WEAPON_SOUNDS = 0xd2,
};

namespace TESAudio
{
    void PlayWeaponFireSounds(const BGSSoundKeywordMapping& arMapping, NiAVObject& arObject, BSSoundHandle& arSound, BSSoundHandle& arSound2D) throw();
}

class TESObjectREFR;

ExtraRefWeaponSounds* SetupWeaponSounds_f(TESObjectREFR& arRef) throw();   // SetupWeaponSounds (anonymous namespace): adds the sounds extra data

// src: PC_PDB_2019 (TESObjectREFR: Get3D in vtable slot 140, the extra data list at 0x100)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    void PlayWeaponFireSounds();
    // The weapon sounds kept in the extra data, read under the list's lock.
    ExtraRefWeaponSounds* GetWeaponSounds() const
    {
        ExtraDataList* pList = spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return reinterpret_cast<ExtraRefWeaponSounds*>(pList->kList.GetExtraData(EXTRA_REF_WEAPON_SOUNDS));
    }

    char cRefData[0x100 - 0x08];
    ExtraDataList* spExtraList;          // 0x100
};

// Plays the weapon fire sounds kept with the reference, setting them up first if needed.
// src: PC_PDB_2019 0x14047e380
void TESObjectREFR::PlayWeaponFireSounds()
{
    ExtraRefWeaponSounds* pSounds = GetWeaponSounds();
    if (!pSounds)
        pSounds = SetupWeaponSounds_f(*this);
    NiAVObject* p3D = Get3D();
    if (pSounds && p3D)
        TESAudio::PlayWeaponFireSounds(*pSounds->pSoundMapping, *p3D, pSounds->kFireSound, pSounds->kFireSound2D);
}
}   // namespace f4m_14047e380

// @f4 0x14047e550
// TESObjectREFR::GetHealth   tesobjectrefr_extradata.cpp:1252
namespace f4m_14047e560 {
extern const float DAT_142c4b7a8;

class ActorValueOwner {
public:
    virtual void v00();
    virtual float GetActorValue(void* info);
};

struct ActorValues {
    uint8_t unk00[0xd8];
    void* health;
};
ActorValues* BSTSingletonImplicit_QInstance();

struct TESForm {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01b[0x3d];
    ActorValueOwner valueOwner;
    uint8_t unk060[0x80];
    void* baseForm;
    uint8_t unk0e8[0x18];
    void* extraList;
    uint8_t unk108[0x28];
    uint32_t flags;
};

float ExtraDataList_GetHealth(void* extraList, void* baseForm);

// Returns the reference's health.
float TESObjectREFR_GetHealth(TESForm* form) {
    TESForm* actor = form->formType == 0x41 ? form : 0;
    if (actor) {
        if ((actor->flags & 0x1e0000) == 0xe0000) {
            return DAT_142c4b7a8;
        }
        void* health = BSTSingletonImplicit_QInstance()->health;
        return actor->valueOwner.GetActorValue(health);
    }
    return ExtraDataList_GetHealth(form->extraList, form->baseForm);
}
}   // namespace f4m_14047e560

// @f4 0x14047e5c0
// TESObjectREFR::SetHealth   tesobjectrefr_extradata.cpp:1285
namespace f4m_14047e5d0 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

void ExtraDataList_SetHealth(unsigned __int64, unsigned __int64, float);

void TESObjectREFR_SetHealth(Object* apThis, float afArg1)
{
	ExtraDataList_SetHealth(apThis->u100, apThis->ue0, afArg1);
}
}   // namespace f4m_14047e5d0

// @f4 0x14047e5e0
// TESObjectREFR::GetItemHealthPercent   tesobjectrefr_extradata.cpp:1274
namespace f4m_14047e5f0 {
// TESObjectREFR_GetItemHealthPercent: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047e5f0 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetHealthPerc();
};

struct Object_14047e5f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047e5f0* inner;  // 100

    void TESObjectREFR_GetItemHealthPercent();
};

void Object_14047e5f0::TESObjectREFR_GetItemHealthPercent()
{
    inner->ExtraDataList_GetHealthPerc();
}
}   // namespace f4m_14047e5f0

// @f4 0x14047e760
// TESObjectREFR::SetRadius   tesobjectrefr_extradata.cpp:1373
#pragma push_macro("ExtraDataList_14047e770")
#pragma push_macro("FormTypeBits_14047e770")
#pragma push_macro("LOADED_REF_DATA_14047e770")
#pragma push_macro("TESForm_14047e770")
#pragma push_macro("TESObjectREFR_14047e770")
namespace f4m_14047e770 {
// addr: 0x14047e770
// src: public symbol name, PC_PDB_2019 0x14047e770
// TESObjectREFR::SetRadius: stores a radius on the reference extra data and loaded data.

#define FormTypeBits_14047e770 FormTypeBits
#define TESForm_14047e770 TESForm
#define LOADED_REF_DATA_14047e770 LOADED_REF_DATA
#define ExtraDataList_14047e770 ExtraDataList
#define TESObjectREFR_14047e770 TESObjectREFR

struct FormTypeBits_14047e770
{
    unsigned int reserved : 16;
    unsigned int kind : 8;
    unsigned int rest : 8;
};

struct TESForm_14047e770
{
    char          padding0[0x10];
    unsigned int  formFlags;
    char          padding14[4];
    FormTypeBits_14047e770  typeBits;
    char          padding1c[0x130];
    unsigned int  cellRadiusValue;
};

struct LOADED_REF_DATA_14047e770
{
    char  padding0[0x1c];
    float radius;
};

struct ExtraDataList_14047e770
{
    void SetRadius(float afVal);
};

extern TESForm_14047e770* pMapMarker;
extern int      DAT_143730328;
extern float    DAT_142c4b194;

struct TESObjectREFR_14047e770
{
    char              padding0[0x10];
    unsigned int      formFlags;
    char              padding14[0xcc];
    TESForm_14047e770*          parentForm;
    char              paddinge8[8];
    LOADED_REF_DATA_14047e770*  loadedData;
    char              paddingf8[8];
    ExtraDataList_14047e770*    extraList;

    bool IsMarker() const;
};


void TESObjectREFR_SetRadius(TESObjectREFR_14047e770* self, float afVal)
{
    float radius = 0.0f;

    if (self->IsMarker() && ((unsigned char)(self->formFlags >> 13) & 1))
        radius = afVal;

    TESForm_14047e770* pParent = self->parentForm;
    switch (pParent->typeBits.kind)
    {
    case 0x22:
    {
        float cellRadius = (float)pParent->cellRadiusValue;
        bool same;
        if (cellRadius > afVal)
            same = !((cellRadius - afVal) >= DAT_142c4b194);
        else
            same = !((afVal - cellRadius) >= DAT_142c4b194);
        if (!same)
            radius = afVal - cellRadius;
        break;
    }
    case 0x24:
        if (pParent == pMapMarker)
        {
            radius = afVal;
            float worldRadius = (float)DAT_143730328;
            bool same;
            if (worldRadius > afVal)
                same = !((worldRadius - afVal) >= DAT_142c4b194);
            else
                same = !((afVal - worldRadius) >= DAT_142c4b194);
            if (same)
                radius = 0.0f;
        }
        break;
    }

    self->extraList->SetRadius(radius);
    if (self->loadedData)
        self->loadedData->radius = radius;
}
}   // namespace f4m_14047e770
#pragma pop_macro("ExtraDataList_14047e770")
#pragma pop_macro("FormTypeBits_14047e770")
#pragma pop_macro("LOADED_REF_DATA_14047e770")
#pragma pop_macro("TESForm_14047e770")
#pragma pop_macro("TESObjectREFR_14047e770")

// @f4 0x14047e860
// TESObjectREFR::GetFOV   tesobjectrefr_extradata.cpp:1415
namespace f4m_14047e870 {
// Looks a value up on the owner.  src: traced callee
extern "C" float ExtraDataList_GetLightFOV(void* p);

// The effect object.  src: reasoned name
struct EffectObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;     // +0x1a
    uint8_t m_pad01b[0x141];
    float m_fField15c;      // +0x15c
};

// The owner.  src: reasoned name
struct EffectOwner {
    uint8_t m_pad000[0xe0];
    EffectObject* m_pField0e0;   // +0xe0
    uint8_t m_pad0e8[0x18];
    void* m_pField100;           // +0x100
};

// Returns the object's base value plus the looked-up contribution.  src: reasoned name
float TESObjectREFR_GetFOV(EffectOwner* self)
{
    EffectObject* object = self->m_pField0e0;
    float result = 0.0f;

    if (object->m_ucKind1a == 0x22)
    {
        result = object->m_fField15c;
        result += ExtraDataList_GetLightFOV(self->m_pField100);
    }

    return result;
}
}   // namespace f4m_14047e870

// @f4 0x14047ea60
// TESObjectREFR::GetShadowDepthBias   tesobjectrefr_extradata.cpp:1549
namespace f4m_14047ea70 {
struct FUN_14047ea70_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct FUN_14047ea70_Data;
float ExtraDataList_GetLightShadowDepthBias(FUN_14047ea70_Data* data);

// Reasoned: the value of the data at 0x100 when the form at 0xe0 is of type 0x22, else 0.
struct FUN_14047ea70_Object
{
    float TESObjectREFR_GetShadowDepthBias() const;

    uint8_t             unk00[0xe0];
    FUN_14047ea70_Form* form;   // 0xe0
    uint8_t             unkE8[0x18];
    FUN_14047ea70_Data* data;   // 0x100
};

float FUN_14047ea70_Object::TESObjectREFR_GetShadowDepthBias() const
{
    if (form->formType == 0x22)
        return ExtraDataList_GetLightShadowDepthBias(data);
    return 0.0f;
}
}   // namespace f4m_14047ea70

// @f4 0x14047ea90
// TESObjectREFR::SetShadowDepthBias   tesobjectrefr_extradata.cpp:1566
namespace f4m_14047eaa0 {
struct Tag {};

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t kind;
};

struct Owner
{
    uint8_t pad0[0xe0];
    Object* object;
    uint8_t pade8[0x18];
    void* target;
};

void ExtraDataList_SetLightShadowDepthBias(void*);

void TESObjectREFR_SetShadowDepthBias(Owner* owner, Tag)
{
    if (owner->object->kind == 0x22)
    {
        ExtraDataList_SetLightShadowDepthBias(owner->target);
    }
}
}   // namespace f4m_14047eaa0

// @f4 0x14047ebb0
// TESObjectREFR::GetTimeLeft   tesobjectrefr_extradata.cpp:1648
namespace f4m_14047ebc0 {
// addr: 0x14047ebc0
// src: reasoned from the PC_PDB_2019 name TESObjectREFR::GetTimeLeft at 0x14047ebc0

struct BSExtraData14047ebc0
{
    char pad00[0x18];
    float timeLeft;
};

struct BSReadWriteLock14047ebc0
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct ReadLockGuard14047ebc0
{
    BSReadWriteLock14047ebc0* lock;
};

struct ExtraDataList14047ebc0
{
    char pad00[0x08];
    char baseList[0x18];
    BSReadWriteLock14047ebc0 lock;
};

struct TESBoundObject14047ebc0
{
    char pad000[0x1a];
    uint8_t formType;
    char pad01b[0x148 - 0x1b];
    int32_t timeLeft;
};

struct TESObjectREFR14047ebc0
{
    char pad000[0xe0];
    TESBoundObject14047ebc0* objectReference;
    char pad0e8[0x100 - 0xe8];
    ExtraDataList14047ebc0* extraList;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock14047ebc0* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock14047ebc0* lock);
BSExtraData14047ebc0* BaseExtraList_GetExtraData(void* baseList, uint8_t type);

// Returns the time left stored on the reference, or the base object's default time.
float TESObjectREFR_GetTimeLeft(TESObjectREFR14047ebc0* self)
{
    float result = -1.0f;
    if (self->objectReference->formType == 0x22) {
        TESBoundObject14047ebc0* base = self->objectReference;
        if (base) {
            ExtraDataList14047ebc0* list = self->extraList;
            BSExtraData14047ebc0* extra;
            {
                ReadLockGuard14047ebc0 guard = { &list->lock };
                BSReadWriteLock_LockForRead(guard.lock);
                extra = BaseExtraList_GetExtraData(list->baseList, 0x27);
                if (guard.lock)
                    BSReadWriteLock_UnlockRead(guard.lock);
            }
            if (extra)
                result = extra->timeLeft;
            else
                result = (float)base->timeLeft;
        }
    }
    return result;
}
}   // namespace f4m_14047ebc0

// @f4 0x14047ed10
// TESObjectREFR::GetOwner   tesobjectrefr_extradata.cpp:3545
namespace f4m_14047ed20 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

unsigned __int64 ExtraDataList_GetOwnerAsNPC(unsigned __int64);
void ExtraDataList_GetOwnerFaction(unsigned __int64);

void TESObjectREFR_GetOwner(Object* apThis)
{
	unsigned __int64 r0 = ExtraDataList_GetOwnerAsNPC(apThis->u100);
	if (!r0)
	{
	unsigned __int64 v0 = r0;
	ExtraDataList_GetOwnerFaction(apThis->u100);
	return;
	}
}
}   // namespace f4m_14047ed20

// @f4 0x14047ed50
// TESObjectREFR::GetOwnerAsNPC   tesobjectrefr_extradata.cpp:3531
namespace f4m_14047ed60 {
// TESObjectREFR_GetOwnerAsNPC: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ed60 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetOwnerAsNPC();
};

struct Object_14047ed60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047ed60* inner;  // 100

    void TESObjectREFR_GetOwnerAsNPC();
};

void Object_14047ed60::TESObjectREFR_GetOwnerAsNPC()
{
    inner->ExtraDataList_GetOwnerAsNPC();
}
}   // namespace f4m_14047ed60

// @f4 0x14047ed70
// TESObjectREFR::GetOwnerAsFaction   tesobjectrefr_extradata.cpp:3538
namespace f4m_14047ed80 {
// TESObjectREFR_GetOwnerAsFaction: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ed80 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetOwnerFaction();
};

struct Object_14047ed80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047ed80* inner;  // 100

    void TESObjectREFR_GetOwnerAsFaction();
};

void Object_14047ed80::TESObjectREFR_GetOwnerAsFaction()
{
    inner->ExtraDataList_GetOwnerFaction();
}
}   // namespace f4m_14047ed80

// @f4 0x14047ed90
// TESObjectREFR::GetOwnerRawForm   tesobjectrefr_extradata.cpp:3557
namespace f4m_14047eda0 {
struct HandleRefObject_14047eda0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct ExtraDataList_14047eda0;

struct Form_14047eda0
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x20 - 0x1b];
    void* owner;                      // 0x20
};

struct ExtraHandle_14047eda0
{
    char pad00[8];
    uint32_t handle;                  // 0x08
};

struct TESObjectREFR_14047eda0
{
    char pad00[0x1a];
    uint8_t formType;                                // 0x1a
    char pad1b[0x20 - 0x1b];
    HandleRefObject_14047eda0 handleRefObject;       // 0x20
    char pad30[0xb8 - 0x30];
    void* parentCell;                                // 0xb8
    char padc0[0xe0 - 0xc0];
    Form_14047eda0* baseForm;                        // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList_14047eda0* extraList;              // 0x100
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_14047eda0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void* ExtraDataList_GetOwner(ExtraDataList_14047eda0* list);
ExtraHandle_14047eda0* ExtraDataList_GetTeleport(ExtraDataList_14047eda0* list);
Form_14047eda0* TESObjectREFR_GetEncounterZone(TESObjectREFR_14047eda0* ref);
void* TESObjectCELL_GetOwner(void* cell);
extern Form_14047eda0* BGSEncounterZone_pNoZone;

static TESObjectREFR_14047eda0* LookupRef(uint32_t handle)
{
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&handle, sp);
    return sp.ptr;
}

void* TESObjectREFR_GetOwnerRawForm(TESObjectREFR_14047eda0* self)
{
    void* result = ExtraDataList_GetOwner(self->extraList);
    TESObjectREFR_14047eda0* actor = self->formType == 0x41 ? self : 0;
    if (actor)
        return result;
    if (!result)
    {
        ExtraHandle_14047eda0* extra = ExtraDataList_GetTeleport(self->extraList);
        if (extra)
        {
            TESObjectREFR_14047eda0* ref = LookupRef(extra->handle);
            if (ref)
            {
                result = ExtraDataList_GetOwner(ref->extraList);
                HandleRefObject_14047eda0* o = &ref->handleRefObject;
                if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                    o->DeleteThis();
            }
        }
        if (!result)
        {
            Form_14047eda0* base = self->baseForm;
            if (!(base && (base->formType == 0x2a || base->formType == 0x37)))
            {
                uint8_t type = base->formType;
                if (!(type == 0x1b || type == 0x20 || type == 0x31))
                {
                    Form_14047eda0* form = TESObjectREFR_GetEncounterZone(self);
                    if (form && form != BGSEncounterZone_pNoZone)
                        result = form->owner;
                    if (!result && self->parentCell)
                        result = TESObjectCELL_GetOwner(self->parentCell);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14047eda0

// @f4 0x14047eec0
// TESObjectREFR::GetOwnershipGlobal   tesobjectrefr_extradata.cpp:3599
namespace f4m_14047eed0 {
// addr: 0x14047eed0
// src: reasoned; PC_PDB_2019 0x14047eed0 (TESObjectREFR::GetOwnershipGlobal); RTTI (BSHandleRefObject)

struct TESGlobal_14047eed0;
struct TESObjectCELL_14047eed0;
struct DoorTeleportData_14047eed0;

struct BSHandleRefObject_14047eed0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

struct TESObjectREFR_14047eed0
{
    char pad00[0x20];
    BSHandleRefObject_14047eed0 handleRefObject;   // 0x20
    char pad30[0x88];
    TESObjectCELL_14047eed0* pParentCell;          // 0xb8
    char padc0[0x40];
    void* extraList;                               // 0x100
};

template <class T>
struct NiPointer_14047eed0
{
    T* m_pObject;

    ~NiPointer_14047eed0() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14047eed0* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t BSUntypedPointerHandle_hNull;

TESGlobal_14047eed0* ExtraDataList_GetGlobal(void* extraList) throw();
DoorTeleportData_14047eed0* ExtraDataList_GetTeleport(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_14047eed0** out) throw();
void GetLinkedDoorFromTeleportData_f(DoorTeleportData_14047eed0* teleport, TESObjectREFR_14047eed0** out) throw();
TESGlobal_14047eed0* TESObjectCELL_GetOwnershipGlobal(TESObjectCELL_14047eed0* cell) throw();

TESGlobal_14047eed0* TESObjectREFR_GetOwnershipGlobal(TESObjectREFR_14047eed0* refr)
{
    TESGlobal_14047eed0* global = ExtraDataList_GetGlobal(refr->extraList);
    if (!global)
    {
        {
            DoorTeleportData_14047eed0* teleport = ExtraDataList_GetTeleport(refr->extraList);
            uint32_t handle = BSUntypedPointerHandle_hNull;
            TESObjectREFR_14047eed0* linked = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&handle, &linked);
            GetLinkedDoorFromTeleportData_f(teleport, &linked);
            NiPointer_14047eed0<TESObjectREFR_14047eed0> spdoor;
            spdoor.m_pObject = linked;
            if (spdoor.m_pObject)
                global = ExtraDataList_GetGlobal(spdoor.m_pObject->extraList);
        }
        if (!global && refr->pParentCell)
            global = TESObjectCELL_GetOwnershipGlobal(refr->pParentCell);
    }
    return global;
}
}   // namespace f4m_14047eed0

// @f4 0x14047efa0
// TESObjectREFR::GetOwnershipRank   tesobjectrefr_extradata.cpp:3632
namespace f4m_14047efb0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class DoorTeleportData;
class HandleManager;
class TESObjectREFR;
class TESObjectCELL;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    int GetRank() const throw();
    DoorTeleportData* GetTeleport() const throw();
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
__declspec(noalias) void GetLinkedDoorFromTeleportData(DoorTeleportData* apTeleport, ObjectRefSmartPointer& arspdoor) throw();

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;   // the invalid reference handle

// src: PC_PDB_2019 (BGSEncounterZone: its owner rank at 0x30)
class BGSEncounterZone
{
public:
    char cData00[0x30];
    signed char cOwnerRank;   // 0x30
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;   // the default encounter zone

// src: PC_PDB_2019 (TESObjectCELL::GetOwnershipRank)
class TESObjectCELL
{
public:
    int GetOwnershipRank() throw();
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    __declspec(noalias) virtual bool AddChange(int aiChangeFlags) throw();   // slot 13 (+0x68)

    int GetOwnershipRank();
    BGSEncounterZone* GetEncounterZone() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;           // 0xb8
    char cReferenceDataC0[0x100 - 0xc0];
    ExtraDataList* pExtraList;            // 0x100
};

// The reference's ownership rank: its own, else that of the door it links to, its encounter zone or its cell (0 when
// none has one).
// src: PC_PDB_2019 0x14047efb0
int TESObjectREFR::GetOwnershipRank()
{
    int iRank = pExtraList->GetRank();
    if (iRank == -1)
    {
        DoorTeleportData* pTeleport = pExtraList->GetTeleport();
        BSPointerHandle<TESObjectREFR> hDoor = BSUntypedPointerHandle_hNull;
        ObjectRefSmartPointer spdoor;
        BSPointerHandleManagerInterface_GetSmartPointer(hDoor, spdoor);
        GetLinkedDoorFromTeleportData(pTeleport, spdoor);
        if (spdoor)
            iRank = spdoor->pExtraList->GetRank();
    }
    if (iRank == -1)
    {
        BGSEncounterZone* pZone = GetEncounterZone();
        if (pZone && pZone != BGSEncounterZone_pNoZone)
            iRank = pZone->cOwnerRank;
        if (iRank == -1)
        {
            if (pParentCell)
                iRank = pParentCell->GetOwnershipRank();
            if (iRank == -1)
                iRank = 0;
        }
    }
    return iRank;
}
}   // namespace f4m_14047efb0

// @f4 0x14047f0a0
// TESObjectREFR::GetHasOwner   tesobjectrefr_extradata.cpp:3515
namespace f4m_14047f0b0 {
extern "C" {
    void* ExtraDataList_GetOwner(void* param_rcx);
}

extern "C" bool TESObjectREFR_GetHasOwner(void** param_rcx)
{
    struct TargetContainer {
        uint8_t unk00[0x100];
        void* target;
    };

    TargetContainer* container = (TargetContainer*)param_rcx;
    void* target = container->target;
    void* result = ExtraDataList_GetOwner(target);

    return (result != nullptr);
}
}   // namespace f4m_14047f0b0

// @f4 0x14047f0d0
// TESObjectREFR::SetOwner   tesobjectrefr_extradata.cpp:3670
namespace f4m_14047f0e0 {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*Release)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct Node;
struct NodeVtbl {
    void* f00[13];
    int (*SetFlag)(Node* self, int flag); // +0x68
};
struct Node {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 inner;     // +0x100
};

extern unsigned char g_1438cce04[]; // int default handle value
void BSPointerHandleManagerInterface_GetSmartPointer(int* handleValue, Node** outNode);
void ExtraDataList_SetOwnership(__int64 inner, __int64 arg, int flags);
__int64 ExtraDataList_GetTeleport(__int64 inner);
void GetLinkedDoorFromTeleportData_f(__int64 source, Node** outNode);

void TESObjectREFR_SetOwner(Node* node, __int64 arg)
{
    ExtraDataList_SetOwnership(node->inner, arg, 0);
    node->vtbl->SetFlag(node, 64);
    __int64 source = ExtraDataList_GetTeleport(node->inner);

    Node* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)g_1438cce04;
        Node* found = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handleValue, &found);
        GetLinkedDoorFromTeleportData_f(source, &found);
        linked = found;
    }
    if (linked) {
        ExtraDataList_SetOwnership(linked->inner, 0, 0);
        linked->vtbl->SetFlag(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->Release((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace f4m_14047f0e0

// @f4 0x14047f190
// TESObjectREFR::SetGlobal   tesobjectrefr_extradata.cpp:3691
namespace f4m_14047f1a0 {
struct RefCounted;
struct RefCountedVtbl {
    void* f00;
    void (*Release)(__int64 self); // +0x08 (takes the object address as an integer)
};
struct RefCounted {
    RefCountedVtbl* vtbl; // +0x00
    long refCount;        // +0x08 (low 10 bits are the count)
};
struct Node;
struct NodeVtbl {
    void* f00[13];
    int (*SetFlag)(Node* self, int flag); // +0x68
};
struct Node {
    NodeVtbl* vtbl;    // +0x00
    char pad08[0x18];
    RefCounted handle; // +0x20
    char pad30[0xD0];
    __int64 inner;     // +0x100
};

extern unsigned char g_1438cce04[]; // int default handle value
void BSPointerHandleManagerInterface_GetSmartPointer(int* handleValue, Node** outNode);
void ExtraDataList_SetGlobal(__int64 inner, __int64 arg);
__int64 ExtraDataList_GetTeleport(__int64 inner);
void GetLinkedDoorFromTeleportData_f(__int64 source, Node** outNode);

void TESObjectREFR_SetGlobal(Node* node, __int64 arg)
{
    ExtraDataList_SetGlobal(node->inner, arg);
    node->vtbl->SetFlag(node, 64);
    __int64 source = ExtraDataList_GetTeleport(node->inner);

    Node* linked;
    {   // Q14: address-taken locals live in a block that ends before the final call
        int handleValue = *(int*)g_1438cce04;
        Node* found = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handleValue, &found);
        GetLinkedDoorFromTeleportData_f(source, &found);
        linked = found;
    }
    if (linked) {
        ExtraDataList_SetGlobal(linked->inner, 0);
        linked->vtbl->SetFlag(linked, 64);
        RefCounted* handle = &linked->handle;
        if ((_InterlockedDecrement(&handle->refCount) & 1023) == 0)
            handle->vtbl->Release((__int64)handle); // Q14: tail call through a vtable function pointer; a pointer argument would cost the tail call
    }
}
}   // namespace f4m_14047f1a0

// @f4 0x14047f310
// TESObjectREFR::RemoveOwner   tesobjectrefr_extradata.cpp:3734
namespace f4m_14047f320 {
struct FUN_14047f320_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

class FUN_14047f320_Object {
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
    virtual void SetState(int state);

    void TESObjectREFR_RemoveOwner();
    void Reset();

    char unknown8[0x18];
    FUN_14047f320_Counter counter;
    char unknown30[0xd0];
    void* widget;
};

void ExtraDataList_SetOwnership(void* widget, int first, int second);
void ExtraDataList_SetGlobal(void* widget, int value);
void ExtraDataList_SetRank(void* widget, int value);
void* ExtraDataList_GetTeleport(void* widget);
void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, FUN_14047f320_Object** result);
void GetLinkedDoorFromTeleportData_f(void* owner, FUN_14047f320_Object** target);

extern uint32_t BSUntypedPointerHandle_hNull;

void FUN_14047f320_Object::Reset()
{
    ExtraDataList_SetOwnership(widget, 0, 0);
    ExtraDataList_SetGlobal(widget, 0);
    ExtraDataList_SetRank(widget, -1);
    SetState(0x40);
}

// Resets this object, then resets the object registered under the global handle after handing it the owner.
void FUN_14047f320_Object::TESObjectREFR_RemoveOwner()
{
    Reset();
    void* owner = ExtraDataList_GetTeleport(widget);
    uint32_t handle = BSUntypedPointerHandle_hNull;
    FUN_14047f320_Object* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &found);
    GetLinkedDoorFromTeleportData_f(owner, &found);
    FUN_14047f320_Object* other = found;
    if (other) {
        other->Reset();
        FUN_14047f320_Counter* held = &other->counter;
        if ((_InterlockedDecrement((long*)&held->refCount) & 0x3ff) == 0) {
            held->Destroy();
        }
    }
}
}   // namespace f4m_14047f320

// @f4 0x14047f410
// TESObjectREFR::GetEncounterZone   tesobjectrefr_extradata.cpp:3759
namespace f4m_14047f420 {
struct ExtraDataList;
struct ReferenceBase;
struct ObjectTemplate;
struct ObjectInstance;
struct InstanceData;

struct ObjectReference
{
    void* vtable;
    uintptr_t referenceData08;
    uintptr_t referenceData10;
    uintptr_t referenceData18;
    uintptr_t referenceData20;
    uintptr_t referenceData28;
    uintptr_t referenceData30;
    uintptr_t referenceData38;
    uintptr_t referenceData40;
    uintptr_t referenceData48;
    uintptr_t referenceData50;
    uintptr_t referenceData58;
    uintptr_t referenceData60;
    uintptr_t referenceData68;
    uintptr_t referenceData70;
    uintptr_t referenceData78;
    uintptr_t referenceData80;
    uintptr_t referenceData88;
    uintptr_t referenceData90;
    uintptr_t referenceData98;
    uintptr_t referenceDataA0;
    uintptr_t referenceDataA8;
    uintptr_t referenceDataB0;
    ReferenceBase* baseObject;
    uintptr_t referenceDataC0;
    uintptr_t referenceDataC8;
    uint64_t instanceKey;
    uintptr_t referenceDataD8;
    uintptr_t referenceDataE0;
    uintptr_t referenceDataE8;
    uintptr_t referenceDataF0;
    uintptr_t referenceDataF8;
    ExtraDataList* extraData;
};

InstanceData* ExtraDataList_GetEncounterZone(ExtraDataList* list);
ObjectInstance* ExtraDataList_GetLocation(ExtraDataList* list);
InstanceData* TESObjectCELL_GetEncounterZone(ReferenceBase* base);
ObjectTemplate* TESObjectREFR_GetWorldSpace(ObjectReference* reference);
ObjectInstance* TESWorldSpace_GetLocationForWorldCoord(ObjectTemplate* objectTemplate, const uint64_t* key);
InstanceData* BGSLocation_GetEncounterZone(ObjectInstance* instance, bool resolve);
InstanceData* TESWorldSpace_GetEncounterZone(ObjectTemplate* objectTemplate);

InstanceData* TESObjectREFR_GetEncounterZone(ObjectReference* reference)
{
    InstanceData* data = ExtraDataList_GetEncounterZone(reference->extraData);
    if (data)
        return data;

    if (reference->baseObject)
    {
        data = TESObjectCELL_GetEncounterZone(reference->baseObject);
        if (data)
            return data;
    }

    ObjectTemplate* objectTemplate = TESObjectREFR_GetWorldSpace(reference);
    if (objectTemplate)
    {
        ObjectInstance* instance = TESWorldSpace_GetLocationForWorldCoord(objectTemplate, &reference->instanceKey);
        if (instance)
        {
            InstanceData* resolved = BGSLocation_GetEncounterZone(instance, true);
            if (resolved)
                return resolved;
        }
        return TESWorldSpace_GetEncounterZone(objectTemplate);
    }

    ObjectInstance* instance = ExtraDataList_GetLocation(reference->extraData);
    if (instance)
        return BGSLocation_GetEncounterZone(instance, true);
    return data;
}
}   // namespace f4m_14047f420

// @f4 0x14047f4f0
// TESObjectREFR::GetLocationEncounterZone   tesobjectrefr_extradata.cpp:3798
namespace f4m_14047f500 {
extern "C" void* TESObjectCELL_GetEncounterZone(void* self);
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" void* TESWorldSpace_GetEncounterZone(void* self);

extern "C" void* TESObjectREFR_GetLocationEncounterZone(void* self)
{
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xB8);
    if (cell != nullptr) {
        return TESObjectCELL_GetEncounterZone(cell);
    }
    void* result = TESObjectREFR_GetWorldSpace(self);
    if (result != nullptr) {
        return TESWorldSpace_GetEncounterZone(result);
    }
    return nullptr;
}
}   // namespace f4m_14047f500

// @f4 0x14047f530
// TESObjectREFR::SetEncounterZone   tesobjectrefr_extradata.cpp:3813
namespace f4m_14047f540 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void ExtraDataList_SetEncounterZone(unsigned __int64);

void TESObjectREFR_SetEncounterZone(Object* apThis)
{
	ExtraDataList_SetEncounterZone(apThis->u100);
	apThis->V13(0x20000000);
}
}   // namespace f4m_14047f540

// @f4 0x14047f560
// TESObjectREFR::GetCalcLevel   tesobjectrefr_extradata.cpp:4129
namespace f4m_14047f570 {
class BGSEncounterZone;
class TESWorldSpace;
class Actor;

extern BGSEncounterZone* BGSEncounterZone_pNoZone;
extern Actor* pPlayer;
extern unsigned short ileveladjust;
extern int DAT_1436eae60;
extern unsigned short DAT_1436eae48;

class Actor
{
public:
    unsigned short GetLevel() const;
};

class BGSEncounterZone
{
public:
    unsigned char ucPad00[0x44];     // 0x00
    unsigned short usLevel;          // 0x44

    unsigned short GetCalcedZoneLevel();
};

class TESWorldSpace
{
public:
    unsigned char ucPad00[0x2C0];    // 0x00
    void* pCellData;                 // 0x2C0

    unsigned int GetDefaultLevelForCell(int iX, int iY) const;
};

class TESObjectREFR;

extern TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* pThis);

class TESObjectREFR
{
public:
    unsigned char ucPad00[0xD0];     // 0x00
    float fPosX;                     // 0xD0
    float fPosY;                     // 0xD4
    unsigned char ucPadD8[0x110 - 0xD8];

    BGSEncounterZone* GetEncounterZone() const;
    unsigned short GetCalcLevel(bool abAllowShift) const;
};

static inline int FloorToInt(float f)
{
    float fInt = (float)(int)f;
    if (!(f - fInt >= 0.0f))
        fInt -= 1.0f;
    return (int)fInt;
}

// src: PC_PDB_2019 0x14047f570
unsigned short TESObjectREFR::GetCalcLevel(bool abAllowShift) const
{
    unsigned short usLevel;
    BGSEncounterZone* pZone = GetEncounterZone();
    if (pZone && pZone != BGSEncounterZone_pNoZone)
    {
        if (pZone->usLevel)
            usLevel = pZone->usLevel;
        else
            usLevel = pZone->GetCalcedZoneLevel();
    }
    else
    {
        TESWorldSpace* pWorld = TESObjectREFR_GetWorldSpace(const_cast<TESObjectREFR*>(this));
        if (pWorld && pWorld->pCellData)
            usLevel = (unsigned short)pWorld->GetDefaultLevelForCell(FloorToInt(fPosX) >> 12, FloorToInt(fPosY) >> 12);
        else
            usLevel = pPlayer->GetLevel();
    }

    if (abAllowShift)
    {
        unsigned short usShift = ++ileveladjust;
        if (usShift > DAT_1436eae60)
        {
            usShift = (unsigned short)-DAT_1436eae48;
            ileveladjust = usShift;
        }
        usLevel += usShift;
    }

    if (usLevel < 1)
        return 1;
    return usLevel;
}
}   // namespace f4m_14047f570

// @f4 0x14047f6a0
// TESObjectREFR::SetSayToTopicInfo   tesobjectrefr_extradata.cpp:3822
namespace f4m_14047f6b0 {
extern "C" {
    void ExtraDataList_SetExtraSayToTopicDialogueItem(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void TESObjectREFR_SetSayToTopicInfo(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    ExtraDataList_SetExtraSayToTopicDialogueItem(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14047f6b0

// @f4 0x14047f6d0
// TESObjectREFR::SetSayToTopic   tesobjectrefr_extradata.cpp:3828
namespace f4m_14047f6e0 {
extern "C" {
    void ExtraDataList_SetExtraSayToTopicOnExtra(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void TESObjectREFR_SetSayToTopic(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    ExtraDataList_SetExtraSayToTopicOnExtra(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14047f6e0

// @f4 0x14047f700
// TESObjectREFR::SetActorCause   tesobjectrefr_extradata.cpp:3845
namespace f4m_14047f710 {
// Sets the reference's actor cause: stores it in the reference's extra data, then marks the change for saving
// (change flag 0x80000000).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class ActorCause;

class ExtraDataList
{
public:
    void ExtraDataList_SetActorCauseExtra(ActorCause* cause);
};

// Bethesda's intrusive smart pointer (after CommonLibF4 BSTSmartPointer.h).
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return _ptr; }

    T* _ptr;
};

// Slots after CommonLibF4 TESForms.h (AddChange, slot 0D); the others named by their offsets.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual bool AddChange(uint32_t changeFlags);

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectREFR); extraList after CommonLibF4 TESObjectREFRs.h.
class TESObjectREFR : public TESForm
{
public:
    void TESObjectREFR_SetActorCause(ActorCause* cause);

    unsigned char unknown020[0xE0];
    BSTSmartPointer<ExtraDataList> extraList;
};

void TESObjectREFR::TESObjectREFR_SetActorCause(ActorCause* cause)
{
    extraList->ExtraDataList_SetActorCauseExtra(cause);
    AddChange(0x80000000);
}
}   // namespace f4m_14047f710

// @f4 0x14047f730
// TESObjectREFR::GetActorCause   tesobjectrefr_extradata.cpp:3836
namespace f4m_14047f740 {
class BSExtraData;
class ExtraDataList;
class ActorCause;

BSExtraData* GetActorCauseExtraData(const ExtraDataList* list);

// The extra data this getter returns: its payload at +0x18.  src: reasoned name (registry getter)
struct ExtraActorCause {
    char unknown000[0x18];
    ActorCause* actorCause;
};

// A reference with its extra data list at +0x100.  src: reasoned name
struct ReferenceWithExtra {
    char unknown000[0x100];
    ExtraDataList* extraList;

    ActorCause* TESObjectREFR_GetActorCause();
};

ActorCause* ReferenceWithExtra::TESObjectREFR_GetActorCause()
{
    ExtraActorCause* extra = (ExtraActorCause*)GetActorCauseExtraData(extraList);
    if (extra)
        return extra->actorCause;
    return 0;
}
}   // namespace f4m_14047f740

// @f4 0x14047fab0
// TESObjectREFR::GetValue   tesobjectrefr_extradata.cpp:1292
namespace f4m_14047fac0 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

unsigned __int64 ExtraDataList_GetInstanceData(unsigned __int64);
void TESValueForm_GetFormValue(unsigned __int64, unsigned __int64);

void TESObjectREFR_GetValue(Object* apThis)
{
	unsigned __int64 r0 = ExtraDataList_GetInstanceData(apThis->u100);
	TESValueForm_GetFormValue(apThis->ue0, r0);
}
}   // namespace f4m_14047fac0

// @f4 0x14047fae0
// TESObjectREFR::GetActorWidthOrRefDiameter   tesobjectrefr_extradata.cpp:1299
namespace f4m_14047faf0 {
class TESObjectREFR;

float TESObjectREFR_GetRadius(const TESObjectREFR* reference);

// src: CommonLibF4 TESObjectREFR::GetActorWidthOrRefDiameter, vtable slot 0x67.
float GetActorWidthOrRefDiameter(const TESObjectREFR* reference)
{
    return TESObjectREFR_GetRadius(reference) * 2.0f;
}
}   // namespace f4m_14047faf0

// @f4 0x14047fb00
// TESObjectREFR::GetActorHeightOrRefBound   tesobjectrefr_extradata.cpp:1306
namespace f4m_14047fb10 {
void TESObjectREFR_GetModelBoundHeight();

void TESObjectREFR_GetActorHeightOrRefBound(void)
{
    TESObjectREFR_GetModelBoundHeight();
    return;
}
}   // namespace f4m_14047fb10

// @f4 0x14047fb10
// TESObjectREFR::AddTeleport   tesobjectrefr_extradata.cpp:1711
namespace f4m_14047fb20 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 ExtraDataList_GetTeleport(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 DoorTeleportData_ctor(unsigned __int64);
void ExtraDataList_SetTeleportPtr(unsigned __int64, unsigned __int64);

unsigned __int64 TESObjectREFR_AddTeleport(Object* apThis)
{
	unsigned __int64 r0 = ExtraDataList_GetTeleport(apThis->u100);
	unsigned __int64 v1;
	v1 = r0;
	if (!r0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x28, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = DoorTeleportData_ctor(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	ExtraDataList_SetTeleportPtr(apThis->u100, v0);
	apThis->V13(0x20000);
	v1 = v0;
	}
	return v1;
}
}   // namespace f4m_14047fb20

// @f4 0x14047fbb0
// TESObjectREFR::RemoveTeleport   tesobjectrefr_extradata.cpp:1730
namespace f4m_14047fbc0 {
class ExtraDataList;
class Owner_14047fbc0;

class BSExtraData {
public:
    char pad[0x18];
    void* target;
};

bool RemoveTeleportExtraData(ExtraDataList* list);
BSExtraData* GetNavmeshPortalExtraData(const ExtraDataList* list);
bool RemoveNavmeshPortalExtraData(ExtraDataList* list);
void NavMesh_DeleteDoorPortalFromTriangle(void* target, Owner_14047fbc0* owner);

class Owner_14047fbc0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Notify(uint32_t flags);
    char pad[0x100 - 8];
    ExtraDataList* extraDataList;

    void TESObjectREFR_RemoveTeleport();
};

void Owner_14047fbc0::TESObjectREFR_RemoveTeleport()
{
    RemoveTeleportExtraData(extraDataList);
    BSExtraData* portal = GetNavmeshPortalExtraData(extraDataList);
    if (portal) {
        void* t = portal->target;
        if (t)
            NavMesh_DeleteDoorPortalFromTriangle(t, this);
        RemoveNavmeshPortalExtraData(extraDataList);
    }
    Notify(0x20000);
}
}   // namespace f4m_14047fbc0

// @f4 0x14047fc10
// TESObjectREFR::GetTeleport   tesobjectrefr_extradata.cpp:1704
namespace f4m_14047fc20 {
// TESObjectREFR_GetTeleport: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047fc20 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetTeleport();
};

struct Object_14047fc20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047fc20* inner;  // 100

    void TESObjectREFR_GetTeleport();
};

void Object_14047fc20::TESObjectREFR_GetTeleport()
{
    inner->ExtraDataList_GetTeleport();
}
}   // namespace f4m_14047fc20

// @f4 0x14047fc30
// TESObjectREFR::GetLinkedDoorTeleportPosition   tesobjectrefr_extradata.cpp:1776
namespace f4m_14047fc40 {
extern "C" void* ExtraDataList_GetTeleport(void* self);
extern "C" void* GetLinkedTeleportData_f(void* self);
extern "C" void* DoorTeleportData_GetTeleportPosition(void* self);
extern "C" void* NiPoint3_ZERO;

extern "C" void* TESObjectREFR_GetLinkedDoorTeleportPosition(void* self)
{
    void* p = ExtraDataList_GetTeleport(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    void* result = GetLinkedTeleportData_f(p);
    if (result != nullptr) {
        return DoorTeleportData_GetTeleportPosition(result);
    }
    return &NiPoint3_ZERO;
}
}   // namespace f4m_14047fc40

// @f4 0x14047fc70
// TESObjectREFR::GetLinkedDoorTeleportRotation   tesobjectrefr_extradata.cpp:1785
namespace f4m_14047fc80 {
extern "C" void* ExtraDataList_GetTeleport(void* self);
extern "C" void* GetLinkedTeleportData_f(void* self);
extern "C" void* DoorTeleportData_GetTeleportRotation(void* self);
extern "C" void* NiPoint3_ZERO;

extern "C" void* TESObjectREFR_GetLinkedDoorTeleportRotation(void* self)
{
    void* p = ExtraDataList_GetTeleport(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100));
    void* result = GetLinkedTeleportData_f(p);
    if (result != nullptr) {
        return DoorTeleportData_GetTeleportRotation(result);
    }
    return &NiPoint3_ZERO;
}
}   // namespace f4m_14047fc80

// @f4 0x14047fcb0
// TESObjectREFR::GetMapMarkerData   tesobjectrefr_extradata.cpp:1795
namespace f4m_14047fcc0 {
// TESObjectREFR_GetMapMarkerData: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047fcc0 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetMapMarkerData();
};

struct Object_14047fcc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047fcc0* inner;  // 100

    void TESObjectREFR_GetMapMarkerData();
};

void Object_14047fcc0::TESObjectREFR_GetMapMarkerData()
{
    inner->ExtraDataList_GetMapMarkerData();
}
}   // namespace f4m_14047fcc0

// @f4 0x14047fcd0
// TESObjectREFR::GetMapMarkerName   tesobjectrefr_extradata.cpp:1802
namespace f4m_14047fce0 {
uint64_t ExtraDataList_GetMapMarkerData(uint64_t);
uint64_t MapMarkerData_GetLocationName(uint64_t);

extern unsigned char DAT_142c4bb83[];

uint64_t TESObjectREFR_GetMapMarkerName(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    const uint64_t callResult1 = ExtraDataList_GetMapMarkerData(value1);
    if (!(callResult1 == 0)) {
        return MapMarkerData_GetLocationName(callResult1);
    }
    return reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_14047fce0

// @f4 0x14047fd10
// TESObjectREFR::AddLock   tesobjectrefr_extradata.cpp:1813
namespace f4m_14047fd20 {
extern "C" {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void* ExtraDataList_GetLock(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ExtraDataList_SetLockPtr(void*, void*);
}

struct Block {
    uint8_t a;
    uint64_t b;
    uint8_t c;
    uint32_t d;
};

struct Owner {
    uint8_t pad0[0x100];
    void* handle;
};

void* TESObjectREFR_AddLock(Owner* owner)
{
    void* existing = ExtraDataList_GetLock(owner->handle);
    if (existing)
    {
        return existing;
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Block* mem = (Block*)DAT_1438cc980.Allocate(0x18, 0, false);
    Block* blk;
    if (mem)
    {
        mem->a = 0;
        mem->b = 0;
        mem->c = 0;
        mem->d = 0;
        blk = mem;
    }
    else
    {
        blk = nullptr;
    }
    ExtraDataList_SetLockPtr(owner->handle, blk);
    return blk;
}
}   // namespace f4m_14047fd20

// @f4 0x14047fed0
// TESObjectREFR::GetLock   tesobjectrefr_extradata.cpp:1851
namespace f4m_14047fee0 {
// addr: 0x14047fee0
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct REFR_LOCK_14047fee0;
struct DoorTeleportData_14047fee0;

struct BSHandleRefObject_14047fee0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;       // 0x08
};

struct TESObjectREFR_14047fee0
{
    char pad00[0x20];
    BSHandleRefObject_14047fee0 handleRefObject;   // 0x20
    char pad30[0xd0];
    void* extraList;                               // 0x100
};

template <class T>
struct NiPointer_14047fee0
{
    T* m_pObject;

    ~NiPointer_14047fee0() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_14047fee0* o = &m_pObject->handleRefObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

extern uint32_t BSUntypedPointerHandle_hNull;

REFR_LOCK_14047fee0* ExtraDataList_GetLock(void* extraList) throw();
DoorTeleportData_14047fee0* ExtraDataList_GetTeleport(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_14047fee0** out) throw();
void GetLinkedDoorFromTeleportData_f(DoorTeleportData_14047fee0* teleport, TESObjectREFR_14047fee0** out) throw();

REFR_LOCK_14047fee0* TESObjectREFR_GetLock(TESObjectREFR_14047fee0* refr)
{
    REFR_LOCK_14047fee0* lock = ExtraDataList_GetLock(refr->extraList);
    if (!lock)
    {
        DoorTeleportData_14047fee0* teleport = ExtraDataList_GetTeleport(refr->extraList);
        uint32_t handle = BSUntypedPointerHandle_hNull;
        TESObjectREFR_14047fee0* linked = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &linked);
        GetLinkedDoorFromTeleportData_f(teleport, &linked);
        NiPointer_14047fee0<TESObjectREFR_14047fee0> door;
        door.m_pObject = linked;
        if (door.m_pObject)
            lock = ExtraDataList_GetLock(door.m_pObject->extraList);
    }
    return lock;
}
}   // namespace f4m_14047fee0

// @f4 0x14047ff80
// TESObjectREFR::GetMyLock   tesobjectrefr_extradata.cpp:1827
namespace f4m_14047ff90 {
// TESObjectREFR_GetMyLock: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_14047ff90 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetLock();
};

struct Object_14047ff90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_14047ff90* inner;  // 100

    void TESObjectREFR_GetMyLock();
};

void Object_14047ff90::TESObjectREFR_GetMyLock()
{
    inner->ExtraDataList_GetLock();
}
}   // namespace f4m_14047ff90

// @f4 0x14047ffa0
// TESObjectREFR::GetLockLevel   tesobjectrefr_extradata.cpp:1867
namespace f4m_14047ffb0 {
void REFR_LOCK_GetLevel(void*, void*);
void* TESObjectREFR_GetLock(void*);

void TESObjectREFR_GetLockLevel(void* object)
{
    void* result = TESObjectREFR_GetLock(object);
    if (result != 0) {
        REFR_LOCK_GetLevel(result, object);
    }
}
}   // namespace f4m_14047ffb0

// @f4 0x14047ffd0
// TESObjectREFR::UnLock   tesobjectrefr_extradata.cpp:1938
namespace f4m_14047ffe0 {
extern "C" void* TESObjectREFR_GetExtraLock(void* self);
extern "C" void REFR_LOCK_SetLocked(void* self, uint32_t flags);
extern "C" void TESObjectREFR_AddLockChange(void* self);

extern "C" void TESObjectREFR_UnLock(void* self)
{
    void* p = TESObjectREFR_GetExtraLock(self);
    if (p != nullptr) {
        REFR_LOCK_SetLocked(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18), 0);
        TESObjectREFR_AddLockChange(self);
    }
}
}   // namespace f4m_14047ffe0

// @f4 0x140480010
// TESObjectREFR::Lock   tesobjectrefr_extradata.cpp:1928
namespace f4m_140480020 {
extern "C" void* TESObjectREFR_GetExtraLock(void* self);
extern "C" void REFR_LOCK_SetLocked(void* self, bool flag);
extern "C" void TESObjectREFR_AddLockChange(void* self);

extern "C" void TESObjectREFR_Lock(void* self)
{
    void* p = TESObjectREFR_GetExtraLock(self);
    if (p != nullptr) {
        REFR_LOCK_SetLocked(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18), true);
        TESObjectREFR_AddLockChange(self);
    }
}
}   // namespace f4m_140480020

// @f4 0x140480050
// TESObjectREFR::GetExtraLock   tesobjectrefr_extradata.cpp:1902
namespace f4m_140480060 {
void TESObjectREFR_GetExtraLock();

void TESObjectREFR_GetExtraLock_2(void)
{
    TESObjectREFR_GetExtraLock();
    return;
}
}   // namespace f4m_140480060

// @f4 0x140480120
// TESObjectREFR::IsLeveledCreature   tesobjectrefr_extradata.cpp:3973
namespace f4m_140480130 {
class ExtraDataList;
class TESLeveledList;

// Whether the list holds the leveled-creature marker.  src: symbol in the executable
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

// Tests the leveled list's entries for form type 0x2E (level -1: any).
bool TESActorBaseData_GetUsesLeveledTemplate(const TESLeveledList* list, int32_t level);

// src: RTTI (class name); the common form header.
struct TESForm {
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    const TESLeveledList* GetLeveledList() const { return reinterpret_cast<const TESLeveledList*>(reinterpret_cast<const uint8_t*>(this) + 0x68); }
};

// src: RTTI (class name); only the base object and the extra data list are read.
struct TESObjectREFR {
    TESForm* GetBaseObject() const { return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
    ExtraDataList* GetExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    bool TESObjectREFR_IsLeveledCreature();
};

// True when the base object is form type 0x2D and either the extra data carries the
// leveled-creature marker or the base's leveled list passes its entry test.
bool TESObjectREFR::TESObjectREFR_IsLeveledCreature()
{
    bool result = false;
    if (GetBaseObject() && GetBaseObject()->formType == 0x2d) {
        if (ContainsLeveledCreatureExtraData(GetExtraList()))
            result = true;
        else if (TESActorBaseData_GetUsesLeveledTemplate(GetBaseObject()->GetLeveledList(), -1))
            result = true;
    }
    return result;
}
}   // namespace f4m_140480130

// @f4 0x1404801b0
// TESObjectREFR::HasLeveledCreatureCalced   tesobjectrefr_extradata.cpp:3997
namespace f4m_1404801c0 {
class ExtraDataList;
bool ContainsLeveledCreatureExtraData(const ExtraDataList* list);

struct FUN_1404801c0_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: whether this NPC reference (base form type 0x2d) carries leveled creature data.
struct FUN_1404801c0_Ref
{
    bool TESObjectREFR_HasLeveledCreatureCalced() const;

    uint8_t             unk00[0xe0];
    FUN_1404801c0_Form* baseForm;  // 0xe0
    uint8_t             unkE8[0x18];
    ExtraDataList*      extraList; // 0x100
};

bool FUN_1404801c0_Ref::TESObjectREFR_HasLeveledCreatureCalced() const
{
    if (baseForm && baseForm->formType == 0x2d)
        return ContainsLeveledCreatureExtraData(extraList);
    return false;
}
}   // namespace f4m_1404801c0

// @f4 0x1404801e0
// TESObjectREFR::SetLeveledCreature   tesobjectrefr_extradata.cpp:4007
namespace f4m_1404801f0 {
class DispatchInterface1404801f0_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t ExtraDataList_SetLeveledCreature(uint64_t, uint64_t, uint64_t);
uint64_t TESForm_ForceChange(uint64_t, uint32_t);

uint64_t TESObjectREFR_SetLeveledCreature(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value281 = *reinterpret_cast<const uint8_t*>(value151 + 0x1a);
    if (value281 != 0x2d) {
        return value151;
    } else {
        if ((arg2 == 0) || (arg3 == 0)) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1404801f0_43*>(arg1)->Invoke(0x40000);
        } else {
            TESForm_ForceChange(arg1, 0x40000);
        }
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        const uint64_t callResult831 = ExtraDataList_SetLeveledCreature(value701, arg2, arg3);
        return callResult831;
    }
}
}   // namespace f4m_1404801f0

// @f4 0x140480490
// TESObjectREFR::CalcLooseModRank   tesobjectrefr_extradata.cpp:4104
namespace f4m_1404804a0 {
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray_1404804a0 : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct Params_1404804a0
{
    int32_t id;                 // 0x00
    uint16_t flags16;           // 0x04
    uint8_t flags8;             // 0x06
    ScrapArray_1404804a0 array; // 0x08
};

struct Child_1404804a0
{
    char pad[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a
};

struct Other_1404804a0;

class Ref_1404804a0
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void SetFlags(uint32_t flags);
    void TESObjectREFR_CalcLooseModRank();

    char pad[0xe0 - 8];
    Child_1404804a0* child;     // 0xe0
    char padE8[0x100 - 0xe8];
    void* other;                // 0x100
};

void* TESObjectMISC_GetDefaultMod(Child_1404804a0*) throw();
int16_t TESObjectREFR_GetCalcLevel(Ref_1404804a0*) throw();
uint8_t Attachment_Mod_CalculateModRank(void*, void*, Params_1404804a0*, void*) throw();
void ExtraDataList_SetModRank(void*, uint32_t) throw();

void Ref_1404804a0::TESObjectREFR_CalcLooseModRank()
{
    Child_1404804a0* c = child;
    if (c->type == 0x23 && (bool)((c->flags >> 7) & 1))
    {
        void* target = TESObjectMISC_GetDefaultMod(c);
        if (target)
        {
            Params_1404804a0 params;
            params.id = 0;
            params.flags16 = 0;
            params.flags8 = 0;
            params.array.heap = 0;
            params.array.data = 0;
            params.array.capacity = 0;
            BSTArrayBase_ctor(&params.array.base);
            params.id = TESObjectREFR_GetCalcLevel(this);
            uint8_t result = Attachment_Mod_CalculateModRank(0, target, &params, 0);
            ExtraDataList_SetModRank(other, result);
            SetFlags(0x80000000);
            if (params.array.data)
            {
                params.array.Deallocate();
                params.array.base.size = 0;
            }
            BSTArrayBase_dtor(&params.array.base);
        }
    }
}
}   // namespace f4m_1404804a0

// @f4 0x140480570
// TESObjectREFR::IsValidLeveledItemBase   tesobjectrefr_extradata.cpp:4032
namespace f4m_140480580 {
extern "C" void TESLeveledList_ForEachNonListFormRecursive(void* self, void* pair);

struct Cls_140480580 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
};

extern "C" uint8_t TESObjectREFR_IsValidLeveledItemBase(Cls_140480580* self, Cls_140480580* other)
{
    void** vtable = *reinterpret_cast<void***>(self);
    uint8_t flag = 1;
    typedef uint32_t (__fastcall *Fn)(void*);
    uint32_t result = reinterpret_cast<Fn>(vtable[0x19])(self);
    struct {
        uint8_t* pFlag;
        uint32_t* pResult;
    } pair;
    pair.pFlag = &flag;
    pair.pResult = &result;
    TESLeveledList_ForEachNonListFormRecursive(other->unk68, &pair);
    return flag;
}
}   // namespace f4m_140480580

// @f4 0x1404805c0
// TESObjectREFR::QBoundInsideMultibound   tesobjectrefr_extradata.cpp:2153
namespace f4m_1404805d0 {
struct Cls_1404805d0 {
    void* vtable;
};

struct Cls_1404805d0_b {
    uint8_t unk00[0xb0];
    uint32_t unk0b0;
    uint8_t unk0b4[0x8];
    uint32_t unk0bc;
};

struct Cls_1404805d0_c {
    uint8_t unk00[0x18];
    void* unk18;
};

extern "C" bool TESObjectREFR_QBoundInsideMultibound(Cls_1404805d0* self, Cls_1404805d0_c* arg)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn0)(Cls_1404805d0*);
    Cls_1404805d0_b* obj = static_cast<Cls_1404805d0_b*>(
        reinterpret_cast<Fn0>(vt[0x460 / 8])(self));
    if (obj == nullptr || obj->unk0bc == 0) {
        return false;
    }
    void** vt2 = *reinterpret_cast<void***>(arg->unk18);
    typedef int (__fastcall *Fn1)(void*, void*);
    int r = reinterpret_cast<Fn1>(vt2[0x158 / 8])(arg->unk18, &obj->unk0b0);
    return r == 2;
}
}   // namespace f4m_1404805d0

// @f4 0x140480610
// TESObjectREFR::QCenterInsideMultibound   tesobjectrefr_extradata.cpp:2191
namespace f4m_140480620 {
struct Vec3_140480620 {
    float x;
    float y;
    float z;
};

extern "C" void BSMultiBound_GetPointWithin(void* self, Vec3_140480620* vec);

struct Obj_140480620 {
    uint8_t unk00[0xD0];
    float x;
    float y;
    float z;
};

extern "C" void TESObjectREFR_QCenterInsideMultibound(Obj_140480620* self, void* out)
{
    Vec3_140480620 v;
    v.x = self->x;
    v.y = self->y;
    v.z = self->z;
    BSMultiBound_GetPointWithin(out, &v);
}
}   // namespace f4m_140480620

// @f4 0x140480670
// TESObjectREFR::QVerticesInsideMultibound   tesobjectrefr_extradata.cpp:2345
namespace f4m_140480680 {
extern "C" {
    struct FUN_140480680_VTable {
        uint8_t unk00[0x460];
        void (*func_460)(void* self);
    };

    struct FUN_140480680_Base {
        FUN_140480680_VTable* vtable;
    };
}

uint8_t TESObjectREFR_QVerticesInsideMultibound(FUN_140480680_Base* self)
{
    self->vtable->func_460(self);
    return 0;
}
}   // namespace f4m_140480680

// @f4 0x140480690
// TESObjectREFR::QWithinMultibound   tesobjectrefr_extradata.cpp:2355
namespace f4m_1404806a0 {
struct Point
{
    float x;
    float y;
    float z;

    Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Bounds
{
    Point center;
    uint32_t extent;
};

struct ObjectData
{
    uint8_t dataState[0xb0];
    Bounds bounds;
};

struct SceneObject;
struct SceneObjectDispatch
{
    void* precedingMethods[0x8c];
    ObjectData* (*getData)(SceneObject*);
};

struct Volume;
struct VolumeDispatch
{
    void* precedingMethods[0x2b];
    uint32_t (*classify)(Volume*, const Bounds&);
};

struct Volume
{
    const VolumeDispatch* dispatch;
    bool Contains(const Bounds& bounds) { return dispatch->classify(this, bounds) == 2; }
};

struct Region
{
    uint8_t regionState[0x18];
    Volume* volume;

    bool ContainsBounds(const ObjectData* data) const
    {
        if (!data || !data->bounds.extent)
            return false;
        return volume->dispatch->classify(volume, data->bounds) == 2 ? true : false;
    }
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0xc8];
    Point position;

    bool TESObjectREFR_QWithinMultibound(Region* region, bool useBounds);
};

bool BSMultiBound_GetPointWithin(Region*, const Point&);

bool SceneObject::TESObjectREFR_QWithinMultibound(Region* region, bool useBounds)
{
    Point point(position.x, position.y, position.z);
    const bool contains = BSMultiBound_GetPointWithin(region, point);
    if (contains)
    {
        if (!useBounds || region->ContainsBounds(dispatch->getData(this)))
            return true;
    }
    else if (useBounds)
        return false;

    dispatch->getData(this);
    return false;
}
}   // namespace f4m_1404806a0

// @f4 0x140480760
// TESObjectREFR::GetMultiBoundData   tesobjectrefr_extradata.cpp:2380
namespace f4m_140480770 {
uint64_t ExtraDataList_GetMultiBoundData(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t pBoundMarker;
extern uint64_t pRoomMarker;

uint64_t TESObjectREFR_GetMultiBoundData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = pBoundMarker;
    if (!(value1 == value2)) {
        const uint64_t value3 = pRoomMarker;
        if (!(value1 == value3)) {
            return static_cast<uint64_t>(0);
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
        return ExtraDataList_GetMultiBoundData(value4, value1, arg3, arg4);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
    return ExtraDataList_GetMultiBoundData(value3, value1, arg3, arg4);
}
}   // namespace f4m_140480770

// @f4 0x140480840
// TESObjectREFR::GetMultiBound   tesobjectrefr_extradata.cpp:2423
namespace f4m_140480850 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
    uint8_t pad14[0xcc];
    void* me0; // +0xe0
    uint8_t pade8[0x18];
    void* m100; // +0x100
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* pBoundMarker;
extern void* pRoomMarker;
void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void* ExtraDataList_GetMultiBound(void*);
void* ExtraDataList_SetMultiBound(void*, void*);
void* MultiBoundMarkerData_CreateMultiBoundForRef(void*);

void* TESObjectREFR_GetMultiBound(Object2* ahRef)
{
    Object* tmp;
    int tmp2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(ahRef, &tmp);
    void* value9 = 0;
    Object4* value10 = (Object4*)tmp;
    if ((void*)tmp->me0 == (void*)pBoundMarker || (void*)tmp->me0 == (void*)pRoomMarker)
    {
        void* value7 = 0;
        void* value8 = tmp;
        if ((((uint8_t)(tmp->m10 >> 5) & 1)) == 0)
        {
            Object3* value2 = (Object3*)tmp;
            void* result2 = ExtraDataList_GetMultiBound(tmp->m100);
            void* value6 = result2;
            if (result2 == 0)
            {
                tmp2 = ahRef->m0;
                void* result3 = MultiBoundMarkerData_CreateMultiBoundForRef(&tmp2);
                ExtraDataList_SetMultiBound(value2->m100, result3);
                value6 = result3;
            }
            value7 = value6;
            value8 = value2;
        }
        value9 = value7;
        value10 = (Object4*)value8;
    }
    Object5* sub = (Object5*)&value10->m20;
    long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
    if (((result5 - 1) & 0x3ff) == 0)
    {
        sub->vf1();
    }
    return value9;
}
}   // namespace f4m_140480850

// @f4 0x140480900
// TESObjectREFR::FreeMultiBound   tesobjectrefr_extradata.cpp:2444
namespace f4m_140480910 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

void ExtraDataList_SetMultiBound(unsigned __int64, unsigned int);

void TESObjectREFR_FreeMultiBound(Object* apThis)
{
	ExtraDataList_SetMultiBound(apThis->u100, 0);
}
}   // namespace f4m_140480910

// @f4 0x140480920
// TESObjectREFR::GetMultiBoundRoom   tesobjectrefr_extradata.cpp:2451
namespace f4m_140480930 {
// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(refCount) & 0x3ff; }

    volatile long refCount;  // 08
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}

    const uint32_t* GetBits() const { return &handle.iHandle; }

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESBoundObject;
class BSMultiBoundRoom;
class HandleManager;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : ptr(0) {}
    // Takes over a reference the caller already holds.
    struct Adopt {};
    NiPointer(T* apObject, Adopt) throw() : ptr(apObject) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// src: PC_PDB_2019 (RoomRefData: the refs linked to a room marker)
class RoomRefData
{
public:
    char pad00[0x10];
    BSSimpleList<ObjectRefHandle> RefList;  // 10
};

// src: PC_PDB_2019 (ExtraDataList room accessors)
class ExtraDataList
{
public:
    BSMultiBoundRoom* GetRoom() throw();
    void SetRoom(BSMultiBoundRoom* apRoom) throw();
    void AddRoomLinkedRoomRef(ObjectRefHandle ahRef) throw();
    bool GetRoomIsMaster() throw();
    RoomRefData* GetRoomLinkedRefData() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR; only the parts used here)
class TESObjectREFR
{
public:
    static BSMultiBoundRoom* GetMultiBoundRoom(ObjectRefHandle ahRef);

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    ObjectRefHandle GetHandle();

    char pad00[0x10];
    uint32_t formFlags;               // 10
    char pad14[0x0c];
    BSHandleRefObject handleRef;      // 20
    char pad30[0xb0];
    TESBoundObject* objectReference;  // e0 (data.objectReference)
    char pade8[0x18];
    ExtraDataList* spExtraList;       // 100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() throw() : pObject(0) {}

    TESObjectREFR* pObject;
};

// src: shared symbol map (BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer)
bool ResolveHandle_14000ac90(const unsigned int* phHandle, SmartPtr_14000ac90& arspObject) throw();

// src: PC_PDB_2019 (MultiBoundMarkerData)
class MultiBoundMarkerData
{
public:
    static BSMultiBoundRoom* CreateRoomForRef(ObjectRefHandle ahRef) throw();
};

extern TESBoundObject* pBoundMarker;      // room marker
extern TESBoundObject* pRoomMarker;      // room marker (other kind)
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;  // the invalid handle

inline ObjectRefHandle TESObjectREFR::GetHandle()
{
    if (handleRef.QRefCount() == 0)
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

// src: PC_PDB_2019 0x140480930 (Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
BSMultiBoundRoom* TESObjectREFR::GetMultiBoundRoom(ObjectRefHandle ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && (spref->objectReference == pBoundMarker || spref->objectReference == pRoomMarker) &&
        !spref->IsDeleted() && spref->spExtraList->GetRoomIsMaster())
    {
        BSMultiBoundRoom* pRoom = spref->spExtraList->GetRoom();
        if (!pRoom)
        {
            pRoom = MultiBoundMarkerData::CreateRoomForRef(ahRef);
            spref->spExtraList->SetRoom(pRoom);
            RoomRefData* pRoomData = spref->spExtraList->GetRoomLinkedRefData();
            if (pRoomData)
            {
                BSSimpleList<ObjectRefHandle>* pNode = &pRoomData->RefList;
                while (pNode && pNode->m_item.handle.iHandle)
                {
                    SmartPtr_14000ac90 spLinked;
                    ResolveHandle_14000ac90(pNode->m_item.GetBits(), spLinked);
                    NiPointer<TESObjectREFR> spexref(spLinked.pObject, NiPointer<TESObjectREFR>::Adopt());
                    if (spexref)
                    {
                        spexref->spExtraList->AddRoomLinkedRoomRef(spref->GetHandle());
                        spref->spExtraList->AddRoomLinkedRoomRef(pNode->m_item);
                    }
                    pNode = pNode->m_pkNext;
                }
            }
        }
        return pRoom;
    }
    return 0;
}
}   // namespace f4m_140480930

// @f4 0x140480af0
// TESObjectREFR::GetMultiBoundRef   tesobjectrefr_extradata.cpp:2520
namespace f4m_140480b00 {
// TESObjectREFR_GetMultiBoundRef: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480b00 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetMultiBoundRef();
};

struct Object_140480b00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140480b00* inner;  // 100

    void TESObjectREFR_GetMultiBoundRef();
};

void Object_140480b00::TESObjectREFR_GetMultiBoundRef()
{
    inner->ExtraDataList_GetMultiBoundRef();
}
}   // namespace f4m_140480b00

// @f4 0x140480b10
// TESObjectREFR::SetMultiBoundRef   tesobjectrefr_extradata.cpp:2526
namespace f4m_140480b20 {
extern void* pBoundMarker;
extern void* pRoomMarker;

void ExtraDataList_SetMultiBoundRef(void* arg);

struct ObjectB20_140480b20
{
    uint8_t unk00[0xE0];
    void* typeInfo;             
    uint8_t unkE8[0x100 - 0xE8];
    void* field100;             
};

void TESObjectREFR_SetMultiBoundRef(ObjectB20_140480b20* self, ObjectB20_140480b20* other)
{
    if (other != 0)
    {
        void* typeInfo = other->typeInfo;
        if (typeInfo != pBoundMarker && typeInfo != pRoomMarker)
            return;
    }

    if (self == other)
        return;

    ExtraDataList_SetMultiBoundRef(self->field100);
}
}   // namespace f4m_140480b20

// @f4 0x140480b50
// TESObjectREFR::GetSpawnContainer   tesobjectrefr_extradata.cpp:2025
namespace f4m_140480b60 {
struct Object;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

void ExtraDataList_GetSpawnContainer(unsigned __int64);

unsigned __int64 TESObjectREFR_GetSpawnContainer(Object* apThis, unsigned __int64 auiArg1)
{
	ExtraDataList_GetSpawnContainer(apThis->u100);
	return auiArg1;
}
}   // namespace f4m_140480b60

// @f4 0x140480c30
// TESObjectREFR::GetBaseLocationRefType   tesobjectrefr_extradata.cpp:1950
namespace f4m_140480c40 {
uint64_t TESForm_GetFormComponent(uint64_t, uint32_t);

uint64_t TESObjectREFR_GetBaseLocationRefType(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult1 = TESForm_GetFormComponent(value1, 0x524c4643);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        return value3;
    }
    return callResult1;
}
}   // namespace f4m_140480c40

// @f4 0x140480d00
// TESObjectREFR::HasLocationRefType   tesobjectrefr_extradata.cpp:1980
namespace f4m_140480d10 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class BGSLocationRefType;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSLocationRefType* forcedType;
};
extern "C" BaseFormComponent* TESForm_GetFormComponent(TESForm*, uint32_t);
class ExtraDataList {
public:
    bool HasLocationRefType(const BGSLocationRefType*) const;
};
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* BaseObject() const {
        return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0);
    }
    const ExtraDataList* ExtraData() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    bool HasLocationRefType(BGSLocationRefType* type) const;
};

// src: PC_PDB_2019 0x140480d10
bool TESObjectREFR::HasLocationRefType(BGSLocationRefType* type) const
{
    TESBoundObject* object = BaseObject();
    if (object) {
        BGSForcedLocRefType* forced = static_cast<BGSForcedLocRefType*>(TESForm_GetFormComponent(object, 'RLFC'));
        if (forced && ((!type && forced->forcedType) || (type && type == forced->forcedType)))
            return true;
    }
    return ExtraData()->HasLocationRefType(type);
}
}   // namespace f4m_140480d10

// @f4 0x140480d70
// TESObjectREFR::GetLocRefTypeArray   tesobjectrefr_extradata.cpp:1995
namespace f4m_140480d80 {
struct ReadWriteLock
{
    uint32_t state;
    uint32_t owner;
};

struct ExtraDataList
{
    void* records;
    void* presenceBits;
    void* recordPool;
    ReadWriteLock lock;
};

struct ExtraRecord
{
    void* vtable;
    ExtraRecord* next;
    uint8_t type;
    void* value;
};

struct ReferenceData
{
    void* owner;
    ExtraDataList extras;
};

struct Reference
{
    uint8_t baseReference[0x100];
    ReferenceData* data;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
ExtraRecord* BaseExtraList_GetExtraData(ExtraDataList* extras, uint8_t type);

struct ReadLockScope
{
    ReadWriteLock* heldLock;

    void Enter(ReadWriteLock* lock)
    {
        heldLock = lock;
        BSReadWriteLock_LockForRead(heldLock);
    }

    void Leave()
    {
        if (heldLock)
            BSReadWriteLock_UnlockRead(heldLock);
    }
};

void** TESObjectREFR_GetLocRefTypeArray(Reference* reference)
{
    ReferenceData* data = reference->data;
    ReadLockScope scope;
    scope.Enter(&data->extras.lock);
    ExtraRecord* record = BaseExtraList_GetExtraData(&data->extras, 0x8b);
    scope.Leave();
    return record ? &record->value : 0;
}
}   // namespace f4m_140480d80

// @f4 0x140480dd0
// TESObjectREFR::CleanUpNewSpecialRef   tesobjectrefr_extradata.cpp:2009
namespace f4m_140480de0 {
struct DataHandler {
    uint8_t unk0000[0x100d];
    bool loading;
};
extern DataHandler* DAT_1458cf080;

struct ExtraEntry {
    uint64_t unk00;
    void* value;
};

struct ExtraList;
ExtraEntry* TESForm_GetFormComponent(ExtraList* list, uint32_t signature);

struct Cell;
bool ExtraDataList_HasLocationRefType(Cell* cell, uint32_t flags);
struct CellManager;
CellManager* ExtraDataList_GetLocation(Cell* cell);

struct TESObjectREFR;
void BGSLocation_AddNewSpecialRef(CellManager* manager, TESObjectREFR* ref, uint32_t flags);

struct TESObjectREFR {
    void TESObjectREFR_CleanUpNewSpecialRef();
    bool TESForm_IsCreated();

    uint8_t unk000[0x14];
    uint32_t formID;
    uint8_t flags;
    uint8_t unk019[0xc7];
    ExtraList* extra;
    uint8_t unk0e8[0x18];
    Cell* parentCell;
};

// Registers the reference with its cell's manager when it qualifies.
void TESObjectREFR::TESObjectREFR_CleanUpNewSpecialRef() {
    if (!formID || !(flags & 1) || !TESForm_IsCreated() || DAT_1458cf080->loading) {
        return;
    }
    if (extra) {
        ExtraEntry* entry = TESForm_GetFormComponent(extra, 0x524c4643);
        if (entry && entry->value) {
            goto add;
        }
    }
    if (!ExtraDataList_HasLocationRefType(parentCell, 0)) {
        return;
    }
add:
    CellManager* manager = ExtraDataList_GetLocation(parentCell);
    if (manager) {
        BGSLocation_AddNewSpecialRef(manager, this, 0);
    }
}
}   // namespace f4m_140480de0

// @f4 0x140480e70
// TESObjectREFR::CheckUsesExternalEmittance   tesobjectrefr_extradata.cpp:2107
namespace f4m_140480e80 {
// Private type for TESObjectREFR (not in shared headers yet, flagged Q5)
struct TESObjectREFR { // src: PDB 1.10.155
    void* vtable;              // +0x00
    char pad8[0xD8];           // +0x08 to +0xE0
    void* pObjectReference;    // +0xE0
    char padE8[0x18];          // +0xE8 to +0x100
    void* spExtraList;         // +0x100
};

// ExtraDataList::GetEmittanceSource  // src: PDB 1.10.155
extern "C" void* ExtraDataList_GetEmittanceSource(void* a1);

// FindEmittanceProperty  // src: PDB 1.10.155
extern "C" char FindEmittanceProperty_f(void* a1);

// TESObjectREFR::CheckUsesExternalEmittance  // src: PDB 1.10.155
char __fastcall TESObjectREFR_CheckUsesExternalEmittance(TESObjectREFR* self) {
    if (*(unsigned char*)((char*)self->pObjectReference + 0x1A) == 0x22) {
        void* emittanceSource = ExtraDataList_GetEmittanceSource(self->spExtraList);
        if (emittanceSource != nullptr) {
            return 1;
        }
    }
    
    void* p3D = ((void* (__fastcall*)(TESObjectREFR*))((void**)self->vtable)[0x460 / 8])(self);
    
    if (p3D != nullptr) {
        void* p3D_2 = ((void* (__fastcall*)(TESObjectREFR*))((void**)self->vtable)[0x460 / 8])(self);
        char emittanceProperty = FindEmittanceProperty_f(p3D_2);
        
        if (!emittanceProperty) {
            ExtraDataList_GetEmittanceSource(self->spExtraList);
        }
        
        return emittanceProperty;
    }
    
    return 0;
}
}   // namespace f4m_140480e80

// @f4 0x140480f00
// TESObjectREFR::GetEmittanceSource   tesobjectrefr_extradata.cpp:2126
namespace f4m_140480f10 {
struct Holder140480f10 {
    uint8_t unk000[0x100];
    void* object100;
};

void ExtraDataList_GetEmittanceSource(void* object);

// Forwards the object held at +0x100 to the shared helper.
void TESObjectREFR_GetEmittanceSource(Holder140480f10* holder)
{
    ExtraDataList_GetEmittanceSource(holder->object100);
}
}   // namespace f4m_140480f10

// @f4 0x140480f20
// TESObjectREFR::SetEmittanceSource   tesobjectrefr_extradata.cpp:2133
namespace f4m_140480f30 {
struct FUN_140480f30_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct FUN_140480f30_Extra;
void ExtraDataList_SetEmittanceSource(FUN_140480f30_Extra* extra);

// Reasoned: updates the extra data (0x100) unless the form is of another type than 0x22 / 0x3d.
struct FUN_140480f30_Ref
{
    void TESObjectREFR_SetEmittanceSource(const FUN_140480f30_Form* form);

    uint8_t              unk00[0x100];
    FUN_140480f30_Extra* extra; // 0x100
};

void FUN_140480f30_Ref::TESObjectREFR_SetEmittanceSource(const FUN_140480f30_Form* form)
{
    if (form)
    {
        int32_t type = form->formType;
        if (type != 0x22 && type != 0x3d)
            return;
    }
    ExtraDataList_SetEmittanceSource(extra);
}
}   // namespace f4m_140480f30

// @f4 0x140480f50
// TESObjectREFR::GetRandomTeleportMarker   tesobjectrefr_extradata.cpp:2534
namespace f4m_140480f60 {
// TESObjectREFR_GetRandomTeleportMarker: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480f60 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetRandomTeleportMarker();
};

struct Object_140480f60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140480f60* inner;  // 100

    void TESObjectREFR_GetRandomTeleportMarker();
};

void Object_140480f60::TESObjectREFR_GetRandomTeleportMarker()
{
    inner->ExtraDataList_GetRandomTeleportMarker();
}
}   // namespace f4m_140480f60

// @f4 0x140480f70
// TESObjectREFR::SetRandomTeleportMarker   tesobjectrefr_extradata.cpp:2541
namespace f4m_140480f80 {
// TESObjectREFR_SetRandomTeleportMarker: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140480f80 {
    uint64_t unk00;  // 00

    void ExtraDataList_SetRandomTeleportMarker();
};

struct Object_140480f80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140480f80* inner;  // 100

    void TESObjectREFR_SetRandomTeleportMarker();
};

void Object_140480f80::TESObjectREFR_SetRandomTeleportMarker()
{
    inner->ExtraDataList_SetRandomTeleportMarker();
}
}   // namespace f4m_140480f80

// @f4 0x140480f90
// TESObjectREFR::AreRefLinksCircular   tesobjectrefr_extradata.cpp:2615
namespace f4m_140480fa0 {
extern "C" void* ExtraDataList_GetLinkedRef(void* self, int a2, bool a3);

struct Cls_140480fa0 {
    uint8_t unk00[0x100];
    void* ptr100;
};

extern "C" bool TESObjectREFR_AreRefLinksCircular(Cls_140480fa0* self)
{
    void* node = ExtraDataList_GetLinkedRef(self->ptr100, 0, true);
    if (node != nullptr) {
        do {
            if (self == node) {
                return true;
            }
            node = ExtraDataList_GetLinkedRef(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x100), 0, true);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_140480fa0

// @f4 0x140480ff0
// TESObjectREFR::GetLinkedRef   tesobjectrefr_extradata.cpp:2548
namespace f4m_140481000 {
class BGSKeyword;
class ExtraDataList;

class TESObjectREFR;

TESObjectREFR* ExtraDataList_GetLinkedRef(ExtraDataList* list, BGSKeyword* keyword, bool unk);

// A placed object: its extra data list at 0x100.  src: modding community (F4SE TESObjectREFR)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    char unk00[0x100];
    ExtraDataList* extraDataList;
};

// The reference linked to this one under the keyword.  src: modding community (F4SE 0.6.23, GetLinkedRef_Native)
TESObjectREFR* TESObjectREFR::GetLinkedRef(BGSKeyword* keyword)
{
    return ExtraDataList_GetLinkedRef(extraDataList, keyword, true);
}
}   // namespace f4m_140481000

// @f4 0x140481010
// TESObjectREFR::SetLinkedRef   tesobjectrefr_extradata.cpp:2555
namespace f4m_140481020 {
class BGSDynamicPersistenceManager;
class BGSKeyword;
class ExtraDataList;
class ExtraLinkedRef;
class TESForm;
class TESObjectREFR;
class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR *, TESForm *);
    bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
class ExtraDataList {
public:
    bool HasExtra(unsigned char) const;
    TESObjectREFR * GetLinkedRef(BGSKeyword *, bool) const;
    void SetLinkedRefData(TESObjectREFR *, BGSKeyword *, bool);
};
class ExtraLinkedRef {
public:
    static bool IsTransientLinkedRefKeyword(BGSKeyword const *);
};
class TESObjectREFR {
public:
    bool GetPermanentlyPersistent() const;
    void SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword);
};

extern uint8_t * DAT_1458d0888;
extern int64_t pSplineEndpointMarker;

void ExtraDataList_AddLinkedRefChild(uint8_t *, uint8_t, uint8_t *);
void ExtraDataList_RemoveLinkedRefChild(uint8_t *, uint8_t, uint8_t *);

uint8_t * TESObjectREFR_GetHandle(uint8_t *, uint8_t *);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }
inline bool bit_14(uint32_t f) { return (f >> 14) & 1; }

// src: PC_PDB_2019 0x140481020
void TESObjectREFR::SetLinkedRef(TESObjectREFR * apRef, BGSKeyword * apKeyword)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apRef;
    uint8_t * a2 = (uint8_t *)apKeyword;
    bool v1;
    uint8_t *this_00;

    this_00 = ((uint8_t *)(((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->GetLinkedRef((BGSKeyword *)(a2), true)));
    if (this_00 != a1) {
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)self + 0x68))(self,0x100);
        ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->SetLinkedRefData((TESObjectREFR *)(a1), (BGSKeyword *)(a2), false);
        if ((bit_3(*(uint32_t *)(self + 0x10))) && ((!bit_14(*(uint32_t *)(self + 0x10)) || (*(int64_t *)(self + 0xe0) == pSplineEndpointMarker)))) {
            uint32_t home_8;
            uint32_t home_10;
            TESObjectREFR_GetHandle(self,(uint8_t *)&home_8);
            if ((this_00 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(this_00 + 0x10)) || (*(int64_t *)(this_00 + 0xe0) == pSplineEndpointMarker)))) {
                home_10 = home_8;
                ExtraDataList_RemoveLinkedRefChild(*(uint8_t **)(this_00 + 0x100),(uint8_t)(&home_10),0);
                v1 = ((TESObjectREFR *)(this_00))->GetPermanentlyPersistent();
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->DemoteReference((TESObjectREFR *)(this_00), (TESForm *)((uint8_t *)self), false);
                }
            }
            if ((a1 != (uint8_t *)0x0) && ((!bit_14(*(uint32_t *)(a1 + 0x10)) || (*(int64_t *)(a1 + 0xe0) == pSplineEndpointMarker)))) {
                home_10 = home_8;
                ExtraDataList_AddLinkedRefChild(*(uint8_t **)(a1 + 0x100),(uint8_t)(&home_10),a2);
                v1 = ((TESObjectREFR *)(a1))->GetPermanentlyPersistent();
                if (!v1) {
                    v1 = ExtraLinkedRef::IsTransientLinkedRefKeyword((BGSKeyword const *)(a2));
                    if (!v1) {
                        ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->PromoteReference((TESObjectREFR *)(a1), (TESForm *)((uint8_t *)self));
                        v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
                        if (!v1) {
                            ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->PromoteReference((TESObjectREFR *)(self), (TESForm *)((uint8_t *)self));
                        }
                    }
                }
            }
            v1 = ((TESObjectREFR *)(self))->GetPermanentlyPersistent();
            if (!v1) {
                v1 = ((ExtraDataList *)(*(uint8_t **)(self + 0x100)))->HasExtra('P');
                if (!v1) {
                    ((BGSDynamicPersistenceManager *)(DAT_1458d0888))->DemoteReference((TESObjectREFR *)(self), (TESForm *)((uint8_t *)self), false);
                }
            }
        }
    }
    return;
}
}   // namespace f4m_140481020

// @f4 0x1404811d0
// TESObjectREFR::GetAcousticParent   tesobjectrefr_extradata.cpp:2047
namespace f4m_1404811e0 {
extern "C" {
    void ExtraDataList_GetAcousticParent(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* TESObjectREFR_GetAcousticParent(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    ExtraDataList_GetAcousticParent(arg1, arg2);
    return arg2;
}
}   // namespace f4m_1404811e0

// @f4 0x140481200
// TESObjectREFR::SetAcousticParent   tesobjectrefr_extradata.cpp:2054
namespace f4m_140481210 {
struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    uint8_t pad0[0xe0];
    Object2* me0;
};

struct Object5
{
    int m0;
    Object5() {}
    Object5(const Object5& o) : m0(o.m0) {}
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    Object2* me0;
    uint8_t pade8[0x18];
    void* m100;

    void TESObjectREFR_SetAcousticParent(Object5 aParentSpace);
};

extern int BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void ExtraDataList_SetAcousticParent(void*, Object5);

void TESObjectREFR::TESObjectREFR_SetAcousticParent(Object5 aParentSpace)
{
    if (me0 != 0 && me0->m1a == 0x12)
    {
        Object3* tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(&aParentSpace, &tmp);
        Object3* spref = tmp;
        Object6* value5 = (Object6*)spref;
        if (spref != 0 && spref->me0 != 0 && spref->me0->m1a == 0x13)
        {
            ExtraDataList_SetAcousticParent(m100, aParentSpace);
        }
        else
        {
            Object5 empty;
            empty.m0 = BSUntypedPointerHandle_hNull;
            ExtraDataList_SetAcousticParent(m100, empty);
        }
        if (value5 != 0)
        {
            Object7* sub = (Object7*)&value5->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace f4m_140481210

// @f4 0x140481810
// TESObjectREFR::IsActivatingChildren   tesobjectrefr_extradata.cpp:2637
namespace f4m_140481820 {
extern "C" float ExtraDataList_GetActivateChildrenTimer(void* param_rcx);

extern "C" bool TESObjectREFR_IsActivatingChildren(void* param_rcx)
{
    struct Object_140481820 {
        uint8_t unk00[0x100];
        void* member;
    };

    Object_140481820* self = (Object_140481820*)param_rcx;
    float val = ExtraDataList_GetActivateChildrenTimer(self->member);

    return (val > 0.0f);
}
}   // namespace f4m_140481820

// @f4 0x1404819a0
// TESObjectREFR::UpdateChildActivates   tesobjectrefr_extradata.cpp:2683
namespace f4m_1404819b0 {
extern float DAT_145b5b6d0;

struct Object_1404819b0
{
    uint32_t unk00;                                  
    float timer;                                     
};

struct Object2_1404819b0
{
    BSSimpleList<Object_1404819b0*>* ExtraDataList_GetActivateRefChildren();
    float ExtraDataList_GetActivateChildrenTimer();
    void ExtraDataList_SetActivateChildrenTimer(float timer);
};

struct CountedObject_1404819b0
{
    virtual void unk00() {}
    virtual void unk08() {}

    long refCount;                                   

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            unk08();
    }
};

struct Object3_1404819b0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70(uint32_t flags) = 0;

    uint8_t pad08[0x18];                             
    CountedObject_1404819b0 counted;                 
    uint8_t pad30[0xd0];                             
    Object2_1404819b0* extraData;              

    bool TESObjectREFR_ActivateRef(Object3_1404819b0* target, void* bound, int count,
                       bool flag1, bool flag2, bool flag3);
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(Object_1404819b0* handle, Object3_1404819b0*& child);

bool TESObjectREFR_UpdateChildActivates(Object3_1404819b0* self)
{
    bool changed = false;
    float delta = DAT_145b5b6d0;
    BSSimpleList<Object_1404819b0*>* children = self->extraData->ExtraDataList_GetActivateRefChildren();
    float timer = self->extraData->ExtraDataList_GetActivateChildrenTimer();
    float upper = timer + delta;

    BSSimpleList<Object_1404819b0*>* node = children;
    while (node != nullptr && (node->m_pkNext != nullptr || node->m_item != nullptr))
    {
        Object_1404819b0* data = node->m_item;
        float childTime = data->timer;
        if (childTime > timer)
        {
            if (!(childTime > upper))
            {
                Object3_1404819b0* fetched = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_2(data, fetched);
                Object3_1404819b0* child = fetched;
                if (child != nullptr)
                {
                    child->TESObjectREFR_ActivateRef(self, nullptr, 1, false, false, false);
                    child->counted.DecRef();
                }
            }
            else
            {
                changed = true;
            }
        }
        node = node->m_pkNext;
    }

    if (!changed)
    {
        self->unk70(0x4000000);
        upper = 0.0f;
    }
    self->extraData->ExtraDataList_SetActivateChildrenTimer(upper);
    return changed;
}
}   // namespace f4m_1404819b0

// @f4 0x140481b00
// TESObjectREFR::GetEnableStateParent   tesobjectrefr_extradata.cpp:3192
namespace f4m_140481b10 {
extern "C" {
    void ExtraDataList_GetEnableStateParent(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[32];
};

void* TESObjectREFR_GetEnableStateParent(TargetObject* self, void* param2) {
    TargetObject* obj = self;
    TargetObject* arg1 = (TargetObject*)obj->unk00[32];
    void* arg2 = param2;

    ExtraDataList_GetEnableStateParent(arg1, arg2);
    return arg2;
}
}   // namespace f4m_140481b10

// @f4 0x140481c30
// TESObjectREFR::GetEnableStateInverse   tesobjectrefr_extradata.cpp:3213
namespace f4m_140481c40 {
// TESObjectREFR_GetEnableStateInverse: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140481c40 {
    uint64_t unk00;  // 00

    void ExtraDataList_IsEnableStateInverse();
};

struct Object_140481c40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140481c40* inner;  // 100

    void TESObjectREFR_GetEnableStateInverse();
};

void Object_140481c40::TESObjectREFR_GetEnableStateInverse()
{
    inner->ExtraDataList_IsEnableStateInverse();
}
}   // namespace f4m_140481c40

// @f4 0x140481c50
// TESObjectREFR::SetEnableStateInverse   tesobjectrefr_extradata.cpp:3220
namespace f4m_140481c60 {
// TESObjectREFR_SetEnableStateInverse: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140481c60 {
    uint64_t unk00;  // 00

    void ExtraDataList_SetEnableStateInverse();
};

struct Object_140481c60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140481c60* inner;  // 100

    void TESObjectREFR_SetEnableStateInverse();
};

void Object_140481c60::TESObjectREFR_SetEnableStateInverse()
{
    inner->ExtraDataList_SetEnableStateInverse();
}
}   // namespace f4m_140481c60

// @f4 0x140482060
// TESObjectREFR::GetEnableStateChildList   tesobjectrefr_extradata.cpp:3430
namespace f4m_140482070 {
// TESObjectREFR_GetEnableStateChildList: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct Inner_140482070 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetEnableStateChildren();
};

struct Object_140482070 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    Inner_140482070* inner;  // 100

    void TESObjectREFR_GetEnableStateChildList();
};

void Object_140482070::TESObjectREFR_GetEnableStateChildList()
{
    inner->ExtraDataList_GetEnableStateChildren();
}
}   // namespace f4m_140482070

// @f4 0x1404827a0
// TESObjectREFR::AttachAllChildRef3D   tesobjectrefr_extradata.cpp:3090
namespace f4m_1404827b0 {
struct TESObjectREFR;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object4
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

struct Object5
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    uint8_t pad8[0xe8];
    Object6* mf0;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned short m20;
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned short m20;
};

struct Object8
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern uint32_t DAT_1436d9b50;
extern unsigned char DAT_1436d9990;
extern unsigned char FixedStrings_strRefAttachNode[];
void* BSPointerHandleManagerInterface_GetSmartPointer(BSSimpleList<uint32_t>*, void*);
BSSimpleList<uint32_t>* ExtraDataList_GetAttachRefChildren(void*);
void* ConfigureFadeNodeRange(void*, float, int);
void* TESObjectREFR_UnregisterFromPrecomputedVisibility(void*);
unsigned char TESObjectREFR_IsMarker(void*);
void* AttachRef3DToParent3D(void*, void*, void*, void*);
void* CreateAttachRefController(void*, void*, void*);
void* NiAVObject_Update(void*, void*);
Object3* BSUtilities_GetObjectByName(void*, void*, unsigned char, bool);

struct TESObjectREFR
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    void TESObjectREFR_AttachAllChildRef3D();
    uint8_t pad8[0xe8];
    Object7* pLoadedData;
    uint8_t padf8[0x8];
    void* m100;
};

void TESObjectREFR::TESObjectREFR_AttachAllChildRef3D()
{
    BSSimpleList<uint32_t>* result = ExtraDataList_GetAttachRefChildren(this->m100);
    if (result && (result->m_pkNext || result->m_item))
    {
        Object3* result3 = BSUtilities_GetObjectByName(this->vf140(), FixedStrings_strRefAttachNode, 1, true);
        if (result3)
        {
            void* ud = result3->vf4();
            if (ud)
            {
                do
                {
                    Object4* spchild = 0;
                    BSPointerHandleManagerInterface_GetSmartPointer(result, &spchild);
                    Object8* value16 = (Object8*)spchild;
                    if (spchild != 0)
                    {
                        Object5* value7 = (Object5*)spchild;
                        void* result6 = spchild->vf140();
                        if (result6 != 0)
                        {
                            if (DAT_1436d9990 != 0)
                            {
                                CreateAttachRefController(this, ud, value7);
                            }
                            else
                            {
                                void* result8 = value7->vf140();
                                AttachRef3DToParent3D(this, ud, value7, result8);
                                if (value7->mf0 != 0)
                                {
                                    value7->mf0->m20 |= 0x2000;
                                }
                                TESObjectREFR_UnregisterFromPrecomputedVisibility(value7);
                                unsigned char result11 = TESObjectREFR_IsMarker(value7);
                                if (result11 != 0 && this->pLoadedData != 0)
                                {
                                    this->pLoadedData->m20 |= 0x100;
                                }
                            }
                        }
                        value16 = (Object8*)value7;
                    }
                    BSSimpleList<uint32_t>* value21 = result->m_pkNext;
                    if (value16 != 0)
                    {
                        Object9* sub = (Object9*)&value16->m20;
                        long result12 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                        if (((result12 - 1) & 0x3ff) == 0)
                        {
                            sub->vf1();
                        }
                    }
                    result = value21;
                } while (result != 0);
                void* result14 = this->vf140();
                StackObj20 tmp2;
                tmp2.m8 = 0;
                tmp2.m0 = 0.0f;
                tmp2.m10 = 0;
                tmp2.m18 = 0;
                NiAVObject_Update(result14, &tmp2);
                ConfigureFadeNodeRange(result14, (float)((__int64)(DAT_1436d9b50)), 0);
            }
        }
    }
}
}   // namespace f4m_1404827b0

// @f4 0x140482980
// TESObjectREFR::DetachAllChildRef3D   tesobjectrefr_extradata.cpp:3138
namespace f4m_140482990 {
// addr: 0x140482990
// src: RTTI (BSHandleRefObject); Gamebryo (NiPointer<T>); reasoned

struct BSHandleRefObject_140482990
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140482990
{
    char pad00[0x20];
    BSHandleRefObject_140482990 handleRefObject;
    char pad30[0xd0];
    void* extraList;
};

template <class T>
struct NiPointer_140482990
{
    T* m_pObject;

    ~NiPointer_140482990() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject_140482990* o = &m_pObject->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

BSSimpleList<uint32_t>* ExtraDataList_GetAttachRefChildren(void* extraList) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_140482990** out) throw();
void TESObjectREFR_DetachFromParentRef3D(TESObjectREFR_140482990* refr) throw();

void TESObjectREFR_DetachAllChildRef3D(TESObjectREFR_140482990* self)
{
    BSSimpleList<uint32_t>* node = ExtraDataList_GetAttachRefChildren(self->extraList);
    if (node && (node->m_pkNext || node->m_item))
    {
        do
        {
            TESObjectREFR_140482990* raw = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&node->m_item, &raw);
            NiPointer_140482990<TESObjectREFR_140482990> refr;
            refr.m_pObject = raw;
            if (refr.m_pObject)
                TESObjectREFR_DetachFromParentRef3D(refr.m_pObject);
            node = node->m_pkNext;
        } while (node);
    }
}
}   // namespace f4m_140482990

// @f4 0x140482a20
// TESObjectREFR::StoreRefAttachNodeInitialPosition   tesobjectrefr_extradata.cpp:2976
namespace f4m_140482a30 {
// src: Gamebryo (NiMatrix3: three 16-byte rows)
class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMatrix)
    {
        for (int i = 0; i < 3; ++i)
        {
            const float f3 = arMatrix.m_pEntry[i][3];
            const float f2 = arMatrix.m_pEntry[i][2];
            const float f1 = arMatrix.m_pEntry[i][1];
            const float f0 = arMatrix.m_pEntry[i][0];
            m_pEntry[i][0] = f0;
            m_pEntry[i][1] = f1;
            m_pEntry[i][2] = f2;
            m_pEntry[i][3] = f3;
        }
        return *this;
    }
    float m_pEntry[3][4];
};

// src: Gamebryo (NiTransform: rotation, translation, scale)
class __declspec(align(16)) NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }
    // Copies the transform as four 16-byte rows; the scale default is written first and then overwritten
    // by the last row (translation and scale).
    NiTransform(const NiTransform& arTransform)
    {
        const float* pSource = &arTransform.m_Rotate.m_pEntry[0][0];
        float* pDest = &m_Rotate.m_pEntry[0][0];
        _mm_store_ps(pDest, _mm_load_ps(pSource));
        _mm_store_ps(pDest + 4, _mm_load_ps(pSource + 4));
        _mm_store_ps(pDest + 8, _mm_load_ps(pSource + 8));
        m_fScale = 1.0f;
        _mm_store_ps(pDest + 12, _mm_load_ps(pSource + 12));
    }

    NiTransform operator*(const NiTransform& arTransform) const;

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class BSFixedString;

// src: PC_PDB_2019 (NiAVObject: its parent at 0x28, local transform at 0x30)
class NiNode;
class NiAVObject
{
public:
    char cData00[0x28];
    NiNode* m_pkParent;          // 0x28
    NiTransform m_kLocal;        // 0x30
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 (BSUtilities)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDontAttach);
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetAttachNodeInitialTransform(const NiTransform& arTransform);
};

extern const BSFixedString FixedStrings_strRefAttachNode;   // the name of the attach node

// src: PC_PDB_2019 (TESObjectREFR; virtual slots from the class vtable)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void SetBiped3DLoading(unsigned int auiCount);   // slot 119 (+0x3b8) (name assumed)
    virtual void OnBipedLoaded();   // slot 120 (+0x3c0) (name assumed)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460) (name assumed)

    void StoreRefAttachNodeInitialPosition();

    char cData08[0x18 - 0x8];
    unsigned short sInGameFormFlags;   // 0x18
    char cData1A[0x100 - 0x1a];
    ExtraDataList* pExtraList;         // 0x100
};

// Saves the attach node's transform relative to the root of the reference's 3D in its extra data.
// src: PC_PDB_2019 0x140482a30
void TESObjectREFR::StoreRefAttachNodeInitialPosition()
{
    if (static_cast<unsigned char>(sInGameFormFlags >> 2) & 1)
    {
        NiAVObject* pAttachNode = BSUtilities::GetObjectByName(Get3D(), FixedStrings_strRefAttachNode, true, true);
        if (pAttachNode)
        {
            NiTransform kTransform(pAttachNode->m_kLocal);
            for (NiNode* pParent = pAttachNode->m_pkParent; pParent; pParent = pParent->m_pkParent)
                kTransform = pParent->m_kLocal * kTransform;
            pExtraList->SetAttachNodeInitialTransform(kTransform);
        }
    }
}
}   // namespace f4m_140482a30

// @f4 0x140482d60
// TESObjectREFR::SetDroppedItemData   tesobjectrefr_extradata.cpp:3439
namespace f4m_140482d70 {
uint64_t TESObjectREFR_GetRefPersists(uint64_t);
uint64_t TESObjectREFR_GetQuestObject(uint64_t);
uint64_t ExtraDataList_AddDroppedItem(uint64_t, uint64_t);
uint64_t TESObjectREFR_GetHandle(uint64_t, uint64_t);
uint64_t ExtraDataList_SetItemDropper(uint64_t, uint64_t);
class DispatchInterface140482d70_7f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t TESObjectREFR_pPlayerRefr;

void TESObjectREFR_SetDroppedItemData(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    if (!(arg2 == 0)) {
        if (!(arg1 == 0)) {
            const uint64_t value301 = TESObjectREFR_pPlayerRefr;
            if (!(arg1 == value301)) {
                const uint64_t callResult421 = TESObjectREFR_GetRefPersists(arg2);
                if (!(static_cast<uint8_t>(callResult421) != 0)) {
                    const uint64_t callResult541 = TESObjectREFR_GetQuestObject(arg2);
                    if (!(static_cast<uint8_t>(callResult541) != 0)) {
                        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x100);
                        ExtraDataList_AddDroppedItem(value631, arg2);
                        TESObjectREFR_GetHandle(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
                        const uint32_t value911 = outputValue1;
                        const uint64_t value951 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
                        outputValue2 = value911;
                        ExtraDataList_SetItemDropper(value951, reinterpret_cast<uintptr_t>(&outputValue2));
                        const uint64_t value1161 = *reinterpret_cast<const uint64_t*>(arg2);
                        reinterpret_cast<DispatchInterface140482d70_7f*>(arg2)->Invoke(0x80000000u);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140482d70

// @f4 0x140482e00
// TESObjectREFR::GetPackageStartLocationWorld   tesobjectrefr_extradata.cpp:3466
namespace f4m_140482e10 {
extern void **ExtraDataList_GetPackageStartLocation(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *GetTypedExtraForm74(const void *object) {
  void *extraData = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x100);
  void **holder = ExtraDataList_GetPackageStartLocation(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 74)
      return form;
  }
  return 0;
}
}   // namespace f4m_140482e10

// @f4 0x140482e30
// TESObjectREFR::GetPackageStartLocationInteriorCell   tesobjectrefr_extradata.cpp:3479
namespace f4m_140482e40 {
extern void **ExtraDataList_GetPackageStartLocation(void *extraData);
// src: reasoned — resolves an extra-data form only when its type matches.
void *GetTypedExtraForm63(const void *object) {
  void *extraData = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x100);
  void **holder = ExtraDataList_GetPackageStartLocation(extraData);
  if (holder && *holder) {
    void *form = *holder;
    if (*(static_cast<const uint8_t *>(form) + 0x1A) == 63)
      return form;
  }
  return 0;
}
}   // namespace f4m_140482e40

// @f4 0x140482e60
// TESObjectREFR::GetPackageStartLocationCoord   tesobjectrefr_extradata.cpp:3492
namespace f4m_140482e70 {
extern "C" void* ExtraDataList_GetPackageStartLocation(void* self);

struct FUN_140482e70_Struct {
    uint8_t unk00[0xd0];
    uint64_t unkD0;
    uint8_t unkD8[0x28];
    void* unk100;
};

extern "C" void* TESObjectREFR_GetPackageStartLocationCoord(FUN_140482e70_Struct* self)
{
    void* result = ExtraDataList_GetPackageStartLocation(self->unk100);
    if (result != nullptr) {
        return reinterpret_cast<uint8_t*>(result) + 8;
    }
    return &self->unkD0;
}
}   // namespace f4m_140482e70

// @f4 0x140482ea0
// TESObjectREFR::SetPackageStartLocation   tesobjectrefr_extradata.cpp:3506
namespace f4m_140482eb0 {
struct Self
{
    void**   m_pVt;
    uint8_t  m_auGap08[0xf8];
    void*    m_pField100;
};

typedef void (*VFunc)(Self* self, int arg);

extern "C" void ExtraDataList_SetPackageStartLocation(void* p, void* a2, void* a3, void* a4, float a5);

void TESObjectREFR_SetPackageStartLocation(Self* self, void* a2, void* a3, void* a4, float a5)
{
    ExtraDataList_SetPackageStartLocation(self->m_pField100, a2, a3, a4, a5);
    ((VFunc)self->m_pVt[13])(self, 0x800);
}
}   // namespace f4m_140482eb0

// @f4 0x140482f30
// <lambda_81e17b85b79bbe9e72f9ceec68300b6c>::operator()   aiprocess.h:1380
namespace f4m_140482f40 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_81e17b85_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140482f40

// @f4 0x140482f60
// <lambda_6698efe1e1a137857174f9b606efaed4>::operator()   aiprocess.h:1395
namespace f4m_140482f70 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6698efe1_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140482f70

// @f4 0x140483090
// `anonymous namespace'::CheckFurnitureInteractingStateFunctor::operator()   tesobjectrefr_extradata.cpp:495
namespace f4m_1404830a0 {
// addr: 0x1404830a0

// A reference-counted header: vtable at +0x00, count at +0x08.
// src: reasoned name
class RefCounted_1404830a0
{
public:
    virtual void Slot0() throw();        // 0x00
    virtual void DeleteThis() throw();   // 0x08

    uint32_t m_uiRefCount;       // 0x08
};

// The object the lookup returns: reference header at +0x20, flags at +0x134,
// another pointer at +0x300.  src: reasoned name
struct LookupObject_1404830a0
{
    uint8_t pad000[0x20];
    RefCounted_1404830a0 m_kRef;      // +0x20
    uint8_t pad030[0x104];
    uint32_t field134;      // +0x134
    uint8_t pad138[0x1c8];
    void* field300;         // +0x300
};

// The holder whose byte at +0x08 accumulates the result.  src: reasoned name
struct Holder_1404830a0
{
    void* field00;          // +0x00
    bool  field08;          // +0x08
};

// src: reasoned name
extern "C" void* TESObjectREFR_GetMarkerUser(void* handle, uint32_t* outId, uint32_t a3, bool a4) throw();
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_3(void* handle, void** outObject) throw();
extern "C" bool AIProcess_IsInstantInteractionInProgress(void* object) throw();

struct Ptr1404830a0
{
    LookupObject_1404830a0* p;
    ~Ptr1404830a0() throw()
    {
        if (p)
        {
            RefCounted_1404830a0* ref = &p->m_kRef;
            if (((_InterlockedExchangeAdd((long*)&ref->m_uiRefCount, -1) - 1) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
};

// src: reasoned name
int32_t CheckFurnitureInteractingStateFunctor_op_call(Holder_1404830a0* self, uint32_t a2) throw()
{
    uint32_t id;
    void* handle = TESObjectREFR_GetMarkerUser(self->field00, &id, a2, true);
    void* found = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, &found);
    Ptr1404830a0 ptr;
    ptr.p = (LookupObject_1404830a0*)found;
    if (ptr.p)
    {
        LookupObject_1404830a0* object = ptr.p;
        bool matched = object->field300 != NULL
                    && !AIProcess_IsInstantInteractionInProgress(object->field300)
                    && (object->field134 & 0xc0000) == 0x80000;
        self->field08 &= matched;
        return 1;
    }
    self->field08 = false;
    return 0;
}
}   // namespace f4m_1404830a0

// @f4 0x140483280
// <lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a>::operator()   tesobjectrefr_extradata.cpp:635
namespace f4m_140483290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0xb8];
    Object3* mb8;
};

struct Object3
{
    uint8_t pad0[0x44];
    uint8_t m44;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern void* TaskQueueInterface_pInstance;
void BSPointerHandleManagerInterface_GetSmartPointer_4(void*, void*);
void TESObjectREFR_GetMarkerUser(void*, void*, int, unsigned char);
void TaskQueueInterface_QueueStopInteractingQuick(void*, void*, unsigned char, int);

int lambda_d6da41d1_op_call(Object* apArg1, int apArg2)
{
    int huser;
    Object2* spuser;
    int tmp;
    TESObjectREFR_GetMarkerUser(apArg1->m0, &huser, apArg2, 1);
    spuser = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_4(&huser, &spuser);
    if (spuser != 0)
    {
        Object4* value6 = (Object4*)spuser;
        if (spuser->mb8 != 0)
        {
            uint8_t value5 = spuser->mb8->m44;
            if (((uint8_t)(value5 - 4) & 0xfb) == 0)
            {
                tmp = huser;
                TaskQueueInterface_QueueStopInteractingQuick(TaskQueueInterface_pInstance, &tmp, 1, 0);
            }
        }
        Object5* sub = (Object5*)&value6->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140483290

// @f4 0x140483330
// <lambda_22e5717ae323e4562b8d33e92ee5c8ae>::operator()   tesobjectrefr_extradata.cpp:1143
namespace f4m_140483340 {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	Type2_0* p0;
};

struct Object
{
	unsigned __int64 u0;
};

struct Member8_Type2_0
{
	char data[0x8];
};

struct Type2_0
{
	char pad00[0x8];
	Member8_Type2_0 k8;
	unsigned int u10;
};

void BGSAnimSoundStateManager_StartSavedSound(unsigned __int64, unsigned __int64, void*, unsigned int);

unsigned int lambda_22e5717a_op_call(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	BGSAnimSoundStateManager_StartSavedSound(apThis->u0, auiArg1, &apArg2->p0->k8, apArg2->p0->u10);
	return 1;
}
}   // namespace f4m_140483340

// @f4 0x140483360
// `anonymous namespace'::SetupWeaponSounds   tesobjectrefr_extradata.cpp:1156
namespace f4m_140483370 {
void* operator new(size_t) throw();
void operator delete(void*) throw();

class BGSKeyword;
class BGSSoundKeywordMapping;
class TBO_InstanceData;
class TESObjectCELL;

template <class T> class BSScrapArray;

class ExtraRefWeaponSounds : public BSExtraData {
public:
    ExtraRefWeaponSounds(const BGSSoundKeywordMapping& mapping) throw();
    const BGSSoundKeywordMapping* soundKeywords;
    char pad20[0x10];
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    BSExtraData* GetExtraData(unsigned char type) const throw();
    bool RemoveExtra(unsigned char type) throw();
    TBO_InstanceData* GetInstanceData() const throw();
};

template <class T, class RefCount = void>
class BSTSmartPointer {
public:
    T* ptr;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    unsigned char formType;
};

class TESBoundObject : public TESForm {
};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData;
    void CollectSoundKeywords(BSScrapArray<const BGSKeyword*>& keywords, const InstanceData* instance) const throw();
};

class TESObjectREFR {
public:
    char pad00[0xb8];
    TESObjectCELL* pParentCell;
    char padC0[0x20];
    TESBoundObject* objectReference;
    char padE8[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* allocator;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern "C" void BSTArrayBase_dtor(BSTArrayBase*) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSTArray() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BGSAudio {
bool KeywordListToSoundData(const BSScrapArray<const BGSKeyword*>& keywords, const BGSSoundKeywordMapping*& outMapping) throw();
}

namespace {

// src: PC_PDB_2019 0x140483370
ExtraRefWeaponSounds* SetupWeaponSounds(TESObjectREFR& arRef) {
    TESBoundObject* obj = arRef.objectReference;
    ExtraRefWeaponSounds* result = 0;
    const BGSSoundKeywordMapping* soundKeywords = 0;
    if (obj != 0 && obj->formType == 0x2b) {
        TBO_InstanceData* instanceData = arRef.spExtraList.ptr->GetInstanceData();
        BSScrapArray<const BGSKeyword*> pmapping;
        static_cast<TESObjectWEAP*>(obj)->CollectSoundKeywords(pmapping, reinterpret_cast<const TESObjectWEAP::InstanceData*>(instanceData));
        if (BGSAudio::KeywordListToSoundData(pmapping, soundKeywords)) {
            BSExtraData* extra = arRef.spExtraList.ptr->GetExtraData(0xd2);
            if (extra == 0) {
                result = new ExtraRefWeaponSounds(*soundKeywords);
                arRef.spExtraList.ptr->AddExtra(result);
            } else {
                result = static_cast<ExtraRefWeaponSounds*>(extra);
                result->soundKeywords = soundKeywords;
            }
        } else {
            arRef.spExtraList.ptr->RemoveExtra(0xd2);
        }
    }
    return result;
}

}
}   // namespace f4m_140483370

// @f4 0x140483490
// FindEmittanceProperty   tesobjectrefr_extradata.cpp:2070
namespace f4m_1404834a0 {
class NiNode;
class BSGeometry;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                    // 0x08
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16

    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T& operator[](unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiAVObject : public NiObject
{
public:
    char pad_008[0x118];
};

class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class NiProperty
{
public:
    char pad_000[0x30];
};

class BSShaderProperty : public NiProperty
{
public:
    unsigned __int64 m_uiFlags;    // 0x30
};

class BSGeometry : public NiAVObject
{
public:
    char pad_120[0x10];
    NiPointer<NiProperty> spEffectState;     // 0x130
    NiPointer<BSShaderProperty> spShaderProperty;   // 0x138
};

// src: PC_PDB_2019 0x1404834a0
bool FindEmittanceProperty(NiAVObject* apObj)
{
    bool bResult = false;
    if (apObj)
    {
        BSGeometry* pGeometry = apObj->IsGeometry();
        if (pGeometry)
        {
            BSShaderProperty* pShader = pGeometry->spShaderProperty.m_pObject;
            if (pShader && (pShader->m_uiFlags & 0x20000000) > 0)
                bResult = true;
        }
        else if (NiNode* pNode = apObj->IsNode())
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                if (FindEmittanceProperty(pNode->m_kChildren[i]))
                {
                    bResult = true;
                    break;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1404834a0

// @f4 0x140483560
// TESObjectREFR_ExtraDataNS::AttachToParentPhysics   tesobjectrefr_extradata.cpp:2729
namespace f4m_140483570 {
class NiAVObject;

enum COL_LAYER
{
    L_UNIDENTIFIED = 0
};

class CFilter
{
public:
    uint32_t GetSystemGroup() const { return filter >> 16; }

private:
    uint32_t filter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, uint32_t group);
}

struct MotionTypeFunctor
{
};

void BSVisit_TraverseScenegraphNPCollision(NiAVObject* object, const MotionTypeFunctor& functor);

namespace TESObjectREFR_ExtraDataNS
{
void AttachToParentPhysics(NiAVObject* parent, NiAVObject* child);
}

// src: PC_PDB_2019 0x140483570
void TESObjectREFR_ExtraDataNS::AttachToParentPhysics(NiAVObject* parent, NiAVObject* child)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(child)) {
        BSVisit_TraverseScenegraphNPCollision(child, MotionTypeFunctor());
        bhkNPCollisionObject* parentCollision = bhkUtilFunctions::FindFirstCollisionObject(parent);
        if (parentCollision) {
            bhkUtilFunctions::SetLayerAndGroup(child, L_UNIDENTIFIED, parentCollision->GetCollisionFilterInfo().GetSystemGroup());
        }
    }
}
}   // namespace f4m_140483570

// @f4 0x1404835d0
// <lambda_bd2b512d42489cf17f27a0c500b22ea0>::operator()   tesobjectrefr_extradata.cpp:2735
namespace f4m_1404835e0 {
void bhkNPCollisionObject_SetMotionType(void*, uint32_t);
uint8_t bhkNPCollisionObject_IsBodyConstrainedChild(void*);

int lambda_bd2b512d_op_call(void*, void* object)
{
    if (bhkNPCollisionObject_IsBodyConstrainedChild(object) == 0) {
        bhkNPCollisionObject_SetMotionType(object, 2);
    }
    return 0;
}
}   // namespace f4m_1404835e0

// @f4 0x140483600
// <lambda_bd2b512d42489cf17f27a0c500b22ea0>::<helper_func_cdecl>   tesobjectrefr_extradata.cpp:2739
namespace f4m_140483610 {
void bhkNPCollisionObject_SetMotionType(void*, uint32_t);
uint8_t bhkNPCollisionObject_IsBodyConstrainedChild(void*);

int lambda_bd2b512d(void* object)
{
    if (bhkNPCollisionObject_IsBodyConstrainedChild(object) == 0) {
        bhkNPCollisionObject_SetMotionType(object, 2);
    }
    return 0;
}
}   // namespace f4m_140483610

// @f4 0x140484350
// <lambda_4361ad206f1029420678feb7826305c6>::operator()   tesobjectrefr_extradata.cpp:2925
namespace f4m_140484360 {
uint64_t bhkNPCollisionObject_IsBodyStaticOrKeyframed(uint64_t);

uint32_t lambda_4361ad20_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsBodyStaticOrKeyframed(arg2);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint16_t*>(arg2 + 0x18) | 8);
    return 0;
}
}   // namespace f4m_140484360

// @f4 0x140484380
// <lambda_4361ad206f1029420678feb7826305c6>::<helper_func_cdecl>   tesobjectrefr_extradata.cpp:2929
namespace f4m_140484390 {
uint64_t bhkNPCollisionObject_IsBodyStaticOrKeyframed();

uint32_t lambda_4361ad20(uint64_t arg1)
{
    const uint64_t callResult1 = bhkNPCollisionObject_IsBodyStaticOrKeyframed();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return 0;
    }
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x18) | 8);
    return 0;
}
}   // namespace f4m_140484390

// @f4 0x1404843c0
// `anonymous namespace'::RemoveAttachedRefController   tesobjectrefr_extradata.cpp:2938
namespace f4m_1404843d0 {
class NiRTTI;
class NiTimeController;
class NiExtraData;
class BSFadeNode;

class NiObject {
public:
    virtual ~NiObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual BSFadeNode* IsFadeNode() throw();

    char pad08[0x08];
};

class NiObjectNET : public NiObject {
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const throw();
    void RemoveController(NiTimeController* apController) throw();
    NiExtraData* GetExtraData(const BSFixedString& arName) const throw();

    char pad10[0x20];
};

class __declspec(align(16)) NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& src) { Set(src.x, src.y, src.z, src.w); return *this; }
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    float x, y, z, w;
};

class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    char padB0[0x108 - 0xb0];
    uint64_t flags : 32;
};

struct LOADED_REF_DATA {
    char pad[0x20];
    uint16_t flags;
};

class NiExtraData {
public:
    char pad[0x18];
    uint32_t flags;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D() throw();

    void CheckAnimsNeedTransformUpdates(BSFadeNode& arNode) const throw();

    char pad08[0xf0 - 8];
    LOADED_REF_DATA* pLoadedData;
};

extern NiRTTI BSAttachRefController_ms_RTTI;
extern BSFixedString BSXFlags_TagS;

namespace {

// src: PC_PDB_2019 0x1404843d0
void RemoveAttachedRefController(TESObjectREFR& arRef) throw()
{
    NiAVObject* node = arRef.Get3D();
    if (!node)
        return;
    NiTimeController* controller = node->GetController(&BSAttachRefController_ms_RTTI);
    if (!controller)
        return;
    node->RemoveController(controller);
    node->m_kLocal = node->m_kWorld;
    if (arRef.pLoadedData)
        arRef.pLoadedData->flags &= 0xdfff;
    NiExtraData* extra = node->GetExtraData(BSXFlags_TagS);
    if (extra)
        extra->flags &= 0xfffffeff;
    if ((uint8_t)(node->flags >> 14) & 1) {
        BSFadeNode* fade = node->IsFadeNode();
        if (fade)
            arRef.CheckAnimsNeedTransformUpdates(*fade);
    }
}

}
}   // namespace f4m_1404843d0

// @f4 0x140484540
// <lambda_62b214dc878a95f2481abeff134ed39c>::operator()   tesobjectrefr_extradata.cpp:4038
namespace f4m_140484550 {
typedef uint64_t (*MemberCallback140484550_16)(uint64_t);
uint64_t TESObjectREFR_GetRefSavedFormTypeForBaseObject(uint64_t);

uint64_t lambda_62b214dc_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140484550_16*>(value101 + 0x170))(arg2);
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t callResult351 = TESObjectREFR_GetRefSavedFormTypeForBaseObject(arg2);
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value441 = *reinterpret_cast<const uint32_t*>(value401);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value461) = static_cast<uint8_t>(((value401 & 0xffffffffffffff00ULL) | static_cast<uint8_t>(static_cast<uint32_t>(callResult351) == value441)));
    } else {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value561) = 0;
    }
    const uint64_t value621 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(value621);
    return static_cast<uint8_t>(value721 != static_cast<uint8_t>(0));
}
}   // namespace f4m_140484550

// @f4 0x1404845b0
// <lambda_153a883757706a1869832d78954869b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404845c0 {
struct EventTarget;

// Global manager; its event queue sits at 0x200.
struct EventManager
{
    uint8_t headerData[0x200];
    uint8_t queue[0x40];  // 0x200
};

extern EventManager* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* queue, EventTarget* target, uint32_t event);

// Queues the event for the target when there is one; never stops the enumeration.
bool lambda_153a8837_op_call(const uint32_t* event, EventTarget* const* target)
{
    if (*target)
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->queue, *target, *event);
    return false;
}
}   // namespace f4m_1404845c0

// @f4 0x140484630
// <lambda_829baad3650d0dae9f4dec3eb16de741>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140484640 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_829baad3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140484640

// @f4 0x140484700
// <lambda_550f6f7a748dace9cdcd8758ad446eb8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140484710 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_550f6f7a_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140484710

// @f4 0x140484750
// <lambda_550f6f7a748dace9cdcd8758ad446eb8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140484760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_550f6f7a(ManagedObject* const& object)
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
}   // namespace f4m_140484760

// @f4 0x1404847d0
// <lambda_91d32187f21276969e36f4eadcf2f6ef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404847e0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_91d32187_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404847e0

// @f4 0x1404847f0
// <lambda_91d32187f21276969e36f4eadcf2f6ef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140484800 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_91d32187(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140484800

// @f4 0x140484860
// <lambda_4b9f91bb69631002c2b83f94cd149b00>::operator()   aiprocess.h:1441
namespace f4m_140484870 {
class TESForm;
class FormEntryArray;

struct FormEntry140484870 {
    TESForm* form;
};

struct FormTypeCollector140484870 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140484870* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140484870(FormTypeCollector140484870* collector, const FormEntry140484870& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140484870

// @f4 0x1404848a0
// <lambda_39d903ade46f9c1949dcc4531fea3fe9>::operator()   aiprocess.h:1453
namespace f4m_1404848b0 {
void BSTArray_Add_2(void* apArg1);

int lambda_39d903ad_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1404848b0

// @f4 0x1404848c0
// <lambda_24564d09d67e9bc3fe776a9bcb06be9f>::operator()   niobjectnet.h:127
namespace f4m_1404848d0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_24564d09_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404848d0

// @f4 0x140484920
// <lambda_24564d09d67e9bc3fe776a9bcb06be9f>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_140484930 {
struct MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* BSXFlags_ctor(void* storage);

BSXFlags* lambda_24564d09()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t flagsSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, flagsSize, 0, false);
    return storage ? BSXFlags_ctor(storage) : 0;
}
}   // namespace f4m_140484930

// @f4 0x1404849b0
// <lambda_ebe2d5c92ca322a3c53f5aad3c1488d2>::operator()   aiprocess.h:1441
namespace f4m_1404849c0 {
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
int lambda_ebe2d5c9_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1404849c0

// @f4 0x1404849e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:606
namespace f4m_1404849f0 {
struct ScatterTableEntry1404849f0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1404849f0* next;
};

extern void BSTScatterTableEntry_dtor(ScatterTableEntry1404849f0* entry);   // entry destructor

struct ScatterTable1404849f0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1404849f0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1404849f0(ScatterTable1404849f0* table, ScatterTableEntry1404849f0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1404849f0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1404849f0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1404849f0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor(entry);
                    } else {
                        BSTScatterTableEntry_dtor(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1404849f0

// @f4 0x140484f40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1505
namespace f4m_140484f50 {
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

// A reference in the world.  src: RTTI
class TESObjectREFR;

// The extra data of a reference's animation sounds.  src: modding community (Buffout 4 PDB, name)
class ExtraAnimSounds {
public:
    // One saved sound.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its count, then the sound
    // name at +8 and a value at +0x10)
    struct SoundData {
        uint32_t refCount;
        BSFixedString sound;
        uint32_t value;
    };
};

// Plays the sounds of animation states.  src: modding community (Buffout 4 PDB, name)
class BGSAnimSoundStateManager {
public:
    // BGSAnimSoundStateManager::StartSavedSound  // src: modding community (Buffout 4 PDB)
    static void BGSAnimSoundStateManager_StartSavedSound(TESObjectREFR& ref, BSFixedString& name, BSFixedString& sound, uint32_t value);
};

// A hash table: names to saved animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SoundTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<ExtraAnimSounds::SoundData> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_22e5717ae323e4562b8d33e92ee5c8ae_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_22e5717ae323e4562b8d33e92ee5c8ae_: starts each saved sound on the reference (its type has no name in C++).
struct StartSounds {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<ExtraAnimSounds::SoundData>& data)
    {
        BGSAnimSoundStateManager::BGSAnimSoundStateManager_StartSavedSound(ref, name, data->sound, data->value);
        return BSContainer::kContinue;
    }

    TESObjectREFR& ref;
};

// Calls the functor on each used entry until it says to stop.
template <>
void SoundTable::BSTScatterTableBase_ForEachImpl<StartSounds>(StartSounds& functor)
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
}   // namespace f4m_140484f50

// @f4 0x140484ff0
// TESLeveledList::ForEachNonListFormRecursive<<lambda_62b214dc878a95f2481abeff134ed39c> >   tesleveledlist.h:245
namespace f4m_140485000 {
// src: PC_PDB_2019 0x140485000
// TESLeveledList::ForEachNonListFormRecursive<lambda>: walks a leveled list's base entries, descending into nested
// leveled lists, and runs the functor on every other form until it asks to stop. This instantiation's functor
// (from TESObjectREFR_ExtraData.cpp) checks that each form is a bound object of a given projectile source category.

namespace BSContainer {
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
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
    virtual bool IsBoundObject() const;     // 2e (reasoned: guards the bound-object query below)
};

int GetProjectileSourceCategory(const TESForm* apForm);

// src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT
{
    TESForm* pForm;             // 00
    void* pItemExtra;           // 08
    unsigned short usCount;     // 10
    unsigned short usLevel;     // 12
    signed char cChanceNone;    // 14
};

// src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (TESLeveledList)
class TESLeveledList : public BaseFormComponent
{
public:
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);

    template <class Func>
    BSContainer::ForEachResult ForEachNonListFormRecursive(const Func& arFunc) const;

    void* pChanceGlobal;                // 08
    void* pKeywordChanceA;              // 10
    LEVELED_OBJECT* pLeveledListA;      // 18
    LEVELED_OBJECT** pScriptAddedListA; // 20
    unsigned char ucScriptListCount;    // 28
    unsigned char ucBaseListCount;      // 29
};

template <class Func>
BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive(const Func& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < ucBaseListCount && eResult == BSContainer::kContinue; ++i)
    {
        if (pLeveledListA[i].pForm)
        {
            TESLeveledList* pList = GetFormAsLeveledList(pLeveledListA[i].pForm);
            if (pList)
                eResult = pList->ForEachNonListFormRecursive(arFunc);
            else
                eResult = arFunc(pLeveledListA[i].pForm);
        }
    }
    return eResult;
}

// The lambda of the original: every form must be a bound object of the wanted projectile source category.
struct MatchesProjectileSourceCategory
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm->IsBoundObject())
            rbMatches = GetProjectileSourceCategory(apForm) == riCategory;
        else
            rbMatches = false;
        return rbMatches ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& rbMatches;
    const int& riCategory;
};

template BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive<MatchesProjectileSourceCategory>(const MatchesProjectileSourceCategory&) const;
}   // namespace f4m_140485000

// @f4 0x140485120
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:342
namespace f4m_140485130 {
struct Node
{
    uint64_t key;
    uint8_t value;
    uint8_t unknown009[7];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* endMarker;
};

bool BSTScatterTableKernel_GetAt(BucketTable* table, Node* buckets, uint32_t mask, uint64_t* key, uint8_t* valueOut)
{
    Node* found = NULL;
    if (buckets != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & mask;
        Node* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_140485130

// @f4 0x140485250
// NiObjectNET::GetOrCreateExtraData<<lambda_24564d09d67e9bc3fe776a9bcb06be9f> >   niobjectnet.h:107
namespace f4m_140485260 {
struct SubMap_140485260 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140485260* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor(SubMap_140485260* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_140485260* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140485260() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140485260 {
    void* lock;
    AutoWriteLock_140485260(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140485260() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140485260 {
    uint32_t prev;
    AutoTag_140485260(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag_140485260() {
        etMemContextS = prev;
    }
};

struct Handler_140485260 {
    uint64_t unk00[4];
    SubMap_140485260* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140485260::Dispatch(void* a2, void* a3) {
    AutoTag_140485260 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140485260(), sizeof(SubMap_140485260), 0, false);
        SubMap_140485260* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140485260 guard(&created->lock);
            }
            BSTArray_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140485260(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_140485260

// @f4 0x140485390
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:962
namespace f4m_1404853a0 {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace f4m_1404853a0

// @f4 0x140485430
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:962
namespace f4m_140485440 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_2(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140485440

// @f4 0x1404854d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:438
namespace f4m_1404854e0 {
struct ScatterEntry_1404854e0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1404854e0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1404854e0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1404854e0;
extern ScatterEntry_1404854e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1404854e0* table, ScatterEntry_1404854e0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1404854e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1404854e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1404854e0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1404854e0::InsertEntry(ScatterEntry_1404854e0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1404854e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1404854e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1404854e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1404854e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1404854e0), entry, sizeof(ScatterEntry_1404854e0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404854e0

// @f4 0x140485640
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:438
namespace f4m_140485650 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140485650

// @f4 0x1404857b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1058
namespace f4m_1404857c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1404857c0

// @f4 0x140485840
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:1058
namespace f4m_140485850 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140485850

// @f4 0x1404858d0
// BSVisit::TraverseScenegraphNPCollision<<lambda_4361ad206f1029420678feb7826305c6> >   bsnodevisitation.h:241
namespace f4m_1404858e0 {
struct PhysicsBody;
struct NiNode;

struct CollisionObject
{
    typedef PhysicsBody* (*GetBodyMethod)(CollisionObject* object);

    bool HasBody()
    {
        return reinterpret_cast<GetBodyMethod>(methods[25])(this) != 0;
    }

    const void* const* methods;
    uint32_t referenceCount;
    void* sceneObject;
    uint16_t flags;
};

bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(CollisionObject* object);

struct Vector3
{
    float x, y, z;
};

struct MatrixRow
{
    Vector3 axis;
    float padding;
};

struct Transform
{
    MatrixRow right;
    MatrixRow forward;
    MatrixRow up;
    Vector3 translation;
    float scale;
};

struct Bound
{
    Vector3 center;
    float radius;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* AsGeometry();
    virtual NiNode* AsNode();

    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    Transform local;
    Transform world;
    Transform previousWorld;
    Bound worldBound;
    CollisionObject* collision;
    void* properties;
    uint64_t flags;
    void* userData;
};

struct SceneChild
{
    NiAVObject* object;

    NiAVObject* Get() const { return object; }
};

struct ChildArray
{
    void* allocator;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t endIndex;

    const SceneChild& GetAt(unsigned int index) const { return entries[index]; }
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

int BSVisit_TraverseScenegraphNPCollision_2(NiAVObject* object, void* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (object)
    {
        CollisionObject* collision = object->collision;
        if (collision && collision->HasBody() && !bhkNPCollisionObject_IsBodyStaticOrKeyframed(collision))
            collision->flags |= 8;

        NiNode* node = object->AsNode();
        if (node)
        {
            const unsigned int endIndex = node->children.endIndex;
            for (; index < endIndex && result != 1; ++index)
                result = BSVisit_TraverseScenegraphNPCollision_2(node->children.GetAt(index).Get(), visitor);
        }
    }
    return result;
}
}   // namespace f4m_1404858e0

// @f4 0x1404859a0
// BSVisit::TraverseScenegraphNPCollision<<lambda_bd2b512d42489cf17f27a0c500b22ea0> >   bsnodevisitation.h:241
namespace f4m_1404859b0 {
// addr: 0x1404859b0
// src: public symbol PC_PDB_2019 0x1404859b0
// BSVisit::TraverseScenegraphNPCollision, visitor body inlined

struct bhkNPCollisionObject_1404859b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void* GetBody();
};

// collision object query, bhkNPCollisionObject::SetMotionType
extern bool bhkNPCollisionObject_IsBodyConstrainedChild(bhkNPCollisionObject_1404859b0* apCollision);
extern void bhkNPCollisionObject_SetMotionType(const bhkNPCollisionObject_1404859b0* apCollision, int aePreset);

struct NiNode_1404859b0;

struct NiAVObject_1404859b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode_1404859b0* IsNode();

    uint8_t pad08[0xf8];
    bhkNPCollisionObject_1404859b0* spCollisionObject;
};

struct NiNode_1404859b0 : NiAVObject_1404859b0 {
    uint8_t pad108[0x20];
    NiAVObject_1404859b0** children;
    uint16_t capacity;
    uint16_t childCount;
};

struct Visitor_1404859b0 {
    uint8_t dummy;
};

int BSVisit_TraverseScenegraphNPCollision(NiAVObject_1404859b0* apAVObject, Visitor_1404859b0& visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject) {
        bhkNPCollisionObject_1404859b0* collision = apAVObject->spCollisionObject;
        if (collision && collision->GetBody() && !bhkNPCollisionObject_IsBodyConstrainedChild(collision)) {
            bhkNPCollisionObject_SetMotionType(collision, 2);
        }
        NiNode_1404859b0* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->childCount;
            for (; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                NiAVObject_1404859b0** children = node->children;
                NiAVObject_1404859b0* child = children[i];
                result = BSVisit_TraverseScenegraphNPCollision(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1404859b0

// @f4 0x140485a70
// BSTDefaultScrapScatterTable<unsigned int,bool>::BSTDefaultScrapScatterTable<unsigned int,bool>   bstscraphashmap.h:61
namespace f4m_140485a80 {
extern unsigned char DAT_1436eae74[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* cbuffer);

struct ScatterEntry;

// BSTDefaultScrapScatterTable<uint, bool> // src: PDB 1.10.155
struct ScatterKernel
{
    char           gap0;
    unsigned int   uiSize;
    unsigned int   uiFree;
    unsigned int   uiLastFree;
    ScatterEntry*  pTerminator;
};

struct ScrapAllocator
{
    void* pThreadScrapHeap;
};

struct BSTDefaultScrapScatterTable_ctor : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    BSTDefaultScrapScatterTable_ctor();
};

// BSTDefaultScrapScatterTable<unsigned int,bool>::BSTDefaultScrapScatterTable<unsigned int,bool>  // src: PDB 1.10.155
BSTDefaultScrapScatterTable_ctor::BSTDefaultScrapScatterTable_ctor()
{
    pTerminator = (ScatterEntry*)DAT_1436eae74;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    pTable = nullptr;
}
}   // namespace f4m_140485a80

// @f4 0x140485ad0
// BSTDefaultScrapScatterTable<TESObjectREFR *,bool>::BSTDefaultScrapScatterTable<TESObjectREFR *,bool>   bstscraphashmap.h:61
namespace f4m_140485ae0 {
extern const char DAT_1436eae70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1436eae70;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140485ae0

// @f4 0x140485b30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,bool,BSTDefaultScrapScatterTable<unsigned int,bool> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,bool,BSTDefaultScrapScatterTable<unsigned int,bool> >   bsthashmap.h:151
namespace f4m_140485b40 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436eae74;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_1436eae74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140485b40

// @f4 0x140485b90
// BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *,bool,BSTDefaultScrapScatterTable<TESObjectREFR *,bool> > >::BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *,bool,BSTDefaultScrapScatterTable<TESObjectRE   bsthashmap.h:151
namespace f4m_140485ba0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140485ba0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140485ba0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140485ba0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436eae70;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140485ba0* BSTHashMapBase_ctor_2(InitObject_140485ba0* self)
{
    self->vtable = &DAT_1436eae70;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140485ba0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140485ba0

// @f4 0x140485bf0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1004
namespace f4m_140485c00 {
extern const char DAT_1436eae74[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_1436eae74;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140485c00

// @f4 0x140485c50
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:1004
namespace f4m_140485c60 {
extern const char DAT_1436eae70[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_2(Entry* entry)
{
    entry->field_10 = DAT_1436eae70;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140485c60

// @f4 0x140485d30
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,bool,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int,bool,BSTScatterTableDefaultKVSt   bstscraphashmap.h:32
namespace f4m_140485d40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140485d40

// @f4 0x140485d70
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESObjectREFR *,bool,BSTScatterTableDefau   bstscraphashmap.h:32
namespace f4m_140485d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_2(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140485d80

// @f4 0x140485db0
// BSTScrapHashMap<unsigned int,bool>::BSTScrapHashMap<unsigned int,bool>   bstscraphashmap.h:81
namespace f4m_140485dc0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140485dc0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140485dc0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140485dc0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436eae74;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140485dc0* BSTScrapHashMap_ctor(InitObject_140485dc0* self)
{
    self->vtable = &DAT_1436eae74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140485dc0 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140485dc0

// @f4 0x140485e10
// BSTScrapHashMap<TESObjectREFR *,bool>::BSTScrapHashMap<TESObjectREFR *,bool>   bstscraphashmap.h:81
namespace f4m_140485e20 {
struct MemoryManager;
struct ScrapHeap;
struct ScatterEntry;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const ScatterEntry DAT_1436eae70;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScrapHeap* heap) : heap(heap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t policyState[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScrapHashMap_ctor_2();
};

ScratchScatterTable* ScratchScatterTable::BSTScrapHashMap_ctor_2()
{
    chainEnd = &DAT_1436eae70;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_140485e20

// @f4 0x140485f70
// ExtraAnimSounds::SoundData::SoundData   extradataobjects.h:3847
namespace f4m_140485f80 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &source);
  const char *data;
};
// src: reasoned — constructs a tagged name/value record with a copied fixed
// string.
struct TaggedNameRecord {
  uint32_t tag;
  BSFixedString name;
  uint32_t value;
  TaggedNameRecord(const BSFixedString &source, uint32_t initialValue);
};
TaggedNameRecord::TaggedNameRecord(const BSFixedString &source,
                                   uint32_t initialValue)
    : tag(0), name(source), value(initialValue) {}
}   // namespace f4m_140485f80

// @f4 0x140485fe0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1024
namespace f4m_140485ff0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_140485ff0

// @f4 0x140486080
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:1024
namespace f4m_140486090 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_2(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140486090

// @f4 0x1404861b0
// NiPointer<BSXFlags>::operator=   nismartpointer.h:155
namespace f4m_1404861c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1404861c0

// @f4 0x140486240
// BSTScatterTableEntry<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140486250 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140486250

// @f4 0x1404862f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1176
namespace f4m_140486300 {
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* a, void* b);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls_140486300 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* data;
    void* unk20;
};

struct Node_140486300 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" uint32_t BSTScatterTableBase_ClearImpl(Cls_140486300* self, uint8_t flag)
{
    Node_140486300* node = static_cast<Node_140486300*>(self->unk20);
    uint32_t result;
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(node, &node->unk04);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_140486300*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->data, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_140486300

// @f4 0x1404864a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:301
namespace f4m_1404864b0 {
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

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1404864b0

// @f4 0x140486500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1133
namespace f4m_140486510 {
// One entry of the hash bucket chain.  src: reasoned name
struct HashEntry
{
    int m_iKey;                 // +0x00
    unsigned char m_ucField4;   // +0x04
    char pad5[3];
    HashEntry* m_pNext;         // +0x08
};

// The hash map.  src: reasoned name
struct HashMap
{
    char pad0[0x04];
    unsigned int m_uiCount;     // +0x04
    char pad8[0x08];
    HashEntry* m_pSentinel;     // +0x10
    char pad18[0x08];
    HashEntry* m_pEntries;      // +0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aHash, int aKey, int aSeed);

// Looks the key up and returns its flag byte.
// src: reasoned name
bool BSTScatterTableBase_GetAtImpl(HashMap* self, int* aKey, unsigned char* aOut, void* aUnused)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    HashEntry* found = NULL;
    if (self->m_pEntries != NULL)
    {
        unsigned long long index = (unsigned long long)(self->m_uiCount - 1) & hash;
        HashEntry* entry = (HashEntry*)((char*)self->m_pEntries + index * 16);
        if (entry != NULL && entry->m_pNext != NULL)
        {
            do
            {
                if (entry->m_iKey == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->m_pNext;
                if (entry == NULL)
                    break;
            } while (entry != self->m_pSentinel);
        }
    }

    bool result = found != NULL;
    if (result)
        *aOut = (unsigned char)found->m_ucField4;
    return result;
}
}   // namespace f4m_140486510

// @f4 0x140486590
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:1133
namespace f4m_1404865a0 {
struct Form;
void BSCRC32_GenerateCRC(uint32_t* hash, const Form* form, uint32_t seed);

struct FormFlagEntry
{
    const Form* form;
    bool flag;
    FormFlagEntry* next;
};

struct FormFlagTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormFlagEntry* chainEnd;
    void* allocator;
    FormFlagEntry* entries;

    void Find(const FormFlagEntry*& found, const Form* const& key, uint32_t hash) const
    {
        FormFlagEntry* buckets = entries;
        found = 0;
        if (buckets)
        {
            const FormFlagEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->form == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }

    bool BSTScatterTableBase_GetAtImpl_2(const Form* const& key, bool& flag) const;
};

bool FormFlagTable::BSTScatterTableBase_GetAtImpl_2(const Form* const& key, bool& flag) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    const FormFlagEntry* entry;
    Find(entry, key, hash);
    const bool found = entry != 0;
    if (found)
        flag = entry->flag;
    return found;
}
}   // namespace f4m_1404865a0

// @f4 0x140486660
// GetLinkedDoorFromTeleportData   tesobjectrefr_extradata.cpp:1837
namespace f4m_140486670 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, void** out);

struct Obj_140486670 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140486670 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void GetLinkedDoorFromTeleportData_f(void* self, void** slot)
{
    if (self != nullptr) {
        uint32_t handle = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        void* resolved = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &resolved);
        void* old = *slot;
        void* ptr = resolved;
        if (old != ptr) {
            if (ptr != nullptr) {
                Obj_140486670* obj = reinterpret_cast<Obj_140486670*>(ptr);
                _InterlockedIncrement(&obj->refCount);
                ptr = resolved;
            }
            *slot = ptr;
            if (old != nullptr) {
                RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(old) + 0x20);
                long prev = _InterlockedDecrement(&rc->refCount);
                long val = prev;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            ptr = resolved;
        }
        if (ptr != nullptr) {
            RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    } else {
        void* old = *slot;
        if (old != nullptr) {
            RefCounted_140486670* rc = reinterpret_cast<RefCounted_140486670*>(reinterpret_cast<uint8_t*>(old) + 0x20);
            *slot = nullptr;
            long prev = _InterlockedDecrement(&rc->refCount);
            long val = prev;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_140486670

// @f4 0x140486720
// GetLinkedTeleportData   tesobjectrefr_extradata.cpp:1755
namespace f4m_140486730 {
class DoorTeleportData
{
public:
    void* pTransitionCell;
    uint32_t hLinkedDoor;
    float position[3];
    float rotation[3];
    uint8_t cFlags;
};

class TESObjectREFR;

class ExtraDataList
{
public:
    DoorTeleportData* GetTeleport() const;
};

class HandleRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    HandleRefObject handleRefObject;
    char pad30[0xD0];
    ExtraDataList* extraDataList;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, SmartPtr_14000ac90& out);
extern "C" DoorTeleportData* ExtraDataList_GetTeleport(const ExtraDataList* list);

// src: PC_PDB_2019 0x140486730
DoorTeleportData* GetLinkedTeleportData(DoorTeleportData* apTel)
{
    DoorTeleportData* result = nullptr;
    if (apTel) {
        uint32_t handle = apTel->hLinkedDoor;
        SmartPtr_14000ac90 spdoorRef;
        spdoorRef.ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, spdoorRef);
        TESObjectREFR* spdoor = spdoorRef.ptr;
        if (spdoor) {
            DoorTeleportData* teleport = spdoor->extraDataList->GetTeleport();
            HandleRefObject* refObject = &spdoor->handleRefObject;
            long count = _InterlockedExchangeAdd(&refObject->refCount, -1) - 1;
            if ((count & 0x3FF) == 0)
                refObject->DeleteThis();
            result = teleport;
        }
    }
    return result;
}
}   // namespace f4m_140486730

// @f4 0x1404867b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:236
namespace f4m_1404867c0 {
struct HashEntry_1404867c0
{
    uint64_t value;     // 00
    HashEntry_1404867c0* next;    // 08
};

struct HashTable_1404867c0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1404867c0* BSTScatterTableKernel_GetNewEntry(HashTable_1404867c0* table, HashEntry_1404867c0* entries)
{
    HashEntry_1404867c0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1404867c0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1404867c0

// @f4 0x140486800
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:236
namespace f4m_140486810 {
// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values bool: the counts of a hash table.
struct TESObjectREFRBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* BSTScatterTableKernel_GetNewEntry_2(TESObjectREFRBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntryKernel::BSTScatterTableKernel_GetNewEntry_2(TESObjectREFRBoolEntry* entries)
{
    TESObjectREFRBoolEntry* entry = nullptr;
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
}   // namespace f4m_140486810

// @f4 0x140486960
// TESObjectREFR::IsSkyMarker   tesobjectrefr.h:665
namespace f4m_140486970 {
struct Object_140486970
{
    char pad00[0x10];
    uint32_t flags;                 // 0x10

    bool TESObjectREFR_IsMarker();
    bool TESObjectREFR_IsSkyMarker();

    inline bool HasFlag() const { return (flags >> 13) & 1; }
};

bool Object_140486970::TESObjectREFR_IsSkyMarker()
{
    if (TESObjectREFR_IsMarker() && HasFlag())
        return true;
    return false;
}
}   // namespace f4m_140486970

// @f4 0x1404869a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:148
namespace f4m_1404869b0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1404869b0

// @f4 0x1404869b0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:148
namespace f4m_1404869c0 {
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1404869c0

// @f4 0x1404869c0
// `anonymous namespace'::CheckFurnitureInteractingStateFunctor::QAllActorsReadyAndMarkersFull   tesobjectrefr_extradata.cpp:482
namespace f4m_1404869d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int CheckFurnitureInteractingStateFunctor_QAllActorsReadyAndMarkersFull(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404869d0

// @f4 0x1404869d0
// BGSForcedLocRefType::QForcedType   bgsforcedlocreftype.h:42
namespace f4m_1404869e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSForcedLocRefType_QForcedType(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404869e0

// @f4 0x1404869e0
// `anonymous namespace'::CalculateFirstFreeMarkerFunctor::QFoundMarker   tesobjectrefr_extradata.cpp:395
namespace f4m_1404869f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1404869f0 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int CalculateFirstFreeMarkerFunctor_QFoundMarker(Owner_1404869f0* p) { return p->value; }
}   // namespace f4m_1404869f0

// @f4 0x1404869f0
// TESWorldSpace::QHasDefaultLeveledData   tesworldspace.h:646
namespace f4m_140486a00 {
struct Obj {
    char m_pad_0x0[0x2c0];
    void* m_value;
};

bool TESWorldSpace_QHasDefaultLeveledData(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140486a00

// @f4 0x140486a00
// TESFurniture::QIsPerch   tesfurniture.h:119
namespace f4m_140486a10 {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned TESFurniture_QIsPerch(Obj* self) { return (self->m_value >> 26) & 1; }
}   // namespace f4m_140486a10

// @f4 0x140486a10
// BSTScatterTableDefaultKVStorage<TESObjectREFR *,bool>::QKey   bstscattertable.h:1615
namespace f4m_140486a20 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_140486a20

// @f4 0x140486a20
// BSTScatterTableEntry<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140486a30 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_140486a30

// @f4 0x140486a30
// BGSEncounterZone::QOwnerFactionRank   bgsencounterzone.h:105
namespace f4m_140486a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int BGSEncounterZone_QOwnerFactionRank(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140486a40

// @f4 0x140486a40
// BSAttachRefController::QParentNode   bsattachrefcontroller.h:63
namespace f4m_140486a50 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* BSAttachRefController_QParentNode(Obj* self) { return self->m_value; }
}   // namespace f4m_140486a50

// @f4 0x140486a50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:163
namespace f4m_140486a60 {
// src: reasoned name

extern unsigned char DAT_1436eae74[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436eae74;
}
}   // namespace f4m_140486a60

// @f4 0x140486a60
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:163
namespace f4m_140486a70 {
// src: reasoned name

extern unsigned char DAT_1436eae70[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436eae70;
}
}   // namespace f4m_140486a70

// @f4 0x140486a70
// BSTScatterTableDefaultKVStorage<TESObjectREFR *,bool>::QValue   bstscattertable.h:1616
namespace f4m_140486a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140486a80

// @f4 0x140486a80
// BSTScatterTableEntry<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140486a90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140486a90

// @f4 0x140486a90
// BGSEncounterZone::QZoneLevel   bgsencounterzone.h:126
namespace f4m_140486aa0 {
// Reasoned: runs the setup only while the 16-bit count at 0x44 is 0.
struct FUN_140486aa0_Object
{
    void BGSEncounterZone_GetCalcedZoneLevel();
    void BGSEncounterZone_QZoneLevel();

    uint8_t  unk00[0x44];
    volatile uint16_t count; // 0x44, updated by other threads
};

void FUN_140486aa0_Object::BGSEncounterZone_QZoneLevel()
{
    if (count == 0)
        BGSEncounterZone_GetCalcedZoneLevel();
}
}   // namespace f4m_140486aa0

// @f4 0x140486aa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:916
namespace f4m_140486ab0 {
struct HashEntry
{
    uint32_t key;
    void* chain;
};

struct HashAllocator;

struct HashTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;
    HashAllocator* allocator;
    HashEntry* entries;

    void BSTScatterTableBase_Rehash();
};

HashEntry* ScrapHeap_Allocate(HashAllocator* allocator, size_t size, uint32_t alignment);
void ScrapHeap_Deallocate(HashAllocator* allocator, HashEntry* entries);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void HashTable::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = ScrapHeap_Allocate(allocator, sizeof(HashEntry) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeHint = newCapacity;

    if (newEntries)
    {
        for (; newCapacity != 0; --newCapacity, ++newEntries)
            newEntries->chain = 0;
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        for (; oldCapacity != 0; ++entry)
        {
            --oldCapacity;
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace f4m_140486ab0

// @f4 0x140486b70
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:916
namespace f4m_140486b80 {
// Element of the hashed array (0x18 bytes).
struct Node140486b80 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140486b80 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140486b80* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_2();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_4(Cls140486b80*, Node140486b80*, int, Node140486b80*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140486b80::BSTScatterTableBase_Rehash_2()
{
    uint32_t count = f04;
    Node140486b80* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140486b80* data = (Node140486b80*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140486b80), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140486b80* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140486b80* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_4(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140486b80

// @f4 0x140486c60
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundDa   bsthashmap.h:238
namespace f4m_140486c70 {
struct UnkTable_140486c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140486c70
{
    uint64_t unk00;
    UnkTable_140486c70 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140486c70* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140486c70* owner, uint64_t* key)
{
    UnkTable_140486c70* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140486c70

// @f4 0x140486cb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:691
namespace f4m_140486cc0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140486cc0

// @f4 0x140486cd0
// BSSimpleList<TESObjectREFR *>::RemoveHead   bssimplelist.inl:190
namespace f4m_140486ce0 {
struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*NodeDisposer)(ListNode* node, void* context);

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSSimpleList_RemoveAll(ListNode* head, NodeDisposer dispose, void* context);

void BSSimpleList_RemoveHead(ListNode* head, NodeDisposer dispose, void* context)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (dispose)
            return dispose(next, context);

        BSSimpleList_RemoveAll(next, 0, 0);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, next, false);
    }
    head->value = 0;
}
}   // namespace f4m_140486ce0

// @f4 0x140486d60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:1159
namespace f4m_140486d70 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140486d70(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140486d70

// @f4 0x140486dd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:370
namespace f4m_140486de0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140486de0

// @f4 0x140486f60
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:370
namespace f4m_140486f70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140486f70

// @f4 0x1404870b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1077
namespace f4m_1404870c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404870c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1404870c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1404870c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1404870c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1404870c0

// @f4 0x140487140
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESO   bstscattertable.h:1077
namespace f4m_140487150 {
struct HashMap_140487150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140487150* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140487150* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140487150* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140487150

// @f4 0x1429ce380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ce390 {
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
}   // namespace f4m_1429ce390

// @f4 0x1429ce3b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ce3c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ce3c0

// @f4 0x1429ce3c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ce3d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429ce3d0

// @f4 0x1429ce3d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ce3e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ce3e0

// @f4 0x1429ce3e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ce3f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ce3f0

// @f4 0x1429ce3f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ce400 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ce400

// @f4 0x1429ce400
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ce410 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ce410

// @f4 0x1429ce410
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ce420 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429ce420

// @f4 0x1429ce420
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ce430 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429ce430

// @f4 0x1429ce440
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ce450 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ce450

// @f4 0x1429ce460
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ce470 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ce470

// @f4 0x1429ce470
// `anonymous namespace'::`dynamic initializer for 'WaterCurrentGeometryNodeName''   tesobjectrefr_extradata.cpp:4169
namespace f4m_1429ce480 {
class BSFixedString;

extern BSFixedString DAT_1459d9608;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_WaterCurrentGeometryNodeName();
extern int atexit_f(void (*cleanup)());

void init_WaterCurrentGeometryNodeName()
{
    BSFixedString_ctor(&DAT_1459d9608, "WaterCurrentGeometryNode");
    atexit_f(destroy_WaterCurrentGeometryNodeName);
}
}   // namespace f4m_1429ce480

// @f4 0x1429ce4a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ce4b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ce4b0

// @f4 0x1429ce4c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ce4d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ce4d0

// @f4 0x1429ce4e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429ce4f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429ce4f0

// @f4 0x1429ce500
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ce510 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ce510

// @f4 0x1429ce520
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ce530 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ce530

// @f4 0x1429ce600
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ce610 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d9624;
extern "C" float DAT_1459d9628;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d9624 = v;
    DAT_1459d9628 = v;
}
}   // namespace f4m_1429ce610

// @f4 0x1429ce630
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ce640 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d9614;
extern "C" float DAT_1459d9618;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d9614 = v;
    DAT_1459d9618 = v;
}
}   // namespace f4m_1429ce640

// @f4 0x142b6aa00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6aa10 {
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
void DestroyNiPtrArray_142b6aa10() {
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
}   // namespace f4m_142b6aa10

// @f4 0x142b6aa60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6aa70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6aa70

// @f4 0x142b6aa70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6aa80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6aa80

// @f4 0x142b6aa80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6aa90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6aa90

// @f4 0x142b6aa90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6aaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6aaa0

// @f4 0x142b6aaa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6aab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6aab0

// @f4 0x142b6aab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6aac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6aac0

// @f4 0x142b6aac0
// `anonymous namespace'::`dynamic atexit destructor for 'WaterCurrentGeometryNodeName''
namespace f4m_142b6aad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d9608;
void BSFixedString_dtor(void *object);

void destroy_WaterCurrentGeometryNodeName() { BSFixedString_dtor(&DAT_1459d9608); }
}   // namespace f4m_142b6aad0
