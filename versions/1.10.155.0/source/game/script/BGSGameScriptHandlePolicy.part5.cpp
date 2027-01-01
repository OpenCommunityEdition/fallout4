#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include <stddef.h>
#include <atomic>
#include "BSTArray.h"
#include <new>
#include "BaseFormComponent.h"

// @f4 0x1412e1cb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412e1cc0 {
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
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412e1cc0

// @f4 0x1412e1d00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412e1d10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412e1d10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412e1d10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412e1d10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412e1d10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412e1d10** item)
{
    EntryManager1412e1d10* manager = DAT_1458cd0a0;
    Entry1412e1d10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412e1d10

// @f4 0x1412e1d50
// <lambda_4d1c08999c57ddd39265f5b7103bd44e>::operator()   bgsbasealias.h:166
namespace f4m_1412e1d60 {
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
int lambda_4d1c0899_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412e1d60

// @f4 0x1412e1d80
// <lambda_4d1c08999c57ddd39265f5b7103bd44e>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412e1d90 {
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
int lambda_4d1c0899(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412e1d90

// @f4 0x1412e1db0
// GameScript::HandlePolicy::HandleIsType   bgsgamescripthandlepolicy.cpp:661
namespace f4m_1412e1dc0 {
class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;
extern BGSBaseAlias *GameScript_GetAlias(unsigned short, unsigned);
extern const BGSBaseAlias *BGSLocAlias_IsLocAlias(const BGSBaseAlias *);
extern BGSRefCollectionAlias *BGSRefCollectionAlias_IsRefCollectionAlias(BGSBaseAlias *);
extern BGSRefAlias *BGSRefAlias_IsRefAlias(BGSBaseAlias *);
extern int TESForm_GetFormTypeByNumericID(unsigned);
extern bool TESObjectREFR_IsReferenceFormType(int);

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(unsigned, unsigned __int64) const;
    virtual bool GetHandleType(unsigned __int64, unsigned &) const;
    virtual bool IsHandleLoaded(unsigned __int64) const;
    virtual bool IsHandleObjectAvailable(unsigned __int64) const;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
    virtual unsigned __int64 EmptyHandle() const;
};
}

enum ScriptFormType {
    keyword = 4,
    locationRefType = 5,
    activator = 0x1b,
    talkingActivator = 0x1c,
    flora = 0x29,
    furniture = 0x2a,
    miscItem = 0x23,
    key = 0x2f,
    constructibleObject = 0x8f,
    soulGem = 0x36,
    staticObject = 0x24,
    movableStatic = 0x26,
    reference = 0x40,
    baseAlias = 0xa0,
    refAlias = 0xa1,
    locationAlias = 0xa2,
    refCollectionAlias = 0xa5,
    activeEffect = 0xa3,
    inputEnableLayer = 0xa4
};

// src: PC_PDB_2019 0x1412e1dc0
bool GameScript::HandlePolicy::HandleIsType(unsigned auiType, unsigned __int64 auiHandle) const
{
    bool matches = false;
    if (auiHandle != EmptyHandle()) {
        if (auiType == ~0u) {
            matches = true;
        } else {
            unsigned short kind = static_cast<unsigned short>(auiHandle >> 48);
            if (kind == 0) {
                unsigned short aliasID = static_cast<unsigned short>(auiHandle >> 32);
                bool hasAlias = aliasID != 0xffff;
                if (auiType != baseAlias) {
                    if (auiType == refAlias || auiType == locationAlias || auiType == refCollectionAlias) {
                        if (hasAlias) {
                            BGSBaseAlias *alias = GameScript_GetAlias(aliasID, static_cast<unsigned>(auiHandle));
                            if (alias) {
                                if (auiType == locationAlias)
                                    matches = BGSLocAlias_IsLocAlias(alias) != 0;
                                else if (auiType == refCollectionAlias)
                                    matches = BGSRefCollectionAlias_IsRefCollectionAlias(alias) != 0;
                                else if (auiType == refAlias)
                                    matches = BGSRefAlias_IsRefAlias(alias) != 0;
                            }
                        }
                    } else if (auiType != activeEffect && auiType != inputEnableLayer) {
                        if (auiType == 0) {
                            matches = !hasAlias;
                        } else if (!hasAlias) {
                            int form = TESForm_GetFormTypeByNumericID(static_cast<unsigned>(auiHandle));
                            matches = static_cast<unsigned>(form) == auiType;
                            if (!matches) {
                                switch (auiType) {
                                case keyword: matches = form == locationRefType; break;
                                case activator: matches = form == talkingActivator || form == flora || form == furniture; break;
                                case miscItem: matches = form == key || form == constructibleObject || form == soulGem; break;
                                case staticObject: matches = form == movableStatic; break;
                                case reference: matches = TESObjectREFR_IsReferenceFormType(form); break;
                                }
                            }
                        }
                    }
                } else {
                    matches = hasAlias;
                }
            } else if (kind == 1) {
                matches = auiType == 0 || auiType == reference;
            } else if (kind == 2) {
                matches = auiType == activeEffect;
            } else if (kind == 3) {
                matches = auiType == inputEnableLayer;
            }
        }
    }
    return matches;
}
}   // namespace f4m_1412e1dc0

// @f4 0x1412e2020
// GameScript::HandlePolicy::GetHandleType   bgsgamescripthandlepolicy.cpp:750
namespace f4m_1412e2030 {
// src: PC_PDB_2019 0x1412e2030

enum ENUM_FORM_ID {};

class BGSBaseAlias;

void* BGSLocAlias_IsLocAlias(BGSBaseAlias* apAlias);

class BGSRefCollectionAlias {
public:
    static BGSRefCollectionAlias* IsRefCollectionAlias(BGSBaseAlias* apAlias);
};

class BGSRefAlias {
public:
    static BGSRefAlias* IsRefAlias(BGSBaseAlias* apAlias);
};

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    static ENUM_FORM_ID GetFormTypeByNumericID(unsigned int auiFormID);

    uint64_t f00[3];
    uint16_t f18;
    uint8_t formType; // +0x1a
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t EmptyHandle() const; // +0x30 (6)

    bool GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const;
};

// src: PC_PDB_2019 0x1412e2030
bool HandlePolicy::GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const
{
    bool bValid = (aHandle != EmptyHandle());
    if (bValid) {
        uint16_t usUpper = static_cast<uint16_t>(aHandle >> 48);
        if (usUpper == 0) {
            uint16_t usAlias = static_cast<uint16_t>(aHandle >> 32);
            uint32_t uiFormID = static_cast<uint32_t>(aHandle);
            if (usAlias != 0xffff) {
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                if (pForm && pForm->formType == 0x50) {
                    BGSBaseAlias* pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAlias);
                    if (pAlias) {
                        if (BGSLocAlias_IsLocAlias(pAlias)) {
                            arTypeOut = 0xa2;
                        } else if (BGSRefCollectionAlias::IsRefCollectionAlias(pAlias)) {
                            arTypeOut = 0xa5;
                        } else if (BGSRefAlias::IsRefAlias(pAlias)) {
                            arTypeOut = 0xa1;
                        } else {
                            bValid = false;
                        }
                    } else {
                        bValid = false;
                    }
                } else {
                    bValid = false;
                }
            } else {
                ENUM_FORM_ID eFormType = TESForm::GetFormTypeByNumericID(uiFormID);
                arTypeOut = eFormType;
                bValid = (eFormType != 0);
            }
        } else if (usUpper == 1) {
            arTypeOut = 0x40;
        } else if (usUpper == 2) {
            arTypeOut = 0xa3;
        } else if (usUpper == 3) {
            arTypeOut = 0xa4;
        } else {
            bValid = false;
        }
    }
    return bValid;
}

} // namespace GameScript
}   // namespace f4m_1412e2030

// @f4 0x1412e2140
// GameScript::HandlePolicy::IsHandleLoaded   bgsgamescripthandlepolicy.cpp:798
namespace f4m_1412e2150 {
// TESForm::GetFormByNumericID (not declared in TESForm.h)
TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);

class BGSBaseAlias;

// src: PDB 1.10.155 (base, GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int aiAliasID) const;
};

// src: PDB 1.10.155 (vtable, AliasName at 0x08, pOwningQuest at 0x10)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;  // 0x08
    TESQuest* pOwningQuest;   // 0x10
};

// src: PC_PDB_2019 0x141b20ae0 (IsLayerInUse)
class BSInputEnableManager
{
public:
    bool IsLayerInUse(unsigned int auiLayerID);
};

extern BSInputEnableManager* DAT_1458d0780;

namespace GameScript
{
    // src: PC_PDB_2019 0x1412e2150 (virtual slots 0..6)
    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    namespace
    {
        // src: PC_PDB_2019 0x1412e4cf0
        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID);

        // Q14: bool helper preserves the game's shr/test sequence on iFormFlags bit 21
        inline bool IsFormStillLoading(const TESForm* apForm)
        {
            return ((apForm->iFormFlags >> 21) & 1) != 0;
        }
    }
}

// src: PC_PDB_2019 0x1412e2150
bool GameScript::HandlePolicy::IsHandleLoaded(unsigned __int64 auiHandle) const
{
    bool bLoaded = (auiHandle == EmptyHandle());
    if (!bLoaded)
    {
        unsigned short usType = static_cast<unsigned short>(auiHandle >> 48);
        if (usType == 0)
        {
            unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            if (usAliasID == 0xFFFF)
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                bLoaded = pForm && !IsFormStillLoading(pForm);
            }
            else
            {
                TESForm* pForm = TESForm_GetFormByNumericID(uiFormID);
                BGSBaseAlias* pAlias = 0;
                if (pForm && pForm->cFormType == 0x50)
                {
                    pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAliasID);
                }
                bLoaded = pAlias && !IsFormStillLoading(pAlias->pOwningQuest);
            }
        }
        else if (usType == 1)
        {
            TESObjectREFR* pRefr = GetInventoryObjectRefr(
                static_cast<unsigned short>(auiHandle >> 32),
                static_cast<unsigned int>(auiHandle));
            bLoaded = pRefr && !IsFormStillLoading(pRefr);
        }
        else if (usType == 2)
        {
            TESForm* pForm = TESForm_GetFormByNumericID(static_cast<unsigned int>(auiHandle));
            bLoaded = pForm && !IsFormStillLoading(pForm);
        }
        else if (usType == 3)
        {
            bLoaded = DAT_1458d0780->IsLayerInUse(static_cast<unsigned int>(auiHandle));
        }
    }
    return bLoaded;
}
}   // namespace f4m_1412e2150

// @f4 0x1412e2230
// GameScript::HandlePolicy::IsHandleObjectAvailable   bgsgamescripthandlepolicy.cpp:842
namespace f4m_1412e2240 {
extern unsigned char DAT_1458d0780[];
__int64 TESForm_GetFormByNumericID(int);
__int64 TESQuest_GetAlias(__int64, int);
__int64 GameScript_GetInventoryObjectBase(__int64, __int64);
unsigned char BSInputEnableManager_IsLayerInUse(__int64, __int64);

unsigned char GameScript_HandlePolicy_IsHandleObjectAvailable(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    unsigned char v1039;
    __int64 v1044;
    unsigned char v1054;
    __int64 v1061;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1076;
    unsigned char v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned char t20;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)48);
    if ((unsigned short)(v1004) == (unsigned short)0) {
        v1005 = (__int64)((__int64)(a1));
        v1006 = (unsigned int)((int)65535);
        v1007 = (__int64)((unsigned __int64)(v1005) >> (unsigned char)32);
        v1008 = (unsigned int)((unsigned int)(a1));
        if ((unsigned short)(v1007) != (unsigned short)(v1006)) {
            v1009 = (unsigned int)((unsigned int)0);
            v1014 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
            if (v1014 != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)80) {
                    v1023 = (unsigned int)((unsigned short)(v1007));
                    v1024 = (__int64)(v1014);
                    v1014 = (__int64)TESQuest_GetAlias((__int64)(v1024), (int)((int)(v1023)));
                    v1009 = (__int64)(v1014);
                }
            }
            v1039 = (unsigned char)(v1009 != (__int64)0);
            return (unsigned char)(v1039);
        }
        v1044 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1008)));
        v1054 = (unsigned char)(v1044 != (__int64)0);
        return (unsigned char)(v1054);
    }
    if ((unsigned short)(v1004) == (unsigned short)1) {
        v1061 = (__int64)GameScript_GetInventoryObjectBase((__int64)((unsigned __int64)(a1) >> (unsigned char)32), (__int64)(a1));
        v1070 = (unsigned char)(v1061 != (__int64)0);
        return (unsigned char)(v1070);
    }
    if ((unsigned short)(v1004) == (unsigned short)2) {
        v1071 = (unsigned int)((unsigned int)(a1));
        v1076 = (__int64)TESForm_GetFormByNumericID((int)((int)(v1071)));
        v1085 = (unsigned char)(v1076 != (__int64)0);
        return (unsigned char)(v1085);
    }
    if ((unsigned short)(v1004) == (unsigned short)3) {
        v1086 = (__int64)((__int64)(*(__int64*)DAT_1458d0780));
        t20 = (unsigned char)BSInputEnableManager_IsLayerInUse((__int64)(v1086), (__int64)((__int64)(a1)));
        return (unsigned char)(t20);
    }
    v1087 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1087);
}
}   // namespace f4m_1412e2240

// @f4 0x1412e2300
// GameScript::HandlePolicy::ShouldAttemptToCleanHandle   bgsgamescripthandlepolicy.cpp:868
namespace f4m_1412e2310 {
// GameScript::HandlePolicy, virtual function slot 5.  src: RTTI (GameScript::HandlePolicy vftable)

extern void* DAT_1458cf080;
bool TESDataHandler_IsFormIDCreated(void* a1, uint64_t a2);

struct GameScript {
    bool HandlePolicy(uint64_t a2);
};

bool GameScript::HandlePolicy(uint64_t a2) {
    uint16_t policy = static_cast<uint16_t>(a2 >> 48);
    return policy == 1 || (policy == 0 && TESDataHandler_IsFormIDCreated(DAT_1458cf080, a2));
}
}   // namespace f4m_1412e2310

// @f4 0x1412e2340
// GameScript::HandlePolicy::EmptyHandle   bgsgamescripthandlepolicy.cpp:875
namespace f4m_1412e2350 {
// Returns the constant.
uint64_t GameScript_HandlePolicy_EmptyHandle()
{
    return 0xffff00000000ULL;
}
}   // namespace f4m_1412e2350

// @f4 0x1412e2620
// GameScript::HandlePolicy::HasParent   bgsgamescripthandlepolicy.cpp:961
namespace f4m_1412e2630 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_HandlePolicy_HasParent(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t, void*)>(p0))[1](p0, 0x40, p1);
}
}   // namespace f4m_1412e2630

// @f4 0x1412e2720
// GameScript::HandlePolicy::GetHandleScriptsMovedFrom   bgsgamescripthandlepolicy.cpp:1014
namespace f4m_1412e2730 {
class DispatchInterface1412e2730_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t GameScript_GetInventoryObjectRefr(uint64_t, uint32_t);

uint64_t GameScript_HandlePolicy_GetHandleScriptsMovedFrom(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1412e2730_10*>(arg1)->Invoke();
    if (!(static_cast<uint32_t>((arg2 >> 0x30)) != 1)) {
        const uint64_t callResult2 = GameScript_GetInventoryObjectRefr((arg2 >> 0x20), static_cast<uint32_t>(arg2));
        if (!(callResult2 == 0)) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult2 + 0x14);
            return (static_cast<uint64_t>(value4) | 0xffff00000000ULL);
        }
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1412e2730

// @f4 0x1412e2e00
// GameScript::HandlePolicy::ReleaseHandle   bgsgamescripthandlepolicy.cpp:1132
namespace f4m_1412e2e10 {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern void BSCRC32_GenerateCRC(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned etMemContextS;
template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  unsigned hash(Handle key) const {
    unsigned code;
    BSCRC32_GenerateCRC(&code, key, 0);
    return code;
  }
  bool lookup(Handle key, V &value) const {
    unsigned code = hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (code & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
typedef RegistryMap<unsigned> Counts;
typedef RegistryMap<bool> Flags;
extern bool BSTScatterTableKernel_SetAt(Counts *, Counts::Entry *, unsigned, const Handle &,
                          const unsigned &, const Overwrite &);
extern bool BSTScatterTableKernel_SetAt_2(Flags *, Flags::Entry *, unsigned, const Handle &,
                          const bool &, const Overwrite &);
extern void BSTScatterTableBase_Rehash(Counts *);
extern void BSTScatterTableBase_Rehash_2(Flags *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() { etMemContextS = previous; }
};
struct ScopedLock {
  BSSpinLock *guard;
  explicit ScopedLock(BSSpinLock &l) : guard(&l) { BSSpinLock_Lock(guard, 0); }
  void release() {
    if (guard) {
      long n = guard->lockCount;
      long left = n - 1;
      if (!left) {
        guard->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&guard->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&guard->lockCount);
    }
  }
};
template <class T> struct HandleMap {
  void *policy;
  T table;
};
namespace GameScript {
struct HandlePolicy {
  void *dispatch;
  BSSpinLock lock;
  HandleMap<Counts> persistRefCount;
  HandleMap<Flags> queuedPromotes;
  void ReleaseHandle(Handle key);
};
} // namespace GameScript
// src: RTTI and modding community, HandlePolicy virtual slot 14
void GameScript::HandlePolicy::ReleaseHandle(Handle key) {
  const Handle lookupKey = key;
  ScopedLock locker(this->lock);
  unsigned count;
  Counts &counts = persistRefCount.table;
  if (counts.lookup(lookupKey, count) && count) {
    MemoryContext context(18);
    if (count != 1 && count != ~0u) {
      --count;
      unsigned hash = counts.hash(lookupKey);
      Overwrite overwrite;
      while (
          !BSTScatterTableKernel_SetAt(&counts, counts.entries, hash, key, count, overwrite))
        BSTScatterTableBase_Rehash(&counts);
    } else {
      Flags &flags = queuedPromotes.table;
      bool marked;
      if (flags.lookup(lookupKey, marked) && marked) {
        unsigned code = flags.hash(lookupKey);
        if (flags.entries) {
          Flags::Entry *e = flags.entries + (code & (flags.capacity - 1));
          if (e->next) {
            Flags::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Flags::Entry *next = e->next;
                if (next == flags.sentinel) {
                  if (previous)
                    previous->next = flags.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++flags.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != flags.sentinel);
          }
        }
      } else {
        bool value = false;
        unsigned hash = flags.hash(lookupKey);
        Overwrite overwrite;
        while (
            !BSTScatterTableKernel_SetAt_2(&flags, flags.entries, hash, key, value, overwrite))
          BSTScatterTableBase_Rehash_2(&flags);
      }
      {
        unsigned code = counts.hash(lookupKey);
        if (counts.entries) {
          Counts::Entry *e = counts.entries + (code & (counts.capacity - 1));
          if (e->next) {
            Counts::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Counts::Entry *next = e->next;
                if (next == counts.sentinel) {
                  if (previous)
                    previous->next = counts.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++counts.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != counts.sentinel);
          }
        }
      }
    }
    context.restore();
  }
  locker.release();
}
}   // namespace f4m_1412e2e10

// @f4 0x1412e31d0
// GameScript::HandlePolicy::ConvertHandleToString   bgsgamescripthandlepolicy.cpp:1184
namespace f4m_1412e31e0 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    const char* QString() const throw();
    uint32_t QLength() const throw();

    void* pData;
};

class TESForm {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetEditorName();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t unk08;
    uint32_t uiFlags;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t ucFormType;
};

class TESQuest_1412e31e0 : public TESForm {
};

struct TopicParent_1412e31e0 : public TESForm {
    char unk20[0x20];
    TESQuest_1412e31e0* pQuest;

    bool TestBoolFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    bool IsInitialized() const { return TestBoolFlag(3); }
    TESQuest_1412e31e0* GetOwnerQuest() const { return pQuest; }
};
struct TopicInfo_1412e31e0 : public TESForm {
    TopicParent_1412e31e0* pParent;
    TopicParent_1412e31e0* GetParentTopic() const { return pParent; }
    TESQuest_1412e31e0* GetQuest() const {
        TopicParent_1412e31e0* pTopic = GetParentTopic();
        return (pTopic && pTopic->IsInitialized()) ? pTopic->GetOwnerQuest() : 0;
    }
};

struct Alias_1412e31e0 {
    void* pVtable;
    BSFixedString sName;
    TESForm* pQuest;
};

class BSInputEnableLayer {
public:
    uint32_t DecRef() throw();

    uint32_t uiLayerID;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pHeld = pObject;
        if (pHeld && pHeld->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pHeld, false);
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript {
class HandlePolicy;
}

class BSInputEnableManager {
public:
    bool GetLayer(uint32_t auiLayerID, BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) throw();

private:
    void GetLayerDebugName(uint32_t auiLayerID, BSFixedString& arName) const throw();

    friend class GameScript::HandlePolicy;
};

extern BSInputEnableManager* DAT_1458d0780;

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...) throw();


struct MemoryContextScope_1412e31e0 {
    uint32_t uiPrevious;

    MemoryContextScope_1412e31e0(uint32_t auiContext) : uiPrevious(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~MemoryContextScope_1412e31e0() {
        etMemContextS = uiPrevious;
    }
};

template <uint32_t N>
inline void CopyName_1412e31e0(char (&arDest)[N], const char* apSource) {
    strncpy_s(arDest, N, apSource, N - 1);
    arDest[N - 1] = 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual void V00();
    virtual bool HandleIsType(uint32_t auiType, uint64_t auiHandle) const;
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual uint64_t EmptyHandle() const;
    virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void* GetObjectForHandle(uint32_t auiType, uint64_t auiHandle) const;
    virtual void V13(); virtual void V14();
};
}

namespace GameScript {
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    virtual void ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const;
};
}

// src: PC_PDB_2019 0x1412e31e0
void GameScript::HandlePolicy::ConvertHandleToString(uint64_t auiHandle, BSFixedString& arsString) const {
    char sbuffer[0x104];
    TESForm* pQuest;
    if (auiHandle == EmptyHandle()) {
        strcpy_s(sbuffer, 0x104, "None");
    } else {
        char snameBuffer[0x50];
        uint16_t usType = (uint16_t)(auiHandle >> 48);
        if (usType == 0) {
            if (HandleIsType(0, auiHandle)) {
                TESForm* pForm = (TESForm*)GetObjectForHandle(0, auiHandle);
                if (pForm) {
                    if (pForm->ucFormType == 0x4f) {
                        pQuest = ((TopicInfo_1412e31e0*)pForm)->GetQuest();
                        if (pQuest) {
                            CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on quest %s (%08X)", pForm->uiFormID, snameBuffer, pQuest->uiFormID);
                        } else {
                            FormatTextBuffer(sbuffer, 0x104, "topic info %08X on <nullptr quest>", pForm->uiFormID);
                        }
                    } else {
                        CopyName_1412e31e0(snameBuffer, pForm->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "%s (%08X)", snameBuffer, pForm->uiFormID);
                    }
                    goto done;
                }
            } else if (HandleIsType(0xa0, auiHandle)) {
                Alias_1412e31e0* pAlias = (Alias_1412e31e0*)GetObjectForHandle(0xa0, auiHandle);
                if (pAlias) {
                    CopyName_1412e31e0(snameBuffer, pAlias->sName.QString());
                    if (pAlias->pQuest) {
                        char squestNameBuffer[0x50];
                        CopyName_1412e31e0(squestNameBuffer, pAlias->pQuest->GetEditorName());
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on quest %s (%08X)", snameBuffer, squestNameBuffer, pAlias->pQuest->uiFormID);
                    } else {
                        FormatTextBuffer(sbuffer, 0x104, "alias %s on <nullptr quest> (%08X)", snameBuffer, (uint32_t)auiHandle);
                    }
                    goto done;
                }
            }
            uint16_t usAlias = (uint16_t)(auiHandle >> 32);
            if (usAlias != 0xffff) {
                pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
                if (pQuest) {
                    const char* pName = pQuest->GetEditorName();
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on %squest %s (%08X)", usAlias, pQuest->ucFormType == 0x50 ? "" : "NON-", pName, (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "<nullptr alias> (%hu) on <nullptr quest> (%08X)", usAlias, (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "<nullptr form> (%08X)", (uint32_t)auiHandle);
            }
        } else if (usType == 1) {
            uint16_t usItem = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in container %s (%08X)", usItem, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Item %hu in <nullptr container> (%08X)", usItem, (uint32_t)auiHandle);
            }
        } else if (usType == 2) {
            uint16_t usEffect = (uint16_t)(auiHandle >> 32);
            pQuest = TESForm::GetFormByNumericID((uint32_t)auiHandle);
            if (pQuest) {
                CopyName_1412e31e0(snameBuffer, pQuest->GetEditorName());
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on %s (%08X)", usEffect, snameBuffer, pQuest->uiFormID);
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Active effect %hu on <nullptr actor> (%08X)", usEffect, (uint32_t)auiHandle);
            }
        } else if (usType == 3) {
            BSTSmartPointer<BSInputEnableLayer> penableLayer;
            if (DAT_1458d0780->GetLayer((uint32_t)auiHandle, penableLayer) && penableLayer != 0) {
                BSFixedString sdebugName;
                DAT_1458d0780->GetLayerDebugName(penableLayer->uiLayerID, sdebugName);
                if (sdebugName.QLength() == 0) {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer <no name> (%08X)", (uint32_t)auiHandle);
                } else {
                    FormatTextBuffer(sbuffer, 0x104, "Input enable layer %s (%08X)", sdebugName.QString(), (uint32_t)auiHandle);
                }
            } else {
                FormatTextBuffer(sbuffer, 0x104, "Invalid input enable layer (%08X)", (uint32_t)auiHandle);
            }
        } else {
            FormatTextBuffer(sbuffer, 0x104, "Unknown handle (%016I64X)", auiHandle);
        }
    }
done:
    MemoryContextScope_1412e31e0 context(0x12);
    arsString = sbuffer;
}
}   // namespace f4m_1412e31e0

// @f4 0x1412e3710
// GameScript::HandlePolicy::GetHandleForFormID   bgsgamescripthandlepolicy.cpp:1324
namespace f4m_1412e3720 {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0xffff00000000;

    return result | mask;
}
}   // namespace f4m_1412e3720

// @f4 0x1412e3730
// GameScript::HandlePolicy::GetHandleForAliasID   bgsgamescripthandlepolicy.cpp:1333
namespace f4m_1412e3740 {
// Reasoned: packs a 16-bit high part and a 32-bit low part into a 64-bit key.
uint64_t GameScript_HandlePolicy_GetHandleForAliasID(uint16_t high, uint32_t low)
{
    return ((uint64_t)high << 32) | low;
}
}   // namespace f4m_1412e3740

// @f4 0x1412e3750
// GameScript::HandlePolicy::GetHandleForInventoryID   bgsgamescripthandlepolicy.cpp:1343
namespace f4m_1412e3760 {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = high | low;
    uint64_t mask = 0x1000000000000ULL;

    return combined | mask;
}
}   // namespace f4m_1412e3760

// @f4 0x1412e3770
// GameScript::HandlePolicy::GetHandleForActiveEffectID   bgsgamescripthandlepolicy.cpp:1354
namespace f4m_1412e3780 {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForActiveEffectID(uint16_t cx, uint32_t edx)
{
    uint64_t low = static_cast<uint64_t>(edx);
    uint64_t high = static_cast<uint64_t>(cx) << 32;

    uint64_t combined = low | high;
    uint64_t mask = 0x2000000000000ULL;

    return combined | mask;
}
}   // namespace f4m_1412e3780

// @f4 0x1412e3790
// GameScript::HandlePolicy::GetHandleForInputEnableLayerID   bgsgamescripthandlepolicy.cpp:1364
namespace f4m_1412e37a0 {
extern "C" uint64_t GameScript_HandlePolicy_GetHandleForInputEnableLayerID(uint32_t ecx)
{
    uint64_t result = static_cast<uint64_t>(ecx);
    uint64_t mask = 0x3000000000000;

    return result | mask;
}
}   // namespace f4m_1412e37a0

// @f4 0x1412e4280
// GameScript::HandlePolicy::GetSaveRemappedFormID   bgsgamescripthandlepolicy.cpp:1578
namespace f4m_1412e4290 {
namespace BSCRC32 {
// src: PC_PDB_2019 0x141b107a0
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed) throw();
}

// src: reasoned layout for the scatter table used by ChangedFormIDs
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

private:
    const Entry* Find(const Key& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next) {
            return 0;
        }
        do {
            if (entry->key == key) {
                break;
            }
            entry = entry->next;
            if (!entry) {
                break;
            }
            if (entry == sentinel) {
                entry = 0;
                break;
            }
        } while (entry);
        return entry;
    }

    void* allocatorContext;
    unsigned int growthState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    const Entry* sentinel;
    void* allocationContext;
    Entry* entries;
};

namespace BSScript {
// src: PC_PDB_2019, base of GameScript::HandlePolicy
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
};
}

namespace GameScript {
// src: PC_PDB_2019 0x1412e4290
class HandlePolicy : public BSScript::IObjectHandlePolicy {
public:
    unsigned int GetSaveRemappedFormID(unsigned int aSavedFormID) const;

private:
    mutable BSSpinLock kPersistLock;
    BSTHashMap<unsigned __int64, unsigned int> kPersistRefCount;
    BSTHashMap<unsigned __int64, bool> kQueuedPromotes;
    mutable BSSpinLock RemapLock;
    BSTHashMap<unsigned int, unsigned int> ChangedFormIDs;
};

// src: PC_PDB_2019 0x1412e4290
unsigned int HandlePolicy::GetSaveRemappedFormID(unsigned int aSavedFormID) const {
    BSAutoLock<BSSpinLock> lock(RemapLock);
    ChangedFormIDs.GetAt(aSavedFormID, aSavedFormID);
    return aSavedFormID;
}
}
}   // namespace f4m_1412e4290

// @f4 0x1412e4350
// GameScript::HandlePolicy::DropSaveLoadRemapData   bgsgamescripthandlepolicy.cpp:1587
namespace f4m_1412e4360 {
// GameScript_HandlePolicy_DropSaveLoadRemapData: clears a lock-guarded hash table while a per-thread allocator context is switched to 0x12.
// Layout read from the code: spin lock at +0x70, hash table of 16-byte entries from +0x84.

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();
void BSTScatterTableKernel_NoOpFunctor(void* key, void* value) throw();

// Per-thread memory context id, swapped for the duration of the clear.
extern __declspec(thread) uint32_t etMemContextS;

struct HashEntry {
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct TableOwner {
    uint8_t pad00[0x70];
    BSSpinLock lock;
    uint8_t pad78[0x0C];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint8_t pad90[0x10];
    HashEntry* entries;

    void GameScript_HandlePolicy_DropSaveLoadRemapData();
};

struct MemoryContextScope {
    uint32_t saved;
    explicit MemoryContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

struct SpinLockGuard {
    BSSpinLock* lock;
    explicit SpinLockGuard(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        // the last holder clears the owner before dropping the count
        if (lock) {
            lock->Unlock();
        }
    }
};

void TableOwner::GameScript_HandlePolicy_DropSaveLoadRemapData()
{
    MemoryContextScope context(0x12);
    SpinLockGuard guard(&lock);
    HashEntry* entry = entries;
    if (entry) {
        for (uint32_t left = capacity; left; ) {
            --left;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_1412e4360

// @f4 0x1412e4480
// GameScript::BaseHandleReaderWriter::GetHandleVersion   bgsgamescripthandlepolicy.cpp:1604
namespace f4m_1412e4490 {
// Returns the fixed value 0x2; what the value means is not known yet.
int GameScript_BaseHandleReaderWriter_GetHandleVersion()
{
    return 0x2;
}
}   // namespace f4m_1412e4490

// @f4 0x1412e4490
// GameScript::BaseHandleReaderWriter::WriteHandle   bgsgamescripthandlepolicy.cpp:1613
namespace f4m_1412e44a0 {
struct WriteBuffer_1412e44a0
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint16_t* current;                   
};

struct RecordStream_1412e44a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(uint32_t size, uint16_t* data);

    uint64_t unk08_;                     
    WriteBuffer_1412e44a0* buffer;       
    uint8_t direct;                      
};

struct RecordHandler_1412e44a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28(RecordStream_1412e44a0* stream, uint32_t code);
};

int BSStorage_PrepareStreamBuffer(RecordStream_1412e44a0* stream, int size);
int BSStorage_Write(RecordStream_1412e44a0* stream, uint32_t code);

static __forceinline bool writeWord_1412e44a0(RecordStream_1412e44a0* stream, uint16_t word)
{
    if (stream->direct != 0 && stream->buffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(stream, 2) != 0)
            return false;
        WriteBuffer_1412e44a0* buffer = stream->buffer;
        uint16_t value = word;
        *buffer->current = value;
        ++buffer->current;
        return true;
    }
    if (stream->unk28(2, &word) != 0)
        return false;
    return true;
}

bool GameScript_BaseHandleReaderWriter_WriteHandle(RecordHandler_1412e44a0* handler, RecordStream_1412e44a0* stream, uint64_t packed)
{
    uint16_t kind = (uint16_t)(packed >> 48);
    uint16_t sub = 0;
    uint32_t code = 0;
    bool flag = true;

    if (kind == 0)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 1)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 2)
    {
        sub = (uint16_t)(packed >> 32);
        code = (uint32_t)packed;
    }
    else if (kind == 3)
    {
        flag = false;
        code = (uint32_t)packed;
    }

    bool ok = writeWord_1412e44a0(stream, kind) && writeWord_1412e44a0(stream, sub);

    if (flag)
    {
        if (ok && handler->unk28(stream, code))
            return true;
        return false;
    }
    if (ok && BSStorage_Write(stream, code) == 0)
        return true;
    return false;
}
}   // namespace f4m_1412e44a0

// @f4 0x1412e45f0
// GameScript::BaseHandleReaderWriter::ReadHandle   bgsgamescripthandlepolicy.cpp:1654
namespace f4m_1412e4600 {
struct Cls_1412e4600 {
    void* vtable;
    void* unk08;
};

extern "C" bool GameScript_BaseHandleReaderWriter_ReadHandle(Cls_1412e4600* self, void* arg2, void** out)
{
    void* rcx = self->unk08;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[6])(rcx);
    void** selfVtbl = *reinterpret_cast<void***>(self);
    void* local = rsi;
    bool bl = reinterpret_cast<bool(*)(void*, void*, void**)>(selfVtbl[4])(self, arg2, &local);
    void* rcx2 = self->unk08;
    void** vtbl2 = *reinterpret_cast<void***>(rcx2);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl2[11])(rcx2, local);
    *out = rax;
    if (rax == rsi) {
        *out = local;
    }
    return bl;
}
}   // namespace f4m_1412e4600

// @f4 0x1412e4680
// GameScript::BaseHandleReaderWriter::ReadHandleNoRemap   bgsgamescripthandlepolicy.cpp:1673
namespace f4m_1412e4690 {
class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int aType, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, unsigned int& arType) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
};

class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const = 0;
    virtual void unk28();
    virtual bool ReadFormID(const BSStorage& aStorage, uint32_t& arFormID) const = 0;
};
}

namespace GameScript {
class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter {
public:
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const;

    const BSScript::IObjectHandlePolicy& TheHandlePolicy;
};
}

// src: PC_PDB_2019 0x1412e4690
bool GameScript::BaseHandleReaderWriter::ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& arObjHandle) const
{
    uint16_t usType = 0;
    uint16_t usSecondaryID = 0;
    uint32_t primaryID = 0;
    bool bResult = ReadValue(aStorage, usType);
    const bool bIsHandle = usType != 3;
    bResult = bResult && ReadValue(aStorage, usSecondaryID);
    if (bIsHandle)
        bResult = bResult && ReadFormID(aStorage, primaryID);
    else
        bResult = bResult && ReadValue(aStorage, primaryID);
    if (bResult) {
        if (usType == 1)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x1000000000000ULL;
        else if (usType == 2)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32) | 0x2000000000000ULL;
        else if (usType == 0)
            arObjHandle = primaryID | ((uint64_t)usSecondaryID << 32);
        else if (usType == 3)
            arObjHandle = primaryID | 0x3000000000000ULL;
    } else {
        arObjHandle = TheHandlePolicy.EmptyHandle();
    }
    return bResult;
}
}   // namespace f4m_1412e4690

// @f4 0x1412e4820
// GameScript::DataFileHandleReaderWriter::DataFileHandleReaderWriter   bgsgamescripthandlepolicy.cpp:1724
namespace f4m_1412e4830 {
extern char DAT_142d8e388[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DataFileHandleReaderWriter_ctor(char* p0, char* p1, char* p2)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p2;
    *reinterpret_cast<char**>((p0 + 0x10)) = p1;
    *reinterpret_cast<char**>(p0) = DAT_142d8e388;
    return p0;
}
}   // namespace f4m_1412e4830

// @f4 0x1412e4840
// GameScript::DataFileHandleReaderWriter::WriteFormID   bgsgamescripthandlepolicy.cpp:1733
namespace f4m_1412e4850 {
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

namespace BSScript
{
    struct IObjectHandlePolicy;
    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual unsigned short GetSaveVersion() const = 0;
        virtual bool WriteHandle(BSStorage&, uint64_t) const = 0;
        virtual bool ReadHandle(const BSStorage&, uint64_t&) const = 0;
        virtual bool ReadHandleNoRemap(const BSStorage&, uint64_t&) const = 0;
    };
}

class TESFile;
namespace GameScript
{
    class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage&, unsigned int) const = 0;
        virtual bool ReadFormID(const BSStorage&, unsigned int&) const = 0;
        BSScript::IObjectHandlePolicy* handlePolicy;
    };

    class DataFileHandleReaderWriter : public BaseHandleReaderWriter
    {
    protected:
        virtual bool WriteFormID(BSStorage& storage, unsigned int formID) const;
        TESFile* file;
    };

    // src: PC_PDB_2019 0x1412e4850
    bool DataFileHandleReaderWriter::WriteFormID(BSStorage& storage, unsigned int formID) const
    {
        return storage.Write(formID) == BSStorageDefs::kSuccess;
    }
}
}   // namespace f4m_1412e4850

// @f4 0x1412e48c0
// GameScript::DataFileHandleReaderWriter::ReadFormID   bgsgamescripthandlepolicy.cpp:1743
namespace f4m_1412e48d0 {
// GameScript::DataFileHandleReaderWriter::ReadFormID  // src: PDB 1.10.155

struct TESFile;  // src: PDB 1.10.155

void TESForm_AddCompileIndex(unsigned int* auiID, TESFile* aFile);  // TESForm::AddCompileIndex  // src: PDB 1.10.155

namespace BSStorageDefs {
enum ErrorCode : int  // src: PDB 1.10.155
{
    ERROR_NONE = 0,
    NOTSUPPORTED = 2,
};
}

struct BSStorage;  // src: PDB 1.10.155

struct BSStorageVtbl  // src: PDB 1.10.155
{
    void* reserved0[4];
    BSStorageDefs::ErrorCode (*Read)(BSStorage* aThis, unsigned __int64 aSize, unsigned __int8* aBuffer);
    void* reserved1[8];
};

struct BSStorage  // src: PDB 1.10.155
{
    BSStorageVtbl* vft;
};

namespace GameScript {
struct BaseHandleReaderWriter  // src: PDB 1.10.155
{
    void* vft;
    const void* TheHandlePolicy;
};

struct DataFileHandleReaderWriter : BaseHandleReaderWriter  // src: PDB 1.10.155
{
    TESFile* rkDestFile;

    bool GameScript_DataFileHandleReaderWriter_ReadFormID(BSStorage* arkStorage, unsigned int* aruiFormID);
};
}  // namespace GameScript

bool GameScript::DataFileHandleReaderWriter::GameScript_DataFileHandleReaderWriter_ReadFormID(BSStorage* arkStorage, unsigned int* aruiFormID)
{
    unsigned int formID;
    BSStorageDefs::ErrorCode status = arkStorage->vft->Read(arkStorage, 4, (unsigned __int8*)&formID);
    if (status == BSStorageDefs::ERROR_NONE)
        *aruiFormID = formID;
    bool success = (status == BSStorageDefs::ERROR_NONE);
    if (success)
        TESForm_AddCompileIndex(aruiFormID, rkDestFile);
    else
        *aruiFormID = 0;
    return success;
}
}   // namespace f4m_1412e48d0

// @f4 0x1412e4940
// GameScript::SaveFileHandleReaderWriter::SaveFileHandleReaderWriter   bgsgamescripthandlepolicy.cpp:1757
namespace f4m_1412e4950 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142d8e3c8;
Obj* GameScript_SaveFileHandleReaderWriter_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142d8e3c8; return self; }
}   // namespace f4m_1412e4950

// @f4 0x1412e4960
// GameScript::SaveFileHandleReaderWriter::WriteFormID   bgsgamescripthandlepolicy.cpp:1766
namespace f4m_1412e4970 {
void GameScript_WriteFormIDToSave(void* handle, unsigned int value);

// Forwards the handle and value to the shared writer helper.
struct SaveFileHandleReaderWriter
{
    virtual void GameScript_SaveFileHandleReaderWriter_WriteFormID(void* handle, unsigned int value);
};

void SaveFileHandleReaderWriter::GameScript_SaveFileHandleReaderWriter_WriteFormID(void* handle, unsigned int value)
{
    GameScript_WriteFormIDToSave(handle, value);
}
}   // namespace f4m_1412e4970

// @f4 0x1412e4980
// GameScript::SaveFileHandleReaderWriter::ReadFormID   bgsgamescripthandlepolicy.cpp:1775
namespace f4m_1412e4990 {
void GameScript_ReadFormIDFromSaveNoRemap(void*, void*, void*);

void GameScript_SaveFileHandleReaderWriter_ReadFormID(void* apArg1, void* apArg2, void* apArg3)
{
    GameScript_ReadFormIDFromSaveNoRemap(apArg2, apArg3, apArg3);
}
}   // namespace f4m_1412e4990

// @f4 0x1412e49a0
// GameScript::`anonymous namespace'::GetType   bgsgamescripthandlepolicy.cpp:88
namespace f4m_1412e49b0 {
// src: REASONED extracts the most significant 16 bits of a 64-bit value.
uint16_t ReadHighWordOfQword(uint64_t value) {
    return static_cast<uint16_t>(value >> 48);
}
}   // namespace f4m_1412e49b0

// @f4 0x1412e49b0
// GameScript::`anonymous namespace'::HandleIsAliasOrForm   bgsgamescripthandlepolicy.cpp:97
namespace f4m_1412e49c0 {
// src: reasoned - checks whether the upper sixteen bits are zero.
bool HasZeroUpperWord(unsigned __int64 value)
{
    return static_cast<unsigned int>(value >> 48) == 0;
}
}   // namespace f4m_1412e49c0

// @f4 0x1412e49c0
// GameScript::`anonymous namespace'::HandleIsInventoryID   bgsgamescripthandlepolicy.cpp:105
namespace f4m_1412e49d0 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 1.
bool GameScript_HandleIsInventoryID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 1;
}
}   // namespace f4m_1412e49d0

// @f4 0x1412e49e0
// GameScript::`anonymous namespace'::HandleIsActiveEffectID   bgsgamescripthandlepolicy.cpp:113
namespace f4m_1412e49f0 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 2.
bool GameScript_HandleIsActiveEffectID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 2;
}
}   // namespace f4m_1412e49f0

// @f4 0x1412e4a00
// GameScript::`anonymous namespace'::HandleIsInputEnableLayerID   bgsgamescripthandlepolicy.cpp:121
namespace f4m_1412e4a10 {
// A 64-bit value whose top 16 bits carry a kind tag: whether the tag is 3.
bool GameScript_HandleIsInputEnableLayerID(unsigned __int64 a_value)
{
	return (unsigned int)(a_value >> 48) == 3;
}
}   // namespace f4m_1412e4a10

// @f4 0x1412e4a20
// GameScript::`anonymous namespace'::GetAliasID   bgsgamescripthandlepolicy.cpp:129
namespace f4m_1412e4a30 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are clear, else 0xFFFF.
uint16_t GameScript_GetAliasID(uint64_t handle)
{
    uint16_t result = 0xFFFF;
    if ((uint32_t)(handle >> 48) == 0)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4a30

// @f4 0x1412e4a50
// GameScript::`anonymous namespace'::GetFormID   bgsgamescripthandlepolicy.cpp:143
namespace f4m_1412e4a60 {
// Reasoned: the low 32 bits of a 64-bit handle when its top 16 bits are clear, else 0.
uint32_t GameScript_GetFormID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 0 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4a60

// @f4 0x1412e4a70
// GameScript::`anonymous namespace'::GetUniqueInventoryID   bgsgamescripthandlepolicy.cpp:154
namespace f4m_1412e4a80 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 1, else 0.
uint16_t GameScript_GetUniqueInventoryID(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 1)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4a80

// @f4 0x1412e4a90
// GameScript::`anonymous namespace'::GetContainerID   bgsgamescripthandlepolicy.cpp:168
namespace f4m_1412e4aa0 {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 1, else 0.
uint32_t GameScript_GetContainerID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 1 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4aa0

// @f4 0x1412e4ab0
// GameScript::`anonymous namespace'::GetActiveEffectID   bgsgamescripthandlepolicy.cpp:179
namespace f4m_1412e4ac0 {
// Reasoned: bits 32-47 of a 64-bit handle whose top 16 bits are 2, else 0.
uint16_t GameScript_GetActiveEffectID(uint64_t handle)
{
    uint16_t result = 0;
    if ((uint32_t)(handle >> 48) == 2)
        result = (uint16_t)(handle >> 32);
    return result;
}
}   // namespace f4m_1412e4ac0

// @f4 0x1412e4ad0
// GameScript::`anonymous namespace'::GetEffectTargetID   bgsgamescripthandlepolicy.cpp:193
namespace f4m_1412e4ae0 {
// Reasoned: the low 32 bits of a 64-bit handle whose top 16 bits are 2, else 0.
uint32_t GameScript_GetEffectTargetID(uint64_t handle)
{
    return (uint32_t)(handle >> 48) == 2 ? (uint32_t)handle : 0;
}
}   // namespace f4m_1412e4ae0

// @f4 0x1412e4af0
// GameScript::`anonymous namespace'::GetInputEnableLayerID   bgsgamescripthandlepolicy.cpp:204
namespace f4m_1412e4b00 {
uint32_t GameScript_GetInputEnableLayerID(uint64_t value)
{
    uint32_t tag = (uint32_t)(value >> 48);
    return tag == 3 ? (uint32_t)value : 0xFFFFFFFF;
}
}   // namespace f4m_1412e4b00

// @f4 0x1412e4b10
// GameScript::`anonymous namespace'::GetAlias   bgsgamescripthandlepolicy.cpp:216
namespace f4m_1412e4b20 {
struct Result0;

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* TESForm_GetFormByNumericID(unsigned int);
unsigned int TESQuest_GetAlias(Result0*, unsigned int);

unsigned int GameScript_GetAlias(unsigned short auiArg0, unsigned int auiArg1)
{
	Result0* r0 = TESForm_GetFormByNumericID((unsigned int)auiArg1);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u1a == 0x50)
	{
	if ((unsigned short)((unsigned short)auiArg0) != 0xffff)
	{
	return TESQuest_GetAlias(v0, (unsigned short)((unsigned short)auiArg0));

	}
	}
	}
	return 0;
}
}   // namespace f4m_1412e4b20

// @f4 0x1412e4b60
// GameScript::`anonymous namespace'::FindBaseObjVisitor::operator()   bgsgamescripthandlepolicy.cpp:253
namespace f4m_1412e4b70 {
// The object holding the two pointers.  src: reasoned name
struct Object {
    void* field0;   // +0x00
    void* field8;   // +0x08
};

// The source argument whose first pointer is stored.  src: reasoned name
struct Arg {
    void* field0;   // +0x00
};

extern "C" void BGSInventoryItem_ForEachExtraList(Arg* arg, Object* self);

// Stores the argument's pointer and reports whether the object's own is clear.
// src: reasoned name
bool GameScript_FindBaseObjVisitor_op_call(Object* self, Arg* arg)
{
    self->field8 = arg->field0;
    BGSInventoryItem_ForEachExtraList(arg, self);
    return self->field0 == NULL;
}
}   // namespace f4m_1412e4b70

// @f4 0x1412e4ba0
// GameScript::`anonymous namespace'::FindBaseObjVisitor::operator()   bgsgamescripthandlepolicy.cpp:263
namespace f4m_1412e4bb0 {
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* out16, uint32_t* out32);

struct Cls_1412e4bb0 {
    void* ptr00;
    void* ptr08;
    uint16_t u16_10;
    uint8_t unk12[6];
};

extern "C" uint32_t GameScript_FindBaseObjVisitor_op_call_2(Cls_1412e4bb0* self, void* arg)
{
    uint16_t local30 = 0;
    uint32_t local40 = 0;
    uint32_t edi = 0;
    ExtraDataList_GetUniqueID(arg, &local30, &local40);
    if (local30 == self->u16_10) {
        self->ptr00 = self->ptr08;
    }
    uint8_t dil = (self->ptr00 == nullptr) ? 1 : 0;
    return dil;
}
}   // namespace f4m_1412e4bb0

// @f4 0x1412e4c00
// GameScript::`anonymous namespace'::GetInventoryObjectBase   bgsgamescripthandlepolicy.cpp:279
namespace f4m_1412e4c10 {
struct ResultPair {
    void* object;
    void* field8;
    uint16_t field10;
};

struct ResultArg {
    void* value;
    ResultPair* result;
};

void* TESForm_GetFormByNumericID(uint32_t formId);
void* TESObjectREFR_HasContainer(void* object);
void* BGSInventoryItem_GetScratchItem();
void BSTArray_ForEach(void* object, ResultPair* result);
void TESContainer_ForEachContainerObject(void* object, ResultArg* arg);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

void* GameScript_GetInventoryObjectBase(uint16_t arg0, uint32_t arg1)
{
    void* ret = 0;
    void* object = TESForm_GetFormByNumericID(arg1);
    if (object != 0) {
        void* vresult = (*(void* (**)(void*))((char*)*(void**)object + 0x198))(object);
        if (vresult != 0) {
            ResultPair result;
            result.object = ret;
            result.field8 = ret;
            result.field10 = arg0;

            void* fieldF8 = *(void**)((char*)vresult + 0xf8);
            if (fieldF8 != 0) {
                BSSpinLock* lock = (BSSpinLock*)((char*)fieldF8 + 0x78);
                BSReadWriteLock_LockForRead(lock);
                BSTArray_ForEach((char*)fieldF8 + 0x58, &result);
                if (lock != 0) {
                    BSReadWriteLock_UnlockRead(lock);
                }
            } else {
                void* allocator = TESObjectREFR_HasContainer(vresult);
                if (allocator != 0) {
                    ResultArg arg;
                    arg.value = BGSInventoryItem_GetScratchItem();
                    arg.result = &result;
                    TESContainer_ForEachContainerObject(allocator, &arg);
                }
            }

            ret = result.object;
        }
    }

    return ret;
}
}   // namespace f4m_1412e4c10

// @f4 0x1412e4f30
// GameScript::`anonymous namespace'::FindInputLayerByID   bgsgamescripthandlepolicy.cpp:481
namespace f4m_1412e4f40 {
struct TargetStruct
{
    uint32_t unk00;
};

extern "C" bool GameScript_FindInputLayerByID(TargetStruct* self, uint32_t val)
{
    TargetStruct* target = *(TargetStruct**)self;
    if (target != nullptr)
    {
        if (target->unk00 == val)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1412e4f40

// @f4 0x1412e52e0
// <lambda_335b3efe32e4a293cf6b350adf3dbfb1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412e52f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_335b3efe_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e52f0

// @f4 0x1412e5360
// <lambda_6c02b69007e13d946466f5f8def5492f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412e5370 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6c02b690_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e5370

// @f4 0x1412e53e0
// <lambda_aa27b36bae12774fdd1747424793cd29>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412e53f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aa27b36b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412e53f0

// @f4 0x1412e5470
// <lambda_e292e621651dfb1381c1331abab157ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412e5480 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e292e621_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412e5480

// @f4 0x1412e5490
// <lambda_e292e621651dfb1381c1331abab157ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412e54a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e292e621(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412e54a0

// @f4 0x1412e54e0
// <lambda_f509fee29b7939eb2d9f1c823e7d74fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412e54f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f509fee2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412e54f0

// @f4 0x1412e5530
// <lambda_f509fee29b7939eb2d9f1c823e7d74fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412e5540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f509fee2(ManagedObject* const& object)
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
}   // namespace f4m_1412e5540

// @f4 0x1412e5590
// <lambda_8622111f0d5ce9c1b475a64786a7b1af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412e55a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8622111f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412e55a0

// @f4 0x1412e55e0
// <lambda_8622111f0d5ce9c1b475a64786a7b1af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412e55f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8622111f(ManagedObject* const& object)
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
}   // namespace f4m_1412e55f0

// @f4 0x1412e5660
// <lambda_2cbcd0390020ab116c186f63a1e7efa2>::operator()   tesobjectrefr.h:1015
namespace f4m_1412e5670 {
typedef uint64_t code_t(...);

uint8_t BGSInventoryItem_ForEachExtraList(int64_t, int64_t *a2);

unsigned int lambda_2cbcd039_op_call(int64_t *a1, int *a2)
{
    unsigned int minValue = 1;
    uint64_t *destPtr;
    unsigned int handleValue;
    int64_t targetObject;
    int64_t *sourcePtr;
    int64_t *targetPtr;

    if (a2 != (int *)0x0) {
        destPtr = (uint64_t *)*a1;
        handleValue = (unsigned int)*a2;
        *destPtr = *(uint64_t *)(a2 + 2);
        targetObject = destPtr[1];
        if (targetObject != 0) {
            if (handleValue < minValue) {
                handleValue = minValue;
            }
            *(unsigned int *)(targetObject + 0x20) = handleValue;
        }
        sourcePtr = (int64_t *)*a1;
        targetPtr = (int64_t *)a1[1];
        targetPtr[1] = *sourcePtr;
        BGSInventoryItem_ForEachExtraList((int64_t)sourcePtr, targetPtr);
        minValue = (*targetPtr == 0);
    }
    return minValue;
}
}   // namespace f4m_1412e5670

// @f4 0x1412e56f0
// <lambda_3c69f32d168f096f5b4a6fe24f0547e6>::operator()   tesobjectrefr.h:1015
namespace f4m_1412e5700 {
struct CursorTarget {
    uint8_t header[0x20];
    uint32_t count;
};

struct VisitCursor {
    void* node;
    CursorTarget* target;

    void Set(void* newNode, uint32_t count) {
        node = newNode;
        if (target)
            target->count = count < 1 ? 1 : count;
    }
};

struct VisitState {
    void* visitor;
    int result;
};

struct VisitEntry {
    uint32_t count;
    void* node;
};

void BGSInventoryItem_ForEachExtraList_2(VisitCursor* cursor, VisitState* state);

// Visits one entry: points the cursor at it and runs the visitor.
struct VisitEntryClosure {
    VisitCursor* cursor;
    VisitState* state;

    int lambda_3c69f32d_op_call(VisitEntry* entry) const;
};

int VisitEntryClosure::lambda_3c69f32d_op_call(VisitEntry* entry) const {
    int result = 1;
    if (entry) {
        cursor->Set(entry->node, entry->count);
        VisitState* visit = state;
        BGSInventoryItem_ForEachExtraList_2(cursor, visit);
        result = visit->result;
    }
    return result;
}
}   // namespace f4m_1412e5700

// @f4 0x1412e5790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:606
namespace f4m_1412e57a0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1412e57a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412e57a0

// @f4 0x1412e5860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:606
namespace f4m_1412e5870 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1412e5870(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412e5870

// @f4 0x1412e5930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1200
namespace f4m_1412e5940 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
bool __fastcall GameScript_PersistObject(uint64_t key);
bool __fastcall GameScript_ReleaseObject(uint64_t key);
}

struct IterEntry_1412e5940 {
    uint64_t key;
    uint8_t flag;
    uint8_t pad09[7];
    IterEntry_1412e5940* next;
};

struct IterScatterTable_1412e5940 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry_1412e5940* sentinel;
    uint64_t pad18;
    IterEntry_1412e5940* entries;

    // Iterates scatter-table entries and removes entries whose predicate returns true.
    // src: PC_PDB_2019 0x1412e5940
    void PurgeMatchingEntries();
};

void IterScatterTable_1412e5940::PurgeMatchingEntries() {
    IterEntry_1412e5940* cur = 0;
    IterEntry_1412e5940* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry_1412e5940* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        bool remove = cur->flag ? GameScript_PersistObject(cur->key) : GameScript_ReleaseObject(cur->key);
        if (remove) {
            IterEntry_1412e5940* next = cur->next;
            if (next) {
                IterEntry_1412e5940* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC(&h, cur->key, 0);
                    IterEntry_1412e5940* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->flag = next->flag;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1412e5940

// @f4 0x1412e5ac0
// Find<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,bool __cdecl(BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount> const &,unsigned int),BSTArrayHeapAllocator,   bstarrayalg.h:197
namespace f4m_1412e5ad0 {
struct Cls_1412e5ad0 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" uint32_t Find_f(Cls_1412e5ad0* self, uint32_t* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* base = self->data;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            uint32_t off = i;
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(off) * 8;
            if (pred(elem, *key)) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_1412e5ad0

// @f4 0x1412e5be0
// ActiveEffectList::ForEach<GameScript::`anonymous namespace'::FindActiveEffectFunctor>   magictarget.h:62
namespace f4m_1412e5bf0 {
class TESObjectREFR;

void BSTArray_ForEach_2(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach_2(this);
    unk18--;
}
}   // namespace f4m_1412e5bf0

// @f4 0x1412e5c00
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::FindBaseObjVisitor>   bstarray.h:688
namespace f4m_1412e5c10 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };


    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the base object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindBaseObjVisitor, anonymous namespace; layout from its use)
struct FindBaseObjVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// BSTArray<BGSInventoryItem>::ForEach<FindBaseObjVisitor>: visits the items until the visitor stops.
// src: PC_PDB_2019 0x1412e5c10
BSContainer::ForEachResult BSTArray_ForEach(const BSTArray<BGSInventoryItem>& arItems, FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1412e5c10

// @f4 0x1412e5ce0
// BGSInventoryList::ForEach<GameScript::`anonymous namespace'::FindBaseObjVisitor>   bgsinventorylist.h:147
namespace f4m_1412e5cf0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412e5cf0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1412e5cf0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1412e5cf0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412e5cf0 {
    explicit ReadLockGuard1412e5cf0(ReadWriteLock1412e5cf0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1412e5cf0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1412e5cf0* lock;
};

struct Collection1412e5cf0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412e5cf0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection1412e5cf0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1412e5cf0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_1412e5cf0

// @f4 0x1412e5d30
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::FindRefrObjVisitor>   bstarray.h:688
namespace f4m_1412e5d40 {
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

namespace GameScript {
namespace {
struct FindRefrObjVisitor;
}
}

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>  // src: modding
    // community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachExtraList_2(GameScript::FindRefrObjVisitor& functor);

    TESBoundObject* object;
    void* stacks;
};

namespace GameScript {
namespace {
// Finds a reference's object in the extra data of the items.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindRefrObjVisitor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.BGSInventoryItem_ForEachExtraList_2(*this);
        return result;
    }

    uint8_t pad00[0x8];
    BSContainer::ForEachResult result;  // src: reasoned (+0x8)
};
}
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GameScript::FindRefrObjVisitor>(GameScript::FindRefrObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1412e5d40

// @f4 0x1412e5db0
// BGSInventoryList::ForEach<GameScript::`anonymous namespace'::FindRefrObjVisitor>   bgsinventorylist.h:147
namespace f4m_1412e5dc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1412e5dc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1412e5dc0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1412e5dc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1412e5dc0 {
    explicit ReadLockGuard1412e5dc0(ReadWriteLock1412e5dc0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1412e5dc0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1412e5dc0* lock;
};

struct Collection1412e5dc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1412e5dc0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_3(void* items, void* argument) throw();

// Run BSTArray_ForEach_3 on the items under the read lock.
void Collection1412e5dc0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard1412e5dc0 guard(&lock);
    BSTArray_ForEach_3(items, argument);
}
}   // namespace f4m_1412e5dc0

// @f4 0x1412e5e00
// MagicTarget::ForEachActiveEffect<GameScript::`anonymous namespace'::FindActiveEffectFunctor>   magictarget.h:258
namespace f4m_1412e5e10 {
// MagicTarget_ForEachActiveEffect: forwards to the object's handler (slot 7), marking the handler busy (nesting
// counter at +0x18) for the duration of the call.

struct NestedHandler
{
    void BSTArray_ForEach_2(void* a_argument);

    unsigned char pad00[0x18];
    unsigned char depth;
};

class HandlerOwner
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual NestedHandler* GetHandler();

    void MagicTarget_ForEachActiveEffect(void* a_argument);
};

void HandlerOwner::MagicTarget_ForEachActiveEffect(void* a_argument)
{
    NestedHandler* handler = GetHandler();
    if (handler) {
        ++handler->depth;
        handler->BSTArray_ForEach_2(a_argument);
        --handler->depth;
    }
}
}   // namespace f4m_1412e5e10

// @f4 0x1412e5e40
// TESContainer::ForEachContainerObject<<lambda_2cbcd0390020ab116c186f63a1e7efa2> >   tescontainer.h:183
namespace f4m_1412e5e50 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusID, unsigned int& aruiFormID) const;
};

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
    };


    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The visitor of BGSGameScriptHandlePolicy.cpp that finds the object whose stack has a unique id.
// src: PC_PDB_2019 (GameScript::FindUniqueIDVisitor; layout from its use)
struct FindUniqueIDVisitor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        pCurrentObject = arItem.pObject;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = (*this)(*pStack->spExtra);
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra)
    {
        unsigned short usID = 0;
        unsigned int uiFormID = 0;
        arExtra.GetUniqueID(usID, uiFormID);
        if (usID == usUniqueID)
            pFoundObject = pCurrentObject;
        return pFoundObject ? BSContainer::Stop : BSContainer::Continue;
    }

    TESBoundObject* pFoundObject;
    TESBoundObject* pCurrentObject;
    unsigned short usUniqueID;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the visitor.
class lambda_2cbcd0390020ab116c186f63a1e7efa2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rVisitor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    FindUniqueIDVisitor& rVisitor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x1412e5e50
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_2cbcd0390020ab116c186f63a1e7efa2>(const lambda_2cbcd0390020ab116c186f63a1e7efa2& arFunc);
}   // namespace f4m_1412e5e50

// @f4 0x1412e5f50
// TESContainer::ForEachContainerObject<<lambda_3c69f32d168f096f5b4a6fe24f0547e6> >   tescontainer.h:183
namespace f4m_1412e5f60 {
struct Limits {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t minimum;
};

struct Sink {
    void* value;
    Limits* limits;
};

struct Status {
    uint64_t unk00;
    int32_t state;
};

struct Item {
    uint32_t count;
    void* payload;
};

struct Context {
    Sink* sink;
    Status* status;
};

struct ItemList {
    uint64_t unk00;
    Item** items;
    uint32_t size;

    int TESContainer_ForEachContainerObject_2(Context* ctx);
};

void BGSInventoryItem_ForEachExtraList_2(Sink* sink, Status* status);

static int ApplyItem(Context* ctx, Item* item)
{
    int result = 1;
    if (item) {
        Sink* sink = ctx->sink;
        void* payload = item->payload;
        uint32_t count = item->count;
        sink->value = payload;
        if (sink->limits) {
            if (count < 1)
                count = 1;
            sink->limits->minimum = count;
        }
        Status* status = ctx->status;
        BGSInventoryItem_ForEachExtraList_2(ctx->sink, status);
        result = status->state;
    }
    return result;
}

int ItemList::TESContainer_ForEachContainerObject_2(Context* ctx)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i) {
        result = ApplyItem(ctx, items[i]);
        if (result != 1)
            i = size;
    }
    return result;
}
}   // namespace f4m_1412e5f60

// @f4 0x1412e5ff0
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindBaseObjVisitor>   bgsinventoryitem.h:274
namespace f4m_1412e6000 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetUniqueID  // src: modding community (Buffout 4 PDB)
    void ExtraDataList_GetUniqueID(uint16_t& uniqueID, uint32_t& baseID);
};

namespace GameScript {
namespace {
struct FindBaseObjVisitor;
}
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

namespace GameScript {
namespace {
// Finds the base object of the stack with one unique id.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindBaseObjVisitor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        uint16_t id = 0;
        uint32_t baseID = 0;
        extra->ExtraDataList_GetUniqueID(id, baseID);
        if (id == uniqueID) {
            found = candidate;
        }
        return found == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESForm* found;
    TESForm* candidate;  // src: reasoned (+0x8)
    uint16_t uniqueID;   // src: reasoned (+0x10)
};
}
}

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GameScript::FindBaseObjVisitor>(GameScript::FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(stack->extra);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1412e6000

// @f4 0x1412e6070
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>   bgsinventoryitem.h:274
namespace f4m_1412e6080 {
// src: PC_PDB_2019 0x1412e6080
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }

class TESObjectREFR;
template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: unsigned int bits; };
template <class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle { public: H h; };

class ExtraDataList {
public:
    void GetUniqueID(unsigned short& aId, unsigned int& aUniqueId) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle(void) const;
};

struct SmartPtr_14000ac90 { void* m_p; };
bool ResolveHandle_14000ac90(unsigned int const* aHandle, SmartPtr_14000ac90& aOut);

class RefCounted { public: void** m_vtable; volatile long m_refCount; };
class TESObjectREFR_impl { public: char m_pad[0x20]; RefCounted m_refCounted; };

class BGSInventoryItemStack {
public:
    char m_pad0[0x10];
    BGSInventoryItemStack* m_next;
    ExtraDataList* m_extra;
};
class BGSInventoryItem {
public:
    void* pObject;
    BGSInventoryItemStack* spStackData;
};

class FindRefrObjVisitor {
public:
    void* m_refr;
    int m_count;
    unsigned short m_key;
};

// src: PC_PDB_2019 0x1412e6080
BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_2(BGSInventoryItem const* this_, FindRefrObjVisitor& arFunctor)
{
    BGSInventoryItemStack* stack = this_->spStackData;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    int zero = 0;

    while (stack)
    {
        ExtraDataList* extra = stack->m_extra;
        unsigned short id = (unsigned short)zero;
        unsigned int unique = (unsigned int)zero;
        extra->GetUniqueID(id, unique);
        if (id == arFunctor.m_key)
        {
            SmartPtr_14000ac90 sp;
            unsigned int const* ph = (unsigned int const*)&extra->GetOriginalReferenceHandle();
            sp.m_p = 0;
            ResolveHandle_14000ac90(ph, sp);
            void* found = sp.m_p;
            arFunctor.m_count = zero;
            arFunctor.m_refr = found;
            if (found)
            {
                RefCounted* rc = &((TESObjectREFR_impl*)found)->m_refCounted;
                long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
                if (((prev - 1) & 0x3ff) == 0)
                    ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
            }
        }
        result = (BSContainer::ForEachResult)arFunctor.m_count;
        stack = stack->m_next;
        if (result == BSContainer::kContinue)
            continue;
        break;
    }
    return result;
}
}   // namespace f4m_1412e6080

// @f4 0x1412e6310
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_1412e6320 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1412e6320

// @f4 0x1412e6380
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:342
namespace f4m_1412e6390 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_2(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_2(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1412e6390

// @f4 0x1412e63f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_1412e6400 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1412e6400

// @f4 0x1412e64b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:962
namespace f4m_1412e64c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is unused).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header (BSTHashMap layout).
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t good;        // 0x0c
    MapEntry* sentinel;   // 0x10
    uint64_t allocator;   // 0x18
    MapEntry* entries;    // 0x20
};

// Destroys one entry's key and value.
typedef void (*EntryDestructor)(MapEntry* entry, uint64_t* value);

// Clears the map: destroys every used bucket, optionally frees the bucket block, and resets the counts.
void BSTScatterTableBase_KillTable_2(HashMap* map, EntryDestructor destroy, bool freeEntries)
{
    MapEntry* entry = map->entries;
    if (entry)
    {
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeEntries)
        {
            GameHeapFree(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->good = map->capacity;
}
}   // namespace f4m_1412e64c0

// @f4 0x1412e6570
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:962
namespace f4m_1412e6580 {
struct MemoryManager;
struct EntryOwner;
struct EntryKey;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void GameScript_MergeHandlePromoteFunctor_op_call(EntryOwner* owner, EntryKey* key, uint8_t value);

struct TableEntry
{
    EntryKey* key;
    uint8_t value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_KillTable_3(EntryTable* table, EntryOwner* owner, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                GameScript_MergeHandlePromoteFunctor_op_call(owner, entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_1412e6580

// @f4 0x1412e6630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:438
namespace f4m_1412e6640 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1412e6640

// @f4 0x1412e67a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:438
namespace f4m_1412e67b0 {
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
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
}   // namespace f4m_1412e67b0

// @f4 0x1412e6910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_1412e6920 {
bool BSTScatterTableKernel_SetAt(void* table, void* pTable, unsigned int hash, void* aKey, void* aValue, void* previousValue); // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash(void* table); // src: PDB 1.10.155 (Rehash)
void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 key, int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)

struct ScatterTable
{
    char reserved[0x20];
    void* pTable;

    // BSTScatterTableBase::SetAtImpl  // src: PDB 1.10.155
    bool BSTScatterTableBase_SetAtImpl(unsigned __int64* aKey, unsigned int* aValue, void* previousValue);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl(unsigned __int64* aKey, unsigned int* aValue, void* previousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool inserted = BSTScatterTableKernel_SetAt(this, pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash(this);
        inserted = BSTScatterTableKernel_SetAt(this, pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace f4m_1412e6920

// @f4 0x1412e69a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1058
namespace f4m_1412e69b0 {
// Scatter table base: the table pointer lives at offset 0x20. // src: PDB 1.10.155
struct BSTScatterTableBase {
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155
};

extern "C" {
void BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 key, int seed);
bool BSTScatterTableKernel_SetAt_2(void* table, void* pTable, unsigned int crc, void* key, bool* value, void* previousValue);
void BSTScatterTableBase_Rehash_2(void* table);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_2(BSTScatterTableBase* table, unsigned __int64* aKey, bool* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, *aKey, 0);
    unsigned int hash = crc;

    bool result = BSTScatterTableKernel_SetAt_2(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    while (!result) {
        BSTScatterTableBase_Rehash_2(table);
        result = BSTScatterTableKernel_SetAt_2(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace f4m_1412e69b0

// @f4 0x1412e6a40
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_1412e6a50 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1412e6a50

// @f4 0x1412e6d10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1024
namespace f4m_1412e6d20 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1412e6d20

// @f4 0x1412e6f20
// GameScript::`anonymous namespace'::FindActiveEffectFunctor::operator()   bgsgamescripthandlepolicy.cpp:641
namespace f4m_1412e6f30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindActiveEffectFunctor_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*)>(value4))[0](value4, 1, value1);
                    }
                }
            }
        }
    }
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x8));
    bool value14 = value13 == 0;
    return value14;
}
}   // namespace f4m_1412e6f30

// @f4 0x1412e6f80
// GameScript::`anonymous namespace'::FindRefrObjVisitor::operator()   bgsgamescripthandlepolicy.cpp:306
namespace f4m_1412e6f90 {
void BGSInventoryItem_ForEachExtraList_2(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FindRefrObjVisitor_op_call(char* p0, void* p1)
{
    BGSInventoryItem_ForEachExtraList_2(p1, p0);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x8));
    return v2;
}
}   // namespace f4m_1412e6f90

// @f4 0x1412e7040
// GameScript::`anonymous namespace'::FindUniqueIDVisitor::operator()   bgsgamescripthandlepolicy.cpp:371
namespace f4m_1412e7050 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned char mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14; // +0x14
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


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* ExtraDataList_GetOriginalReferenceHandle(void*, void*);
void* ExtraDataList_GetUniqueID(void*, void*, void*);

int GameScript_FindUniqueIDVisitor_op_call(Object* apArg1, void* apArg2)
{
    int tmp;
    Object3* tmp2;
    int tmp3;
    void* result = ExtraDataList_GetOriginalReferenceHandle(apArg2, &tmp);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(result, &tmp2);
    Object4* value6 = (Object4*)tmp2;
    if (tmp2 != 0 && tmp2->m14 == apArg1->m0->m14)
    {
        tmp3 = 0;
        void* value4 = tmp2;
        ExtraDataList_GetUniqueID(apArg2, &apArg1->mc, &tmp3);
        apArg1->m8 = 0;
        value6 = (Object4*)value4;
    }
    int value11 = apArg1->m8;
    if (value6 != 0)
    {
        Object5* sub = (Object5*)&value6->m20;
        int value8 = apArg1->m8;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value8;
    }
    return value11;
}
}   // namespace f4m_1412e7050

// @f4 0x1412e70e0
// GameScript::`anonymous namespace'::HandlePromoteFunctor::operator()   bgsgamescripthandlepolicy.cpp:577
namespace f4m_1412e70f0 {
uint8_t GameScript_ReleaseObject(char*);
uint8_t GameScript_PersistObject(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_HandlePromoteFunctor_op_call(char* arg0, char* arg1, uint8_t arg2, char* arg3)
{
    if (arg2 != 0) {
        uint8_t result2 = GameScript_PersistObject(arg1);
        *reinterpret_cast<uint8_t*>(arg3) = result2;
        return 1;
    }
    uint8_t result1 = GameScript_ReleaseObject(arg1);
    *reinterpret_cast<uint8_t*>(arg3) = result1;
    return 1;
}
}   // namespace f4m_1412e70f0

// @f4 0x1412e7120
// GameScript::`anonymous namespace'::MergeHandlePromoteFunctor::operator()   bgsgamescripthandlepolicy.cpp:599
namespace f4m_1412e7130 {
// GameScript::(anonymous namespace)::MergeHandlePromoteFunctor::operator() (0x1412e7130): merges one handle's
// persistence wish into the promoted-handle map. A handle already there with a different wish is dropped; a new
// handle is added with its wish.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // Copies the key's value out; false if the key is not there.
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pEntry = FindImpl(pEntries, uiHash, kKey);
        bool bFound = pEntry != 0;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    // Removes the key if it is there.
    __forceinline bool Remove(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        if (!pEntries)
            return false;
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return false;
        entry_type* pPrev = 0;
        do
        {
            if (pEntry->kKey == kKey)
                goto found;
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        return false;
    found:
        entry_type* pNext = pEntry->pNext;
        if (pNext == pSentinel)
        {
            if (pPrev)
                pPrev->pNext = pSentinel;
            pEntry->pNext = 0;
        }
        else
        {
            pEntry->pNext = 0;
            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
            pNext->pNext = 0;
        }
        ++uiFree;
        return true;
    }

protected:
    entry_type* FindImpl(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

private:
    void Rehash();

    friend class BSTScatterTableKernel<Traits>;

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) const {}
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    // Stores the value under the key; false when the table must grow first.
    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor);

    // Stores the value under the key, growing the table until it fits.
    __forceinline void Insert(const key_type& arKey, const value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == arKey)
        {
            pEntry->kValue = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = arKey;
        pFree->kValue = arValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = arKey;
        pBucket->kValue = arValue;
    }
    return true;
}


struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace GameScript
{
    namespace
    {
        // Merges each handle's persistence wish into the promoted-handle map.
        struct MergeHandlePromoteFunctor
        {
            BSContainer::ForEachResult operator()(unsigned __int64 akHandle, bool abOldWantedPersist);

            BSTHashMap<unsigned __int64, bool, BSTDefaultScatterTable>* pPromotedHandles;
        };
    }
}

// src: PC_PDB_2019 0x1412e7130
BSContainer::ForEachResult GameScript::MergeHandlePromoteFunctor::operator()(unsigned __int64 akHandle, bool abOldWantedPersist)
{
    bool bWantedPersist;
    if (pPromotedHandles->GetValue(akHandle, bWantedPersist))
    {
        if (bWantedPersist != abOldWantedPersist)
            pPromotedHandles->Remove(akHandle);
    }
    else
    {
        pPromotedHandles->Insert(akHandle, abOldWantedPersist);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1412e7130

// @f4 0x1412e7310
// BSTScatterTableEntry<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412e7320 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1412e7320

// @f4 0x1412e7360
// BSTScatterTableEntry<unsigned __int64,bool,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1412e7370 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1412e7370

// @f4 0x1412e73b0
// GameScript::BaseHandleReaderWriter::`scalar deleting destructor'
namespace f4m_1412e73c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_BaseHandleReaderWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412e73c0

// @f4 0x1412e7410
// GameScript::DataFileHandleReaderWriter::`scalar deleting destructor'
namespace f4m_1412e7420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_DataFileHandleReaderWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412e7420

// @f4 0x1412e7470
// BSScript::IHandleReaderWriter::`scalar deleting destructor'
namespace f4m_1412e7480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* BSScript_IHandleReaderWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412e7480

// @f4 0x1412e74d0
// GameScript::SaveFileHandleReaderWriter::`scalar deleting destructor'
namespace f4m_1412e74e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_IHandleReaderWriter_dtor(void*, int);

void* GameScript_SaveFileHandleReaderWriter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_IHandleReaderWriter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1412e74e0

// @f4 0x1412e7530
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1412e7540 {
// An object with an intrusive reference count at +4.
struct CountedObject_1412e7540 {
    uint32_t m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct CountedPointer_1412e7540 {
    CountedObject_1412e7540* m_object;

    CountedPointer_1412e7540(const CountedPointer_1412e7540& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray_1412e7540 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t BSTArray_Add(const CountedPointer_1412e7540& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray_1412e7540::BSTArray_Add(const CountedPointer_1412e7540& a_item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer_1412e7540));
    if (index != 0xFFFFFFFF)
        new (static_cast<CountedPointer_1412e7540*>(allocator.data) + index) CountedPointer_1412e7540(a_item);
    return index;
}
}   // namespace f4m_1412e7540

// @f4 0x1412e75a0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1412e75b0 {
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSInputEnableLayerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1412e75b0

// @f4 0x1412e75e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412e75f0 {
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
}   // namespace f4m_1412e75f0

// @f4 0x1412e7630
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,bool,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1412e7640 {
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
}   // namespace f4m_1412e7640

// @f4 0x1412e7800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412e7810 {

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
}   // namespace f4m_1412e7810

// @f4 0x1412e7840
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,bool,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1412e7850 {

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
}   // namespace f4m_1412e7850

// @f4 0x1412e78f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:301
namespace f4m_1412e7900 {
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

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1412e7900

// @f4 0x1412e7950
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:301
namespace f4m_1412e7960 {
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

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1412e7960

// @f4 0x1412e79b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_1412e79c0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1412e79c0

// @f4 0x1412e7a50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1133
namespace f4m_1412e7a60 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool BSTScatterTableBase_GetAtImpl_2(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::BSTScatterTableBase_GetAtImpl_2(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1412e7a60

// @f4 0x1412e7b10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_1412e7b20 {
// BSTScatterTableEntry<unsigned___int64, uint>: one slot of the hash table.
struct UInt64UintEntry {
    uint64_t key;
    uint32_t value;
    UInt64UintEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values uint: the counts of a hash table.
struct UInt64UintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64UintEntry* GetNewEntry(UInt64UintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64UintEntry* UInt64UintEntryKernel::GetNewEntry(UInt64UintEntry* entries)
{
    UInt64UintEntry* entry = nullptr;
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
}   // namespace f4m_1412e7b20

// @f4 0x1412e7b70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:236
namespace f4m_1412e7b80 {
// BSTScatterTableEntry<unsigned___int64, bool>: one slot of the hash table.
struct UInt64BoolEntry {
    uint64_t key;
    bool value;
    UInt64BoolEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values bool: the counts of a hash table.
struct UInt64BoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BoolEntry* GetNewEntry(UInt64BoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BoolEntry* UInt64BoolEntryKernel::GetNewEntry(UInt64BoolEntry* entries)
{
    UInt64BoolEntry* entry = nullptr;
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
}   // namespace f4m_1412e7b80

// @f4 0x1412e7ce0
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1412e7cf0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_1412e7cf0

// @f4 0x1412e7d10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_1412e7d20 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1412e7d20

// @f4 0x1412e7d20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:148
namespace f4m_1412e7d30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1412e7d30

// @f4 0x1412e7d30
// GameScript::`anonymous namespace'::FindActiveEffectFunctor::QEffect   bgsgamescripthandlepolicy.cpp:635
namespace f4m_1412e7d40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* GameScript_FindActiveEffectFunctor_QEffect(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1412e7d40

// @f4 0x1412e7d40
// GameScript::`anonymous namespace'::FindUniqueIDVisitor::QFoundID   bgsgamescripthandlepolicy.cpp:384
namespace f4m_1412e7d50 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int GameScript_FindUniqueIDVisitor_QFoundID(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_1412e7d50

// @f4 0x1412e7d50
// GameScript::`anonymous namespace'::FindBaseObjVisitor::QFoundObj   bgsgamescripthandlepolicy.cpp:240
namespace f4m_1412e7d60 {
__int64 GameScript_FindBaseObjVisitor_QFoundObj(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1412e7d60

// @f4 0x1412e7d60
// GameScript::`anonymous namespace'::FindRefrObjVisitor::QFoundObj   bgsgamescripthandlepolicy.cpp:331
namespace f4m_1412e7d70 {
__int64 GameScript_FindRefrObjVisitor_QFoundObj(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1412e7d70

// @f4 0x1412e7d70
// BSTScatterTableDefaultKVStorage<unsigned __int64,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_1412e7d80 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1412e7d80

// @f4 0x1412e7d80
// BSTScatterTableDefaultKVStorage<unsigned __int64,bool>::QKey   bstscattertable.h:1615
namespace f4m_1412e7d90 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1412e7d90

// @f4 0x1412e7d90
// BSTScatterTableEntry<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1412e7da0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1412e7da0

// @f4 0x1412e7da0
// BSTScatterTableEntry<unsigned __int64,bool,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1412e7db0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_1412e7db0

// @f4 0x1412e7db0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,bool,BSTDefaultScatterTable<unsigned __int64,bool> > >::QSize   bsthashmap.h:309
namespace f4m_1412e7dc0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412e7dc0

// @f4 0x1412e7dc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1243
namespace f4m_1412e7dd0 {
struct Record_1412e7dd0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_1412e7dd0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412e7dd0

// @f4 0x1412e7dd0
// GameScript::`anonymous namespace'::AddUniqueIDVisitor::QSuccess   bgsgamescripthandlepolicy.cpp:431
namespace f4m_1412e7de0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
};

unsigned int GameScript_AddUniqueIDVisitor_QSuccess(UnkObject* self) {
    return self->unk26;
}
}   // namespace f4m_1412e7de0

// @f4 0x1412e7de0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:163
namespace f4m_1412e7df0 {
extern char DAT_14380b2ac;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14380b2ac;
}
}   // namespace f4m_1412e7df0

// @f4 0x1412e7df0
// BSTScatterTableDefaultKVStorage<unsigned __int64,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_1412e7e00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e00

// @f4 0x1412e7e00
// BSTScatterTableDefaultKVStorage<unsigned __int64,bool>::QValue   bstscattertable.h:1616
namespace f4m_1412e7e10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e10

// @f4 0x1412e7e10
// BSTScatterTableEntry<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1412e7e20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e20

// @f4 0x1412e7e20
// BSTScatterTableEntry<unsigned __int64,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1412e7e30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412e7e30

// @f4 0x1412e7e30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_1412e7e40 {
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
void BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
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
			BSTScatterTableKernel_SetAt_3(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412e7e40

// @f4 0x1412e7f40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:916
namespace f4m_1412e7f50 {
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
void BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSTScatterTableKernel_SetAt_4(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1412e7f50

// @f4 0x1412e8050
// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1412e8060 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired);

class BSInputEnableLayer;
extern unsigned int BSInputEnableLayer_DecRef(BSInputEnableLayer *self);

class BSInputEnableLayer {
public:
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && BSInputEnableLayer_DecRef(entry) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> LayerPtr;

extern void BSTArray_DestructItems(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x1412e8060
void BSTArray<LayerPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        LayerPtr* next = static_cast<LayerPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~LayerPtr();
            size = 0;
        }
    } else {
        BSTArray_DestructItems(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(LayerPtr));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412e8060

// @f4 0x1412e8130
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,unsigned int,BSTDefaultScatterTable<unsigned __int64,unsigned int> > >::Remove   bsthashmap.h:238
namespace f4m_1412e8140 {
struct UnkTable_1412e8140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412e8140
{
    uint64_t unk00;
    UnkTable_1412e8140 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1412e8140* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1412e8140* owner, uint64_t* key)
{
    UnkTable_1412e8140* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412e8140

// @f4 0x1412e8180
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,bool,BSTDefaultScatterTable<unsigned __int64,bool> > >::Remove   bsthashmap.h:238
namespace f4m_1412e8190 {
struct UnkTable_1412e8190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412e8190
{
    uint64_t unk00;
    UnkTable_1412e8190 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_1412e8190* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1412e8190* owner, uint64_t* key)
{
    UnkTable_1412e8190* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412e8190

// @f4 0x1412e81d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:691
namespace f4m_1412e81e0 {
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
}   // namespace f4m_1412e81e0

// @f4 0x1412e81f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:691
namespace f4m_1412e8200 {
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
}   // namespace f4m_1412e8200

// @f4 0x1412e8210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1442
namespace f4m_1412e8220 {
// Real name (PC PDB 2019): BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x1412e8220

struct ScatterEntry
{
    unsigned __int64 Key;
    bool Value;
    ScatterEntry* pNext;
};

struct ScatterIterator
{
    ScatterEntry* pCurr;
    const ScatterEntry* pEnd;
};

struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 key, unsigned int len);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

ScatterIterator* BSTScatterTableBase_RemoveAtImpl(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr == nullptr)
        goto label15;

    ScatterEntry* pNext = pCurr->pNext;
    if (pNext != nullptr)
    {
        if (pNext == table->pTerminator)
        {
            unsigned int aiCRC;
            BSCRC32_GenerateCRC(&aiCRC, pCurr->Key, 0);
            ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
            if (bucket != pCurr)
            {
                ScatterEntry** link = &bucket->pNext;
                if (bucket->pNext != pCurr)
                {
                    bool found;
                    do
                    {
                        bucket = *link;
                        found = bucket->pNext == pCurr;
                        link = &bucket->pNext;
                    } while (!found);
                }
                bucket->pNext = table->pTerminator;
            }
            pNext = pCurr;
            goto advance;
        }
        else
        {
            pCurr->Key = pNext->Key;
            pCurr->Value = pNext->Value;
            pCurr->pNext = pNext->pNext;
            if (pNext >= pCurr)
                goto label11;
        }
    advance:
        ++pCurr;
    label11:
        pNext->pNext = nullptr;
        ++table->uiFree;
    }
    while (IsEmpty(pCurr, where->pEnd))
        ++pCurr;
label15:
    const ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_1412e8220

// @f4 0x1412e8310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1159
namespace f4m_1412e8320 {
struct HashMap_1412e8320
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1412e8320* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1412e8320* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e8320

// @f4 0x1412e8360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1159
namespace f4m_1412e8370 {
struct HashMap_1412e8370
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_1412e8370* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1412e8370* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e8370

// @f4 0x1412e83f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_1412e8400 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_1412e8400

// @f4 0x1412e8540
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:370
namespace f4m_1412e8550 {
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
}   // namespace f4m_1412e8550

// @f4 0x1412e8690
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_1412e86a0 {
struct HashMap_1412e86a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412e86a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1412e86a0* map);

void BSTScatterTableBase_SetAtImpl_3(HashMap_1412e86a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1412e86a0

// @f4 0x1412e8720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1077
namespace f4m_1412e8730 {
struct HashMap_1412e8730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1412e8730* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1412e8730* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1412e8730* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1412e8730

// @f4 0x1412e8900
// GameScript::`anonymous namespace'::AddUniqueIDVisitor::WriteDataImpl   bgsgamescripthandlepolicy.cpp:424
namespace f4m_1412e8910 {
void ExtraDataList_SetUniqueID(char*, uint16_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_AddUniqueIDVisitor_WriteDataImpl(char* p0, void* p1, char* p2)
{
    uint16_t v1 = *reinterpret_cast<uint16_t*>((p0 + 0x1C));
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x18));
    char* v3 = *reinterpret_cast<char**>((p2 + 0x18));
    ExtraDataList_SetUniqueID(v3, v1, v2);
    *reinterpret_cast<uint8_t*>((p0 + 0x1E)) = 0x1;
}
}   // namespace f4m_1412e8910

// @f4 0x142ad2720
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad2730 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad2730

// @f4 0x142ad2740
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad2750 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad2750

// @f4 0x142ad2760
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad2770 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad2770

// @f4 0x142ad2770
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad2780 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad2780

// @f4 0x142ad2790
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad27a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad27a0

// @f4 0x142ad27b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad27c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad27c0

// @f4 0x142ad27d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad27e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad27e0

// @f4 0x142ad27f0
// GameScript::`anonymous namespace'::`dynamic initializer for 'kPersistedInputLayers''   bgsgamescripthandlepolicy.cpp:474
namespace f4m_142ad2800 {
extern unsigned char DAT_145adcab0[];
extern unsigned char DAT_145adcac0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void GameScript_destroy_kPersistedInputLayers();

void GameScript_init_kPersistedInputLayers()
{
    BSTArrayHeapAllocator_ctor(DAT_145adcab0);
    BSTArrayBase_ctor(DAT_145adcac0);
    atexit_f(GameScript_destroy_kPersistedInputLayers);
}
}   // namespace f4m_142ad2800

// @f4 0x142ad2820
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad2830 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad2830

// @f4 0x142ad2850
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2860 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad2860

// @f4 0x142ad2880
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2890 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad2890

// @f4 0x142ad28b0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad28c0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad28c0

// @f4 0x142ad28e0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad28f0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString sUngroupedPropertyGroupNameC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

// Dynamic initializer: sets the global string to empty and registers its release at exit.
void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(&sUngroupedPropertyGroupNameC_f, "");
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad28f0

// @f4 0x142ad2910
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad2920 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad2920

// @f4 0x142ad2940
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad2950 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adcae4;
extern float DAT_145adcae8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adcae4 = fBS2HkScaleSC_f;
	DAT_145adcae8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad2950

// @f4 0x142ad2970
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad2980 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adcad4;
extern float DAT_145adcad8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adcad4 = fHk2BSScaleSC;
	DAT_145adcad8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad2980

// @f4 0x142bf6f20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf6f30 {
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
void DestroyNiPtrArray_142bf6f30() {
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
}   // namespace f4m_142bf6f30

// @f4 0x142bf6fb0
// GameScript::`anonymous namespace'::`dynamic atexit destructor for 'kPersistedInputLayers''
namespace f4m_142bf6fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern int DAT_145adcac0;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145adcab0;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
int BSInputEnableLayer_DecRef(void*);

void GameScript_destroy_kPersistedInputLayers()
{
    Object* value7 = (Object*)DAT_145adcab0;
    if (DAT_145adcab0 != 0)
    {
        Object* value6 = (Object*)DAT_145adcab0;
        if (DAT_145adcac0 != 0)
        {
            void* value = DAT_145adcab0;
            int value2 = DAT_145adcac0;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value5;
            do
            {
                value5 = cur->m0;
                if (cur->m0 != 0 && BSInputEnableLayer_DecRef(cur->m0) == 0)
                {
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_145adcab0);
        DAT_145adcac0 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_145adcac0);
    BSTArrayHeapAllocator_dtor(&DAT_145adcab0);
}
}   // namespace f4m_142bf6fc0

// @f4 0x142bf7070
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf7080

// @f4 0x142bf7080
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf7090

// @f4 0x142bf7090
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf70a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf70a0

// @f4 0x142bf70a0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf70b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf70b0

// @f4 0x142bf70b0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf70c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC_2() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf70c0

// @f4 0x142bf70c0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf70d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf70d0
