#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f52810
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f52820 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f52820

// @f4 0x140f52830
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f52840 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f52840

// @f4 0x140f52870
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f52880 {
// lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f52880 { int value; };
Self140f52880* lambda_3917b636_ctor(Self140f52880* self, Self140f52880* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f52880

// @f4 0x140f52880
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f52890 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f52890

// @f4 0x140f528d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f528e0 {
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
}   // namespace f4m_140f528e0

// @f4 0x140f52a90
// DialoguePackage::~DialoguePackage   dialoguepackage.cpp:46
namespace f4m_140f52aa0 {
// The package manager keeps raw pointers to the package it is currently
// using; both slots have to be cleared when the package goes away.
struct DialoguePackageRegistry {
    char reserved[0x9f8];
    void* activePackage;
    void* pendingPackage;
};

extern "C" DialoguePackageRegistry* pPlayer;
extern "C" void TESPackage_dtor(void* package);

class DialoguePackage {
public:
    virtual ~DialoguePackage();

private:
    char reserved[0xc8];
    void* dialogueData;
};

// src: RTTI (the vtable written at entry is ??_7DialoguePackage@@6B@)
DialoguePackage::~DialoguePackage() {
    if (this == pPlayer->activePackage)
        pPlayer->activePackage = nullptr;
    if (this == pPlayer->pendingPackage)
        pPlayer->pendingPackage = nullptr;
    dialogueData = nullptr;
    TESPackage_dtor(this);
}
}   // namespace f4m_140f52aa0

// @f4 0x140f52ae0
// DialoguePackage::Copy   dialoguepackage.cpp:72
namespace f4m_140f52af0 {
void TESForm_Copy();

void DialoguePackage_Copy(void)
{
    TESForm_Copy();
    return;
}
}   // namespace f4m_140f52af0

// @f4 0x140f52af0
// DialoguePackage::SaveGame   dialoguepackage.cpp:82
namespace f4m_140f52b00 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019
class DialoguePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ActorHandle hTalkingActor;              // c8
    ObjectRefHandle hGenericSecondLoc;      // cc
    ActorHandle hActor;                     // d0
    ActorHandle hTargetActor;               // d4
    bool bActorHeadTrack;                   // d8
    bool bCreatedPack;                      // d9
    float fEventWaitTimer;                  // dc
    float fListenTimer;                     // e0
    bool bSceneGenerated;                   // e4
};

// src: PC_PDB_2019 0x140f52b00
void DialoguePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);

    HandlePointer<Actor> spActor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spActor.m_pointer, 0);
    if (spActor.m_pointer)
        spActor.m_pointer->DecRefCount();
    HandlePointer<Actor> spTargetActor = LookupHandle(hTargetActor);
    apSaveGameBuffer->SaveFormID(spTargetActor.m_pointer, 0);
    if (spTargetActor.m_pointer)
        spTargetActor.m_pointer->DecRefCount();
    HandlePointer<TESObjectREFR> spSecondLoc = LookupHandle(hGenericSecondLoc);
    apSaveGameBuffer->SaveFormID(spSecondLoc.m_pointer, 0);
    if (spSecondLoc.m_pointer)
        spSecondLoc.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(bActorHeadTrack);
    apSaveGameBuffer->Write(bCreatedPack);
}
}   // namespace f4m_140f52b00

// @f4 0x140f52c70
// DialoguePackage::LoadGame   dialoguepackage.cpp:96
namespace f4m_140f52c80 {
class DialoguePackageLoadBuffer;
void BGSLoadGameBuffer_LoadFormID(DialoguePackageLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void BGSLoadGameBuffer_LoadFormID_2(DialoguePackageLoadBuffer* buffer, uint32_t* handle);                            // reads a reference handle
void BGSLoadGameBuffer_LoadDataEndian(DialoguePackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes

// src: RTTI (.?AVDialoguePackage@@, a TESPackage); fields from this function
struct DialoguePackageLoadView {
    uint8_t unk00[0xcc];
    uint32_t unkCC;   // CC (a reference handle)
    uint32_t unkD0;   // D0 (a form ID)
    uint32_t unkD4;   // D4 (a form ID)
    uint8_t unkD8;    // D8
    uint8_t unkD9;    // D9
};

void TESPackage_LoadGame(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of DialoguePackage's vtable); the function's name is not known. Loads the base package, then the
// form IDs at +0xD0 and +0xD4, the handle at +0xCC and the bytes at +0xD8 and +0xD9.
void DialoguePackage_LoadGame(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer)
{
    TESPackage_LoadGame(package, buffer);
    BGSLoadGameBuffer_LoadFormID(buffer, &package->unkD0);
    BGSLoadGameBuffer_LoadFormID(buffer, &package->unkD4);
    BGSLoadGameBuffer_LoadFormID_2(buffer, &package->unkCC);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD8, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD9, 1, 1);
}
}   // namespace f4m_140f52c80

// @f4 0x140f52d00
// DialoguePackage::InitLoadGame   dialoguepackage.cpp:110
namespace f4m_140f52d10 {
void TESForm_InitLoadGame();

void DialoguePackage_InitLoadGame(void)
{
    TESForm_InitLoadGame();
    return;
}
}   // namespace f4m_140f52d10

// @f4 0x140f52d10
// DialoguePackage::IsPackageOwner   dialoguepackage.cpp:120
namespace f4m_140f52d20 {
struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t loadFlags;
    uint8_t formType;
    HandleRefObject handleRef;
};

struct ReferenceOwner
{
    uint8_t ownerState[0xd0];
    ReferenceHandle target;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle* handle, ObjectReference** reference);

bool DialoguePackage_IsPackageOwner(const ReferenceOwner* owner, const ObjectReference* candidate)
{
    ObjectReference* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&owner->target, &resolved);
    const bool matches = resolved == candidate;
    if (resolved)
    {
        resolved->handleRef.Release();
    }
    return matches;
}
}   // namespace f4m_140f52d20

// @f4 0x140f52ee0
// DialoguePackage::SetSceneGenerated   dialoguepackage.cpp:155
namespace f4m_140f52ef0 {
struct DialoguePackage;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct DialoguePackage
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x3];
    int md4; // +0xd4
    uint8_t padd8[0xc];
    unsigned char me4; // +0xe4
};

struct Object2
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object3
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void* vf250(DialoguePackage*, int, unsigned char, unsigned char);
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

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void* Actor_StopMoving(void*, float);

void DialoguePackage_SetSceneGenerated(DialoguePackage* apThis, unsigned char abFlag)
{
    Object2* tmp;
    Object3* tmp2;
    int tmp3;
    Object6* value16;
    void* result;
    int value2;
    void* result2;
    void* value10;
    Object4* value11;
    void* value8;
    void* value9;
    void* value4;
    void* value5;
    void* result3;
    void* result4;
    void* value15;
    Object5* sub;
    long result5;
    void* result6;
    int value21;
    Object7* sub2;
    long result7;
    void* result8;
    apThis->me4 = abFlag;
    tmp = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer(&apThis->md0, &tmp);
    tmp3 = apThis->md4;
    value2 = apThis->md4;
    tmp2 = 0;
    result2 = BSPointerHandleManagerInterface_GetSmartPointer_2(&tmp3, &tmp2);
    value10 = tmp;
    value11 = (Object4*)tmp2;
    if (tmp != 0)
    {
        if (tmp2 == 0)
        {
            value16 = (Object6*)tmp;
            goto L_ba;
        }
        value8 = tmp;
        value9 = tmp2;
        if (tmp->m300 != 0)
        {
            value4 = tmp;
            value5 = tmp2;
            result3 = tmp2->vf250(apThis, 0, 1, 0);
            result4 = Actor_StopMoving(value5, 1.0f);
            value8 = value4;
            value9 = value5;
        }
        value10 = value8;
        value11 = (Object4*)value9;
    }
    value15 = value10;
    if (value11 != 0)
    {
        sub = (Object5*)&value11->m20;
        result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            result6 = sub->vf1();
        }
        value15 = tmp;
    }
    value16 = (Object6*)value15;
    L_ba: ;
    value21 = -1;
    if (value16 != 0)
    {
        sub2 = (Object7*)&value16->m20;
        result7 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result7) & 0x3ff) == 0)
        {
            result8 = sub2->vf1();
        }
        value21 = result7;
    }
}
}   // namespace f4m_140f52ef0

// @f4 0x140f52fd0
// DialoguePackage::GetActorStartedConversation   dialoguepackage.cpp:58
namespace f4m_140f52fe0 {
// DialoguePackage_GetActorStartedConversation: returns the 32-bit handle at +0xD0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140f52fe0 {
    Handle_140f52fe0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140f52fe0 {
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
    uint32_t handle;  // D0

    Handle_140f52fe0 DialoguePackage_GetActorStartedConversation();
};

Handle_140f52fe0 Object_140f52fe0::DialoguePackage_GetActorStartedConversation()
{
    return Handle_140f52fe0(handle);
}
}   // namespace f4m_140f52fe0

// @f4 0x140f52ff0
// DialoguePackage::GetTargetOfConversation   dialoguepackage.cpp:63
namespace f4m_140f53000 {
// DialoguePackage_GetTargetOfConversation: returns the 32-bit handle at +0xD4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140f53000 {
    Handle_140f53000(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140f53000 {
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
    uint32_t unkD0;  // D0
    uint32_t handle;  // D4

    Handle_140f53000 DialoguePackage_GetTargetOfConversation();
};

Handle_140f53000 Object_140f53000::DialoguePackage_GetTargetOfConversation()
{
    return Handle_140f53000(handle);
}
}   // namespace f4m_140f53000

// @f4 0x140f53010
// <lambda_b0a4483bd47715b788c90b47084a1d45>::<lambda_b0a4483bd47715b788c90b47084a1d45>   bsqueuedresourcecollection.h:216
namespace f4m_140f53020 {
// lambda_b0a4483b_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f53020 { int value; };
Self140f53020* lambda_b0a4483b_ctor(Self140f53020* self, Self140f53020* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f53020

// @f4 0x140f53020
// <lambda_b0a4483bd47715b788c90b47084a1d45>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f53030 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b0a4483b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f53030

// @f4 0x140f530a0
// <lambda_ceffc73d5cf70b3438362e1b79675743>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f530b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ceffc73d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f530b0

// @f4 0x140f53130
// <lambda_3767e07537981114b07456ffef8592b2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f53140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3767e075_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f53140

// @f4 0x140f53150
// <lambda_3767e07537981114b07456ffef8592b2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f53160 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_3767e075(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f53160

// @f4 0x140f531a0
// <lambda_40a47cdb37f0d20e2a090b8c7ab4a05e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f531b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_40a47cdb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f531b0

// @f4 0x140f531f0
// <lambda_40a47cdb37f0d20e2a090b8c7ab4a05e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f53200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_40a47cdb(ManagedObject* const& object)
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
}   // namespace f4m_140f53200

// @f4 0x142ab19c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab19d0 {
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
}   // namespace f4m_142ab19d0

// @f4 0x142ab19f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab1a00 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab1a00

// @f4 0x142ab1a00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab1a10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab1a10

// @f4 0x142ab1a10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab1a20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab1a20

// @f4 0x142ab1a20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab1a30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab1a30

// @f4 0x142ab1a30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1a40 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1a40

// @f4 0x142ab1a50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1a60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1a60

// @f4 0x142ab1a70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab1a80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab1a80

// @f4 0x142ab1a80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab1a90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab1a90

// @f4 0x142ab1aa0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab1ab0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab1ab0

// @f4 0x142ab1ac0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab1ad0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab1ad0

// @f4 0x142ab1ae0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab1af0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab1af0

// @f4 0x142ab1b00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab1b10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4684;
extern float DAT_145ad4688;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4684 = fBS2HkScaleSC_f;
    DAT_145ad4688 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab1b10

// @f4 0x142ab1b30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab1b40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4674;
extern float DAT_145ad4678;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4674 = fHk2BSScaleSC;
    DAT_145ad4678 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab1b40

// @f4 0x142be6660
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6670 {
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
void DestroyNiPtrArray_142be6670() {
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
}   // namespace f4m_142be6670

// @f4 0x142be66c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be66d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be66d0

// @f4 0x142be66d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be66e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be66e0

// @f4 0x142be66e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be66f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be66f0
