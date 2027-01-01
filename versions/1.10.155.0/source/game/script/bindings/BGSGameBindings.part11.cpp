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
