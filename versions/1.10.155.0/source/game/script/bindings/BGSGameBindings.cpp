#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "Actor.h"
#include "NiPointer.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1413bfb10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413bfb20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bfb20

// @f4 0x1413bfb60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413bfb70 {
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
}   // namespace f4m_1413bfb70

// @f4 0x1413bfbd0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1413bfbe0 {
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
}   // namespace f4m_1413bfbe0

// @f4 0x1413bfc30
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1413bfc40 {
namespace {

// A single byte-sized state flag stored by the owner.
struct StateFlag {
    bool value;
};

// The polymorphic helper consulted by the owner.
struct StateProbe {
    virtual void probe0() = 0;
    virtual void probe1() = 0;
    virtual void probe2() = 0;
    virtual void probe3() = 0;
    virtual bool evaluate(StateFlag* flag) = 0;
};

// Owner layout: byte flags first, the probe object second.
struct StateOwner {
    StateFlag* flags;
    StateProbe* probe;
};

} // namespace

// lambda_8070c6ed_op_call: 43 bytes.
// If a flag is supplied, ask the probe to evaluate it and fold the
// answer into the owner's flag byte. Always succeeds.
int lambda_8070c6ed_op_call(StateOwner* self, void* unused, StateFlag* flag)
{
    if (flag)
        self->flags->value &= self->probe->evaluate(flag);
    return true;
}
}   // namespace f4m_1413bfc40

// @f4 0x1413bfc80
// <lambda_7cfad79ceff518f8e8843acbf936a5ce>::operator()   aiprocess.h:1380
namespace f4m_1413bfc90 {
void BSTArray_Add(void* target);

int32_t lambda_7cfad79c_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_1413bfc90

// @f4 0x1413bfcb0
// <lambda_55f3e88ccb68652f67970c5ac1abc52c>::operator()   aiprocess.h:1395
namespace f4m_1413bfcc0 {
void BSTArray_Add_2(void* target);

int32_t lambda_55f3e88c_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_1413bfcc0

// @f4 0x1413bfcd0
// <lambda_04a9f9a4f3c6e680eb7a40a5c3752f6b>::operator()   bgsbasealias.h:166
namespace f4m_1413bfce0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_04a9f9a4_op_call: notify the optional object, then report success.
int lambda_04a9f9a4_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1413bfce0

// @f4 0x1413bfd00
// <lambda_04a9f9a4f3c6e680eb7a40a5c3752f6b>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1413bfd10 {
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
int lambda_04a9f9a4(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413bfd10

// @f4 0x1413bfd30
// GameScript::`anonymous namespace'::PlayBinkFunctor::operator()   bgsgamebindings.cpp:140
namespace f4m_1413bfd40 {
struct InitObject_1413bfd40 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint8_t initialized;     
};

struct Output_1413bfd40 {
    union {
        uint64_t unk00;      
        uint32_t unk00Low;   
    };
    uint64_t unk08;          
};

struct StateGlobal_1413bfd40 {
    union {
        uint64_t unk00;      
        uint32_t unk00Low;   
    };
    uint64_t unk08;          
    uint32_t flags;          
};

extern uint8_t Main_bGameSystemsShouldUpdate;
extern StateGlobal_1413bfd40 DAT_145a69250;
extern uint8_t QNoneValue_2_destroy_noneVar;

void nsPlayBinkMenu_PlayBink(uint64_t* target);
void atexit_f(uint8_t* data);
void BSScript_Variable_Assign(Output_1413bfd40* output, StateGlobal_1413bfd40* state);

Output_1413bfd40* GameScript_PlayBinkFunctor_op_call(InitObject_1413bfd40* object, Output_1413bfd40* result)
{
    if (!object->initialized)
    {
        Main_bGameSystemsShouldUpdate = 0;
        nsPlayBinkMenu_PlayBink(&object->unk10);
        object->initialized = 1;
    }

    uint32_t flags = DAT_145a69250.flags;
    if (!(flags & 1))
    {
        flags |= 1;
        DAT_145a69250.unk00 = 0;
        DAT_145a69250.unk00Low = 0;
        DAT_145a69250.unk08 = 0;
        DAT_145a69250.flags = flags;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }

    result->unk00 = 0;
    (&result->unk00Low)[0] = 0;
    result->unk08 = 0;
    BSScript_Variable_Assign(result, &DAT_145a69250);
    return result;
}
}   // namespace f4m_1413bfd40

// @f4 0x1413bfdc0
// GameScript::`anonymous namespace'::PlayBinkFunctor::SaveImpl   bgsgamebindings.cpp:161
namespace f4m_1413bfdd0 {
extern "C" {
__declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);
const char* BSFixedString_QString(const void*);
uint32_t BSStorage_PrepareStreamBuffer(void*, size_t);
uint32_t BSStorage_Write(void*, uint32_t);
}

struct StreamBuf {
    char* base;
    size_t size;
    char* cur;
};

struct StorageObj {
    void** vtbl;
    uint64_t pad8;
    StreamBuf* buf;
    uint8_t buffered;

    uint32_t WriteRaw(size_t size, const void* data) {
        typedef uint32_t (*Fn)(StorageObj*, size_t, const void*);
        return ((Fn)vtbl[5])(this, size, data);
    }

    __forceinline uint32_t WriteString(const char* s) {
        uint32_t len = s ? (uint32_t)strlen(s) : 0;
        if (buffered && buf) {
            uint32_t err = BSStorage_PrepareStreamBuffer(this, (size_t)len + 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            uint32_t len2 = s ? (uint32_t)strlen(s) : 0;
            *(uint32_t*)b->cur = len2;
            b->cur += 4;
            if (len2 != 0) {
                memcpy_s(b->cur, (size_t)(b->base + b->size - b->cur), s, len2);
                b->cur += len2;
            }
            return 0;
        }
        uint32_t err = BSStorage_Write(this, len);
        if (err != 0) {
            return err;
        }
        if (len != 0) {
            return WriteRaw(len, s);
        }
        return 0;
    }

    __forceinline uint32_t WriteU32(uint32_t v) {
        if (buffered && buf) {
            uint32_t err = BSStorage_PrepareStreamBuffer(this, 4);
            if (err != 0) {
                return err;
            }
            StreamBuf* b = buf;
            *(uint32_t*)b->cur = v;
            b->cur += 4;
            return 0;
        }
        return WriteRaw(4, &v);
    }
};

struct EntryObj {
    uint8_t pad0[0x10];
    uint64_t fixedStr;
    uint32_t val18;
};

extern "C" bool GameScript_PlayBinkFunctor_SaveImpl(const EntryObj* self, StorageObj* storage) {
    const char* s = BSFixedString_QString(&self->fixedStr);
    return storage->WriteString(s) == 0 && storage->WriteU32(self->val18) == 0;
}
}   // namespace f4m_1413bfdd0

// @f4 0x1413bff10
// GameScript::`anonymous namespace'::PlayBinkFunctor::LoadImpl   bgsgamebindings.cpp:175
namespace f4m_1413bff20 {
// Objects that count the references held to them. A polymorphic class keeps the count behind its vtable.
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kNone = 0 };

    enum SeekMode { kBegin = 0 };

    class StreamBuffer;
}

// A byte stream something saves itself to and loads itself from.
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned long GetBufferSize() const = 0;
    virtual unsigned long GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(long long a_position, BSStorageDefs::SeekMode a_mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned long a_size, void* a_buffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned long a_size, const void* a_buffer) = 0;

    // Reads one value of any type; what was read is kept only when the read succeeded.
    template <class T>
    BSStorageDefs::ErrorCode Read(T& a_val) const
    {
        __declspec(align(8)) T temp;   // Q14: 8-byte aligned read temporary
        BSStorageDefs::ErrorCode err = Read(sizeof(T), &temp);
        if (err == BSStorageDefs::kNone)
            a_val = temp;
        return err;
    }

    BSStorageDefs::ErrorCode ReadString(BSFixedString& a_string, bool abShortLength) const;

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                                          // 0x18
};

namespace BSScript
{
    // A script virtual machine. Objects that keep one hold its reference count.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
    };
}

namespace GameScript
{
    // The game's holder of the script virtual machine.
    class GameVM
    {
    public:
        void* unk00;   // 0x00
        void* unk08;   // 0x08
        void* unk10;   // 0x10
        void* unk18;   // 0x18
        void* unk20;   // 0x20
        void* unk28;   // 0x28
        void* unk30;   // 0x30
        void* unk38;   // 0x38
        void* unk40;   // 0x40
        void* unk48;   // 0x48
        void* unk50;   // 0x50
        void* unk58;   // 0x58
        void* unk60;   // 0x60
        void* unk68;   // 0x68
        void* unk70;   // 0x70
        void* unk78;   // 0x78
        void* unk80;   // 0x80
        void* unk88;   // 0x88
        void* unk90;   // 0x90
        void* unk98;   // 0x98
        void* unkA0;   // 0xa0
        void* unkA8;   // 0xa8
        BSScript::IVirtualMachine* virtualMachine;   // 0xb0
    };

    extern GameVM* DAT_1458d3308;   // GameVM* pinstanceS: the game's one virtual machine holder

    // A functor the game thread runs later; a smart pointer keeps it alive until then.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        virtual void Run() = 0;
        virtual bool IsLatent() const = 0;
        virtual bool NeedsSave() const { return false; }
        virtual unsigned int GetFunctorTypeID() const = 0;
        virtual bool SaveImpl(BSStorage& a_storage) const = 0;
        virtual bool LoadImpl(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone) = 0;

        // Writes the functor's type and the stack it belongs to, then lets the functor write its own data.
        bool Save(BSStorage& a_storage) const;

    protected:
        unsigned int uiStackID;   // 0x0c

    private:
        // Reads the stack the functor belongs to, then lets the functor read its own data.
        bool Load(const BSStorage& a_storage, unsigned int auiVersion, bool& abDone);
    };

    namespace
    {
        // What the functor needs to know about the movie it plays.
        struct MovieData
        {
            BSFixedString sFileName;
            unsigned int uiFlags;
            unsigned int uiUninitialized;
            bool bStarted;
            BSScript::IVirtualMachine* pVM;
            void SetOptions(bool abInterruptible, bool abLetterBoxed, bool abAudioMuted, bool abMusicMuted)
            {
                if (abInterruptible)
                    uiFlags |= 1;
                else
                    uiFlags &= ~1u;
                if (abLetterBoxed)
                    uiFlags |= 2;
                else
                    uiFlags &= ~2u;
                if (abAudioMuted)
                    uiFlags |= 4;
                else
                    uiFlags &= ~4u;
                if (abMusicMuted)
                    uiFlags |= 8;
                else
                    uiFlags &= ~8u;
                uiFlags &= ~0x10u;
            }
        };

        class PlayBinkFunctor : public DelayFunctor
        {
        public:
            void Run() override;
            bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&) override;

        private:
            MovieData m_data;
        };
    }
}

// src: PC_PDB_2019 0x1413bff20
bool GameScript::PlayBinkFunctor::LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool&)
{
    bool bResult = aStorage.ReadString(m_data.sFileName, false) == BSStorageDefs::kNone;

    if (aScriptSaveVersion >= 14)
    {
        unsigned int uiReadFlags;
        bResult = bResult && aStorage.Read(uiReadFlags) == BSStorageDefs::kNone;
        if (bResult)
            m_data.uiFlags = uiReadFlags;
    }
    else
    {
        bool bInterruptible = false;
        bool bAudioMuted = false;
        bool bMusicMuted = false;
        bool bLetterBoxed = false;

        bResult = bResult && aStorage.Read(bInterruptible) == BSStorageDefs::kNone
            && aStorage.Read(bAudioMuted) == BSStorageDefs::kNone
            && aStorage.Read(bMusicMuted) == BSStorageDefs::kNone
            && aStorage.Read(bLetterBoxed) == BSStorageDefs::kNone;

        m_data.SetOptions(bInterruptible, bLetterBoxed, bAudioMuted, bMusicMuted);
    }

    BSScript::IVirtualMachine* pOld = m_data.pVM;
    BSScript::IVirtualMachine* pNew = DAT_1458d3308->virtualMachine;
    if (pNew != pOld)
    {
        if (pNew)
            _InterlockedIncrement(&pNew->lRefCount);
        m_data.pVM = pNew;
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                delete pOld;
        }
    }

    return bResult;
}
}   // namespace f4m_1413bff20

// @f4 0x1413c01e0
// GameScript::`anonymous namespace'::st_Game_AddAchievement   bgsgamebindings.cpp:235
namespace f4m_1413c01f0 {
// Stand-in for the script VM. Virtual slots 0-60 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void Slot60() {}
    virtual void LogError(void* errorMessage, unsigned int stackId) {}
};

struct BSAwardsSystemUtility {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void AwardAchievement(int achievementID) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

int BSsprintf(char* buffer, unsigned long long size, const char* format, ...);
bool TESDataHandler_CheckModsLoaded(void* handler, bool checkAll);
BSAwardsSystemUtility* BSAwardsSystemUtility_QInstance();
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
extern void* DAT_1458cf080;
extern char DAT_142d8dfc8;

// Papyrus native: formats an achievement message, posts it as a script error and awards the achievement
// when the game's mod check passes.
void GameScript_st_Game_AddAchievement(VirtualMachine* virtualMachine, unsigned int stackId, void* self, int achievementID)
{
    char message[0x400];
    BSsprintf(message, 0x400, "*Achievement %d awarded - a winnar is you!*", achievementID);
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &DAT_142d8dfc8;
    errorMessage.message = message;
    BSFixedString_ctor(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, 0);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    if (!TESDataHandler_CheckModsLoaded(DAT_1458cf080, true)) {
        BSAwardsSystemUtility* awards = BSAwardsSystemUtility_QInstance();
        awards->AwardAchievement(achievementID);
    }
}
}   // namespace f4m_1413c01f0

// @f4 0x1413c02a0
// GameScript::`anonymous namespace'::st_Game_AddPerkPoints   bgsgamebindings.cpp:253
namespace f4m_1413c02b0 {
namespace BSScript { class IVirtualMachine; }

class PlayerCharacter : public Actor
{
public:
    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528;
    uint64_t unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    uint64_t unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668;
    uint64_t unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708;
    uint64_t unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758;
    uint64_t unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798, unk7a0, unk7a8;
    uint64_t unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848;
    uint64_t unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898;
    uint64_t unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8;
    uint64_t unk8f0, unk8f8, unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978, unk980, unk988;
    uint64_t unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8, unk9d0, unk9d8;
    uint64_t unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18, unka20, unka28;
    uint64_t unka30, unka38, unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8;
    uint64_t unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18;
    uint64_t unkb20, unkb28, unkb30, unkb38, unkb40, unkb48, unkb50, unkb58, unkb60, unkb68;
    uint64_t unkb70, unkb78, unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8;
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08;
    uint64_t unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50, unkc58;
    uint64_t unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8;
    uint64_t unkcb0, unkcb8, unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8;
    uint8_t unkcf0;
    uint8_t ucPerkPoints;   // 0xcf1
};
static_assert(offsetof(PlayerCharacter, ucPerkPoints) == 0xcf1, "the perk point count of the player");
extern NiPointer<PlayerCharacter> pPlayer;

// stores the perk point count and tells the listeners
void PlayerCharacter_SetPerkCount(PlayerCharacter* apPlayer, uint8_t aucPerkPoints);

namespace GameScript {

// src: STRING "AddPerkPoints" (native function of the script class Game)
void st_Game_AddPerkPoints(BSScript::IVirtualMachine*, unsigned int, void*, int aiPoints)
{
    const int iMaxPerkPoints = 255;
    const int iPerkPoints = pPlayer->ucPerkPoints;
    if (iPerkPoints < iMaxPerkPoints && aiPoints > 0)
    {
        const int iNewPoints = iPerkPoints + aiPoints;
        PlayerCharacter_SetPerkCount(pPlayer, iNewPoints > iMaxPerkPoints ? static_cast<uint8_t>(iMaxPerkPoints) : static_cast<uint8_t>(iNewPoints));
    }
}

}
}   // namespace f4m_1413c02b0

// @f4 0x1413c02e0
// GameScript::`anonymous namespace'::st_Game_Error   bgsgamebindings.cpp:268
namespace f4m_1413c02f0 {
struct Object_1413c02f0;

struct Object_1413c02f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0(void*, int, int);
};

struct StackObj20_1413c02f0
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d9f340[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, int, void*, void*);
void BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Game_Error(Object_1413c02f0* apArg1, int apArg2, void* apArg3, void* apArg4)
{
    StackObj20_1413c02f0 tmp;
    void* tmp2;
    unsigned char tmp3[16];
    tmp2 = apArg4;
    BSScript_ICachedErrorMessage_ctor(&tmp, apArg2, apArg3, apArg4);
    tmp.m0 = DAT_142d9f340;
    tmp.m8 = &tmp2;
    BSFixedString_ctor(tmp3);
    apArg1->unk1e0(&tmp, apArg2, 2);
    BSFixedString_dtor(tmp3);
    BSScript_ICachedErrorMessage_dtor(&tmp);
}
}   // namespace f4m_1413c02f0

// @f4 0x1413c0390
// GameScript::`anonymous namespace'::st_Game_FadeOutGame   bgsgamebindings.cpp:289
namespace f4m_1413c03a0 {
namespace BSScript { class IVirtualMachine; }

class IFadeDoneCallback;

namespace SendUIMessage {
void ShowFaderMenu(bool abFadingOut, bool abBlackFade, float afFadeDuration, bool abStayFaded, float afSecsBeforeFade,
    IFadeDoneCallback* apCallback, bool abPauseGame, unsigned int auiStackID);
}

namespace GameScript {

// src: STRING "FadeOutGame" (native function of the script class Game)
void st_Game_FadeOutGame(BSScript::IVirtualMachine*, unsigned int, void*, bool abFadingOut, bool abBlackFade, float afSecsBeforeFade, float afFadeDuration, bool abStayFaded)
{
    SendUIMessage::ShowFaderMenu(abFadingOut, abBlackFade, afFadeDuration, abStayFaded, afSecsBeforeFade, 0, true, 0);
}

}
}   // namespace f4m_1413c03a0

// @f4 0x1413c03d0
// GameScript::`anonymous namespace'::st_Game_FastTravel   bgsgamebindings.cpp:300
namespace f4m_1413c03e0 {
struct FixedString_1413c03e0
{
    const char* data;
};

void BSFixedString_ctor(FixedString_1413c03e0* self) throw();
void BSFixedString_dtor(FixedString_1413c03e0* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413c03e0 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413c03e0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

extern void* pPlayer_f;
void* TESObjectREFR_GetHandle(void* obj, void** arg) throw();
void PlayerCharacter_QueueFastTravel(void* a, void* b, int c);

void GameScript_st_Game_FastTravel(BSScript::Logger_1413c03e0* vm, uint32_t stackId, uint32_t unused, void* obj)
{
    if (obj)
    {
        void* scratch;
        void* mgr = pPlayer_f;
        PlayerCharacter_QueueFastTravel(mgr, TESObjectREFR_GetHandle(obj, &scratch), 0);
        return;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot fast-travel to a None object's location");
    vm->Log(&msg, stackId, 2);
    BSFixedString_dtor(&msg.text);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_1413c03e0

// @f4 0x1413c07b0
// <lambda_0f6520bfdc8cd5f68d9cfa588e5a63f4>::operator()   bgsgamebindings.cpp:354
namespace f4m_1413c07c0 {
// src: PC_PDB_2019 0x1413c07c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t lambda_0f6520bf_op_call(uint64_t a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint32_t t3;
    uint32_t r4;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x170))(a1);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t2;
            r4 = BSTArrayBase_AddUninitialized((uint8_t*)(t2 + (uint64_t)0x18), ((uint8_t*)l18), t3, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)r4 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)r4 * (uint64_t)8))) = (uint64_t)a1;
                return 1;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1413c07c0

// @f4 0x1413c0b70
// <lambda_81d0e4615226dae277379e79ff06c119>::operator()   bgsgamebindings.cpp:418
namespace f4m_1413c0b80 {
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool IsCollectible();
};


struct FormCollection {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct FormCollector {
    uint32_t lambda_81d0e461_op_call(TESForm* form);

    FormCollection* collection;
};

// Collects forms that qualify; always continues.
uint32_t FormCollector::lambda_81d0e461_op_call(TESForm* form) {
    if (form && form->IsCollectible()) {
        FormCollection* target = collection;
        uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(TESForm*));
        TESForm** slot = static_cast<TESForm**>(target->allocator.data) + index;
        if (slot) {
            *slot = form;
        }
    }
    return 1;
}
}   // namespace f4m_1413c0b80

// @f4 0x1413c0c00
// GameScript::`anonymous namespace'::st_Game_FindClosestActor   bgsgamebindings.cpp:449
namespace f4m_1413c0c10 {
struct RefBase {
	virtual ~RefBase();
	virtual void DeleteThis();
	volatile long refCount;
	long DecRef()
	{
		return _InterlockedDecrement(&refCount) & 0x3ff;
	}
	void Release()
	{
		if (DecRef() == 0) {
			DeleteThis();
		}
	}
};

class Actor {
public:
	char unused[0x20];
	RefBase refBase;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
};

class ProcessLists {
public:
	void GetClosestActorWithinRangeOfPoint(const NiPoint3& point, float range, NiPointer<Actor>& out) const;
};


extern ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 0x1413c0c10
Actor* GameScript_st_Game_FindClosestActor(void* apVM, unsigned int auiStackID, void*, float arg1, float arg2, float arg3, float arg4)
{
	NiPointer<Actor> spret;
	NiPoint3 pt = { arg1, arg2, arg3 };
	DAT_1458cee98->GetClosestActorWithinRangeOfPoint(pt, arg4, spret);
	Actor* actor = spret.ptr;
	Actor* result = 0;
	if (actor) {
		actor->refBase.Release();
		result = actor;
	}
	return result;
}
}   // namespace f4m_1413c0c10

// @f4 0x1413c0c90
// GameScript::`anonymous namespace'::st_Game_FindRandomActor   bgsgamebindings.cpp:469
namespace f4m_1413c0ca0 {
// src: PC_PDB_2019 0x1413c0ca0
// GameScript::`anonymous namespace'::st_Game_FindRandomActor
// Game/Script/Bindings/BGSGameBindings.cpp

struct Actor;
struct BSScrapArrayAllocator {
    void* block;
    void* data;
    uint32_t capacity;
};

struct ActorArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" {
extern void* DAT_1458cee98;
extern void ProcessLists_GetActorsWithinRangeOfPoint(void* processLists, const NiPoint3& point, float radius, ActorArray& actors);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern uint32_t BSRandom_UnsignedInt(uint32_t bound);
}

inline void ReleaseItems(ActorArray& actors, uint32_t count)
{
    RefCounted** items = (RefCounted**)actors.allocator.data;
    for (uint32_t i = 0; i < count; ++i) {
        RefCounted* ref = items[i];
        if (ref) {
            RefCounted* object = (RefCounted*)((char*)ref + 0x20);
            const long previous = _InterlockedExchangeAdd(&object->refCount, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vtable = object->vtable;
                ((void (*)(RefCounted*))vtable[1])(object);
            }
        }
    }
}

Actor* st_Game_FindRandomActor(void* apVM, unsigned int auiStackID, void* arg0,
                               float arg1, float arg2, float arg3, float arg4)
{
    Actor* found = 0;
    ActorArray actors;
    actors.allocator.block = 0;
    actors.allocator.data = 0;
    actors.allocator.capacity = 0;
    BSTArrayBase_ctor(&actors.base);

    NiPoint3 point;
    point.x = arg1;
    point.y = arg2;
    point.z = arg3;
    ProcessLists_GetActorsWithinRangeOfPoint(DAT_1458cee98, point, arg4, actors);

    if (actors.base.size) {
        uint32_t index = BSRandom_UnsignedInt(actors.base.size);
        found = ((Actor**)actors.allocator.data)[index];
    }

    if (actors.allocator.data) {
        ReleaseItems(actors, actors.base.size);
        BSScrapArrayAllocator_Deallocate(&actors.allocator);
        actors.base.size = 0;
    }
    BSTArrayBase_dtor(&actors.base);
    return found;
}
}   // namespace f4m_1413c0ca0

// @f4 0x1413c0db0
// GameScript::`anonymous namespace'::st_Game_ShowFirstPersonGeometry   bgsgamebindings.cpp:485
namespace f4m_1413c0dc0 {
// Minimal private layouts until the shared headers define these types.
struct BipedAnim {
  volatile long refCount;
  ~BipedAnim();
  void RemoveAllParts();
};
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1 };
struct AIProcess {
  void Set3DUpdateFlag(RESET_3D_FLAGS flag);
};
struct MemoryManager {
  void Deallocate(void* mem, bool aligned);

 protected:
  static void UpdateInitState(char* mgr, unsigned int* fence);
  friend void GameScript_st_Game_ShowFirstPersonGeometry(void*, unsigned int, void*, bool);
};
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned int DAT_1438cce00;   // uiinitFence

struct PlayerCharacter {
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual void vfunc3();
  virtual void vfunc4();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual void vfunc7();
  virtual void vfunc8();
  virtual void vfunc9();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void vfunc88();
  virtual void vfunc89();
  virtual void vfunc90();
  virtual void vfunc91();
  virtual void vfunc92();
  virtual void vfunc93();
  virtual void vfunc94();
  virtual void vfunc95();
  virtual void vfunc96();
  virtual void vfunc97();
  virtual void vfunc98();
  virtual void vfunc99();
  virtual void vfunc100();
  virtual void vfunc101();
  virtual void vfunc102();
  virtual void vfunc103();
  virtual void vfunc104();
  virtual void vfunc105();
  virtual void vfunc106();
  virtual void vfunc107();
  virtual void vfunc108();
  virtual void vfunc109();
  virtual void vfunc110();
  virtual void vfunc111();
  virtual void vfunc112();
  virtual void vfunc113();
  virtual void vfunc114();
  virtual void vfunc115();
  virtual void vfunc116();
  virtual void vfunc117();
  virtual void vfunc118();
  virtual void vfunc119();
  virtual void vfunc120();
  virtual void vfunc121();
  virtual void vfunc122();
  virtual void vfunc123();
  virtual void vfunc124();
  virtual void vfunc125();
  virtual void vfunc126();
  virtual void vfunc127();
  virtual void vfunc128();
  virtual void vfunc129();
  virtual void vfunc130();
  virtual void vfunc131();
  virtual void vfunc132();
  virtual void vfunc133();
  virtual void vfunc134();
  virtual void vfunc135();
  virtual void vfunc136();
  virtual void vfunc137();
  virtual void vfunc138();
  virtual void vfunc139();
  virtual void vfunc140();
  virtual void vfunc141();
  virtual void vfunc142();
  virtual void vfunc143();
  virtual void vfunc144();
  virtual void vfunc145();
  virtual void vfunc146();
  virtual void vfunc147();
  virtual void vfunc148();
  virtual void vfunc149();
  virtual void vfunc150();
  virtual void vfunc151();
  virtual void vfunc152();
  virtual void vfunc153();
  virtual void vfunc154();
  virtual void vfunc155();
  virtual void vfunc156();
  virtual void vfunc157();
  virtual void vfunc158();
  virtual void vfunc159();
  virtual void vfunc160();
  virtual BipedAnim** GetBipedAnim(bool firstPerson);
  char unk08[0x2f8];
  AIProcess* currentProcess;
  char unk308[0xdfe - 0x308];
  unsigned char hideFirstPerson : 5;
  unsigned char firstPersonGeometryHidden : 1;
  unsigned char flagsHigh : 2;
};
extern PlayerCharacter* pPlayer_f;

// src: PC_PDB_2019 0x1413c0dc0
void GameScript_st_Game_ShowFirstPersonGeometry(void* vm, unsigned int stackId, void* formal, bool show) {
  PlayerCharacter* player = pPlayer_f;
  if (show) {
    player->currentProcess->Set3DUpdateFlag(RESET_3D_MODEL);
  } else {
    BipedAnim** ref = player->GetBipedAnim(true);
    BipedAnim* anim = *ref;
    if (*ref) {
      _InterlockedIncrement(&anim->refCount);
    }
    if (anim != 0) {
      anim->RemoveAllParts();
      if (_InterlockedDecrement(&anim->refCount) == 0) {
        anim->~BipedAnim();
        if (DAT_1438cce00 != 2) {
          MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(anim, false);
      }
    }
  }
  pPlayer_f->firstPersonGeometryHidden = !show;
}
}   // namespace f4m_1413c0dc0

// @f4 0x1413c0e70
// GameScript::`anonymous namespace'::st_Game_ShowAllMapMarkers   bgsgamebindings.cpp:509
namespace f4m_1413c0e80 {
struct Item_1413c0e80;

struct Param_1413c0e80
{
    void* value;
};

struct Manager_1413c0e80
{
    char pad00[0x758];
    Item_1413c0e80** data;      // 0x758
    uint32_t capacity;          // 0x760
    uint32_t pad764;
    uint32_t size;              // 0x768

    Item_1413c0e80** begin() { return size == 0 ? 0 : data; }
    Item_1413c0e80** end() { return size == 0 ? 0 : data + size; }
};

extern Manager_1413c0e80* DAT_1458cf080;

int lambda_94d793a7_op_call(Param_1413c0e80* param, Item_1413c0e80* item);

void GameScript_st_Game_ShowAllMapMarkers(void* unused1, void* unused2, void* unused3)
{
    Param_1413c0e80 param;
    Manager_1413c0e80* manager = DAT_1458cf080;
    Item_1413c0e80** it = manager->begin();
    Item_1413c0e80** last = manager->end();
    for (; it != last; ++it)
    {
        if (*it && !lambda_94d793a7_op_call(&param, *it))
            break;
    }
}
}   // namespace f4m_1413c0e80

// @f4 0x1413c1090
// GameScript::`anonymous namespace'::st_Game_GetFormFromFile   bgsgamebindings.cpp:548
namespace f4m_1413c10a0 {
extern unsigned __int64 DAT_1458cf080;
unsigned __int64 BSFixedString_QString(unsigned __int64);
unsigned __int64 TESDataHandler_GetListFile(unsigned __int64, unsigned __int64);
unsigned char TESFile_IsCompiledFile(unsigned __int64);
void TESFile_AdjustFormIDFileIndex(unsigned __int64, void*);
unsigned int TESForm_GetFormByNumericID(unsigned int);

unsigned int GameScript_st_Game_GetFormFromFile(void*, void*, void*, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = BSFixedString_QString(auiArg4);
	unsigned __int64 r1 = TESDataHandler_GetListFile(DAT_1458cf080, r0);
	if (r1)
	{
	unsigned char r2 = TESFile_IsCompiledFile(r1);
	if ((unsigned char)r2)
	{
	TESFile_AdjustFormIDFileIndex(r1, &auiArg3);
	unsigned int r4 = TESForm_GetFormByNumericID(auiArg3);
	return (unsigned int)r4;
	}
	}
	return 0;
}
}   // namespace f4m_1413c10a0

// @f4 0x1413c1100
// GameScript::`anonymous namespace'::st_Game_GetGameSettingFloat   bgsgamebindings.cpp:604
namespace f4m_1413c1110 {
namespace BSScript {
class IVirtualMachine;
}

const char* BSFixedString_QString(const BSFixedString* self);
void GameScript_GetGameSettingValue(const char* name, int kind, const char* typeName, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID, float* out);

// src: PC_PDB_2019 0x1413c1110
float GameScript_st_Game_GetGameSettingFloat(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
{
    float fretVal = 0.0f;
    GameScript_GetGameSettingValue(BSFixedString_QString(&arg1), 5, "float", apVM, auiStackID, &fretVal);
    return fretVal;
}
}   // namespace f4m_1413c1110

// @f4 0x1413c1160
// GameScript::`anonymous namespace'::st_Game_GetGameSettingInt   bgsgamebindings.cpp:616
namespace f4m_1413c1170 {
namespace BSScript {
class IVirtualMachine;
}

extern void* BSFixedString_QString(BSFixedString const& s);
extern int GameScript_GetGameSettingValue_2(void* name, int type, void* dflt, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, int* outVal);
extern char DAT_142c4c124;

// src: PC_PDB_2019 0x1413c1170
int st_Game_GetGameSettingInt(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString const& arg1)
{
    int iretVal = 0;
    GameScript_GetGameSettingValue_2(BSFixedString_QString(arg1), 3, &DAT_142c4c124, apVM, auiStackID, &iretVal);
    return iretVal;
}
}   // namespace f4m_1413c1170

// @f4 0x1413c11c0
// GameScript::`anonymous namespace'::st_Game_GetGameSettingString   bgsgamebindings.cpp:628
namespace f4m_1413c11d0 {
struct VirtualMachine;

struct BSFixedString {
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& rhs);
    const char* data;
};

const char* BSFixedString_QString(BSFixedString* text);
void GameScript_GetGameSettingValue_3(const char* text, int32_t typeCode, const char* typeName, VirtualMachine* virtualMachine, uint32_t stackId, const char** value);

// Papyrus global native: returns the value of the named game setting as a string, or an empty string.
BSFixedString GameScript_st_Game_GetGameSettingString(VirtualMachine* virtualMachine, uint32_t stackId, void* staticTag, BSFixedString* asGameSetting)
{
    const char* value = "";
    GameScript_GetGameSettingValue_3(BSFixedString_QString(asGameSetting), 6, "string", virtualMachine, stackId, &value);
    return BSFixedString(value);
}
}   // namespace f4m_1413c11d0

// @f4 0x1413c1240
// GameScript::`anonymous namespace'::st_Game_GetPlayer   bgsgamebindings.cpp:637
namespace f4m_1413c1250 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* pPlayer_f;

void* GameScript_st_Game_GetPlayer()
{
    return pPlayer_f;
}
}   // namespace f4m_1413c1250

// @f4 0x1413c14d0
// GameScript::`anonymous namespace'::st_Game_GetPlayerGrabbedRef   bgsgamebindings.cpp:674
namespace f4m_1413c14e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct RefCounterBase {
    virtual void Slot00() {}
    virtual void Destroy() {}
    uint32_t refCount;
};

struct ReferencedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    RefCounterBase counter;
};

struct SmartPtr {
    ReferencedObject* object;
    SmartPtr() : object(nullptr) {}
};

struct PlayerCharacterStandIn {
    char field_0000[0xb5c];
    uint32_t grabbedRefHandle;
};

extern PlayerCharacterStandIn* __restrict pPlayer_f;

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, SmartPtr& target);

struct VirtualMachine;

// Papyrus native: returns the reference the player is holding, with its count restored.
ReferencedObject* GameScript_st_Game_GetPlayerGrabbedRef(VirtualMachine* virtualMachine, unsigned int stackId, void* self)
{
    unsigned int handle = pPlayer_f->grabbedRefHandle;
    SmartPtr target;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, target);
    if (nullptr != target.object) {
        RefCounterBase* counter;
        counter = &target.object->counter;
        uint32_t newRefCount = static_cast<uint64_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&counter->refCount), -1)) - 1;
        if ((newRefCount & 0x3ff) == 0) {
            counter->Destroy();
        }
    }
    return target.object;
}
}   // namespace f4m_1413c14e0

// @f4 0x1413c1540
// GameScript::`anonymous namespace'::st_Game_GetPlayersLastRiddenHorse   bgsgamebindings.cpp:687
namespace f4m_1413c1550 {
struct Actor;
struct PlayerCharacter;

// The 32-bit handle bits returned by the mount query.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// Smart pointer wrapper: the resolved object pointer is the first field.  // src: reasoned
struct LastRiddenMountPtr
{
    Actor* spObject;
};

// Refcounted subobject embedded in Actor; slot 1 releases it.  // src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

extern "C" {
extern PlayerCharacter* pPlayer_f;  // the player  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_GetSmartPointer_2(ActorHandle* handle, LastRiddenMountPtr* result);  // GetSmartPointer
}

// PlayerCharacter vtable: the mount query sits at slot 285 (0x8e8).  // src: reasoned
struct PlayerCharacter
{
    virtual void vtblSlot000() = 0;
    virtual void vtblSlot001() = 0;
    virtual void vtblSlot002() = 0;
    virtual void vtblSlot003() = 0;
    virtual void vtblSlot004() = 0;
    virtual void vtblSlot005() = 0;
    virtual void vtblSlot006() = 0;
    virtual void vtblSlot007() = 0;
    virtual void vtblSlot008() = 0;
    virtual void vtblSlot009() = 0;
    virtual void vtblSlot010() = 0;
    virtual void vtblSlot011() = 0;
    virtual void vtblSlot012() = 0;
    virtual void vtblSlot013() = 0;
    virtual void vtblSlot014() = 0;
    virtual void vtblSlot015() = 0;
    virtual void vtblSlot016() = 0;
    virtual void vtblSlot017() = 0;
    virtual void vtblSlot018() = 0;
    virtual void vtblSlot019() = 0;
    virtual void vtblSlot020() = 0;
    virtual void vtblSlot021() = 0;
    virtual void vtblSlot022() = 0;
    virtual void vtblSlot023() = 0;
    virtual void vtblSlot024() = 0;
    virtual void vtblSlot025() = 0;
    virtual void vtblSlot026() = 0;
    virtual void vtblSlot027() = 0;
    virtual void vtblSlot028() = 0;
    virtual void vtblSlot029() = 0;
    virtual void vtblSlot030() = 0;
    virtual void vtblSlot031() = 0;
    virtual void vtblSlot032() = 0;
    virtual void vtblSlot033() = 0;
    virtual void vtblSlot034() = 0;
    virtual void vtblSlot035() = 0;
    virtual void vtblSlot036() = 0;
    virtual void vtblSlot037() = 0;
    virtual void vtblSlot038() = 0;
    virtual void vtblSlot039() = 0;
    virtual void vtblSlot040() = 0;
    virtual void vtblSlot041() = 0;
    virtual void vtblSlot042() = 0;
    virtual void vtblSlot043() = 0;
    virtual void vtblSlot044() = 0;
    virtual void vtblSlot045() = 0;
    virtual void vtblSlot046() = 0;
    virtual void vtblSlot047() = 0;
    virtual void vtblSlot048() = 0;
    virtual void vtblSlot049() = 0;
    virtual void vtblSlot050() = 0;
    virtual void vtblSlot051() = 0;
    virtual void vtblSlot052() = 0;
    virtual void vtblSlot053() = 0;
    virtual void vtblSlot054() = 0;
    virtual void vtblSlot055() = 0;
    virtual void vtblSlot056() = 0;
    virtual void vtblSlot057() = 0;
    virtual void vtblSlot058() = 0;
    virtual void vtblSlot059() = 0;
    virtual void vtblSlot060() = 0;
    virtual void vtblSlot061() = 0;
    virtual void vtblSlot062() = 0;
    virtual void vtblSlot063() = 0;
    virtual void vtblSlot064() = 0;
    virtual void vtblSlot065() = 0;
    virtual void vtblSlot066() = 0;
    virtual void vtblSlot067() = 0;
    virtual void vtblSlot068() = 0;
    virtual void vtblSlot069() = 0;
    virtual void vtblSlot070() = 0;
    virtual void vtblSlot071() = 0;
    virtual void vtblSlot072() = 0;
    virtual void vtblSlot073() = 0;
    virtual void vtblSlot074() = 0;
    virtual void vtblSlot075() = 0;
    virtual void vtblSlot076() = 0;
    virtual void vtblSlot077() = 0;
    virtual void vtblSlot078() = 0;
    virtual void vtblSlot079() = 0;
    virtual void vtblSlot080() = 0;
    virtual void vtblSlot081() = 0;
    virtual void vtblSlot082() = 0;
    virtual void vtblSlot083() = 0;
    virtual void vtblSlot084() = 0;
    virtual void vtblSlot085() = 0;
    virtual void vtblSlot086() = 0;
    virtual void vtblSlot087() = 0;
    virtual void vtblSlot088() = 0;
    virtual void vtblSlot089() = 0;
    virtual void vtblSlot090() = 0;
    virtual void vtblSlot091() = 0;
    virtual void vtblSlot092() = 0;
    virtual void vtblSlot093() = 0;
    virtual void vtblSlot094() = 0;
    virtual void vtblSlot095() = 0;
    virtual void vtblSlot096() = 0;
    virtual void vtblSlot097() = 0;
    virtual void vtblSlot098() = 0;
    virtual void vtblSlot099() = 0;
    virtual void vtblSlot100() = 0;
    virtual void vtblSlot101() = 0;
    virtual void vtblSlot102() = 0;
    virtual void vtblSlot103() = 0;
    virtual void vtblSlot104() = 0;
    virtual void vtblSlot105() = 0;
    virtual void vtblSlot106() = 0;
    virtual void vtblSlot107() = 0;
    virtual void vtblSlot108() = 0;
    virtual void vtblSlot109() = 0;
    virtual void vtblSlot110() = 0;
    virtual void vtblSlot111() = 0;
    virtual void vtblSlot112() = 0;
    virtual void vtblSlot113() = 0;
    virtual void vtblSlot114() = 0;
    virtual void vtblSlot115() = 0;
    virtual void vtblSlot116() = 0;
    virtual void vtblSlot117() = 0;
    virtual void vtblSlot118() = 0;
    virtual void vtblSlot119() = 0;
    virtual void vtblSlot120() = 0;
    virtual void vtblSlot121() = 0;
    virtual void vtblSlot122() = 0;
    virtual void vtblSlot123() = 0;
    virtual void vtblSlot124() = 0;
    virtual void vtblSlot125() = 0;
    virtual void vtblSlot126() = 0;
    virtual void vtblSlot127() = 0;
    virtual void vtblSlot128() = 0;
    virtual void vtblSlot129() = 0;
    virtual void vtblSlot130() = 0;
    virtual void vtblSlot131() = 0;
    virtual void vtblSlot132() = 0;
    virtual void vtblSlot133() = 0;
    virtual void vtblSlot134() = 0;
    virtual void vtblSlot135() = 0;
    virtual void vtblSlot136() = 0;
    virtual void vtblSlot137() = 0;
    virtual void vtblSlot138() = 0;
    virtual void vtblSlot139() = 0;
    virtual void vtblSlot140() = 0;
    virtual void vtblSlot141() = 0;
    virtual void vtblSlot142() = 0;
    virtual void vtblSlot143() = 0;
    virtual void vtblSlot144() = 0;
    virtual void vtblSlot145() = 0;
    virtual void vtblSlot146() = 0;
    virtual void vtblSlot147() = 0;
    virtual void vtblSlot148() = 0;
    virtual void vtblSlot149() = 0;
    virtual void vtblSlot150() = 0;
    virtual void vtblSlot151() = 0;
    virtual void vtblSlot152() = 0;
    virtual void vtblSlot153() = 0;
    virtual void vtblSlot154() = 0;
    virtual void vtblSlot155() = 0;
    virtual void vtblSlot156() = 0;
    virtual void vtblSlot157() = 0;
    virtual void vtblSlot158() = 0;
    virtual void vtblSlot159() = 0;
    virtual void vtblSlot160() = 0;
    virtual void vtblSlot161() = 0;
    virtual void vtblSlot162() = 0;
    virtual void vtblSlot163() = 0;
    virtual void vtblSlot164() = 0;
    virtual void vtblSlot165() = 0;
    virtual void vtblSlot166() = 0;
    virtual void vtblSlot167() = 0;
    virtual void vtblSlot168() = 0;
    virtual void vtblSlot169() = 0;
    virtual void vtblSlot170() = 0;
    virtual void vtblSlot171() = 0;
    virtual void vtblSlot172() = 0;
    virtual void vtblSlot173() = 0;
    virtual void vtblSlot174() = 0;
    virtual void vtblSlot175() = 0;
    virtual void vtblSlot176() = 0;
    virtual void vtblSlot177() = 0;
    virtual void vtblSlot178() = 0;
    virtual void vtblSlot179() = 0;
    virtual void vtblSlot180() = 0;
    virtual void vtblSlot181() = 0;
    virtual void vtblSlot182() = 0;
    virtual void vtblSlot183() = 0;
    virtual void vtblSlot184() = 0;
    virtual void vtblSlot185() = 0;
    virtual void vtblSlot186() = 0;
    virtual void vtblSlot187() = 0;
    virtual void vtblSlot188() = 0;
    virtual void vtblSlot189() = 0;
    virtual void vtblSlot190() = 0;
    virtual void vtblSlot191() = 0;
    virtual void vtblSlot192() = 0;
    virtual void vtblSlot193() = 0;
    virtual void vtblSlot194() = 0;
    virtual void vtblSlot195() = 0;
    virtual void vtblSlot196() = 0;
    virtual void vtblSlot197() = 0;
    virtual void vtblSlot198() = 0;
    virtual void vtblSlot199() = 0;
    virtual void vtblSlot200() = 0;
    virtual void vtblSlot201() = 0;
    virtual void vtblSlot202() = 0;
    virtual void vtblSlot203() = 0;
    virtual void vtblSlot204() = 0;
    virtual void vtblSlot205() = 0;
    virtual void vtblSlot206() = 0;
    virtual void vtblSlot207() = 0;
    virtual void vtblSlot208() = 0;
    virtual void vtblSlot209() = 0;
    virtual void vtblSlot210() = 0;
    virtual void vtblSlot211() = 0;
    virtual void vtblSlot212() = 0;
    virtual void vtblSlot213() = 0;
    virtual void vtblSlot214() = 0;
    virtual void vtblSlot215() = 0;
    virtual void vtblSlot216() = 0;
    virtual void vtblSlot217() = 0;
    virtual void vtblSlot218() = 0;
    virtual void vtblSlot219() = 0;
    virtual void vtblSlot220() = 0;
    virtual void vtblSlot221() = 0;
    virtual void vtblSlot222() = 0;
    virtual void vtblSlot223() = 0;
    virtual void vtblSlot224() = 0;
    virtual void vtblSlot225() = 0;
    virtual void vtblSlot226() = 0;
    virtual void vtblSlot227() = 0;
    virtual void vtblSlot228() = 0;
    virtual void vtblSlot229() = 0;
    virtual void vtblSlot230() = 0;
    virtual void vtblSlot231() = 0;
    virtual void vtblSlot232() = 0;
    virtual void vtblSlot233() = 0;
    virtual void vtblSlot234() = 0;
    virtual void vtblSlot235() = 0;
    virtual void vtblSlot236() = 0;
    virtual void vtblSlot237() = 0;
    virtual void vtblSlot238() = 0;
    virtual void vtblSlot239() = 0;
    virtual void vtblSlot240() = 0;
    virtual void vtblSlot241() = 0;
    virtual void vtblSlot242() = 0;
    virtual void vtblSlot243() = 0;
    virtual void vtblSlot244() = 0;
    virtual void vtblSlot245() = 0;
    virtual void vtblSlot246() = 0;
    virtual void vtblSlot247() = 0;
    virtual void vtblSlot248() = 0;
    virtual void vtblSlot249() = 0;
    virtual void vtblSlot250() = 0;
    virtual void vtblSlot251() = 0;
    virtual void vtblSlot252() = 0;
    virtual void vtblSlot253() = 0;
    virtual void vtblSlot254() = 0;
    virtual void vtblSlot255() = 0;
    virtual void vtblSlot256() = 0;
    virtual void vtblSlot257() = 0;
    virtual void vtblSlot258() = 0;
    virtual void vtblSlot259() = 0;
    virtual void vtblSlot260() = 0;
    virtual void vtblSlot261() = 0;
    virtual void vtblSlot262() = 0;
    virtual void vtblSlot263() = 0;
    virtual void vtblSlot264() = 0;
    virtual void vtblSlot265() = 0;
    virtual void vtblSlot266() = 0;
    virtual void vtblSlot267() = 0;
    virtual void vtblSlot268() = 0;
    virtual void vtblSlot269() = 0;
    virtual void vtblSlot270() = 0;
    virtual void vtblSlot271() = 0;
    virtual void vtblSlot272() = 0;
    virtual void vtblSlot273() = 0;
    virtual void vtblSlot274() = 0;
    virtual void vtblSlot275() = 0;
    virtual void vtblSlot276() = 0;
    virtual void vtblSlot277() = 0;
    virtual void vtblSlot278() = 0;
    virtual void vtblSlot279() = 0;
    virtual void vtblSlot280() = 0;
    virtual void vtblSlot281() = 0;
    virtual void vtblSlot282() = 0;
    virtual void vtblSlot283() = 0;
    virtual void vtblSlot284() = 0;
    virtual ActorHandle* QLastRiddenMount(char& aOut, void* aFormal) = 0;  // src: PDB 1.10.155
};

Actor* GameScript_st_Game_GetPlayersLastRiddenHorse(void* apVM, unsigned int auiStackID, void* aFormal)
{
    char mountQueryResult;
    ActorHandle* handle = pPlayer_f->QLastRiddenMount(mountQueryResult, aFormal);

    LastRiddenMountPtr spmount;
    spmount.spObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, &spmount);

    Actor* result = spmount.spObject;
    if (result != nullptr)
    {
        RefCountedObject* ref = &result->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
        result = spmount.spObject;
    }
    return result;
}
}   // namespace f4m_1413c1550

// @f4 0x1413c15b0
// GameScript::`anonymous namespace'::st_Game_GetRealHoursPassed   bgsgamebindings.cpp:699
namespace f4m_1413c15c0 {
extern int64_t pPlayer_f;
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

float GameScript_st_Game_GetRealHoursPassed(void)
{
    int64_t v1;
    uint64_t UVar2;
    float v3;

    v1 = pPlayer_f;
    if ((*(uint8_t *)(pPlayer_f + 0xe02) & 0x20) == 0) {
        UVar2 = GetTickCount64();
        *(int64_t *)(v1 + 0xc10) = *(int64_t *)(v1 + 0xc10) + (UVar2 - *(int64_t *)(v1 + 0xc08));
        if ((*(uint8_t *)(v1 + 0xe02) & 0x20) == 0) {
            UVar2 = GetTickCount64();
            *(uint64_t *)(v1 + 0xc08) = UVar2;
        }
    }
    v3 = (float)*(int64_t *)(v1 + 0xc10);
    if (*(int64_t *)(v1 + 0xc10) < 0) {
        v3 = v3 + 1.8446744e+19f;
    }
    return v3 * 0.001f * 0.016666668f * 0.016666668f;
}
}   // namespace f4m_1413c15c0

// @f4 0x1413c1630
// GameScript::`anonymous namespace'::st_Game_GetXPForLevel   bgsgamebindings.cpp:711
namespace f4m_1413c1640 {
float GamePlayFormulas_GetRequiredExperiencePoints(int index);

int64_t GameScript_st_Game_GetXPForLevel(int32_t unk0, int32_t unk1, int32_t unk2, int32_t index)
{
    if (index != 0)
        return (int64_t)GamePlayFormulas_GetRequiredExperiencePoints(index);
    return 0;
}
}   // namespace f4m_1413c1640

// @f4 0x1413c1660
// GameScript::`anonymous namespace'::st_Game_IncrementSkill   bgsgamebindings.cpp:726
namespace f4m_1413c1670 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct ActorValueForm {
    unsigned char field_00[0x170];
    int formType;
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
void GameScript_LogFormError(ActorValueForm* form, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
void PlayerCharacter_IncrementSkill(void* player, ActorValueForm* skill, int count);
extern void* pPlayer_f;
extern char DAT_142d8dce0;

// Papyrus native: increments a skill on the player by aiCount.
void GameScript_st_Game_IncrementSkill(VirtualMachine* vm, unsigned int stackId, void* unused, ActorValueForm* skill, int aiCount)
{
    if (skill == 0) {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot increment a None skill";
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
        return;
    }
    if (skill->formType != 2) {
        return GameScript_LogFormError(skill, "is not a skill", vm, stackId, 2);
    }
    return PlayerCharacter_IncrementSkill(pPlayer_f, skill, aiCount);
}
}   // namespace f4m_1413c1670

// @f4 0x1413c1740
// GameScript::`anonymous namespace'::st_Game_IncrementStat   bgsgamebindings.cpp:741
namespace f4m_1413c1750 {
// src: PC_PDB_2019 0x1413c1750

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* a_string) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();
    bool operator==(const BSFixedString& a_rhs) const { return data == a_rhs.data; }

    void* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

}  // namespace Internal

namespace ErrorLogger {
enum Severity {
    kInfo,
    kWarning,
    kError,
    kFatal
};
}  // namespace ErrorLogger

class IVirtualMachine {
public:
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void ReportError(const ICachedErrorMessage& message, unsigned int stackId, ErrorLogger::Severity severity);
};

}  // namespace BSScript

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

namespace MiscStatManager {
bool QueryStat(const BSFixedString& a_name, int& a_value);
int ModVal(const BSFixedString& a_name, int a_amount, bool a_flag);
}

namespace GameScript {
namespace {
void st_Game_IncrementStat(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1, int arg2) throw()
{
    bool denied = arg1 == BSFixedString("Game Difficulty") || arg1 == BSFixedString("Survival Denied");
    if (denied) {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Nope.");
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        FormatTextBuffer(smessageBuffer, 0x100, "Misc stat \"%s\" is not a stat.", arg1.QString());
        BSScript::Internal::CachedErrorMessageImpl<char*> error(smessageBuffer);
        apVM->ReportError(error, auiStackID, BSScript::ErrorLogger::kError);
    } else {
        MiscStatManager::ModVal(arg1, arg2, true);
    }
}
}
}
}   // namespace f4m_1413c1750

// @f4 0x1413c18f0
// GameScript::`anonymous namespace'::st_Game_IsActivateControlsEnabled   bgsgamebindings.cpp:765
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1900 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsActivateControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(2);
}
}   // namespace f4m_1413c1900
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1910
// GameScript::`anonymous namespace'::st_Game_IsVATSControlsEnabled   bgsgamebindings.cpp:776
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1920 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsVATSControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(0x10);
}
}   // namespace f4m_1413c1920
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1930
// GameScript::`anonymous namespace'::st_Game_IsCamSwitchControlsEnabled   bgsgamebindings.cpp:787
namespace f4m_1413c1940 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1459da218;
void PlayerControls_QAllowChangePOV(void*);

void GameScript_st_Game_IsCamSwitchControlsEnabled()
{
    PlayerControls_QAllowChangePOV(DAT_1459da218);
}
}   // namespace f4m_1413c1940

// @f4 0x1413c1950
// GameScript::`anonymous namespace'::st_Game_IsFastTravelControlsEnabled   bgsgamebindings.cpp:798
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1960 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsFastTravelControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(4);
}
}   // namespace f4m_1413c1960
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1970
// GameScript::`anonymous namespace'::st_Game_IsFastTravelEnabled   bgsgamebindings.cpp:809
namespace f4m_1413c1980 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

bool PlayerCharacter_CanFastTravel(char*, uint32_t, void*);
extern char* pPlayer_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_st_Game_IsFastTravelEnabled(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
    };
    Local20 out1;
    char* value1 = pPlayer_f;
    uint32_t value2 = arg1 | 0xffffffff;
    out1.f0 = 0;
    out1.f8 = 0;
    bool result3 = PlayerCharacter_CanFastTravel(value1, value2, &out1);
    char* value4 = out1.f0;
    if (value4 != 0) {
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value4, false);
    }
    return result3;
}
}   // namespace f4m_1413c1980

// @f4 0x1413c19f0
// GameScript::`anonymous namespace'::st_Game_IsFavoritesControlsEnabled   bgsgamebindings.cpp:821
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a00 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsFavoritesControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(0x20);
}
}   // namespace f4m_1413c1a00
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a10
// GameScript::`anonymous namespace'::st_Game_IsFightingControlsEnabled   bgsgamebindings.cpp:832
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a20 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsFightingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x40);
}
}   // namespace f4m_1413c1a20
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a30
// GameScript::`anonymous namespace'::st_Game_IsJournalControlsEnabled   bgsgamebindings.cpp:843
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a40 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsJournalControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->OtherEventEnabled(1);
}
}   // namespace f4m_1413c1a40
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a50
// GameScript::`anonymous namespace'::st_Game_IsJumpingControlsEnabled   bgsgamebindings.cpp:854
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a60 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsJumpingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x400);
}
}   // namespace f4m_1413c1a60
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a70
// GameScript::`anonymous namespace'::st_Game_IsLookingControlsEnabled   bgsgamebindings.cpp:865
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1a80 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsLookingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(2);
}
}   // namespace f4m_1413c1a80
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1a90
// GameScript::`anonymous namespace'::st_Game_IsMenuControlsEnabled   bgsgamebindings.cpp:876
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1aa0 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsMenuControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x100);
}
}   // namespace f4m_1413c1aa0
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1ab0
// GameScript::`anonymous namespace'::st_Game_IsMovementControlsEnabled   bgsgamebindings.cpp:887
namespace f4m_1413c1ac0 {
extern void* DAT_1458d0780;

uint8_t BSInputEnableManager_UserEventEnabled(void*, uint32_t);

bool GameScript_st_Game_IsMovementControlsEnabled()
{
    if (BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 1) != 0) {
        if (BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 1024) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413c1ac0

// @f4 0x1413c1b00
// GameScript::`anonymous namespace'::st_Game_IsPluginInstalled   bgsgamebindings.cpp:899
namespace f4m_1413c1b10 {
extern void* DAT_1458cf080;

void* TESDataHandler_GetListFile(void*, void*);
uint8_t TESFile_IsCompiledFile(void*);
void* BSFixedString_QString(void*);

bool GameScript_st_Game_IsPluginInstalled(void*, void*, void*, void* object)
{
    void* result = TESDataHandler_GetListFile(DAT_1458cf080, BSFixedString_QString(object));
    if (result != 0) {
        if (TESFile_IsCompiledFile(result) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413c1b10

// @f4 0x1413c1b40
// GameScript::`anonymous namespace'::st_Game_IsSneakingControlsEnabled   bgsgamebindings.cpp:911
#pragma push_macro("F4_INPUT_ENABLE_DECL")
namespace f4m_1413c1b50 {
#ifndef F4_INPUT_ENABLE_DECL
#define F4_INPUT_ENABLE_DECL
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
    bool UserEventEnabled(unsigned) const;
};
#endif
extern void* DAT_1458d0780;

bool GameScript_st_Game_IsSneakingControlsEnabled()
{
    return static_cast<const BSInputEnableManager*>(DAT_1458d0780)->UserEventEnabled(0x80);
}
}   // namespace f4m_1413c1b50
#pragma pop_macro("F4_INPUT_ENABLE_DECL")

// @f4 0x1413c1b60
// GameScript::`anonymous namespace'::st_Game_PassTime   bgsgamebindings.cpp:922
namespace f4m_1413c1b70 {
void TaskQueueInterface_QueuePlayerPassTime(void*, unsigned, unsigned);
extern void* TaskQueueInterface_pInstance;

void GameScript_st_Game_PassTime(void*, void*, void*, unsigned value)
{
    TaskQueueInterface_QueuePlayerPassTime(TaskQueueInterface_pInstance, value, 0);
}
}   // namespace f4m_1413c1b70

// @f4 0x1413c1c70
// GameScript::`anonymous namespace'::st_Game_QueryStat   bgsgamebindings.cpp:965
namespace f4m_1413c1c80 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageBufferImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

extern char DAT_142d8dfc8;

bool MiscStatManager_QueryStat(const BSFixedString* name, int* value);
const char* BSFixedString_QString(const BSFixedString* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus global native: returns the value of a named misc stat; an unknown name reports an error and returns 0.
int GameScript_st_Game_QueryStat(VirtualMachine* vm, unsigned int stackId, void*, const BSFixedString* statName)
{
    int value;
    if (!MiscStatManager_QueryStat(statName, &value)) {
        char buffer[0x100];
        FormatTextBuffer(buffer, sizeof(buffer), "Misc stat \"%s\" is not a stat.", BSFixedString_QString(statName));
        CachedErrorMessageBufferImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &DAT_142d8dfc8;
        errorMessage.message = buffer;
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
        return 0;
    }
    return value;
}
}   // namespace f4m_1413c1c80

// @f4 0x1413c1d40
// GameScript::`anonymous namespace'::st_Game_QuitToMainMenu   bgsgamebindings.cpp:983
namespace f4m_1413c1d50 {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d9d068[];
void MemoryManager_UpdateInitState(void*, void*);
void SendUIMessage_StartLoadingScreenFade(unsigned char, float, Result1*, float);

void GameScript_st_Game_QuitToMainMenu()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_142d9d068;
	}
	SendUIMessage_StartLoadingScreenFade(1, 1.0f, r1, 0.0f);
}
}   // namespace f4m_1413c1d50

// @f4 0x1413c1db0
// GameScript::`anonymous namespace'::st_Game_RequestAutosave   bgsgamebindings.cpp:994
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace f4m_1413c1dc0 {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager140cf1220 { public: void QueueTask(unsigned); };
#endif
extern void* pSaveLoadManager;

void GameScript_st_Game_RequestAutosave()
{
    static_cast<Manager140cf1220*>(pSaveLoadManager)->QueueTask(1);
}
}   // namespace f4m_1413c1dc0
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1dd0
// GameScript::`anonymous namespace'::st_Game_RequestModel   bgsgamebindings.cpp:1005
namespace f4m_1413c1de0 {
class NiNode;

// Smart pointer to a reference-counted Ni object. // src: PC_PDB_2019 (NiPointer<NiNode>)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSResource
{
    // Result of a resource database request. // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode
    {
        RC_OK = 0
    };

    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class EntryT>
    class EntryQueue
    {
    public:
        void Push(EntryT* apEntry);  // 0x14000e6f0 for the model database

        BSSpinLock Lock;
        EntryT* pHead;
        EntryT* pTail;
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);  // 0x141b6e100
    };

    // A ring of entry queues. New work goes to the queue before the current one,
    // so the background thread reaches it one full pass later.
    template <class EntryT, unsigned int N>
    class EntryQueueRing
    {
    public:
        void Push(EntryT* apEntry)
        {
            unsigned __int64 uiQueue = uiCurrentQueue + (N - 1);
            uiQueue &= N - 1;
            Queues[uiQueue].Push(apEntry);
        }

        EntryQueue<EntryT> Queues[N];
        volatile unsigned int uiCurrentQueue;
    };

    // A resource database. // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::DataType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        char Unknown[0x88700];
        EntryQueueRing<EntryType, 512> ReleaseQueue;
    };

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;
    };
}

namespace BSModelDB
{
    // src: PC_PDB_2019 (BSModelDB::DBTraits)
    struct DBTraits
    {
        typedef NiPointer<NiNode> DataType;

        // Arguments of a model request. // src: PC_PDB_2019 (BSModelDB::DBTraits::ArgsType)
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::RHandleType<DB::EntryType, DB> Handle;

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apFilename, Handle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

// BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS
extern "C" BSModelDB::DB* DAT_1458cd0a0;

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace
    {
        // Game.RequestModel(string): asks the model database to start loading a model,
        // then lets go of the handle at once.
        // src: PC_PDB_2019 0x1413c1de0
        void st_Game_RequestModel(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, const BSFixedString& arg1)
        {
            BSModelDB::Handle handle;
            handle.pEntry = nullptr;

            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = 0;
            args.uiLoadLevel = 0;
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;

            BSModelDB::Request(arg1.QString(), handle, args, 1);

            // The handle going out of scope: give the entry back to the database.
            BSModelDB::DB::EntryType* pEntry = handle.pEntry;
            if (pEntry)
            {
                BSModelDB::DB* pDB = DAT_1458cd0a0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->ReleaseQueue.Push(pEntry);
                }
            }

            (void)apVM;
            (void)auiStackID;
        }
    }
}
}   // namespace f4m_1413c1de0

// @f4 0x1413c1e70
// GameScript::`anonymous namespace'::st_Game_RequestSave   bgsgamebindings.cpp:1017
#pragma push_macro("F4_QUEUE_MANAGER_DECL")
namespace f4m_1413c1e80 {
#ifndef F4_QUEUE_MANAGER_DECL
#define F4_QUEUE_MANAGER_DECL
class Manager140cf1220 { public: void QueueTask(unsigned); };
#endif
extern void* pSaveLoadManager;

void GameScript_st_Game_RequestSave()
{
    static_cast<Manager140cf1220*>(pSaveLoadManager)->QueueTask(2);
}
}   // namespace f4m_1413c1e80
#pragma pop_macro("F4_QUEUE_MANAGER_DECL")

// @f4 0x1413c1e90
// GameScript::`anonymous namespace'::st_Game_RewardPlayerXP   bgsgamebindings.cpp:1029
namespace f4m_1413c1ea0 {
namespace BSScript { class IVirtualMachine; }

class TESObjectREFR;
class TESObjectWEAP;

class Actor
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon);
};
class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript {

// src: STRING "RewardPlayerXP" (native function of the script class Game)
void st_Game_RewardPlayerXP(BSScript::IVirtualMachine*, unsigned int, void*, unsigned int auiXPAmount, bool abDirect)
{
    pPlayer->RewardExperience(static_cast<float>(auiXPAmount), abDirect, 0, 0);
}

}
}   // namespace f4m_1413c1ea0

// @f4 0x1413c1ec0
// GameScript::`anonymous namespace'::st_Game_ShakeCamera   bgsgamebindings.cpp:1042
namespace f4m_1413c1ed0 {
struct Point3
{
    float x;
    float y;
    float z;

    void Set(float newX, float newY, float newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct SceneReference
{
    unsigned char referenceState[0xd0];
    Point3 position;
};

extern SceneReference* pPlayer_f;
void ShakeCamera(float intensity, const Point3& position, float duration, float rangeScale);

void GameScript_st_Game_ShakeCamera(void*, void*, uint32_t, const SceneReference* source,
                  float intensity, float duration)
{
    const float fullIntensity = 1.0f;
    float strength = intensity;
    if (strength > 0.0f)
    {
        if (strength > fullIntensity)
            strength = fullIntensity;
    }
    else
        strength = 0.0f;

    Point3 position;
    if (source)
    {
        position.Set(source->position.x, source->position.y, source->position.z);
    }
    else
    {
        const SceneReference* fallback = pPlayer_f;
        position.x = fallback->position.x;
        position.y = fallback->position.y;
        position.z = fallback->position.z;
    }
    ShakeCamera(strength, position, duration, 1.0f);
}
}   // namespace f4m_1413c1ed0

// @f4 0x1413c1f70
// GameScript::`anonymous namespace'::st_Game_ShakeController   bgsgamebindings.cpp:1067
namespace f4m_1413c1f80 {
// src: PC_PDB_2019 0x1413c1f80

namespace BSScript
{
	class IVirtualMachine;
}

namespace Rumble
{
	enum RUMBLE_TYPE
	{
		RUMBLE_LARGE = 0,
		RUMBLE_SMALL = 1
	};

	void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afDuration);
}

template <class T>
inline T Clamp(T arValue, T arMin, T arMax)
{
	T result = arMax;
	if (arValue > arMin)
	{
		if (arValue > arMax)
			return result;
	}
	else
	{
		arValue = arMin;
	}
	return arValue;
}

void GameScript_st_Game_ShakeController(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, float afSmallMotor, float afLargeMotor, float afDuration)
{
	afSmallMotor = Clamp(afSmallMotor, 0.0f, 1.0f);
	afLargeMotor = Clamp(afLargeMotor, 0.0f, 1.0f);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_SMALL, afSmallMotor, afDuration);
	Rumble::AddDiscreteRumble(Rumble::RUMBLE_LARGE, afLargeMotor, afDuration);
}
}   // namespace f4m_1413c1f80

// @f4 0x1413c1fe0
// GameScript::`anonymous namespace'::st_Game_SetSittingRotation   bgsgamebindings.cpp:1084
namespace f4m_1413c1ff0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern float DEG_TO_RAD;
extern void* DAT_1458ceb28;
void PlayerCamera_SetSittingRotation(void*, float);

void GameScript_st_Game_SetSittingRotation(void* apArg1, void* apArg2, void* apArg3, float apArg4)
{
    PlayerCamera_SetSittingRotation(DAT_1458ceb28, DEG_TO_RAD * apArg4);
}
}   // namespace f4m_1413c1ff0

// @f4 0x1413c2000
// GameScript::`anonymous namespace'::st_Game_PlayEventCamera   bgsgamebindings.cpp:1096
namespace f4m_1413c2010 {
struct ErrorMessage1413c2010
{
    void* vtable;      
    const char* text;  
};

struct TargetVtable1413c2010
{
    void* unk00[60];                                                    
    void (*unk1e0)(void*, ErrorMessage1413c2010*, uint32_t, uint32_t);  
};

struct FixedString1413c2010
{
    void* data;     
    uint64_t unk08; 
};

struct MessageTarget1413c2010
{
    TargetVtable1413c2010* vtable;  
};

extern "C" {
extern void* DAT_142d8dce0;
extern void* DAT_1458ceb28;
extern const char DAT_142d9d078[];
extern const char DAT_142d9d0a0[];
void PlayerCamera_PlayDialogueCameraEventCam(void* global, void* cameraShot, void* attach, void* attach2);
}

void BSScript_ICachedErrorMessage_ctor(void*, int, void*, void*);
void BSScript_ICachedErrorMessage_dtor(void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

static inline void ReportMissing_1413c2010(MessageTarget1413c2010* target, uint32_t code, const char* text)
{
    ErrorMessage1413c2010 message;
    reinterpret_cast<void (*)(ErrorMessage1413c2010*)>(&BSScript_ICachedErrorMessage_ctor)(&message);
    FixedString1413c2010 fixedText;
    message.text = text;
    message.vtable = &DAT_142d8dce0;
    BSFixedString_ctor(&fixedText);
    target->vtable->unk1e0(target, &message, code, 2);
    BSFixedString_dtor(&fixedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}

void GameScript_st_Game_PlayEventCamera(MessageTarget1413c2010* target, uint32_t code, void* unused, void* cameraShot, void* attachRef)
{
    if (cameraShot != 0)
    {
        if (attachRef != 0)
        {
            PlayerCamera_PlayDialogueCameraEventCam(DAT_1458ceb28, cameraShot, attachRef, attachRef);
            return;
        }
    }
    else
    {
        ReportMissing_1413c2010(target, code, DAT_142d9d078);
        if (attachRef != 0)
            return;
    }
    ReportMissing_1413c2010(target, code, DAT_142d9d0a0);
}
}   // namespace f4m_1413c2010

// @f4 0x1413c2120
// GameScript::`anonymous namespace'::st_Game_Warning   bgsgamebindings.cpp:1117
namespace f4m_1413c2130 {
extern void* DAT_1458d3308;

void GameVM_LogMessage(void*, void*, uint32_t);
void* BSFixedString_QString(void*);

void GameScript_st_Game_Warning(void*, void*, void*, void* object)
{
    GameVM_LogMessage(DAT_1458d3308, BSFixedString_QString(object), 1);
}
}   // namespace f4m_1413c2130

// @f4 0x1413c2150
// GameScript::`anonymous namespace'::st_Game_GetAggressionAV   bgsgamebindings.cpp:1135
namespace f4m_1413c2160 {
struct Ret {
    char m_pad_0x0[0x10];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* GameScript_st_Game_GetAggressionAV() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x10); }
}   // namespace f4m_1413c2160

// @f4 0x1413c2170
// GameScript::`anonymous namespace'::st_Game_GetConfidenceAV   bgsgamebindings.cpp:1141
namespace f4m_1413c2180 {
// GameScript_st_Game_GetConfidenceAV: the pointer at +0x98 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c2180 {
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
    void*    value;  // 98
};

Inner_1413c2180* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetConfidenceAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c2180

// @f4 0x1413c2190
// GameScript::`anonymous namespace'::st_Game_GetSuspiciousAV   bgsgamebindings.cpp:1147
namespace f4m_1413c21a0 {
// GameScript_st_Game_GetSuspiciousAV: the pointer at +0x250 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c21a0 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    void*    value;  // 250
};

Inner_1413c21a0* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetSuspiciousAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c21a0

// @f4 0x1413c21b0
// GameScript::`anonymous namespace'::st_Game_GetHealthAV   bgsgamebindings.cpp:1153
namespace f4m_1413c21c0 {
// GameScript_st_Game_GetHealthAV: the pointer at +0xD8 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c21c0 {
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
    void*    value;  // D8
};

Inner_1413c21c0* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetHealthAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c21c0

// @f4 0x1413c21d0
// GameScript::`anonymous namespace'::st_Game_GetStrengthAV   bgsgamebindings.cpp:1159
namespace f4m_1413c21e0 {
// GameScript_st_Game_GetStrengthAV: the pointer at +0x248 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c21e0 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    void*    value;  // 248
};

Inner_1413c21e0* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetStrengthAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c21e0

// @f4 0x1413c21f0
// GameScript::`anonymous namespace'::st_Game_GetPerceptionAV   bgsgamebindings.cpp:1165
namespace f4m_1413c2200 {
// GameScript_st_Game_GetPerceptionAV: the pointer at +0x170 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c2200 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    void*    value;  // 170
};

Inner_1413c2200* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetPerceptionAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c2200

// @f4 0x1413c2210
// GameScript::`anonymous namespace'::st_Game_GetEnduranceAV   bgsgamebindings.cpp:1171
namespace f4m_1413c2220 {
// GameScript_st_Game_GetEnduranceAV: the pointer at +0xC0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c2220 {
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
    void*    value;  // C0
};

Inner_1413c2220* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetEnduranceAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c2220

// @f4 0x1413c2230
// GameScript::`anonymous namespace'::st_Game_GetCharismaAV   bgsgamebindings.cpp:1177
namespace f4m_1413c2240 {
// GameScript_st_Game_GetCharismaAV: the pointer at +0x88 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c2240 {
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
    void*    value;  // 88
};

Inner_1413c2240* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetCharismaAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c2240

// @f4 0x1413c2250
// GameScript::`anonymous namespace'::st_Game_GetIntelligenceAV   bgsgamebindings.cpp:1183
namespace f4m_1413c2260 {
// GameScript_st_Game_GetIntelligenceAV: the pointer at +0x100 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c2260 {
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
    void*    value;  // 100
};

Inner_1413c2260* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetIntelligenceAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c2260

// @f4 0x1413c2270
// GameScript::`anonymous namespace'::st_Game_GetAgilityAV   bgsgamebindings.cpp:1189
namespace f4m_1413c2280 {
struct Ret {
    char m_pad_0x0[0x18];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* GameScript_st_Game_GetAgilityAV() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x18); }
}   // namespace f4m_1413c2280

// @f4 0x1413c2290
// GameScript::`anonymous namespace'::st_Game_GetLuckAV   bgsgamebindings.cpp:1195
namespace f4m_1413c22a0 {
// GameScript_st_Game_GetLuckAV: the pointer at +0x140 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1413c22a0 {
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
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    void*    value;  // 140
};

Inner_1413c22a0* BSTSingletonImplicit_QInstance();

void* GameScript_st_Game_GetLuckAV()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1413c22a0

// @f4 0x1413c5760
// `GameScript::BindGameToScript'::`2'::st_Game_ClearTempEffects::Game_ClearTempEffects   bgsgamebindings.cpp:1211
namespace f4m_1413c5770 {
// Same code as 0x140cbd370 (matched). Original name unknown.

extern void* DAT_1458cee98;
void ProcessLists_DetachTempEffects(void*, int);

void f_2_st_Game_ClearTempEffects_Game_ClearTempEffects()
{
    ProcessLists_DetachTempEffects(DAT_1458cee98, 0);
}
}   // namespace f4m_1413c5770

// @f4 0x1413c5780
// `GameScript::BindGameToScript'::`3'::st_Game_ClearPrison::Game_ClearPrison   bgsgamebindings.cpp:1212
namespace f4m_1413c5790 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* pPlayer_f;
void PlayerCharacter_ClearPrison(void*);

void f_3_st_Game_ClearPrison_Game_ClearPrison()
{
    PlayerCharacter_ClearPrison(pPlayer_f);
}
}   // namespace f4m_1413c5790

// @f4 0x1413c57a0
// `GameScript::BindGameToScript'::`4'::st_Game_EnablePipboyHDRMask::Game_EnablePipboyHDRMask   bgsgamebindings.cpp:1213
namespace f4m_1413c57b0 {
extern uint8_t ImageSpaceEffectHDR_UsePipboyScreenMask;

// f_4_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask: stores the low byte of the fourth argument into the global at 0x1438c9814.
void f_4_st_Game_EnablePipboyHDRMask_Game_EnablePipboyHDRMask(int unused1, int unused2, int unused3, uint8_t value)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;
    ImageSpaceEffectHDR_UsePipboyScreenMask = value;
}
}   // namespace f4m_1413c57b0

// @f4 0x1413c57b0
// `GameScript::BindGameToScript'::`5'::st_Game_ForceDisableSSRGodraysDirLight::Game_ForceDisableSSRGodraysDirLight   bgsgamebindings.cpp:1223
namespace f4m_1413c57c0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern int DAT_146721bb0;
extern int DAT_146721f50;
extern unsigned char DAT_146721f59;
extern unsigned char DAT_146721f5a;
extern unsigned char DAT_146721f5b;

int f_5_st_Game_ForceDisableSSRGodraysDirLight_Game_ForceDisableSSRGodraysDirLight(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    DAT_146721f59 = apArg4;
    DAT_146721f5a = apArg5;
    DAT_146721f5b = apArg6;
    DAT_146721f50 = DAT_146721bb0;
    return DAT_146721bb0;
}
}   // namespace f4m_1413c57c0

// @f4 0x1413c57e0
// `GameScript::BindGameToScript'::`6'::st_Game_ForceThirdPerson::Game_ForceThirdPerson   bgsgamebindings.cpp:1224
namespace f4m_1413c57f0 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1458ceb28;
void PlayerCamera_Force3rdPerson(void*);

void f_6_st_Game_ForceThirdPerson_Game_ForceThirdPerson()
{
    PlayerCamera_Force3rdPerson(DAT_1458ceb28);
}
}   // namespace f4m_1413c57f0

// @f4 0x1413c5800
// `GameScript::BindGameToScript'::`7'::st_Game_ForceFirstPerson::Game_ForceFirstPerson   bgsgamebindings.cpp:1225
namespace f4m_1413c5810 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1458ceb28;
void PlayerCamera_Force1stPerson(void*);

void f_7_st_Game_ForceFirstPerson_Game_ForceFirstPerson()
{
    PlayerCamera_Force1stPerson(DAT_1458ceb28);
}
}   // namespace f4m_1413c5810

// @f4 0x1413c5820
// `GameScript::BindGameToScript'::`8'::st_Game_GetDifficulty::Game_GetDifficulty   bgsgamebindings.cpp:1228
namespace f4m_1413c5830 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* pPlayer_f;
void PlayerCharacter_GetDifficultyLevel(void*);

void f_8_st_Game_GetDifficulty_Game_GetDifficulty()
{
    PlayerCharacter_GetDifficultyLevel(pPlayer_f);
}
}   // namespace f4m_1413c5830

// @f4 0x1413c5840
// `GameScript::BindGameToScript'::`9'::st_Game_GetForm::Game_GetForm   bgsgamebindings.cpp:1229
namespace f4m_1413c5850 {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// f_9_st_Game_GetForm_Game_GetForm: forwards the fourth argument (numeric form ID) to TESForm::GetFormByNumericID.
TESForm* f_9_st_Game_GetForm_Game_GetForm(int unused1, int unused2, int unused3, uint32_t formID)
{
    (void)unused1;
    (void)unused2;
    (void)unused3;
    return TESForm::GetFormByNumericID(formID);
}
}   // namespace f4m_1413c5850

// @f4 0x1413c5850
// `GameScript::BindGameToScript'::`10'::st_Game_GetPlayerRadioFrequency::Game_GetPlayerRadioFrequency   bgsgamebindings.cpp:1237
namespace f4m_1413c5860 {
// Same code as 0x14019c020 (matched). Original name unknown.
void RadioManager_QCurrentPlayerFreq();

void f_10_st_Game_GetPlayerRadioFrequency_Game_GetPlayerRadioFrequency(void)
{
    RadioManager_QCurrentPlayerFreq();
    return;
}
}   // namespace f4m_1413c5860

// @f4 0x1413c5860
// `GameScript::BindGameToScript'::`11'::st_Game_InitializeMarkerDistances::Game_InitializeMarkerDistances   bgsgamebindings.cpp:1243
namespace f4m_1413c5870 {
// Same code as 0x14019c020 (matched). Original name unknown.
void HUDMenuUtils_InitializeMarkerDistances();

void f_11_st_Game_InitializeMarkerDistances_Game_InitializeMarkerDistances(void)
{
    HUDMenuUtils_InitializeMarkerDistances();
    return;
}
}   // namespace f4m_1413c5870

// @f4 0x1413c5870
// `GameScript::BindGameToScript'::`12'::st_Game_IsPlayerInRadioRange::Game_IsPlayerInRadioRange   bgsgamebindings.cpp:1255
namespace f4m_1413c5880 {
namespace RadioManager { bool IsPlayerInOuterRange(float); }

bool f_12_st_Game_IsPlayerInRadioRange_Game_IsPlayerInRadioRange(void*, void*, void*, float distance)
{
    return RadioManager::IsPlayerInOuterRange(distance);
}
}   // namespace f4m_1413c5880

// @f4 0x1413c5880
// `GameScript::BindGameToScript'::`13'::st_Game_IsPlayerListening::Game_IsPlayerListening   bgsgamebindings.cpp:1256
namespace f4m_1413c5890 {
void RadioManager_IsPlayerListening(float);

void f_13_st_Game_IsPlayerListening_Game_IsPlayerListening(void*, void*, void*, float value)
{
    RadioManager_IsPlayerListening(value);
}
}   // namespace f4m_1413c5890

// @f4 0x1413c5890
// `GameScript::BindGameToScript'::`14'::st_Game_IsPlayerRadioOn::Game_IsPlayerRadioOn   bgsgamebindings.cpp:1257
namespace f4m_1413c58a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void RadioManager_QPlayerRadioEnabled();

void f_14_st_Game_IsPlayerRadioOn_Game_IsPlayerRadioOn(void)
{
    RadioManager_QPlayerRadioEnabled();
    return;
}
}   // namespace f4m_1413c58a0

// @f4 0x1413c58a0
// `GameScript::BindGameToScript'::`15'::st_Game_IsVATSPlaybackActive::Game_IsVATSPlaybackActive   bgsgamebindings.cpp:1261
namespace f4m_1413c58b0 {
struct Record_1413c58b0 { unsigned char unknown[0x40]; unsigned state; };
extern Record_1413c58b0* DAT_1458e2a30;

bool f_15_st_Game_IsVATSPlaybackActive_Game_IsVATSPlaybackActive()
{
    return DAT_1458e2a30->state != 0;
}
}   // namespace f4m_1413c58b0

// @f4 0x1413c58c0
// `GameScript::BindGameToScript'::`16'::st_Game_PrecacheCharGen::Game_PrecacheCharGen   bgsgamebindings.cpp:1264
namespace f4m_1413c58d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void LooksMenuUtils_PreCacheCharGenData();

void f_16_st_Game_PrecacheCharGen_Game_PrecacheCharGen(void)
{
    LooksMenuUtils_PreCacheCharGenData();
    return;
}
}   // namespace f4m_1413c58d0

// @f4 0x1413c58d0
// `GameScript::BindGameToScript'::`17'::st_Game_PrecacheCharGenClear::Game_PrecacheCharGenClear   bgsgamebindings.cpp:1265
namespace f4m_1413c58e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void LooksMenuUtils_ClearCachedCharGenData();

void f_17_st_Game_PrecacheCharGenClear_Game_PrecacheCharGenClear(void)
{
    LooksMenuUtils_ClearCachedCharGenData();
    return;
}
}   // namespace f4m_1413c58e0

// @f4 0x1413c58e0
// `GameScript::BindGameToScript'::`18'::st_Game_ServeTime::Game_ServeTime   bgsgamebindings.cpp:1272
namespace f4m_1413c58f0 {
struct Service_1413c58f0;
struct Operations_1413c58f0 { void* preceding[219]; void (*invoke)(Service_1413c58f0*); };
struct Service_1413c58f0 { Operations_1413c58f0* operations; };
extern void* pPlayer_f;

void f_18_st_Game_ServeTime_Game_ServeTime()
{
    Service_1413c58f0* service = static_cast<Service_1413c58f0*>(pPlayer_f);
    service->operations->invoke(service);
}
}   // namespace f4m_1413c58f0

// @f4 0x1413c5900
// `GameScript::BindGameToScript'::`19'::st_Game_SetCameraTarget::Game_SetCameraTarget   bgsgamebindings.cpp:1273
namespace f4m_1413c5910 {
class Actor;
class PlayerCamera { public: void SetCameraTarget(Actor*); };
extern void* DAT_1458ceb28;

void f_19_st_Game_SetCameraTarget_Game_SetCameraTarget(void*, void*, void*, Actor* target)
{
    static_cast<PlayerCamera*>(DAT_1458ceb28)->SetCameraTarget(target);
}
}   // namespace f4m_1413c5910

// @f4 0x1413c5920
// `GameScript::BindGameToScript'::`20'::st_Game_SetCharGenHUDMode::Game_SetCharGenHUDMode   bgsgamebindings.cpp:1274
namespace f4m_1413c5930 {
void SendHUDMessage_SetCharGenHUDMode(unsigned);

void f_20_st_Game_SetCharGenHUDMode_Game_SetCharGenHUDMode(void*, void*, void*, unsigned value)
{
    SendHUDMessage_SetCharGenHUDMode(value);
}
}   // namespace f4m_1413c5930

// @f4 0x1413c5930
// `GameScript::BindGameToScript'::`21'::st_Game_SetInChargen::Game_SetInChargen   bgsgamebindings.cpp:1275
namespace f4m_1413c5940 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413c5940;
struct Object2_1413c5940;
struct Object3_1413c5940;

struct Object_1413c5940
{
    uint8_t pad0[0xcf2];
    unsigned char mcf2; // +0xcf2
};

struct Object2_1413c5940
{
    unsigned char m0; // +0x0
};

struct Object3_1413c5940
{
    unsigned char m0; // +0x0
};

extern Object_1413c5940* pPlayer_f;

Object2_1413c5940* f_21_st_Game_SetInChargen_Game_SetInChargen(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    Object2_1413c5940* value3;
    if (apArg4 != 0)
    {
        Object2_1413c5940* sub = (Object2_1413c5940*)&pPlayer_f->mcf2;
        sub->m0 |= 1;
        value3 = sub;
    }
    else
    {
        Object3_1413c5940* sub2 = (Object3_1413c5940*)&pPlayer_f->mcf2;
        sub2->m0 &= -2;
        value3 = (Object2_1413c5940*)sub2;
    }
    if (apArg5 != 0)
    {
        value3->m0 |= 2;
    }
    else
    {
        value3->m0 &= -3;
    }
    if (apArg6 != 0)
    {
        value3->m0 |= 4;
        return value3;
    }
    value3->m0 &= -5;
    return value3;
}
}   // namespace f4m_1413c5940

// @f4 0x1413c5970
// `GameScript::BindGameToScript'::`22'::st_Game_ShowPerkVaultBoyOnHUD::Game_ShowPerkVaultBoyOnHUD   bgsgamebindings.cpp:1276
namespace f4m_1413c5980 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

void SendHUDMessage_ShowPerkVaultBoyOnHUD(void*, void*, void*, void*);

void f_22_st_Game_ShowPerkVaultBoyOnHUD_Game_ShowPerkVaultBoyOnHUD(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    SendHUDMessage_ShowPerkVaultBoyOnHUD(apArg4, apArg5, apArg3, apArg4);
}
}   // namespace f4m_1413c5980

// @f4 0x1413c5990
// `GameScript::BindGameToScript'::`23'::st_Game_SetInsideMemoryHUDMode::Game_SetInsideMemoryHUDMode   bgsgamebindings.cpp:1277
namespace f4m_1413c59a0 {
namespace SendHUDMessage { void SetInsideMemoryHUDMode(bool); }

void f_23_st_Game_SetInsideMemoryHUDMode_Game_SetInsideMemoryHUDMode(void*, void*, void*, bool enabled)
{
    SendHUDMessage::SetInsideMemoryHUDMode(enabled);
}
}   // namespace f4m_1413c59a0

// @f4 0x1413c59a0
// `GameScript::BindGameToScript'::`24'::st_Game_SetPlayerAIDriven::Game_SetPlayerAIDriven   bgsgamebindings.cpp:1278
namespace f4m_1413c59b0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* pPlayer_f;
void PlayerCharacter_SetAIControlledPackage(void*, int);

void f_24_st_Game_SetPlayerAIDriven_Game_SetPlayerAIDriven(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4)
{
    PlayerCharacter_SetAIControlledPackage(pPlayer_f, apArg4);
}
}   // namespace f4m_1413c59b0

// @f4 0x1413c59c0
// `GameScript::BindGameToScript'::`25'::st_Game_SetPlayerOnElevator::Game_SetPlayerOnElevator   bgsgamebindings.cpp:1279
namespace f4m_1413c59d0 {
void PlayerCharacter_SetOnElevator(void*, bool);
extern void* pPlayer_f;

void f_25_st_Game_SetPlayerOnElevator_Game_SetPlayerOnElevator(void*, void*, void*, bool enabled)
{
    PlayerCharacter_SetOnElevator(pPlayer_f, enabled);
}
}   // namespace f4m_1413c59d0

// @f4 0x1413c59e0
// `GameScript::BindGameToScript'::`26'::st_Game_SetPlayerRadioFrequency::Game_SetPlayerRadioFrequency   bgsgamebindings.cpp:1280
namespace f4m_1413c59f0 {
namespace RadioManager { void TunePlayerRadio(float, bool); }

void f_26_st_Game_SetPlayerRadioFrequency_Game_SetPlayerRadioFrequency(void*, void*, void*, float frequency)
{
    RadioManager::TunePlayerRadio(frequency, false);
}
}   // namespace f4m_1413c59f0

// @f4 0x1413c59f0
// `GameScript::BindGameToScript'::`27'::st_Game_SetPlayerReportCrime::Game_SetPlayerReportCrime   bgsgamebindings.cpp:1281
namespace f4m_1413c5a00 {
void PlayerCharacter_SetReportCrime(void*, bool);
extern void* pPlayer_f;

void f_27_st_Game_SetPlayerReportCrime_Game_SetPlayerReportCrime(void*, void*, void*, bool enabled)
{
    PlayerCharacter_SetReportCrime(pPlayer_f, enabled);
}
}   // namespace f4m_1413c5a00

// @f4 0x1413c5a10
// `GameScript::BindGameToScript'::`28'::st_Game_ShowFatigueWarningOnHUD::Game_ShowFatigueWarningOnHUD   bgsgamebindings.cpp:1285
namespace f4m_1413c5a20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void SendHUDMessage_ShowFatigueWarningOnHUD();

void f_28_st_Game_ShowFatigueWarningOnHUD_Game_ShowFatigueWarningOnHUD(void)
{
    SendHUDMessage_ShowFatigueWarningOnHUD();
    return;
}
}   // namespace f4m_1413c5a20

// @f4 0x1413c5a20
// `GameScript::BindGameToScript'::`29'::st_Game_ShowTitleSequenceMenu::Game_ShowTitleSequenceMenu   bgsgamebindings.cpp:1286
namespace f4m_1413c5a30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void TitleSequenceMenu_ShowTitleSequenceMenu();

void f_29_st_Game_ShowTitleSequenceMenu_Game_ShowTitleSequenceMenu(void)
{
    TitleSequenceMenu_ShowTitleSequenceMenu();
    return;
}
}   // namespace f4m_1413c5a30

// @f4 0x1413c5a30
// `GameScript::BindGameToScript'::`30'::st_Game_HideTitleSequenceMenu::Game_HideTitleSequenceMenu   bgsgamebindings.cpp:1287
namespace f4m_1413c5a40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void TitleSequenceMenu_HideTitleSequenceMenu();

void f_30_st_Game_HideTitleSequenceMenu_Game_HideTitleSequenceMenu(void)
{
    TitleSequenceMenu_HideTitleSequenceMenu();
    return;
}
}   // namespace f4m_1413c5a40

// @f4 0x1413c5a40
// `GameScript::BindGameToScript'::`31'::st_Game_StartTitleSequence::Game_StartTitleSequence   bgsgamebindings.cpp:1288
namespace f4m_1413c5a50 {
void TitleSequenceMenu_StartSequence(void*);

void f_31_st_Game_StartTitleSequence_Game_StartTitleSequence(void*, void*, void*, void* value)
{
    TitleSequenceMenu_StartSequence(value);
}
}   // namespace f4m_1413c5a50

// @f4 0x1413c5a50
// `GameScript::BindGameToScript'::`32'::st_Game_ShowPipboyBootSequence::Game_ShowPipboyBootSequence   bgsgamebindings.cpp:1289
namespace f4m_1413c5a60 {
void GenericMenu_ShowPipboyBootSequence(void*);

void f_32_st_Game_ShowPipboyBootSequence_Game_ShowPipboyBootSequence(void*, void*, void*, void* value)
{
    GenericMenu_ShowPipboyBootSequence(value);
}
}   // namespace f4m_1413c5a60

// @f4 0x1413c5a60
// `GameScript::BindGameToScript'::`33'::st_Game_ShowPipboyPlugin::Game_ShowPipboyPlugin   bgsgamebindings.cpp:1290
namespace f4m_1413c5a70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void GenericMenu_ShowPipboyPlugin();

void f_33_st_Game_ShowPipboyPlugin_Game_ShowPipboyPlugin(void)
{
    GenericMenu_ShowPipboyPlugin();
    return;
}
}   // namespace f4m_1413c5a70

// @f4 0x1413c5a70
// `GameScript::BindGameToScript'::`34'::st_Game_ShowRaceMenu::Game_ShowRaceMenu   bgsgamebindings.cpp:1291
namespace f4m_1413c5a80 {
class TESObjectREFR;
namespace LooksMenuUtils { void ShowLooksMenu(TESObjectREFR*, unsigned, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*); }

void f_34_st_Game_ShowRaceMenu_Game_ShowRaceMenu(void*, void*, void*, TESObjectREFR* target, unsigned mode, TESObjectREFR* first, TESObjectREFR* second, TESObjectREFR* third)
{
    LooksMenuUtils::ShowLooksMenu(target, mode, first, second, third);
}
}   // namespace f4m_1413c5a80

// @f4 0x1413c5aa0
// `GameScript::BindGameToScript'::`35'::st_Game_ShowSPECIALMenu::Game_ShowSPECIALMenu   bgsgamebindings.cpp:1292
namespace f4m_1413c5ab0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void nsSPECIALMenu_ShowMenu();

void f_35_st_Game_ShowSPECIALMenu_Game_ShowSPECIALMenu(void)
{
    nsSPECIALMenu_ShowMenu();
    return;
}
}   // namespace f4m_1413c5ab0

// @f4 0x1413c5ab0
// `GameScript::BindGameToScript'::`36'::st_Game_ShowTrainingMenu::Game_ShowTrainingMenu   bgsgamebindings.cpp:1293
namespace f4m_1413c5ac0 {
void UIUtils_ShowTrainingMenu(void*);

void f_36_st_Game_ShowTrainingMenu_Game_ShowTrainingMenu(void*, void*, void*, void* value)
{
    UIUtils_ShowTrainingMenu(value);
}
}   // namespace f4m_1413c5ac0

// @f4 0x1413c5ac0
// `GameScript::BindGameToScript'::`37'::st_Game_TriggerScreenBlood::Game_TriggerScreenBlood   bgsgamebindings.cpp:1294
namespace f4m_1413c5ad0 {
enum ScreenSplatterType { DefaultSplatter = 0 };
class ScreenSplatter { public: static void Activate(unsigned, float, ScreenSplatterType); };

void f_37_st_Game_TriggerScreenBlood_Game_TriggerScreenBlood(void*, void*, void*, unsigned count)
{
    ScreenSplatter::Activate(count, 0.0f, DefaultSplatter);
}
}   // namespace f4m_1413c5ad0

// @f4 0x1413c5ae0
// `GameScript::BindGameToScript'::`38'::st_Game_StartDialogueCameraOrCenterOnTarget::Game_StartDialogueCameraOrCenterOnTarget   bgsgamebindings.cpp:1296
namespace f4m_1413c5af0 {
class TESObjectREFR;
namespace BSScript { class IVirtualMachine; }

class PlayerCharacter
{
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* apTarget);
};

extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript
{
// src: reasoned name, the native Game.StartDialogueCameraOrCenterOnTarget
void st_Game_StartDialogueCameraOrCenterOnTarget(BSScript::IVirtualMachine*, unsigned int, void*, TESObjectREFR* apTarget)
{
    pPlayer->StartDialogueCameraOrCenterOnTarget(apTarget);
}
}
}   // namespace f4m_1413c5af0

// @f4 0x1413c5b00
// `GameScript::BindGameToScript'::`39'::st_Game_StopDialogueCamera::Game_StopDialogueCamera   bgsgamebindings.cpp:1297
namespace f4m_1413c5b10 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* pPlayer_f;
void PlayerCharacter_StopDialogueCamera(void*, int, int, unsigned char);

void f_39_st_Game_StopDialogueCamera_Game_StopDialogueCamera(void* apArg1, void* apArg2, void* apArg3, unsigned char apArg4, unsigned char apArg5)
{
    PlayerCharacter_StopDialogueCamera(pPlayer_f, apArg4, apArg5, apArg4);
}
}   // namespace f4m_1413c5b10

// @f4 0x1413c5b20
// `GameScript::BindGameToScript'::`40'::st_Game_TurnPlayerRadioOn::Game_TurnPlayerRadioOn   bgsgamebindings.cpp:1298
namespace f4m_1413c5b30 {
namespace RadioManager { void EnablePlayerRadio(bool, bool); }

void f_40_st_Game_TurnPlayerRadioOn_Game_TurnPlayerRadioOn(void*, void*, void*, bool enabled)
{
    RadioManager::EnablePlayerRadio(enabled, true);
}
}   // namespace f4m_1413c5b30

// @f4 0x1413c5b40
// `GameScript::BindGameToScript'::`41'::st_Game_UsingGamepad::Game_UsingGamepad   bgsgamebindings.cpp:1299
namespace f4m_1413c5b50 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_145a5f668;
void BSInputDeviceManager_QUsingGamepad(void*);

void f_41_st_Game_UsingGamepad_Game_UsingGamepad()
{
    BSInputDeviceManager_QUsingGamepad(DAT_145a5f668);
}
}   // namespace f4m_1413c5b50

// @f4 0x1413c5b70
// <lambda_c9b04b667951b72c68e3d5e2c9a635d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413c5b80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_c9b04b66_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1413c5b80

// @f4 0x1413c5bf0
// <lambda_64e8d56be81e832d762937d7346b9285>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413c5c00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_64e8d56b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413c5c00

// @f4 0x1413c5c80
// <lambda_4621e94e44b8c5d36bfb79bee303f232>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413c5c90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4621e94e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413c5c90

// @f4 0x1413c5ca0
// <lambda_4621e94e44b8c5d36bfb79bee303f232>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413c5cb0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_4621e94e(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413c5cb0

// @f4 0x1413c5d10
// <lambda_e164cd1f3f27e2796038df472e863fcc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413c5d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e164cd1f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413c5d20

// @f4 0x1413c5d60
// <lambda_e164cd1f3f27e2796038df472e863fcc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413c5d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e164cd1f(ManagedObject* const& object)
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
}   // namespace f4m_1413c5d70

// @f4 0x1413c5e00
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_1413c5e10 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1413c5e10

// @f4 0x1413c6260
// BSScript::Internal::CreateVarFromValue<Actor>   bsscripttypetraitsobject.inl:44
namespace f4m_1413c6270 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_2(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_2(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x41, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_2(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1413c6270

// @f4 0x1413c66e0
// <lambda_4878ac00759a56596db9a320cd4fd109>::operator()   aiprocess.h:1441
namespace f4m_1413c66f0 {
// src: modding community (TESForm_1413c66f0, formType at 0x1A)
struct TESForm_1413c66f0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1413c66f0* const& form);

struct FormTypeFilter_1413c66f0
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_4878ac00_op_call(const FormTypeFilter_1413c66f0* filter, TESForm_1413c66f0* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1413c66f0

// @f4 0x1413c6720
// <lambda_d8d2699462cb854dc0c362e3f3d58b11>::operator()   aiprocess.h:1453
namespace f4m_1413c6730 {
void BSTArray_Add_2(void* apArg1);

int lambda_d8d26994_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1413c6730

// @f4 0x1413c6740
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_1413c6750 {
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
}   // namespace f4m_1413c6750

// @f4 0x1413c6810
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_1413c6820 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_1413c6820 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_1413c6820* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_1413c6820 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_3(Owner* owner, void* key, Container* container, RegistryEx_1413c6820* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_1413c6820

// @f4 0x1413c68e0
// BSScript::Internal::BindCObject<Actor>   bsscripttypetraitsobject.inl:21
namespace f4m_1413c68f0 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_2(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1413c68f0

// @f4 0x1413c69b0
// BSScript::Internal::BindCObject<ActorValueInfo>   bsscripttypetraitsobject.inl:21
namespace f4m_1413c69c0 {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct _1413c69c0_Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct _1413c69c0_Holder {
    void* f00;
    _1413c69c0_Ref* ref;
};

struct _1413c69c0_Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct _1413c69c0_Target {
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
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(_1413c69c0_Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct _1413c69c0_Self {
    _1413c69c0_Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, _1413c69c0_Ctx* ctx, _1413c69c0_Target* tgt);
};

void __fastcall _1413c69c0_Self::ApplyValue(void* key, _1413c69c0_Ctx* ctx, _1413c69c0_Target* tgt) {
    _1413c69c0_Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x62, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace f4m_1413c69c0

// @f4 0x1413c6aa0
// <lambda_f503639351d6d28e358504451ef6d30c>::operator()   aiprocess.h:1441
namespace f4m_1413c6ab0 {
struct Form_1413c6ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413c6ab0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1413c6ab0** form);

struct Functor_1413c6ab0
{
    const uint8_t* formType;
    Collector_1413c6ab0** collector;

    uint32_t operator()(Form_1413c6ab0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_f5036393_op_call(Functor_1413c6ab0* self, Form_1413c6ab0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413c6ab0

// @f4 0x1413c6af0
// AddUnique<Actor *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1413c6b00 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1413c6b00

// @f4 0x1413c6ba0
// Find<Actor *,ArrayEqualFunctor<Actor *,Actor *>,BSScrapArrayAllocator,Actor *>   bstarrayalg.h:197
namespace f4m_1413c6bb0 {
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int Find_f(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_f(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}
}   // namespace f4m_1413c6bb0

// @f4 0x1413c6bf0
// Find<Actor *,BSScrapArrayAllocator,Actor *>   bstarrayalg.h:220
namespace f4m_1413c6c00 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1413c6c00

// @f4 0x1413c6c40
// TESDataHandler::ForEachFormOfType<<lambda_94d793a72c0e8ed00245637cb3e34e45> >   tesdatahandler.h:413
namespace f4m_1413c6c50 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_94d793a7_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_94d793a7_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1413c6c50

// @f4 0x1413c6cb0
// BGSListForm::ForEachInList<<lambda_0f6520bfdc8cd5f68d9cfa588e5a63f4> >   bgslistform.h:75
namespace f4m_1413c6cc0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1413c6cc0ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1413c6cc0Functor {
    const void* const* vtable;
    Unknown1413c6cc0ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown1413c6cc0ScrapArray : public Unknown1413c6cc0ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown1413c6cc0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown1413c6cc0Lambda {
    Unknown1413c6cc0ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown1413c6cc0Iterator {
public:
    explicit Unknown1413c6cc0Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1413c6cc0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1413c6cc0Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1413c6cc0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1413c6cc0Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1413c6cc0Iterator(first);
    }
    Unknown1413c6cc0Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1413c6cc0Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6cc0 (BGSListForm::ForEachInList<lambda>)
    void BGSListForm_ForEachInList(const Unknown1413c6cc0Lambda& arFunc);

    Unknown1413c6cc0Array arrayOfForms;
};

void BGSListForm::BGSListForm_ForEachInList(const Unknown1413c6cc0Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            arFunc.rForms.Add(apForm);
        }
    }
}
}   // namespace f4m_1413c6cc0

// @f4 0x1413c6d80
// BGSListForm::ForEachInList<<lambda_81d0e4615226dae277379e79ff06c119> >   bgslistform.h:75
namespace f4m_1413c6d90 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1413c6d90ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1413c6d90Functor {
    const void* const* vtable;
    Unknown1413c6d90ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown1413c6d90ScrapArray : public Unknown1413c6d90ScrapAllocator, public BSTArrayBase {
public:

    void Add(TESForm* const& item)
    {
        Unknown1413c6d90Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
    }
};

// The lambda's captures: the array each matching form is added to.
struct Unknown1413c6d90Lambda {
    Unknown1413c6d90ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown1413c6d90Iterator {
public:
    explicit Unknown1413c6d90Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown1413c6d90Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1413c6d90Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1413c6d90Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1413c6d90Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1413c6d90Iterator(first);
    }
    Unknown1413c6d90Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1413c6d90Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1413c6d90 (BGSListForm::ForEachInList<lambda>)
    void BGSListForm_ForEachInList_2(const Unknown1413c6d90Lambda& arFunc);

    Unknown1413c6d90Array arrayOfForms;
};

void BGSListForm::BGSListForm_ForEachInList_2(const Unknown1413c6d90Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            arFunc.rForms.Add(apForm);
        }
    }
}


}   // namespace f4m_1413c6d90

// @f4 0x1413c74b0
// BSStorage::Read<bool>   bsstorage.h:177
namespace f4m_1413c74c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read(char* arg0, char* arg1)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(arg0))[4](arg0, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *reinterpret_cast<uint8_t*>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1413c74c0

// @f4 0x1413c74e0
// BSScrapArray<TESBoundObject *>::BSScrapArray<TESBoundObject *>   bsscraparray.inl:35
namespace f4m_1413c74f0 {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESBoundObject*>: a BSTArray<TESBoundObject*, BSScrapArrayAllocator>.
class TESBoundObjectPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapArray* TESBoundObjectPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(TESBoundObject*));
    return this;
}
}   // namespace f4m_1413c74f0

// @f4 0x1413c7550
// BSScrapArray<NiPointer<Actor> >::BSScrapArray<NiPointer<Actor> >   bsscraparray.inl:23
namespace f4m_1413c7560 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1413c7560

// @f4 0x1413c7580
// BSTArray<TESBoundObject *,BSScrapArrayAllocator>::BSTArray<TESBoundObject *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1413c7590 {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
class TESBoundObjectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapBSTArray* TESBoundObjectPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(TESBoundObject*));
    return this;
}
}   // namespace f4m_1413c7590

// @f4 0x1413c75f0
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1413c7600 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1413c7600

// @f4 0x1413c7620
// BSScript::Internal::CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >::CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >   bsscripterrorlogger.h:159
namespace f4m_1413c7630 {
extern char DAT_142d9f340;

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
    object->vtable = &DAT_142d9f340;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413c7630

// @f4 0x1413c7660
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>   bgsgamescriptdelayfunctor.h:131
namespace f4m_1413c7670 {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d9ce98[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

void GameScript_DelayFunctorFactory_RegisterFactory(uint32_t functorType, PlayBinkFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (constructor: vtable store, then registers the factory)
PlayBinkFunctorFactory* PlayBinkFunctorFactory_Construct(PlayBinkFunctorFactory* factory)
{
    factory->vtable = DAT_142d9ce98;
    GameScript_DelayFunctorFactory_RegisterFactory(0x19, factory);
    return factory;
}
}   // namespace f4m_1413c7670

// @f4 0x1413c7690
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::NativeFunction0<BSScript::StaticFunctionTag,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c76a0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext_1413c76a0
{
    explicit ScopedMemoryContext_1413c76a0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1413c76a0() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    struct StaticFunctionTag;

    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is NF_util_NativeFunctionBase_ctor.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction0@UStaticFunctionTag@BSScript@@H@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) of a static function under memory context 0x12.
template <>
BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::NativeFunction0(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, true, 0), callback(function)
{
    ScopedMemoryContext_1413c76a0 context(0x12);
    returnType = TypeInfo(3);
}
}   // namespace f4m_1413c76a0

// @f4 0x1413c7710
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,float>::NativeFunction0<BSScript::StaticFunctionTag,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7720 {
extern __declspec(thread) uint32_t etMemContextS;
extern const void* const DAT_142d9df48; // BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedThreadContext() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript {

struct StaticFunctionTag {
};

class NativeFunctionBase;
}

void NF_util_NativeFunctionBase_ctor(BSScript::NativeFunctionBase* function, const char* name, const char* className, bool isStatic,
                   uint32_t paramCount);

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// The base of native script functions; its constructor is out of line.
class NativeFunctionBase
{
public:
    NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t paramCount)
    {
        NF_util_NativeFunctionBase_ctor(this, name, className, isStatic, paramCount);
    }

    const void* vtable;
    char header[0x20];
    TypeInfo returnType;
    char parameters[0x20];
};

// NativeFunction0<StaticFunctionTag, float>: a static native function with no parameters returning a float.
class StaticFloatNativeFunction0 : public NativeFunctionBase
{
public:
    typedef float (*Callback)(StaticFunctionTag* base);

    StaticFloatNativeFunction0(const char* name, const char* className, Callback callback);

    Callback callback;
};

// src: RTTI (BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable); float is script type 4
StaticFloatNativeFunction0::StaticFloatNativeFunction0(const char* name, const char* className, Callback callback)
    : NativeFunctionBase(name, className, true, 0), callback(callback)
{
    vtable = &DAT_142d9df48;
    ScopedThreadContext scope(etMemContextS);
    returnType = TypeInfo(4);
}
}
}   // namespace f4m_1413c7720

// @f4 0x1413c7ac0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::NativeFunction0<BSScript::StaticFunctionTag,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7ad0 {
struct StaticFunctionTag;
typedef bool (*StaticBoolCallback)(StaticFunctionTag*);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetBool()
    {
        rawType = 5;
    }
};

struct NativeArgument;

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    ScriptType resultType;
    NativeArgument* arguments;
    uint32_t argumentCapacity;
    uint32_t argumentCount;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t flags;
    const char* documentation;
    StaticBoolCallback callback;
};

extern const void* DAT_142d9e2b8[];
extern __declspec(thread) int32_t etMemContextS;

void NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* className,
                   bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = etMemContextS;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* function, const char* name,
                              const char* className, StaticBoolCallback callback)
{
    NF_util_NativeFunctionBase_ctor(function, name, className, true, 0);
    function->callback = callback;
    function->vtable = DAT_142d9e2b8;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetBool();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace f4m_1413c7ad0

// @f4 0x1413c7b40
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7b50 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9db18[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9db18;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7b50

// @f4 0x1413c7be0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,unsigned int,unsigned int>::NativeFunction1<BSScript::StaticFunctionTag,unsigned int,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7bf0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e028[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e028;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7bf0

// @f4 0x1413c7c80
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::NativeFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7c90 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9da38[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_3(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9da38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7c90

// @f4 0x1413c7e30
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,BSFixedString,BSFixedString const &>::NativeFunction1<BSScript::StaticFunctionTag,BSFixedString,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7e40 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9dbf8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9dbf8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7e40

// @f4 0x1413c7ed0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::NativeFunction1<BSScript::StaticFunctionTag,void,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7ee0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9d0d8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_5(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9d0d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7ee0

// @f4 0x1413c7f70
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c7f80 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e608[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_6(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e608;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7f80

// @f4 0x1413c8010
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::NativeFunction1<BSScript::StaticFunctionTag,void,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8020 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9eba8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_7(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9eba8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c8020

// @f4 0x1413c81b0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::NativeFunction1<BSScript::StaticFunctionTag,bool,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c81c0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e4c8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_8(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e4c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c81c0

// @f4 0x1413c8370
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8380 {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, int32_t);

struct ScriptType {
    enum PrimitiveKind { kNone = 0, kString = 2, kInteger = 3 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    ScriptType type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const DAT_142d9e1c8[];
extern __declspec(thread) int32_t etMemContextS;

void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction* function, const char* name,
    const char* scriptClass, ScriptCallback callback)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 2);
    function->callback = callback;
    function->dispatch = DAT_142d9e1c8;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(ScriptType::kNone);
    function->arguments[0].type = ScriptType(ScriptType::kString);
    function->arguments[1].type = ScriptType(ScriptType::kInteger);
    context.Leave();
    return function;
}
}   // namespace f4m_1413c8380

// @f4 0x1413c8420
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8430 {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, float);

struct ScriptType {
    enum PrimitiveKind { kNone = 0, kString = 2, kFloat = 4 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    ScriptType type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const DAT_142d9d1b8[];
extern __declspec(thread) int32_t etMemContextS;

void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = etMemContextS;
        etMemContextS = next;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction2_ctor_2(NativeFunction* function, const char* name,
    const char* scriptClass, ScriptCallback callback)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 2);
    function->callback = callback;
    function->dispatch = DAT_142d9d1b8;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(ScriptType::kNone);
    function->arguments[0].type = ScriptType(ScriptType::kString);
    function->arguments[1].type = ScriptType(ScriptType::kFloat);
    context.Leave();
    return function;
}
}   // namespace f4m_1413c8430

// @f4 0x1413c85f0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8600 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e8d8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_3(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e8d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8600

// @f4 0x1413c8950
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8960 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f0c8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_4(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9f0c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8960

// @f4 0x1413c8a00
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8a10 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9ed88[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9ed88;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c8a10

// @f4 0x1413c8c20
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c8c30 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9d698[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9d698;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8c30

// @f4 0x1413c8ff0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c9000 {
class TESForm;
class TESObjectREFR;
namespace BSScript { struct StaticFunctionTag; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(IVirtualMachine*, unsigned, ObjectTypePtr&);
};
class IVirtualMachine {
public:
    VMMethods* methods;
};
enum FormType { Form = 0, Reference = 64 };
enum ScriptType { Object = 1, Float = 4 };

template<FormType Form> inline TypeInfo formType(IVirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch DAT_142d9d398;
extern void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool, unsigned) throw();

template<class Base, class R, class A0, class A1, class A2, class A3, class A4>
class NativeFunction5 : public NativeFunction {
public:
    typedef R (*Callback)(IVirtualMachine*, unsigned, void*, A0, A1, A2, A3, A4);
    Callback callback;
    NativeFunction5(const char*, const char*, Callback, const BSTSmartPointer<IVirtualMachine>&);
};

template<>
// src: PC_PDB_2019 0x1413c9000
NativeFunction5<StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::NativeFunction5(
    const char* asName, const char* asObjName, Callback apStub, const BSTSmartPointer<IVirtualMachine>& apVM) {
    NF_util_NativeFunctionBase_ctor(this, asName, asObjName, true, 5);
    dispatch = &DAT_142d9d398;
    callback = apStub;
    MemoryContext context(18);
    result = formType<Reference>(apVM.ptr);
    parameters.entries[0].type = formType<Form>(apVM.ptr);
    parameters.entries[1].type = TypeInfo(Float);
    parameters.entries[2].type = TypeInfo(Float);
    parameters.entries[3].type = TypeInfo(Float);
    parameters.entries[4].type = TypeInfo(Float);
    context.restore();
}
}
}   // namespace f4m_1413c9000

// @f4 0x1413c9190
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR *,unsigned int,TESObjectREFR *,TESObjectREFR *,TESObjectREFR *>::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c91a0 {
class TESObjectREFR;
namespace BSScript { struct StaticFunctionTag; }
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo BSScript_TypeInfo_ctor(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Reference = 64 };
enum ScriptType { None = 0, Object = 1, Integer = 3 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        BSScript_TypeInfo_ctor(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef void (*Callback)(BSScript::StaticFunctionTag*, TESObjectREFR*, unsigned, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*);
    Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch DAT_142d9eee8;
extern void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* BSScript_NativeFunction5_ctor(NativeFunction* function, const char* name, const char* object,
                        NativeFunction::Callback callback, VirtualMachine** vm) {
    NF_util_NativeFunctionBase_ctor(function, name, object, true, 5);
    function->dispatch = &DAT_142d9eee8;
    function->callback = callback;
    MemoryContext context(18);
    function->result = TypeInfo(None);
    function->parameters.entries[0].type = formType<Reference>(*vm);
    function->parameters.entries[1].type = TypeInfo(Integer);
    function->parameters.entries[2].type = formType<Reference>(*vm);
    function->parameters.entries[3].type = formType<Reference>(*vm);
    function->parameters.entries[4].type = formType<Reference>(*vm);
    context.restore();
    return function;
}
}   // namespace f4m_1413c91a0

// @f4 0x1413c93d0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c93e0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9d2c8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction5_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 5);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9d2c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(4);
		kArray[4].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c93e0

// @f4 0x1413c94d0
// BSScript::NativeFunction6<BSScript::StaticFunctionTag,bool,BSFixedString const &,bool,bool,bool,bool,bool>::NativeFunction6<BSScript::StaticFunctionTag,bool,BSFixedString const &,bool,bool,bool,bool,b   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413c94e0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e6c8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction6_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e6c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
		kArray[3].kType = TypeInfo(5);
		kArray[4].kType = TypeInfo(5);
		kArray[5].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c94e0

// @f4 0x1413c95f0
// BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag,void,BSFixedString const &,bool,bool,bool,bool,bool>::NativeLatentFunction6<BSScript::StaticFunctionTag,void,BSFixedString const &,bool,bool   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413c9600 {
class BSFixedString;

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is BSScript_NativeFunction6_ctor.
    class NativeLatentFunctionBase_FUN_1413c94e0
    {
    public:
        NativeLatentFunctionBase_FUN_1413c94e0(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_FUN_1413c94e0();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6>
    class NativeLatentFunction6 : public NativeLatentFunctionBase_FUN_1413c94e0
    {
    public:
        NativeLatentFunction6(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction6();
    };
}

template <>
BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag, void, const BSFixedString&, bool, bool, bool, bool, bool>::NativeLatentFunction6(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_FUN_1413c94e0(name, className, parameterCount, extra)
{
    extra = TypeInfo(0);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace f4m_1413c9600

// @f4 0x1413c9660
// nsPlayBinkMenu::InitData::InitData   playbinkmenu.h:48
namespace f4m_1413c9670 {
struct Object
{
	char pad00[0x8];
	unsigned int u8;
};
void BSFixedString_ctor(Object* apThis);

Object* nsPlayBinkMenu_InitData_ctor(Object* apThis)
{
	BSFixedString_ctor(apThis);
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1413c9670

// @f4 0x1413c97c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >::~CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >
namespace f4m_1413c97d0 {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void Internal_CachedErrorMessageImpl_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace f4m_1413c97d0

// @f4 0x1413c97e0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>::~ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>   bgsgamescriptdelayfunctor.h:132
namespace f4m_1413c97f0 {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d9ce98[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (destructor: unregisters the type, then the base destructor)
void PlayBinkFunctorFactory_Destruct(PlayBinkFunctorFactory* factory)
{
    factory->vtable = DAT_142d9ce98;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(factory);
}
}   // namespace f4m_1413c97f0

// @f4 0x1413c9a50
// GameScript::`anonymous namespace'::PlayBinkFunctor::~PlayBinkFunctor
namespace f4m_1413c9a60 {
void BSFixedString_dtor(char*);
void GameScript_DelayFunctor_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_PlayBinkFunctor_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    BSFixedString_dtor((arg0 + 0x10));
    GameScript_DelayFunctor_dtor(arg0);
}
}   // namespace f4m_1413c9a60

// @f4 0x1413c9aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >::`scalar deleting destructor'
namespace f4m_1413c9ab0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5d7495b6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5d7495b6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5d7495b6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5d7495b6* CachedErrorMessageImpl_5d7495b6::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413c9ab0

// @f4 0x1413c9b10
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>::`scalar deleting destructor'
namespace f4m_1413c9b20 {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d9ce98[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25>, virtual slot 0 (scalar deleting destructor)
PlayBinkFunctorFactory* PlayBinkFunctorFactory_ScalarDeletingDestructor(PlayBinkFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142d9ce98;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413c9b20

// @f4 0x1413c9b80
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::`scalar deleting destructor'
namespace f4m_1413c9b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9b90

// @f4 0x1413c9be0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,float>::`scalar deleting destructor'
namespace f4m_1413c9bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9bf0

// @f4 0x1413c9c40
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,Actor *>::`scalar deleting destructor'
namespace f4m_1413c9c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9c50

// @f4 0x1413c9ca0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413c9cb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9cb0

// @f4 0x1413c9d00
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,ActorValueInfo const *>::`scalar deleting destructor'
namespace f4m_1413c9d10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9d10

// @f4 0x1413c9d60
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSScript::ArrayWrapper<Actor *> >::`scalar deleting destructor'
namespace f4m_1413c9d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9d70

// @f4 0x1413c9dc0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::`scalar deleting destructor'
namespace f4m_1413c9dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9dd0

// @f4 0x1413c9e20
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413c9e30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9e30

// @f4 0x1413c9e80
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,unsigned int,unsigned int>::`scalar deleting destructor'
namespace f4m_1413c9e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9e90

// @f4 0x1413c9ee0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413c9ef0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9ef0

// @f4 0x1413c9f40
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,TESForm *,int>::`scalar deleting destructor'
namespace f4m_1413c9f50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9f50

// @f4 0x1413c9fa0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,BSFixedString,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413c9fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413c9fb0

// @f4 0x1413ca000
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::`scalar deleting destructor'
namespace f4m_1413ca010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca010

// @f4 0x1413ca060
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::`scalar deleting destructor'
namespace f4m_1413ca070 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca070

// @f4 0x1413ca0c0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::`scalar deleting destructor'
namespace f4m_1413ca0d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_destructor_8(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_destructor_8(uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413ca0d0

// @f4 0x1413ca120
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,Actor *>::`scalar deleting destructor'
namespace f4m_1413ca130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_9(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca130

// @f4 0x1413ca180
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::`scalar deleting destructor'
namespace f4m_1413ca190 {
struct MemoryManager1413ca190;
extern MemoryManager1413ca190 DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager1413ca190* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager1413ca190* pool, void* block, int flags);
void NF_util_NativeFunctionBase_dtor(void* object);

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the heap)
void* ScalarDeletingDestructor1413ca190(void* object, unsigned int flags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413ca190

// @f4 0x1413ca1e0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,TESForm *,unsigned int,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413ca1f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca1f0

// @f4 0x1413ca240
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>::`scalar deleting destructor'
namespace f4m_1413ca250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca250

// @f4 0x1413ca2a0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>::`scalar deleting destructor'
namespace f4m_1413ca2b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca2b0

// @f4 0x1413ca300
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BGSSoundDescriptorForm *>::`scalar deleting destructor'
namespace f4m_1413ca310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_4(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca310

// @f4 0x1413ca360
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::`scalar deleting destructor'
namespace f4m_1413ca370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca370

// @f4 0x1413ca3c0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,ActorValueInfo *,unsigned int>::`scalar deleting destructor'
namespace f4m_1413ca3d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca3d0

// @f4 0x1413ca420
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BGSCameraShot *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413ca430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_7(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca430

// @f4 0x1413ca480
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ca490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_8(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca490

// @f4 0x1413ca4e0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::`scalar deleting destructor'
namespace f4m_1413ca4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca4f0

// @f4 0x1413ca540
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,TESObjectREFR *,float,float>::`scalar deleting destructor'
namespace f4m_1413ca550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca550

// @f4 0x1413ca5a0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ca5b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca5b0

// @f4 0x1413ca600
// BSScript::NativeFunction4<BSScript::StaticFunctionTag,Actor *,float,float,float,float>::`scalar deleting destructor'
namespace f4m_1413ca610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca610

// @f4 0x1413ca660
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,BGSListForm *,float,float,float,float>::`scalar deleting destructor'
namespace f4m_1413ca670 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction5_scalar_deleting_destructor(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction5_scalar_deleting_destructor(uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413ca670

// @f4 0x1413ca6c0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>::`scalar deleting destructor'
namespace f4m_1413ca6d0 {
extern unsigned char DAT_1438cc980[]; // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager initFence

extern void NF_util_NativeFunctionBase_dtor(void *thisPtr);                        // BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR *, TESForm *, float, float, float, float>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSScript_NativeFunction5_scalar_deleting_destructor_2(void *thisPtr, int shouldDeallocate)
{
    NF_util_NativeFunctionBase_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1413ca6d0

// @f4 0x1413ca720
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR *,unsigned int,TESObjectREFR *,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413ca730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca730

// @f4 0x1413ca780
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>::`scalar deleting destructor'
namespace f4m_1413ca790 {
struct MemoryManager;
struct HeapObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void NF_util_NativeFunctionBase_dtor(HeapObject* object);

HeapObject* BSScript_NativeFunction5_scalar_deleting_destructor_4(HeapObject* object, uint32_t destroyFlags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (destroyFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1413ca790

// @f4 0x1413ca7e0
// BSScript::NativeFunction6<BSScript::StaticFunctionTag,bool,BSFixedString const &,bool,bool,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ca7f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca7f0

// @f4 0x1413ca840
// BSScript::NativeLatentFunction6<BSScript::StaticFunctionTag,void,BSFixedString const &,bool,bool,bool,bool,bool>::`scalar deleting destructor'
namespace f4m_1413ca850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction6_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413ca850

// @f4 0x1413ca8a0
// GameScript::`anonymous namespace'::FadeThenMainMenuCallback::`scalar deleting destructor'
namespace f4m_1413ca8b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IFadeDoneCallback, vtable slot 0 is its scalar deleting destructor)
class IFadeDoneCallback
{
public:
	virtual ~IFadeDoneCallback() {}

	void* GameScript_FadeThenMainMenuCallback_scalar_deleting_destructor(unsigned int flags);
};

void* IFadeDoneCallback::GameScript_FadeThenMainMenuCallback_scalar_deleting_destructor(unsigned int flags)
{
	this->IFadeDoneCallback::~IFadeDoneCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1413ca8b0

// @f4 0x1413ca8f0
// GameScript::`anonymous namespace'::PlayBinkFunctor::`scalar deleting destructor'
namespace f4m_1413ca900 {
// A refcounted object with a virtual destructor.
struct RefCounted
{
    virtual ~RefCounted();
    volatile long refCount;  // 0x08
};

// The functor that plays a Bink movie.
struct PlayBinkFunctor
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* name;              // 0x10
    unsigned char pad18[0x10];
    RefCounted* object;      // 0x28
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void GameScript_DelayFunctor_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Destroys the functor and, when deleting is set, frees its storage.
extern "C" PlayBinkFunctor* GameScript_PlayBinkFunctor_scalar_deleting_destructor(PlayBinkFunctor* self, uint32_t deleting)
{
    RefCounted* object = self->object;
    if (object != 0)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    BSFixedString_dtor(&self->name);
    GameScript_DelayFunctor_dtor(self);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1413ca900

// @f4 0x1413ca980
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::StubHandler<int,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413ca990 {
struct Variant {
    uint64_t a;
    uint64_t b;
};

extern "C" uint32_t BSScript_TypeInfo_GetRawType(Variant* v);
extern "C" void BSScript_Variable_Cleanup(Variant* v);

bool NativeFunction0_StubHandler_CallStub(void* unused, uint32_t (*fn)(void*, uint32_t, uint32_t), void* arg, uint32_t n, Variant* out)
{
    uint32_t r = fn(arg, n, 0);
    uint64_t t = 0;
    ((uint32_t*)&t)[0] = 3;
    Variant tmp;
    tmp.a = t;
    tmp.b = 0;
    uint64_t val;
    if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
        val = r;
    } else {
        val = tmp.b;
    }
    uint64_t oldA = out->a;
    out->a = tmp.a;
    uint64_t oldB = out->b;
    tmp.a = oldA;
    tmp.b = oldB;
    out->b = val;
    BSScript_Variable_Cleanup(&tmp);
    return true;
}
}   // namespace f4m_1413ca990

// @f4 0x1413caa00
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>::StubHandler<int,BSFixedString const &,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const    bsscriptnativefunctionimpl.inl:100
namespace f4m_1413caa10 {
struct Count { uint32_t value; uint32_t reserved; };
struct SwapNode { Count count; void* link; };
typedef int (*SwapCallback)(void* a, int b, void* c, void* d);
int BSScript_TypeInfo_GetRawType(SwapNode* n);
void BSScript_Variable_Cleanup(SwapNode* n);
bool NativeFunction1_StubHandler_CallStub(void* unused, SwapCallback cb, void* arg3, void* arg4, int arg5, SwapNode* head)
{
    int r = cb(arg4, arg5, nullptr, arg3);
    Count tmp = {};
    tmp.value = 3;
    SwapNode scratch;
    scratch.count = tmp;
    scratch.link = nullptr;
    int st = BSScript_TypeInfo_GetRawType(&scratch);
    uint64_t nl = (st == 3) ? (uint64_t)(uint32_t)r : (uint64_t)scratch.link;
    uint64_t oc = *(uint64_t*)&scratch.count;
    uint64_t hc = *(uint64_t*)&head->count;
    *(uint64_t*)&head->count = oc;
    *(uint64_t*)&scratch.count = hc;
    uint64_t hl = (uint64_t)head->link;
    scratch.link = (void*)hl;
    head->link = (void*)nl;
    BSScript_Variable_Cleanup(&scratch);
    return true;
}
}   // namespace f4m_1413caa10

// @f4 0x1413cac40
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,Actor *>::StubHandler<Actor *,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cac50 {
typedef uint64_t (*HelperCallback1413cac50_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue_2(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t NativeFunction0_StubHandler_CallStub_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413cac50_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    BSScript_Internal_CreateVarFromValue_2(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413cac50

// @f4 0x1413caca0
// BSScript::NativeFunction4<BSScript::StaticFunctionTag,Actor *,float,float,float,float>::StubHandler<Actor *,float,float,float,float,1,BSScript::NativeFunction4<BSScript::StaticFunctionTag,Actor *,floa   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cacb0 {
struct Handle_1413cacb0
{
    uint64_t first;
    uint64_t second;
};

typedef void* (*Callback_1413cacb0)(void* object, int index, void* extra, float a, float b, float c, float d);

Handle_1413cacb0* BSScript_Internal_CreateVarFromValue_2(Handle_1413cacb0* out, void* value, void* object);
void BSScript_Variable_Cleanup(Handle_1413cacb0* handle);

bool NativeFunction4_StubHandler_CallStub(void* unused, Callback_1413cacb0 callback, float a, float b, float c, float d, void* object, int index, Handle_1413cacb0* result)
{
    void* value = callback(object, index, 0, a, b, c, d);
    Handle_1413cacb0 temp;
    BSScript_Internal_CreateVarFromValue_2(&temp, value, object);
    uint64_t oldFirst = result->first;
    result->first = temp.first;
    uint64_t oldSecond = result->second;
    temp.first = oldFirst;
    uint64_t tempSecond = temp.second;
    temp.second = oldSecond;
    result->second = tempSecond;
    BSScript_Variable_Cleanup(&temp);
    return true;
}
}   // namespace f4m_1413cacb0

// @f4 0x1413cad40
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,TESForm *,int>::StubHandler<TESForm *,int,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,TESForm *,int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cad50 {
struct SwapPair {
    uint64_t first;
    uint64_t second;
};

extern "C" {
void BSScript_Internal_CreateVarFromValue_3(SwapPair* self, void* value, void* arg);
void BSScript_Variable_Cleanup(SwapPair* self);
}

typedef uint64_t (*CallFn)(void*, int32_t, int32_t, int32_t);

bool NativeFunction1_StubHandler_CallStub_2(void* a1, CallFn a2, int32_t a3, void* a4, int32_t a5, SwapPair* a6)
{
    uint64_t result = a2(a4, a5, 0, a3);
    SwapPair local;
    BSScript_Internal_CreateVarFromValue_3(&local, (void*)result, a4);

    uint64_t t1 = local.first;
    uint64_t t2 = a6->first;
    a6->first = t1;
    uint64_t t3 = a6->second;
    local.first = t2;
    uint64_t t4 = local.second;
    local.second = t3;
    a6->second = t4;

    BSScript_Variable_Cleanup(&local);
    return true;
}
}   // namespace f4m_1413cad50

// @f4 0x1413cadb0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,TESForm *,unsigned int,BSFixedString const &>::StubHandler<TESForm *,unsigned int,BSFixedString const &,1,BSScript::NativeFunction2<BSScript::Stat   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cadc0 {
struct ScriptVM;
struct ScriptObject;
struct NativeArguments;
struct NativeFunction;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

typedef ScriptObject* (*NativeCallback)(ScriptVM*, uint32_t, void*, uint32_t,
                                       const NativeArguments*);

void BSScript_Internal_CreateVarFromValue_3(ScriptValue* value, ScriptObject* object, ScriptVM* vm);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool NativeFunction2_StubHandler_CallStub(NativeFunction*, NativeCallback callback, uint32_t argumentCount,
                   const NativeArguments* arguments, ScriptVM* vm, uint32_t stackId,
                   ScriptValue* destination)
{
    ScriptValue value;
    BSScript_Internal_CreateVarFromValue_3(&value, callback(vm, stackId, 0, argumentCount, arguments), vm);
    std::swap(destination->type, value.type);
    std::swap(value.payload, destination->payload);
    BSScript_Variable_Cleanup(&value);
    return true;
}
}   // namespace f4m_1413cadc0

// @f4 0x1413cae20
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,TESObjectREFR *>::StubHandler<TESObjectREFR *,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,TESObjectREFR *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cae30 {
typedef uint64_t (*HelperCallback1413cae30_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t NativeFunction0_StubHandler_CallStub_3(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413cae30_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    BSScript_Internal_CreateVarFromValue(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413cae30

// @f4 0x1413cae80
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,BGSListForm *,float,float,float,float>::StubHandler<TESObjectREFR *,BGSListForm *,float,float,float,float,1,BSScript::NativeFuncti   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cae90 {
// src: PC_PDB_2019 0x1413cae90

class TESObjectREFR;
class BGSListForm;

namespace BSScript
{
    struct TypeInfo
    {
        void* m_type;                                   // 0x00
    };

    class Variable
    {
    public:
        TypeInfo VarType;                               // 0x00
        unsigned __int64 uiValue;                       // 0x08
    };

    namespace Internal
    {
        class VirtualMachine;
    }
}

typedef TESObjectREFR* (*StubFn)(BSScript::Internal::VirtualMachine*, unsigned int, void*,
                                 BGSListForm*, float, float, float, float);

void BSScript_Internal_CreateVarFromValue(BSScript::Variable& out, TESObjectREFR* object, BSScript::Internal::VirtualMachine* vm);
void BSScript_Variable_Cleanup(BSScript::Variable& var);

bool NativeFunction5_StubHandler_CallStub(BSScript::Variable& formal, StubFn apStub, BGSListForm* p1,
                   float p2, float p3, float p4, float p5,
                   BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID,
                   BSScript::Variable& arRetValue)
{
    (void)formal;

    TESObjectREFR* object = apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);

    BSScript::Variable value;
    BSScript_Internal_CreateVarFromValue(value, object, apVM);

    BSScript::TypeInfo const type = value.VarType;
    value.VarType = arRetValue.VarType;
    arRetValue.VarType = type;

    unsigned __int64 const uiValue = value.uiValue;
    value.uiValue = arRetValue.uiValue;
    arRetValue.uiValue = uiValue;

    BSScript_Variable_Cleanup(value);

    return true;
}
}   // namespace f4m_1413cae90

// @f4 0x1413caf30
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>::StubHandler<TESObjectREFR *,TESForm *,float,float,float,float,1,BSScript::NativeFunction5<BSSc   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413caf40 {
class TESObjectREFR;
class TESForm;

namespace BSScript {

class IVirtualMachine;
namespace Internal { class VirtualMachine; }

struct StaticFunctionTag
{
};

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    uintptr_t uiRawType;
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup();
};

}   // namespace BSScript

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (src: PC_PDB_2019)
BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

namespace BSScript {

// src: PC_PDB_2019 (BSScript::NativeFunction5<Base, R, A1..A5>)
template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

    template <class T1, class T2, class T3, class T4, class T5, class T6, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, R (*apStub)(IVirtualMachine*, unsigned int, void*, A1, A2, A3, A4, A5),
                             A1 p1, A2 p2, A3 p3, A4 p4, A5 p5,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue);
    };
};

}   // namespace BSScript

class BSScript::IVirtualMachine
{
};

class BSScript::Internal::VirtualMachine : public BSScript::IVirtualMachine
{
};

// src: PC_PDB_2019 0x1413caf40
// Calls the static native function and stores its result in the return variable.
template <>
template <>
bool BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::StubHandler<
    TESObjectREFR*, TESForm*, float, float, float, float, 1,
    BSScript::NativeFunction5<BSScript::StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float>::DummyStruct>::
    CallStub(Variable&, TESObjectREFR* (*apStub)(IVirtualMachine*, unsigned int, void*, TESForm*, float, float, float, float),
             TESForm* p1, float p2, float p3, float p4, float p5, Internal::VirtualMachine* apVM, unsigned int auiStackID,
             Variable& arRetValue)
{
    Variable kResult = BSScript_Internal_CreateVarFromValue(apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5), *apVM);
    arRetValue = static_cast<Variable&&>(kResult);
    return true;
}
}   // namespace f4m_1413caf40

// @f4 0x1413cafe0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,ActorValueInfo const *>::StubHandler<ActorValueInfo const *,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,ActorValueInfo const *>::Dummy   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413caff0 {
typedef uint64_t (*HelperCallback1413caff0_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue_4(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t NativeFunction0_StubHandler_CallStub_4(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback1413caff0_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    BSScript_Internal_CreateVarFromValue_4(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_1413caff0

// @f4 0x1413cb040
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSScript::ArrayWrapper<Actor *> >::StubHandler<BSScript::ArrayWrapper<Actor *>,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSScript::A   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cb050 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
    void Swap(PapyrusVariable& other)
    {
        uint64_t swapped = rawType;
        rawType = other.rawType;
        other.rawType = swapped;
        swapped = value;
        value = other.value;
        other.value = swapped;
    }
};

extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

// The variable a native function returns: destroyed when the call's temporary ends.  src: reasoned
struct ReturnedVariable : PapyrusVariable
{
    ~ReturnedVariable() { BSScript_Variable_Cleanup(this); }
};

// Copies a value into the result slot (swap with a fresh copy; the old result is destroyed).  src: reasoned
__forceinline void PackVariable(PapyrusVariable* result, const PapyrusVariable& value)
{
    PapyrusVariable copy;
    BSScript_Variable_Assign(&copy, &value);
    PapyrusVariable packed;
    BSScript_Variable_Assign(&packed, &copy);
    BSScript_Variable_Cleanup(&copy);
    uint64_t swapped = result->rawType;
    result->rawType = packed.rawType;
    packed.rawType = swapped;
    swapped = packed.value;
    packed.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&packed);
}

typedef ReturnedVariable (*NativeFunction1413cb050)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and moves the variable it returns into the result)
bool CallNativeFunction_1413cb050(void* stack, NativeFunction1413cb050 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    PackVariable(result, function(vm, stackID, 0));
    return true;
}
}   // namespace f4m_1413cb050

// @f4 0x1413cb190
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>::StubHandler<void,BSFixedString const &,int,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedSt   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb1a0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb1a0)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb1a0(void* stack, NativeFunction1413cb1a0 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb1a0

// @f4 0x1413cb240
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>::StubHandler<void,BSFixedString const &,float,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFix   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb250 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb250)(void* vm, uint32_t stackID, void* base, void* first, float second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb250(void* stack, NativeFunction1413cb250 function, void* first, float second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb250

// @f4 0x1413cb2f0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BGSSoundDescriptorForm *>::StubHandler<void,BSFixedString const &,BGSSoundDescriptorForm *,1,BSScript::NativeFunction2<   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb300 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub_2: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool NativeFunction2_StubHandler_CallStub_2(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb300

// @f4 0x1413cb3a0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::StubHandler<void,int,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb3b0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb3b0)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb3b0(void* stack, NativeFunction1413cb3b0 function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb3b0

// @f4 0x1413cb450
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::StubHandler<void,unsigned int,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::DummyStruct>::CallSt   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb460 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb460)(void* vm, uint32_t stackID, void* base, uint32_t first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb460(void* stack, NativeFunction1413cb460 function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb460

// @f4 0x1413cb500
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::StubHandler<void,unsigned int,bool,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::Dummy   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb510 {
// BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, unsigned int, bool>::StubHandler<
//     void, unsigned int, bool, 1, ...>::CallStub  // src: PDB 1.10.155
//
// The call stub of a static script function that takes an unsigned int and a bool and returns void.
// It runs the marshalled native function and returns "none" as the script result.

namespace BSScript
{
	class Variable;
}

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);
// BSScript::Variable::Assign  // src: PDB 1.10.155
void BSScript_Variable_Assign(BSScript::Variable* a_lhs, const BSScript::Variable* a_rhs);
// atexit  // src: PDB 1.10.155
int atexit_f(void (*a_destructor)());
// dynamic atexit destructor of the shared none value  // src: PDB 1.10.155
void QNoneValue_2_destroy_noneVar_2();

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	// A script value's type tag: a built-in type or a complex type pointer.  // src: PDB 1.10.155
	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08
	};
}

extern BSScript::Variable DAT_145a69250;   // the shared "none" value
extern unsigned DAT_145a69260;             // its initialization guard

// The native function as the virtual machine calls it.
typedef void (*StubFunction)(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apContext,
	unsigned int uiArg, bool bArg);

char NativeFunction2_StubHandler_CallStub_3(void* pFormal, StubFunction apStub, unsigned int p1, bool p2, BSScript::IVirtualMachine* apVM,
	unsigned int auiStackID, BSScript::Variable* arRetValue)
{
	apStub(apVM, auiStackID, nullptr, p1, p2);

	// The shared none value is built on first use.
	if ((DAT_145a69260 & 1) == 0)
	{
		DAT_145a69260 |= 1;
		DAT_145a69250.VarType.uData.pComplexTypeInfo = nullptr;
		DAT_145a69250.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
		DAT_145a69250.uiValue = 0;
		atexit_f(QNoneValue_2_destroy_noneVar_2);
	}

	// Clear the caller's result slot and hand the none value to it.
	BSScript::Variable result;
	result.VarType.uData.pComplexTypeInfo = nullptr;
	result.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
	result.uiValue = 0;
	BSScript_Variable_Assign(&result, &DAT_145a69250);

	BSScript::TypeInfo savedType = result.VarType;
	result.VarType = arRetValue->VarType;
	arRetValue->VarType = savedType;
	unsigned __int64 savedValue = result.uiValue;
	result.uiValue = arRetValue->uiValue;
	arRetValue->uiValue = savedValue;

	BSScript_Variable_Cleanup(&result);
	return true;
}
}   // namespace f4m_1413cb510

// @f4 0x1413cb5b0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::StubHandler<void,float,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb5c0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb5c0)(void* vm, uint32_t stackID, void* base, float first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413cb5c0(void* stack, NativeFunction1413cb5c0 function, float first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb5c0

// @f4 0x1413cb660
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::StubHandler<void,float,float,float,1,BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::Dummy   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb670 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb670)(void* vm, uint32_t stackID, void* base, float first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cb670(void* stack, NativeFunction1413cb670 function, float first, float second, float third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb670

// @f4 0x1413cb720
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,Actor *>::StubHandler<void,Actor *,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,Actor *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb730 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub_3: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool NativeFunction1_StubHandler_CallStub_3(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb730

// @f4 0x1413cb7d0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,ActorValueInfo *,unsigned int>::StubHandler<void,ActorValueInfo *,unsigned int,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,A   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb7e0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb7e0)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cb7e0(void* stack, NativeFunction1413cb7e0 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb7e0

// @f4 0x1413cb880
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BGSCameraShot *,TESObjectREFR *>::StubHandler<void,BGSCameraShot *,TESObjectREFR *,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,vo   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb890 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub_4: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar_2();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool NativeFunction2_StubHandler_CallStub_4(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413cb890

// @f4 0x1413cb930
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR *,unsigned int,TESObjectREFR *,TESObjectREFR *,TESObjectREFR *>::StubHandler<void,TESObjectREFR *,unsigned int,TESObjectREFR *,   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cb940 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cb940)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second, void* third, void* fourth, void* fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction_1413cb940(void* stack, NativeFunction1413cb940 function, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third, fourth, fifth);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cb940

// @f4 0x1413cba10
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,TESObjectREFR *,float,float>::StubHandler<void,TESObjectREFR *,float,float,1,BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,TESOb   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cba20 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cba20)(void* vm, uint32_t stackID, void* base, void* first, float second, float third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cba20(void* stack, NativeFunction1413cba20 function, void* first, float second, float third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cba20

// @f4 0x1413cbad0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::StubHandler<void,bool,bool,1,BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cbae0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbae0)(void* vm, uint32_t stackID, void* base, bool first, bool second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction_1413cbae0(void* stack, NativeFunction1413cbae0 function, bool first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cbae0

// @f4 0x1413cbb80
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>::StubHandler<void,bool,bool,float,float,bool,1,BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bo   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cbb90 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbb90)(void* vm, uint32_t stackID, void* base, bool first, bool second, float third, float fourth, bool fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction_1413cbb90(void* stack, NativeFunction1413cbb90 function, bool first, bool second, float third, float fourth, bool fifth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third, fourth, fifth);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cbb90

// @f4 0x1413cbc70
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::StubHandler<void,bool,bool,bool,1,BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::DummyStruct>::   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413cbc80 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar_2();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413cbc80)(void* vm, uint32_t stackID, void* base, bool first, bool second, bool third);

// src: reasoned name (calls the static native function pointer with no base object and 3 arguments, then resets the result to none)
bool CallNativeFunction_1413cbc80(void* stack, NativeFunction1413cbc80 function, bool first, bool second, bool third, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second, third);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413cbc80

// @f4 0x1413cbd30
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::StubHandler<bool,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cbd40 {
extern "C" {
    uint32_t BSScript_TypeInfo_GetRawType(const void* var);
    void BSScript_Variable_Cleanup(void* var);
}

struct TypeInfo_1413cbd40 {
    uint64_t raw;
    TypeInfo_1413cbd40(uint32_t t = 0) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = t; }
};

struct Variable_1413cbd40 {
    TypeInfo_1413cbd40 type;
    uint64_t value;

    Variable_1413cbd40(TypeInfo_1413cbd40 t) : type(t), value(0) {}
    ~Variable_1413cbd40() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable_1413cbd40& other) {
        TypeInfo_1413cbd40 t = type;
        uint64_t v = value;
        type = other.type;
        other.type = t;
        value = other.value;
        other.value = v;
    }
};

// Invokes a native static script function and packs its return value into outResult.
// src: PC_PDB_2019 0x1413cbd40
bool CallStub_1413cbd40(
    Variable_1413cbd40& self,
    bool (*fn)(void*, uint32_t, void*),
    void* vm,
    uint32_t stackId,
    Variable_1413cbd40& outResult)
{
    (void)self;
    bool ret = fn(vm, stackId, nullptr);
    Variable_1413cbd40 temp(TypeInfo_1413cbd40(5));
    if (BSScript_TypeInfo_GetRawType(&temp) == 5) {
        temp.value = ret ? 1ull : 0ull;
    }
    temp.Swap(outResult);
    return true;
}
}   // namespace f4m_1413cbd40

// @f4 0x1413cbea0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::StubHandler<bool,float,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413cbeb0 {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo_1413cbeb0
{
    TypeInfo_1413cbeb0() {}
    TypeInfo_1413cbeb0(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable_1413cbeb0
{
    uint32_t BSScript_TypeInfo_GetRawType() const; // the type code

    void SetBool(bool flag)
    {
        if (BSScript_TypeInfo_GetRawType() == 5)
        {
            value = flag;
        }
    }
    void BSScript_Variable_Cleanup();           // destructor

    TypeInfo_1413cbeb0 type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap_1413cbeb0(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

typedef uint8_t (*Getter_1413cbeb0)(void* object, uint32_t index, void* unk, float argument);

struct Owner_1413cbeb0
{
    bool NativeFunction1_StubHandler_CallStub_4(Getter_1413cbeb0 getter, float argument, void* object, uint32_t index, Variable_1413cbeb0* result);
};

// Calls the getter and returns its answer as a boolean script variable.
bool Owner_1413cbeb0::NativeFunction1_StubHandler_CallStub_4(Getter_1413cbeb0 getter, float argument, void* object, uint32_t index, Variable_1413cbeb0* result)
{
    uint8_t answer = getter(object, index, NULL, argument);
    Variable_1413cbeb0 variable;
    variable.type = TypeInfo_1413cbeb0(5);
    variable.value = 0;
    variable.SetBool(answer != 0);
    Swap_1413cbeb0(variable.type, result->type);
    Swap_1413cbeb0(variable.value, result->value);
    variable.BSScript_Variable_Cleanup();
    return true;
}
}   // namespace f4m_1413cbeb0

// @f4 0x1413cbf40
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>::Create   bgsgamescriptdelayfunctor.h:136
namespace f4m_1413cbf50 {
// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();  // Q14: The movie name is default-constructed without an exception cleanup.
    ~BSFixedString();

private:
    const char* data;  // src: reasoned from the interned string handle
};

// src: PC_PDB_2019 0x1413cbf50
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x1413cbf50
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* ptr) : pPtr(ptr)
    {
        RefCountPolicy::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* ptr)
    {
        BSTSmartPointer replacement(ptr);
        if (pPtr != replacement.pPtr)
            std::swap(pPtr, replacement.pPtr);
        return *this;
    }

private:
    T* pPtr;
};

// src: RTTI
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;  // src: reasoned from intrusive ownership
};

namespace BSScript
{
class IVirtualMachine;  // src: PC_PDB_2019 script binding parameters
}

namespace GameScript
{
// src: RTTI
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : stackID(0) {}
    virtual ~DelayFunctor();

private:
    unsigned int stackID;  // src: reasoned from the stored script state
};

namespace
{
// src: reasoned from the movie name and playback options
struct BinkPlaybackRequest
{
    BinkPlaybackRequest() : stackID(0) {}

    BSFixedString movieName;
    unsigned int stackID;
    bool interruptible;
    bool muteAudio;
    bool muteMusic;
    bool letterbox;
    bool suspendOverlays;
};

// src: RTTI
class PlayBinkFunctor : public DelayFunctor
{
public:
    PlayBinkFunctor() : virtualMachine(0) {}
    virtual ~PlayBinkFunctor();

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, false);
    }

private:
    BinkPlaybackRequest playback;             // src: reasoned from the script binding arguments
    BSScript::IVirtualMachine* virtualMachine;  // src: reasoned from the latent script call
};
}

// src: RTTI
class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

// src: RTTI
template <class T, int TypeID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413cbf50
template <>
void ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new PlayBinkFunctor;
}
}
}   // namespace f4m_1413cbf50

// @f4 0x1413cc000
// BSScript::TypeTraits<TESForm *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_1413cc010 {
void BSScript_Internal_CreateVarFromValue_3(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_3(apThis);
	return apThis;
}
}   // namespace f4m_1413cc010

// @f4 0x1413cc020
// BSScript::TypeTraits<ActorValueInfo const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_1413cc030 {
void BSScript_Internal_CreateVarFromValue_4(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_4(apThis);
	return apThis;
}
}   // namespace f4m_1413cc030

// @f4 0x1413cc040
// BSScript::TypeTraits<ActorValueInfo *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413cc050 {
struct ScriptObjectRef_1413cc050 {
    void* obj;
};

struct HandlePolicy_1413cc050 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc050* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413cc050* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413cc050(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x62)
void* UnpackScriptForm_1413cc050(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc050(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x62u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x62u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc050

// @f4 0x1413cc100
// BSScript::TypeTraits<BGSCameraShot *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413cc110 {
namespace BSScript
{
    class Object
    {
    public:
        uint64_t BSScript_Object_GetHandle();  // reads the bound handle under the object's lock
    };

    struct ObjectPointer
    {
        Object* object;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool Unk02();
        virtual bool IsHandleObjectAvailable(uint64_t handle);
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void* GetObjectForHandle(uint32_t type, uint64_t handle);
    };

    class Variable
    {
    public:
        uint32_t BSScript_TypeInfo_GetRawType() const;              // raw type
        const ObjectPointer& BSScript_Variable_AsObjectReference() const;  // bound object (empty pointer when not an object)

        bool IsObject() const { return BSScript_TypeInfo_GetRawType() == 1; }
    };
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;  // the script object handle policy

// Returns the game object of handle type 0x63 bound to a script variable, or null when the variable holds
// no object, its handle is of another type, or the handle's object is not available.
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable* variable)
{
    BSScript::Object* object = 0;
    bool valid = variable->IsObject();
    if (valid)
    {
        object = variable->BSScript_Variable_AsObjectReference().object;
        if (!object)
            valid = false;
    }
    if (valid)
    {
        if (BSScript_Object_pHandlePolicy->HandleIsType(0x63, object->BSScript_Object_GetHandle()))
        {
            BSScript::Object* bound = variable->BSScript_Variable_AsObjectReference().object;
            if (bound)
            {
                uint64_t handle = bound->BSScript_Object_GetHandle();
                if (BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(handle))
                    return BSScript_Object_pHandlePolicy->GetObjectForHandle(0x63, handle);
            }
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1413cc110

// @f4 0x1413cc1c0
// BSScript::TypeTraits<BGSListForm *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413cc1d0 {
struct ScriptObjectRef_1413cc1d0 {
    void* obj;
};

struct HandlePolicy_1413cc1d0 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc1d0* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413cc1d0* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413cc1d0(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5e)
void* UnpackScriptForm_1413cc1d0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc1d0(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x5eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5eu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc1d0

// @f4 0x1413cc280
// BSScript::TypeTraits<BGSSoundDescriptorForm *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413cc290 {
struct ScriptObjectRef_1413cc290 {
    void* obj;
};

struct HandlePolicy_1413cc290 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413cc290* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1413cc290* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413cc290(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x84)
void* UnpackScriptForm_1413cc290(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413cc290(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x84u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x84u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413cc290

// @f4 0x1413cc360
// BSScript::Internal::CachedErrorMessageImpl<<lambda_08924520af6e5153ceab8218abff8a40> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413cc370 {
void BSFixedString_ctor_2(char**, char*);
void atexit_f(char*);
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
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value9 = *reinterpret_cast<char**>(value8);
        BSFixedString_op_assign((arg0 + 0x10), value9);
    }
    BSFixedString_op_assign(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1413cc370

// @f4 0x1413cc3e0
// BSScript::TypeTraits<ActorValueInfo *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413cc3f0 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ExtractFromVariable_2(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc3f0(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc3f0

// @f4 0x1413cc420
// BSScript::TypeTraits<BGSCameraShot *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413cc430 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc430(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc430

// @f4 0x1413cc460
// BSScript::TypeTraits<BGSListForm *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413cc470 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ExtractFromVariable_3(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_1413cc470(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_1413cc470

// @f4 0x1413cc4a0
// BSScript::TypeTraits<BGSSoundDescriptorForm *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413cc4b0 {
// BSScript_TypeTraits_GetFromStackFrame: reads element a_index (part a_part) of a script array into a_out when the
// index is in range; returns null otherwise.

struct ScriptVariable;
struct ScriptVM;

struct ScriptArrayRef
{
    void* BSScript_TypeTraits_GetFromStackFrame(unsigned int a_index, unsigned int a_part, void* a_out);

    ScriptVM* vm;
    unsigned char pad08[0x30];
    unsigned int count;
};

ScriptVariable* BSScript_Stack_GetStackFrameVariable(ScriptVM* a_vm, ScriptArrayRef* a_array, unsigned int a_index, unsigned int a_part);
void* BSScript_TypeTraits_ExtractFromVariable_4(ScriptVariable* a_variable, void* a_out);

void* ScriptArrayRef::BSScript_TypeTraits_GetFromStackFrame(unsigned int a_index, unsigned int a_part, void* a_out)
{
    if (a_index < count) {
        return BSScript_TypeTraits_ExtractFromVariable_4(BSScript_Stack_GetStackFrameVariable(vm, this, a_index, a_part), a_out);
    }
    return 0;
}
}   // namespace f4m_1413cc4b0

// @f4 0x1413cc4e0
// GameScript::ConcreteDelayFunctorFactory<GameScript::`anonymous namespace'::PlayBinkFunctor,25>::GetFunctorType   bgsgamescriptdelayfunctor.h:140
namespace f4m_1413cc4f0 {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kPlayBinkFunctorTypeID = 25;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<PlayBinkFunctor, kPlayBinkFunctorTypeID>*)
{
    return kPlayBinkFunctorTypeID;
}
}
}   // namespace f4m_1413cc4f0

// @f4 0x1413cc4f0
// GameScript::`anonymous namespace'::PlayBinkFunctor::GetType   bgsgamebindings.cpp:120
namespace f4m_1413cc500 {
namespace GameScript {
namespace {
class PlayBinkFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const PlayBinkFunctor*)
{
    return 25;
}
}
}   // namespace f4m_1413cc500

// @f4 0x1413cc500
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc510 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc510

// @f4 0x1413cc510
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc520 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc520

// @f4 0x1413cc520
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,Actor *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc530 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc530

// @f4 0x1413cc530
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc540 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc540

// @f4 0x1413cc540
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,ActorValueInfo const *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc550 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc550

// @f4 0x1413cc550
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSScript::ArrayWrapper<Actor *> >::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc560 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_6(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc560

// @f4 0x1413cc560
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc570 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_7(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc570

// @f4 0x1413cc570
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc580 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc580

// @f4 0x1413cc580
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,unsigned int,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc590 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc590

// @f4 0x1413cc590
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5a0

// @f4 0x1413cc5a0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,TESForm *,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5b0

// @f4 0x1413cc5b0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,BSFixedString,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5c0

// @f4 0x1413cc5c0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_6(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5d0

// @f4 0x1413cc5d0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_7(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5e0

// @f4 0x1413cc5e0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc5f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_8(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc5f0

// @f4 0x1413cc5f0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,Actor *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc600 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_9(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc600

// @f4 0x1413cc600
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc610 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_10(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc610

// @f4 0x1413cc610
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,TESForm *,unsigned int,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc620 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc620

// @f4 0x1413cc620
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc630 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc630

// @f4 0x1413cc630
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc640 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc640

// @f4 0x1413cc640
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BGSSoundDescriptorForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc650 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc650

// @f4 0x1413cc650
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc660

// @f4 0x1413cc660
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,ActorValueInfo *,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_6(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc670

// @f4 0x1413cc670
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BGSCameraShot *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_7(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc680

// @f4 0x1413cc680
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc690 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_8(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc690

// @f4 0x1413cc690
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6a0

// @f4 0x1413cc6a0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,TESObjectREFR *,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6b0

// @f4 0x1413cc6b0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6c0

// @f4 0x1413cc6c0
// BSScript::NativeFunction4<BSScript::StaticFunctionTag,Actor *,float,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6d0

// @f4 0x1413cc6d0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,BGSListForm *,float,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6e0

// @f4 0x1413cc6e0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc6f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc6f0

// @f4 0x1413cc6f0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR *,unsigned int,TESObjectREFR *,TESObjectREFR *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc700 {
bool BSScript_NativeFunction5_HasStub_3(void* apThis)
{
	return *(void**)((unsigned char*)apThis + 0x50) != 0;
}
}   // namespace f4m_1413cc700

// @f4 0x1413cc700
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc710 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc710

// @f4 0x1413cc710
// BSScript::NativeFunction6<BSScript::StaticFunctionTag,bool,BSFixedString const &,bool,bool,bool,bool,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413cc720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413cc720

// @f4 0x1413cc720
// GameScript::`anonymous namespace'::PlayBinkFunctor::IsLatent   bgsgamebindings.cpp:113
namespace f4m_1413cc730 {
// Always true (a trivial override).
bool GameScript_PlayBinkFunctor_IsLatent()
{
    return true;
}
}   // namespace f4m_1413cc730

// @f4 0x1413cc730
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc740 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc740

// @f4 0x1413cc790
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc7a0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_5(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, float>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_5(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc7a0

// @f4 0x1413cc7f0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,Actor *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc800 {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue_2(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc800

// @f4 0x1413cc880
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc890 {
struct ScriptVM;
struct ScriptStack;
struct TESForm;

struct ScriptValue
{
    uintptr_t type;
    uintptr_t payload;
};

struct StackFrame
{
    ScriptStack* stack;
};

typedef TESForm* (*NativeCallback)(ScriptVM* vm, uint32_t stackId, void* staticTag);

uint32_t BSScript_Stack_GetPageForFrame(ScriptStack* stack, const StackFrame* frame);
void BSScript_Internal_CreateVarFromValue(ScriptValue* value, TESForm* form, ScriptVM* vm);
void BSScript_Variable_Cleanup(ScriptValue* value);

struct NativeFunction
{
    void* vtable;
    const char* functionName;
    const char* className;
    const char* stateName;
    uint64_t returnType;
    uint64_t parameterInfo[5];
    NativeCallback callback;

    bool BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue* self, ScriptVM* vm, uint32_t stackId,
                       ScriptValue& result, const StackFrame& frame);
};

bool NativeFunction::BSScript_NativeFunction0_MarshallAndDispatch(const ScriptValue*, ScriptVM* vm, uint32_t stackId,
                                  ScriptValue& result, const StackFrame& frame)
{
    BSScript_Stack_GetPageForFrame(frame.stack, &frame);

    const NativeCallback invoke = callback;
    ScriptValue value;
    BSScript_Internal_CreateVarFromValue(&value, invoke(vm, stackId, 0), vm);
    std::swap(result.type, value.type);
    std::swap(value.payload, result.payload);
    BSScript_Variable_Cleanup(&value);
    return true;
}
}   // namespace f4m_1413cc890

// @f4 0x1413cc910
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,ActorValueInfo const *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc920 {
class ActorValueInfo;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(const ActorValueInfo* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue_4(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, const ActorValueInfo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cc920

// @f4 0x1413cc9a0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSScript::ArrayWrapper<Actor *> >::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cc9b0 {
struct ScriptStackFrameArgs
{
    void* first;
};

struct ScriptNativeCall
{
    char pad00[0x50];
    void* callback;

    bool Run_1413cc9b0(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args);
};

void BSScript_Stack_GetPageForFrame(void* first, ScriptStackFrameArgs* args);
bool NativeFunction0_StubHandler_CallStub_6(void* vm, void* callback, void* stack, uint32_t stackId, void* policy);

// src: reasoned name (prepares the argument frame, then forwards to the callback dispatcher)
bool ScriptNativeCall::Run_1413cc9b0(void* vm, void* stack, uint32_t stackId, void* policy, ScriptStackFrameArgs* args)
{
    BSScript_Stack_GetPageForFrame(args->first, args);
    return NativeFunction0_StubHandler_CallStub_6(vm, callback, stack, stackId, policy);
}
}   // namespace f4m_1413cc9b0

// @f4 0x1413cca00
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cca10 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub_7(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_7(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cca10

// @f4 0x1413cca60
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,int,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cca70 {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(BSFixedString* name, const char* text);
void atexit_f(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t NativeFunction1_StubHandler_CallStub(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413cca70

// @f4 0x1413ccb30
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,unsigned int,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ccb40 {
// The table object the parameters come from; only the byte-typed count is read here.
// src: reasoned name
struct ParamTable
{
    void* m_pOwner;         // +0x00
    uint8_t m_unknown08[0x30];
    uint32_t m_uiCount;     // +0x38
};

// The object whose callback is invoked.  src: reasoned name
struct CallbackOwner
{
    uint8_t m_unknown00[0x50];
    void* m_pCallback;      // +0x50
};

extern "C" int BSScript_Stack_GetPageForFrame(void* owner, ParamTable* table);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void* owner, ParamTable* table, uint32_t flags, int index);
extern "C" int BSScript_TypeInfo_GetRawType(void* object);
extern "C" int NativeFunction1_StubHandler_CallStub_5(void* a, void* callback, int value, void* d, int e, void* f);

// Picks the value the callback should see from the table and forwards everything to
// the callback helper.  src: reasoned name
int BSScript_NativeFunction1_MarshallAndDispatch_2(CallbackOwner* self, void* a, void* d, int e, void* f, ParamTable* table)
{
    int index = BSScript_Stack_GetPageForFrame(table->m_pOwner, table);
    int value;
    if (table->m_uiCount > 0)
    {
        void* object = BSScript_Stack_GetStackFrameVariable(table->m_pOwner, table, 0, index);
        if (BSScript_TypeInfo_GetRawType(object) == 3)
        {
            value = *(int*)((char*)object + 8);
            value = value < 0 ? 0 : value;
        }
        else
            value = 0;
    }
    else
        value = 0;
    return NativeFunction1_StubHandler_CallStub_5(a, self->m_pCallback, value, d, e, f);
}
}   // namespace f4m_1413ccb40

// @f4 0x1413ccbe0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ccbf0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

struct StackFrame;
struct VMState;
struct VMHandle;

// Script stack: only the argument count is read here.
struct ScriptStack
{
    StackFrame* frame;
    uint8_t headerData[0x30];
    uint32_t argumentCount;  // 0x38
};

// Native function binding taking one string argument; the native callback sits at 0x50.
struct NativeStringFunction
{
    uint8_t headerData[0x50];
    void* callback;  // 0x50
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

uint32_t BSScript_Stack_GetPageForFrame(StackFrame* frame, ScriptStack* stack);
void* BSScript_Stack_GetStackFrameVariable(StackFrame* frame, ScriptStack* stack, uint32_t index, uint32_t offset);
FixedString* BSScript_Variable_AsStringReference(void* variable);
void BSFixedString_ctor_2(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
bool NativeFunction1_StubHandler_CallStub_6(VMState* vm, void* callback, FixedString* argument, VMHandle* handle, uint32_t stackID, void* result);

// Call: unpacks the string argument (or an empty string when none was passed) and invokes the callback.
bool BSScript_NativeFunction1_MarshallAndDispatch_3(NativeStringFunction* function, VMState* vm, VMHandle* handle, uint32_t stackID, void* result, ScriptStack* stack)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(stack->frame, stack);
    FixedString* argument;
    if (stack->argumentCount > 0)
    {
        argument = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(stack->frame, stack, 0, offset));
    }
    else
    {
        argument = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
    }
    return NativeFunction1_StubHandler_CallStub_6(vm, function->callback, argument, handle, stackID, result);
}
}   // namespace f4m_1413ccbf0

// @f4 0x1413cccb0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,TESForm *,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cccc0 {
class TESForm;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 3 ? variable->value.i : 0;
}

BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Reads the arguments, calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    Callback function = callback;
    R value = function(vm, stackID, 0, arg1);
    Variable packed = BSScript_Internal_CreateVarFromValue_3(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction1<BSScript::StaticFunctionTag, TESForm*, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cccc0

// @f4 0x1413ccd80
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,BSFixedString,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ccd90 {
class BSFixedString;
class Variable;
class Stack;
class VirtualMachine;

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*func)());
void BSFixedString_ctor_2(BSFixedString* string, const char* text);

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, StackFrame* frame, uint32_t index, uint32_t offset);
BSFixedString* BSScript_Variable_AsStringReference(Variable* variable);
bool NativeFunction1_StubHandler_CallStub_7(VirtualMachine* vm, void* callback, BSFixedString* arg, void* registry, uint32_t stackID, void* result);

struct NativeFunction {
    uint8_t unk00[0x50];
    void* callback;
    bool BSScript_NativeFunction1_MarshallAndDispatch_4(VirtualMachine* vm, void* registry, uint32_t stackID, void* result, StackFrame* frame);
};

// Unpacks the string argument (or an empty string when none was passed) and calls the native callback.
bool NativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_4(VirtualMachine* vm, void* registry, uint32_t stackID, void* result, StackFrame* frame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(frame->parent, frame);
    BSFixedString* arg;
    if (frame->argCount > 0) {
        arg = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, 0, offset));
    } else {
        arg = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty_2);
        }
    }
    return NativeFunction1_StubHandler_CallStub_7(vm, callback, arg, registry, stackID, result);
}
}   // namespace f4m_1413ccd90

// @f4 0x1413cce50
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cce60 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline int UnpackInt(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 3 ? variable->value.i : 0;
}

bool NativeFunction1_StubHandler_CallStub_8(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, int>::Callback callback, int arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_8(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cce60

// @f4 0x1413ccef0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ccf00 {
struct Stack;
struct VM;
struct StaticFunctionTag;
struct NativeFunction;

struct ScriptValue
{
    uint64_t type;
    int32_t integer;
};

struct StackFrame
{
    Stack* stack;
    StackFrame* previous;
    NativeFunction* function;
    void* objectType;
    uint64_t instruction;
    uint64_t selfValue[2];
    uint32_t argumentCount;
};

typedef void (*NativeCallback)(VM* vm, uint32_t stackId, StaticFunctionTag* tag, uint32_t argument);

struct NativeFunction
{
    const void* dispatch;
    uint64_t functionMetadata[9];
    NativeCallback callback;

    bool BSScript_NativeFunction1_MarshallAndDispatch_5(ScriptValue* self, VM* vm, uint32_t stackId, ScriptValue* result, StackFrame* frame);
};

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, StackFrame* frame);
ScriptValue* BSScript_Stack_GetStackFrameVariable(Stack* stack, StackFrame* frame, uint32_t argument, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const ScriptValue* value);
bool NativeFunction1_StubHandler_CallStub_9(ScriptValue* self, NativeCallback callback, uint32_t argument,
                   VM* vm, uint32_t stackId, ScriptValue* result);

inline uint32_t ReadUnsignedArgument(StackFrame* frame)
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(frame->stack, frame);
    if (frame->argumentCount > 0)
    {
        const ScriptValue* argument = BSScript_Stack_GetStackFrameVariable(frame->stack, frame, 0, page);
        if (BSScript_TypeInfo_GetRawType(argument) == 3)
        {
            const int32_t value = argument->integer;
            return value < 0 ? 0 : value;
        }
    }
    return 0;
}

bool NativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_5(ScriptValue* self, VM* vm, uint32_t stackId,
                                  ScriptValue* result, StackFrame* frame)
{
    const uint32_t argument = ReadUnsignedArgument(frame);
    return NativeFunction1_StubHandler_CallStub_9(self, callback, argument, vm, stackId, result);
}
}   // namespace f4m_1413ccf00

// @f4 0x1413ccfa0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ccfb0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool NativeFunction1_StubHandler_CallStub_10(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_10(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413ccfb0

// @f4 0x1413cd040
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,Actor *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd050 {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_ExtractFromVariable_5(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cd050

// @f4 0x1413cd0e0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd0f0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, bool, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cd0f0

// @f4 0x1413cd180
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,TESForm *,unsigned int,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd190 {
struct BSFixedString_1413cd190 { const char* data; };

struct Variable_1413cd190 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413cd190 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413cd190 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413cd190& self,
        void* vm,
        uint32_t stackId,
        Variable_1413cd190& outResult,
        const StackFrame_1413cd190& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413cd190* frame);
const Variable_1413cd190* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413cd190* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413cd190 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty)();
const BSFixedString_1413cd190* BSScript_Variable_AsStringReference(const Variable_1413cd190* var);
void BSFixedString_ctor_2(BSFixedString_1413cd190* dst, const char* src);
int atexit_f(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable_1413cd190* var);
void BSScript_Internal_CreateVarFromValue_3(Variable_1413cd190* out, void* obj, void* vm);
void BSScript_Variable_Cleanup(Variable_1413cd190* var);
}

static inline const BSFixedString_1413cd190* UnpackString_1413cd190(const StackFrame_1413cd190& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty));
    }
    return &DAT_1458d4170;
}

static inline uint32_t UnpackUInt_1413cd190(const StackFrame_1413cd190& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable_1413cd190* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

typedef void* (*CbFn_1413cd190)(void*, uint32_t, void*, uint32_t, const BSFixedString_1413cd190*);
static inline bool CallDirectObj_1413cd190(
    CbFn_1413cd190 fn,
    uint32_t a0,
    const BSFixedString_1413cd190* a1,
    void* vm,
    uint32_t stackId,
    Variable_1413cd190& outResult)
{
    void* ret = fn(vm, stackId, 0, a0, a1);
    Variable_1413cd190 tmp;
    BSScript_Internal_CreateVarFromValue_3(&tmp, ret, vm);
    uint64_t t0 = outResult.type;
    outResult.type = tmp.type;
    tmp.type = t0;
    uint64_t t1 = tmp.raw;
    tmp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&tmp);
    return true;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd190
bool NativeFunction_1413cd190::MarshallAndDispatch(
    Variable_1413cd190& self,
    void* vm,
    uint32_t stackId,
    Variable_1413cd190& outResult,
    const StackFrame_1413cd190& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t a0 = UnpackUInt_1413cd190(frame, 0, baseIdx);
    const BSFixedString_1413cd190* a1 = UnpackString_1413cd190(frame, 1, baseIdx);
    return CallDirectObj_1413cd190(reinterpret_cast<CbFn_1413cd190>(this->callback), a0, a1, vm, stackId, outResult);
}
}   // namespace f4m_1413cd190

// @f4 0x1413cd2c0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd2d0 {
struct Context_1413cd2d0 {
    void* node;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct SourceObject_1413cd2d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

struct ResultObject_1413cd2d0 {
    uint64_t unk00;
    uint32_t value;
};

extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();
extern "C" int __cdecl atexit(void (*)(void));

uint32_t BSScript_Stack_GetPageForFrame(void* node, Context_1413cd2d0* ctx);
void* BSScript_Stack_GetStackFrameVariable(void* node, Context_1413cd2d0* ctx, uint32_t index, uint32_t value);
void* BSScript_Variable_AsStringReference(void* obj);
void BSFixedString_ctor_2(void* str, const char* text);
uint32_t BSScript_TypeInfo_GetRawType(void* obj);
bool NativeFunction2_StubHandler_CallStub_5(void* target, void* field, void* text, uint32_t extra, uint64_t third, uint32_t fourth, void* fifth);

bool BSScript_NativeFunction2_MarshallAndDispatch(SourceObject_1413cd2d0* source, void* target, uint64_t third, uint32_t fourth, void* fifth, Context_1413cd2d0* ctx)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(ctx->node, ctx);
    void* text;
    if (ctx->count > 0) {
        text = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(ctx->node, ctx, 0, index));
    } else {
        uint32_t flags = DAT_1458d4178;
        text = DAT_1458d4170;
        if ((flags & 1) == 0) {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor_2(text, (const char*)DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
    }
    uint32_t extra;
    if (ctx->count > 1) {
        ResultObject_1413cd2d0* obj = (ResultObject_1413cd2d0*)BSScript_Stack_GetStackFrameVariable(ctx->node, ctx, 1, index);
        if (BSScript_TypeInfo_GetRawType(obj) == 3) {
            extra = obj->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }
    return NativeFunction2_StubHandler_CallStub_5(target, source->unk50, text, extra, third, fourth, fifth);
}
}   // namespace f4m_1413cd2d0

// @f4 0x1413cd3d0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd3e0 {
struct Holder_1413cd3e0
{
    uint8_t unk00[0x50];
    void* unk50;
};

struct State_1413cd3e0
{
    void* unk00;
    uint8_t unk08[0x30];
    uint32_t count;
};

struct Item_1413cd3e0
{
    uint64_t unk00;
    float unk08;
};

extern "C" {
extern uint8_t DAT_1458d4170[];
extern int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty[];

uint32_t BSScript_Stack_GetPageForFrame(void* object, State_1413cd3e0* state);
void* BSScript_Stack_GetStackFrameVariable(void* object, State_1413cd3e0* state, uint32_t flag, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
uint32_t BSScript_TypeInfo_GetRawType(void* item);
void atexit_f(void* data);
void BSFixedString_ctor_2(void* str, const char* text);
void NativeFunction2_StubHandler_CallStub_6(void* a, void* b, void* c, float d, uint64_t e, uint32_t f, uint64_t g);
}

extern "C" void BSScript_NativeFunction2_MarshallAndDispatch_2(Holder_1413cd3e0* first, void* second, void* third, uint32_t fourth, uint64_t fifth, State_1413cd3e0* state)
{
    uint32_t base = BSScript_Stack_GetPageForFrame(state->unk00, state);
    void* name;
    if (state->count > 0)
    {
        void* entry = BSScript_Stack_GetStackFrameVariable(state->unk00, state, 0, base);
        name = BSScript_Variable_AsStringReference(entry);
    }
    else
    {
        int flag = DAT_1458d4178;
        name = DAT_1458d4170;
        if ((flag & 1) == 0)
        {
            DAT_1458d4178 = flag | 1;
            BSFixedString_ctor_2(name, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
    }

    float value;
    if (state->count > 1)
    {
        Item_1413cd3e0* item = (Item_1413cd3e0*)BSScript_Stack_GetStackFrameVariable(state->unk00, state, 1, base);
        if (BSScript_TypeInfo_GetRawType(item) == 4)
            value = item->unk08;
        else
            value = 0.0f;
    }
    else
    {
        value = 0.0f;
    }

    NativeFunction2_StubHandler_CallStub_6(second, first->unk50, name, value, (uint64_t)third, fourth, fifth);
}
}   // namespace f4m_1413cd3e0

// @f4 0x1413cd4e0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BGSSoundDescriptorForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd4f0 {
struct BSFixedString_1413cd4f0 { const char* data; };

struct Variable_1413cd4f0 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413cd4f0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1413cd4f0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413cd4f0& self,
        void* vm,
        uint32_t stackId,
        Variable_1413cd4f0& outResult,
        const StackFrame_1413cd4f0& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413cd4f0* frame);
Variable_1413cd4f0* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413cd4f0* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_1413cd4f0* __fastcall BSScript_Variable_AsStringReference(const Variable_1413cd4f0* var);
void __fastcall BSFixedString_ctor_2(BSFixedString_1413cd4f0* dst, const char* src);
int __fastcall atexit_f(void (*fn)());
void* __fastcall BSScript_TypeTraits_ExtractFromVariable_4(const Variable_1413cd4f0* var, void* vm);
bool __fastcall NativeFunction2_StubHandler_CallStub_2(Variable_1413cd4f0* self, void* callback, const BSFixedString_1413cd4f0* a0, void* a1, void* vm, uint32_t stackId, Variable_1413cd4f0* outResult);
extern BSFixedString_1413cd4f0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd4f0
bool NativeFunction_1413cd4f0::MarshallAndDispatch(
    Variable_1413cd4f0& self,
    void* vm,
    uint32_t stackId,
    Variable_1413cd4f0& outResult,
    const StackFrame_1413cd4f0& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.GetParent(), &frame);

    const BSFixedString_1413cd4f0* a0;
    if (0 < frame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 0, baseIdx));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty));
        }
        a0 = &DAT_1458d4170;
    }

    void* a1;
    if (1 < frame.GetSize()) {
        a1 = BSScript_TypeTraits_ExtractFromVariable_4(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 1, baseIdx), vm);
    } else {
        a1 = 0;
    }

    return NativeFunction2_StubHandler_CallStub_2(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace f4m_1413cd4f0

// @f4 0x1413cd5f0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,unsigned int,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd600 {
struct Entry_1413cd600
{
	char pad[8];
	union {
		int32_t intValue;
		uint64_t rawValue;
	};
};

struct Args_1413cd600
{
	void* vm;               // 0x00
	char pad08[0x38 - 8];
	uint32_t count;         // 0x38
};

struct Owner_1413cd600
{
	char pad[0x50];
	void* target;           // 0x50
	void BSScript_NativeFunction2_MarshallAndDispatch_3(void* a, void* b, uint32_t c, void* d, Args_1413cd600* args);
};

uint32_t BSScript_Stack_GetPageForFrame(void* vm, Args_1413cd600* args);
Entry_1413cd600* BSScript_Stack_GetStackFrameVariable(void* vm, Args_1413cd600* args, uint32_t index, uint32_t base);
int BSScript_TypeInfo_GetRawType(Entry_1413cd600* entry);
void NativeFunction2_StubHandler_CallStub_3(void* a, void* target, uint32_t first, bool second, void* b, uint32_t c, void* d);

void Owner_1413cd600::BSScript_NativeFunction2_MarshallAndDispatch_3(void* a, void* b, uint32_t c, void* d, Args_1413cd600* args)
{
	uint32_t base = BSScript_Stack_GetPageForFrame(args->vm, args);
	uint32_t first;
	if (args->count > 0) {
		Entry_1413cd600* e = BSScript_Stack_GetStackFrameVariable(args->vm, args, 0, base);
		if (BSScript_TypeInfo_GetRawType(e) == 3) {
			int32_t v = e->intValue;
			first = v < 0 ? 0 : v;
		} else
			first = 0;
	} else
		first = 0;
	bool second;
	if (args->count > 1) {
		Entry_1413cd600* e = BSScript_Stack_GetStackFrameVariable(args->vm, args, 1, base);
		if (BSScript_TypeInfo_GetRawType(e) == 5)
			second = e->rawValue != 0;
		else
			second = false;
	} else
		second = false;
	NativeFunction2_StubHandler_CallStub_3(a, target, first, second, b, c, d);
}
}   // namespace f4m_1413cd600

// @f4 0x1413cd6f0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,ActorValueInfo *,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd700 {
class ActorValueInfo;

namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        void* p;
    } value;
};

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

template <class Base, class Result, class Arg0, class Arg1> class NativeFunction2 {
public:
    typedef Result (*Callback)(Base*, Arg0, Arg1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue,
                             const StackFrame& frame) const;

    uint8_t unk00[0x50];
    Callback callback;
};

}  // namespace BSScript

using namespace BSScript;

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, const StackFrame& frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, const StackFrame& frame, uint32_t index, uint32_t offset);
ActorValueInfo* BSScript_TypeTraits_ExtractFromVariable_2(Variable* variable, IVirtualMachine& vm);
int BSScript_TypeInfo_GetRawType(Variable* variable);
bool NativeFunction2_StubHandler_CallStub_7(Variable& baseValue, NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::Callback callback,
                   ActorValueInfo* arg0, uint32_t arg1, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue);

inline uint32_t UnpackUInt(Variable* variable) {
    if (BSScript_TypeInfo_GetRawType(variable) == 3) {
        int32_t number = variable->value.i;
        return number < 0 ? 0 : number;
    }
    return 0;
}

// src: RTTI
template <>
bool NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue, const StackFrame& frame) const {
    uint32_t offset = BSScript_Stack_GetPageForFrame(frame.parent, frame);
    ActorValueInfo* arg0 = frame.argCount > 0 ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, frame, 0, offset), vm) : 0;
    uint32_t arg1 = frame.argCount > 1 ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, frame, 1, offset)) : 0;

    return NativeFunction2_StubHandler_CallStub_7(baseValue, callback, arg0, arg1, vm, stackID, resultValue);
}
}   // namespace f4m_1413cd700

// @f4 0x1413cd7e0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BGSCameraShot *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd7f0 {
class BGSCameraShot;
class TESObjectREFR;

namespace BSScript
{
    struct StaticFunctionTag;
    class Variable;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
    }
    class StackFrame;

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPage);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;          // 00
        char pad08[0x30];         // 08
        unsigned int uiSize;      // 38
    };

    template <typename T>
    struct TypeTraits
    {
        static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    };

    template <typename Tag, typename Ret, typename A1, typename A2>
    class NativeFunction2
    {
    public:
        struct DummyStruct;
        typedef Ret (*StubFn)(IVirtualMachine*, unsigned int, void*, A1, A2);

        template <typename R, typename B1, typename B2, int N, typename D>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, Ret (*apStub)(IVirtualMachine*, unsigned int, void*, B1, B2), B1 a1, B2 a2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetVal);
        };

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

        char pad08[0x48];         // 08
        StubFn pStub;             // 50
    };
}

// src: PC_PDB_2019 0x1413cd7f0
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot*, TESObjectREFR*>::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    unsigned int auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BGSCameraShot* a1 = (arStackFrame.uiSize > 0)
        ? TypeTraits<BGSCameraShot*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage), (IVirtualMachine&)arVM)
        : 0;

    TESObjectREFR* a2 = (arStackFrame.uiSize > 1)
        ? TypeTraits<TESObjectREFR*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage), (IVirtualMachine&)arVM)
        : 0;

    return StubHandler<void, BGSCameraShot*, TESObjectREFR*, 1, DummyStruct>::CallStub(arSelf, pStub, a1, a2, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413cd7f0

// @f4 0x1413cd8c0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd8d0 {
// src: PC_PDB_2019 0x1413cd8d0
// BSScript::NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch: reads the two bool arguments
// from the caller's stack frame (false when missing or not a bool) and runs the native through its call stub.

struct PapyrusVariable;

namespace BSScript
{
    struct StaticFunctionTag;
    class StackFrame;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;

        unsigned __int64 uiRawType;
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        TypeInfo VarType;           // 00
        unsigned __int64 uiValue;   // 08
    };

    // src: PC_PDB_2019
    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
    };

    // src: PC_PDB_2019
    class StackFrame
    {
    public:
        Stack& rkParent;            // 00
        char pad08[0x30];
        unsigned int uiSize;        // 38
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    // Unpacks a bool argument: false unless the variable really holds a bool.
    inline bool UnpackBool(const Variable& arVar)
    {
        if (arVar.VarType.GetRawType() == TypeInfo::kBool)
            return arVar.uiValue != 0;
        return false;
    }
}

namespace BSScript
{
    // Argument auiIndex of the frame as a bool (false when the frame has fewer arguments).
    inline bool GetBoolArg(const StackFrame& arStackFrame, unsigned int auiIndex, unsigned int auiPage)
    {
        if (arStackFrame.uiSize > auiIndex)
            return UnpackBool(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, auiIndex, auiPage));
        return false;
    }
}

typedef void (*NativeBoolBoolStub)(void* apSelf, unsigned int auiStackID, void* apVM, bool abArg1, bool abArg2);

// BSScript::NativeFunction2<StaticFunctionTag,void,bool,bool>::StubHandler<...>::CallStub
bool NativeFunction2_StubHandler_CallStub_8(void* apSelf, NativeBoolBoolStub apStub, bool abArg1, bool abArg2, void* apVM,
    unsigned int auiStackID, PapyrusVariable* apRetVal);

namespace BSScript
{
    // src: PC_PDB_2019 (only what this function uses)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2
    {
    protected:
        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
            Variable& arRetVal, const StackFrame& arStackFrame) const;

    public:
        char pad08[0x48];
        NativeBoolBoolStub pStub;   // 50
    };

    template <class Base, class R, class A1, class A2>
    bool NativeFunction2<Base, R, A1, A2>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
        unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
    {
        unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        bool bArg1 = GetBoolArg(arStackFrame, 0, uiPage);
        bool bArg2 = GetBoolArg(arStackFrame, 1, uiPage);
        return NativeFunction2_StubHandler_CallStub_8(&arSelf, pStub, bArg1, bArg2, &arVM, auiStackID, (PapyrusVariable*)&arRetVal);
    }

    template bool NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch(Variable& arSelf,
        Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
        const StackFrame& arStackFrame) const;
}
}   // namespace f4m_1413cd8d0

// @f4 0x1413cd9c0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cd9d0 {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct VMState {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t BSScript_Stack_GetPageForFrame(VMArgList* argList, VMState* state);
VMValue* BSScript_Stack_GetStackFrameVariable(VMArgList* argList, VMState* state, uint32_t index, uint32_t offset);
uint32_t BSScript_TypeInfo_GetRawType(VMValue* value);
bool NativeFunction3_StubHandler_CallStub(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(VMState* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = BSScript_Stack_GetStackFrameVariable(state->argList, state, index, offset);
        float result;
        if (BSScript_TypeInfo_GetRawType(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool BSScript_NativeFunction3_MarshallAndDispatch(NativeBinding* binding, void* context, void* extra, uint32_t mode, void* argument, VMState* state)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(state->argList, state);
    float first = ReadFloatArgument(state, 0, offset);
    float second = ReadFloatArgument(state, 1, offset);
    float third = ReadFloatArgument(state, 2, offset);
    return NativeFunction3_StubHandler_CallStub(context, binding->target, first, second, third, extra, mode, argument);
}
}   // namespace f4m_1413cd9d0

// @f4 0x1413cdb10
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,TESObjectREFR *,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cdb20 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdb20
template <>
bool NativeFunction3<StaticFunctionTag, void, TESObjectREFR*, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESObjectREFR* arg1 = TypeTraits<TESObjectREFR* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, TESObjectREFR*, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413cdb20

// @f4 0x1413cdc60
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,void,bool,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cdc70 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdc70
template <>
bool NativeFunction3<StaticFunctionTag, void, bool, bool, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    bool arg3 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, bool, bool, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413cdc70

// @f4 0x1413cdd90
// BSScript::NativeFunction4<BSScript::StaticFunctionTag,Actor *,float,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cdda0 {
class Actor;

namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<float>
{
    static float ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kFloat)
            return arVar.value.f;
        return 0.0f;
    }
    static float GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0.0f;
    }
};

Variable BSScript_Internal_CreateVarFromValue_2(Actor* apValue, IVirtualMachine& arVM);

// src: PC_PDB_2019 (NativeFunction4)
template <class Self, class R, class A1, class A2, class A3, class A4> class NativeFunction4
{
public:
    typedef R (*Function)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4);

    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    Function pFunction;
};

// src: PC_PDB_2019 0x1413cdda0
template <>
bool NativeFunction4<StaticFunctionTag, Actor*, float, float, float, float>::MarshallAndDispatch(Variable&, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
                                                                                               const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    float p2 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    float p3 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    float p4 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    Function pFunc = pFunction;
    Variable kResult(BSScript_Internal_CreateVarFromValue_2(pFunc(&arVM, auiStackID, 0, p1, p2, p3, p4), arVM));
    kResult.Swap(arRetVal);
    return true;
}
} // namespace BSScript
}   // namespace f4m_1413cdda0

// @f4 0x1413cdf50
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,BGSListForm *,float,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413cdf60 {
// src: PC_PDB_2019 0x1413cdf60
// BSScript::NativeFunction5<StaticFunctionTag, TESObjectREFR*, BGSListForm*, float, float, float, float>::MarshallAndDispatch

struct Stack;
struct VirtualMachine;
struct BGSListForm;
struct TESObjectREFR;

struct Variable
{
    uint64_t varType;
    union
    {
        uint64_t uiValue;
        float fValue;
    };
};

struct StackFrame
{
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    Variable self;
    uint32_t size;
    bool instructionsValid;
};

typedef TESObjectREFR* (*NativeCallback)(void* vm, uint32_t stackId, void* tag, BGSListForm* list,
                                         float a, float b, float c, float d);

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, const StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, const StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const Variable* value);
BGSListForm* BSScript_TypeTraits_ExtractFromVariable_3(const Variable* value, VirtualMachine* vm);
bool NativeFunction5_StubHandler_CallStub(Variable& self, NativeCallback callback, BGSListForm* list, float a, float b, float c,
                   float d, VirtualMachine* vm, uint32_t stackId, Variable& result);

inline float FloatFromVariable(const Variable& argument)
{
    if (BSScript_TypeInfo_GetRawType(&argument) == 4)
        return argument.fValue;
    return 0.0f;
}

inline float ExtractFloat(const StackFrame& frame, uint32_t index, uint32_t page)
{
    if (frame.size > index)
        return FloatFromVariable(*BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
    return 0.0f;
}

inline BGSListForm* ExtractList(const StackFrame& frame, uint32_t index, uint32_t page, VirtualMachine& vm)
{
    if (frame.size > index)
        return BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page), &vm);
    return 0;
}

struct NativeFunction5
{
    const void* vtable;
    uint64_t metadata[9];
    NativeCallback callback;

    bool BSScript_NativeFunction5_MarshallAndDispatch(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal,
                               const StackFrame& arStackFrame) const;
};

bool NativeFunction5::BSScript_NativeFunction5_MarshallAndDispatch(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID,
                                    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSListForm* const list = ExtractList(arStackFrame, 0, page, arVM);
    const float a = ExtractFloat(arStackFrame, 1, page);
    const float b = ExtractFloat(arStackFrame, 2, page);
    const float c = ExtractFloat(arStackFrame, 3, page);
    const float d = ExtractFloat(arStackFrame, 4, page);
    return NativeFunction5_StubHandler_CallStub(arSelf, callback, list, a, b, c, d, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413cdf60

// @f4 0x1413ce120
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,TESObjectREFR *,TESForm *,float,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ce130 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce130
template <>
bool NativeFunction5<StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESForm* arg1 = TypeTraits<TESForm* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    float arg5 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<TESObjectREFR*, TESForm*, float, float, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413ce130

// @f4 0x1413ce2f0
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,TESObjectREFR *,unsigned int,TESObjectREFR *,TESObjectREFR *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ce300 {
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
struct StaticFunctionTag;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction5<...>::StubHandler<...>::CallStub).
bool NativeFunction5_StubHandler_CallStub_2(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*),
    TESObjectREFR* aArg1, unsigned int aArg2, TESObjectREFR* aArg3, TESObjectREFR* aArg4, TESObjectREFR* aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413ce300
template <>
bool NativeFunction5<StaticFunctionTag, void, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    TESObjectREFR* p1 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    unsigned int p2 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    TESObjectREFR* p4 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    TESObjectREFR* p5 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return NativeFunction5_StubHandler_CallStub_2(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413ce300

// @f4 0x1413ce480
// BSScript::NativeFunction5<BSScript::StaticFunctionTag,void,bool,bool,float,float,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ce490 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce490
template <>
bool NativeFunction5<StaticFunctionTag, void, bool, bool, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<void, bool, bool, float, float, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413ce490

// @f4 0x1413ce650
// BSScript::NativeFunction6<BSScript::StaticFunctionTag,bool,BSFixedString const &,bool,bool,bool,bool,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413ce660 {
struct BSFixedString_1413ce660 { const char* data; };

struct Variable_1413ce660 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413ce660 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1413ce660 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413ce660& self,
        void* vm,
        uint32_t stackId,
        Variable_1413ce660& outResult,
        const StackFrame_1413ce660& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413ce660* frame);
Variable_1413ce660* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413ce660* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_1413ce660* __fastcall BSScript_Variable_AsStringReference(const Variable_1413ce660* var);
void __fastcall BSFixedString_ctor_2(BSFixedString_1413ce660* dst, const char* src);
int __fastcall atexit_f(void (*fn)());
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const Variable_1413ce660* var);
bool __fastcall NativeFunction6_StubHandler_CallStub(Variable_1413ce660* self, void* callback, const BSFixedString_1413ce660* a0, bool a1, bool a2, bool a3, bool a4, bool a5, void* vm, uint32_t stackId, Variable_1413ce660* outResult);
extern BSFixedString_1413ce660 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty)();
}

static inline bool UnpackBool_1413ce660(const Variable_1413ce660* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413ce660
bool NativeFunction_1413ce660::MarshallAndDispatch(
    Variable_1413ce660& self,
    void* vm,
    uint32_t stackId,
    Variable_1413ce660& outResult,
    const StackFrame_1413ce660& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.GetParent(), &frame);

    const BSFixedString_1413ce660* a0;
    if (0 < frame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 0, baseIdx));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty));
        }
        a0 = &DAT_1458d4170;
    }

    bool a1;
    if (1 < frame.GetSize()) {
        a1 = UnpackBool_1413ce660(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 1, baseIdx));
    } else {
        a1 = false;
    }

    bool a2;
    if (2 < frame.GetSize()) {
        a2 = UnpackBool_1413ce660(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 2, baseIdx));
    } else {
        a2 = false;
    }

    bool a3;
    if (3 < frame.GetSize()) {
        a3 = UnpackBool_1413ce660(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 3, baseIdx));
    } else {
        a3 = false;
    }

    bool a4;
    if (4 < frame.GetSize()) {
        a4 = UnpackBool_1413ce660(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 4, baseIdx));
    } else {
        a4 = false;
    }

    bool a5;
    if (5 < frame.GetSize()) {
        a5 = UnpackBool_1413ce660(BSScript_Stack_GetStackFrameVariable(frame.GetParent(), &frame, 5, baseIdx));
    } else {
        a5 = false;
    }

    return NativeFunction6_StubHandler_CallStub(&self, this->callback, a0, a1, a2, a3, a4, a5, vm, stackId, &outResult);
}
}   // namespace f4m_1413ce660

// @f4 0x1413ce870
// GameScript::`anonymous namespace'::FadeThenMainMenuCallback::OnFadeComplete   bgsgamebindings.cpp:954
namespace f4m_1413ce880 {
extern char* appMain;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_FadeThenMainMenuCallback_OnFadeComplete()
{
    char* v1 = appMain;
    *reinterpret_cast<uint8_t*>((v1 + 0x25)) = 0x1;
}
}   // namespace f4m_1413ce880

// @f4 0x1413ce880
// BSScript::TypeTraits<ActorValueInfo *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_1413ce890 {
class Counted_1413ce890
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;      // 0x08
};

struct Variant_1413ce890
{
    explicit Variant_1413ce890(uint32_t t) : raw(0) { type = t; }
    Variant_1413ce890(const Variant_1413ce890& o) : raw(o.raw) {}
    union
    {
        uint64_t raw;
        uint32_t type;
    };
};

class Source_1413ce890
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool Get(uint32_t id, Counted_1413ce890** out);
};

Variant_1413ce890 BSScript_TypeInfo_ctor(Counted_1413ce890** holder, uint32_t flag);

Variant_1413ce890 BSScript_TypeTraits_QTypeInfo(Source_1413ce890* source)
{
    Counted_1413ce890* held = 0;
    bool ok = source->Get(0x62, &held);
    Variant_1413ce890 result = ok ? BSScript_TypeInfo_ctor(&held, 0) : Variant_1413ce890(1);
    Counted_1413ce890* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1413ce890

// @f4 0x1413ceb40
// BSScript::TypeTraits<ActorValueInfo *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413ceb50 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413ceb50_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413ceb50_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413ceb50(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x62, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413ceb50

// @f4 0x1413ceba0
// BSScript::TypeTraits<BGSCameraShot *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413cebb0 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413cebb0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cebb0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cebb0(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x63, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cebb0

// @f4 0x1413cec00
// BSScript::TypeTraits<BGSListForm *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413cec10 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413cec10_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cec10_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cec10(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x5e, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cec10

// @f4 0x1413cec60
// BSScript::TypeTraits<BGSSoundDescriptorForm *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413cec70 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413cec70_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cec70_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cec70(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x84, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cec70

// @f4 0x1413cecd0
// GameScript::`anonymous namespace'::PlayBinkFunctor::WantsRequeue   bgsgamebindings.cpp:107
namespace f4m_1413cece0 {
extern void* DAT_1458d0898;

void UI_GetMenuOpen(void*, void*);
void* InterfaceStrings_QPlayBinkMenu();

void GameScript_PlayBinkFunctor_WantsRequeue()
{
    void* value = DAT_1458d0898;
    UI_GetMenuOpen(value, InterfaceStrings_QPlayBinkMenu());
}
}   // namespace f4m_1413cece0

// @f4 0x142ad8db0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad8dc0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad8dc0

// @f4 0x142ad8dd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad8de0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad8de0

// @f4 0x142ad8df0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad8e00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad8e00

// @f4 0x142ad8e00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad8e10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad8e10

// @f4 0x142ad8e20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad8e30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad8e30

// @f4 0x142ad8e40
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ad8e50 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ad8e50

// @f4 0x142ad8e60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad8e70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad8e70

// @f4 0x142ad8e80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad8e90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad8e90

// @f4 0x142ad8ea0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad8eb0 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad8eb0

// @f4 0x142ad8ed0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad8ee0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad8ee0

// @f4 0x142ad8f00
// GameScript::`anonymous namespace'::`dynamic initializer for 'sPlayBinkFunctorFactory''   bgsgamebindings.cpp:135
namespace f4m_142ad8f10 {
extern unsigned char sPlayBinkFunctorFactory_f[];
void GameScript_DelayFunctorFactory_RegisterFactory(int, void*);
void atexit_f(void (*)());
void GameScript_destroy_sPlayBinkFunctorFactory();

void GameScript_init_sPlayBinkFunctorFactory()
{
    GameScript_DelayFunctorFactory_RegisterFactory(0x19, sPlayBinkFunctorFactory_f);
    atexit_f(GameScript_destroy_sPlayBinkFunctorFactory);
}
}   // namespace f4m_142ad8f10

// @f4 0x142ad8f30
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad8f40 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad8f40

// @f4 0x142ad8f60
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad8f70 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad8f70

// @f4 0x142ad8f90
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad8fa0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad8fa0

// @f4 0x142ad8fc0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad8fd0 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_2(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad8fd0

// @f4 0x142ad8ff0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad9000 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade644;
extern float DAT_145ade648;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade644 = fBS2HkScaleSC_f;
	DAT_145ade648 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad9000

// @f4 0x142ad9020
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad9030 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade634;
extern float DAT_145ade638;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade634 = fHk2BSScaleSC;
	DAT_145ade638 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad9030

// @f4 0x142bf95f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9600 {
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
void DestroyNiPtrArray_142bf9600() {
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
}   // namespace f4m_142bf9600

// @f4 0x142bf96b0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf96c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf96c0

// @f4 0x142bf96c0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf96d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf96d0

// @f4 0x142bf96d0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'sPlayBinkFunctorFactory''
namespace f4m_142bf96e0 {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>, the global factory instance.
struct PlayBinkFunctorFactory {
    const void* vtable;
};

extern const void* const DAT_142d9ce98[]; // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable
extern PlayBinkFunctorFactory sPlayBinkFunctorFactory_f;

void GameScript_DelayFunctorFactory_UnregisterFactory(uint32_t functorType);
void GameScript_DelayFunctorFactory_dtor(PlayBinkFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (static initializer of the global factory instance)
void GameScript_destroy_sPlayBinkFunctorFactory()
{
    sPlayBinkFunctorFactory_f.vtable = DAT_142d9ce98;
    GameScript_DelayFunctorFactory_UnregisterFactory(0x19);
    GameScript_DelayFunctorFactory_dtor(&sPlayBinkFunctorFactory_f);
}
}   // namespace f4m_142bf96e0

// @f4 0x142bf9700
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9710

// @f4 0x142bf9710
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9720

// @f4 0x142bf9720
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9730

// @f4 0x142bf9730
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9740
