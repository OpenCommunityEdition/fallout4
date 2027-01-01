#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14031e170
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031e180 {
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
}   // namespace f4m_14031e180

// @f4 0x14031e1c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031e1d0 {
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
}   // namespace f4m_14031e1d0

// @f4 0x14031e240
// TESLevSpell::TESLevSpell   teslevspell.cpp:36
namespace f4m_14031e250 {
extern "C" void TESBoundObject_ctor(void* self);
extern "C" void TESLeveledList_ctor(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);
extern "C" void* DAT_142c78b28;
extern "C" void* DAT_142c78e68;

struct TESLevSpell_14031e250 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevSpell_14031e250* TESLevSpell_ctor(TESLevSpell_14031e250* self)
{
    TESBoundObject_ctor(self);
    TESLeveledList_ctor(&self->vtable68);
    self->vtable = &DAT_142c78b28;
    self->vtable68 = &DAT_142c78e68;
    self->unk1a = 0x55;
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace f4m_14031e250

// @f4 0x14031e2a0
// TESLevSpell::~TESLevSpell   teslevspell.cpp:46
namespace f4m_14031e2b0 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
};
extern void* DAT_142c78b28[];
extern void* DAT_142c78e68[];
void TESForm_ClearData(Object* apThis);
void TESLeveledList_dtor(void* apThis);
void TESBoundObject_dtor(Object* apThis);

void TESLevSpell_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c78b28;
	apThis->pVtable68 = DAT_142c78e68;
	TESForm_ClearData(apThis);
	TESLeveledList_dtor(&apThis->pVtable68);
	TESBoundObject_dtor(apThis);
}
}   // namespace f4m_14031e2b0

// @f4 0x14031e760
// TESLevSpell::GetLeveledSpell   teslevspell.cpp:172
namespace f4m_14031e770 {
class SpellItem : public TESForm {
public:
	virtual ~SpellItem();
};

class TESLevSpell;

// src: PC_PDB_2019 0x14031e770
class TESLevSpell {
public:
	SpellItem* GetLeveledSpell(int aeSchool, short asLevel);
};

void TESLevSpell_CalculateCurrentForm(TESLevSpell* self, int aeSchool, short asLevel, TESForm** presultForm, short* pLevel, bool abFlag);

SpellItem* TESLevSpell::GetLeveledSpell(int aeSchool, short asLevel)
{
	TESForm* presultForm = nullptr;
	short scount;
	TESLevSpell_CalculateCurrentForm(this, aeSchool, asLevel, &presultForm, &scount, true);
	if (presultForm)
		return dynamic_cast<SpellItem*>(presultForm);
	return nullptr;
}
}   // namespace f4m_14031e770

// @f4 0x14031e7c0
// TESLevSpell::GetLeveledSpells   teslevspell.cpp:193
namespace f4m_14031e7d0 {
// src: PC_PDB_2019 0x14031e7d0

class SpellItem : public TESForm
{
public:
    virtual ~SpellItem();
};

class TESGlobal;
struct ContainerItemExtra;

struct LEVELED_OBJECT
{
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESLeveledList : public BaseFormComponent
{
public:
    bool GetUseAll();

    TESGlobal* pChanceGlobal;
    void* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
    char padBoundObject[0x48];
};

namespace MagicSystem
{
    enum School
    {
        kSchoolNone = 0
    };
}

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* MemoryManager_Allocate(void* aPool, unsigned int aSize, unsigned int aAlign, bool aClear);
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

class TESLevSpell : public TESBoundObject, public TESLeveledList
{
public:
    virtual ~TESLevSpell();
    BSSimpleList<SpellItem*>* GetLeveledSpells(MagicSystem::School aeSchool, short asLevel);

private:
    void CalculateCurrentForm(MagicSystem::School aeSchool, unsigned short asLevel, TESForm*& arOutForm, unsigned short& arLevel, bool abUseAll);
};

BSSimpleList<SpellItem*>* TESLevSpell::GetLeveledSpells(MagicSystem::School aeSchool, short asLevel)
{
    BSSimpleList<SpellItem*>* pResult = nullptr;

    if (GetUseAll())
    {
        LEVELED_OBJECT* pLeveledList = pLeveledListA;
        if (pLeveledList != nullptr)
        {
            for (unsigned char ucIndex = 0; ucIndex < ucBaseListCount; ++ucIndex)
            {
                    LEVELED_OBJECT* pEntry = &pLeveledList[ucIndex];
                    SpellItem* pSpell = nullptr;
                    TESLevSpell* pSubList;
                    TESForm* pCurrentForm;
                    unsigned short usLevel;

                    if (pResult == nullptr)
                    {
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        void* pMemory = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                        if (pMemory != nullptr)
                        {
                            pResult = (BSSimpleList<SpellItem*>*)pMemory;
                            pResult->m_item = nullptr;
                            pResult->m_pkNext = nullptr;
                        }
                        else
                        {
                            pResult = nullptr;
                        }
                    }

                    pSpell = dynamic_cast<SpellItem*>(pEntry->pForm);
                    if (pSpell != nullptr)
                    {
                        if (pResult->m_item != nullptr)
                        {
                            if (DAT_1438cce00 != 2)
                                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                            void* pMemory = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                            BSSimpleList<SpellItem*>* pNewNode;
                            if (pMemory != nullptr)
                            {
                                pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                pNewNode->m_item = pResult->m_item;
                                pNewNode->m_pkNext = nullptr;
                            }
                            else
                            {
                                pNewNode = nullptr;
                            }
                            pNewNode->m_pkNext = pResult->m_pkNext;
                            pResult->m_pkNext = pNewNode;
                            pResult->m_item = pSpell;
                        }
                        else
                        {
                            pResult->m_item = pSpell;
                        }
                    }
                    else
                    {
                        pSubList = dynamic_cast<TESLevSpell*>(pEntry->pForm);
                        if (pSubList != nullptr)
                        {
                            pCurrentForm = nullptr;
                            pSubList->CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);
                            if (pCurrentForm != nullptr)
                            {
                                pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
                                if (pSpell != nullptr)
                                {
                                    if (pResult->m_item != nullptr)
                                    {
                                        if (DAT_1438cce00 != 2)
                                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                                        void* pMemory = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                                        BSSimpleList<SpellItem*>* pNewNode;
                                        if (pMemory != nullptr)
                                        {
                                            pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                            pNewNode->m_item = pResult->m_item;
                                            pNewNode->m_pkNext = nullptr;
                                        }
                                        else
                                        {
                                            pNewNode = nullptr;
                                        }
                                        pNewNode->m_pkNext = pResult->m_pkNext;
                                        pResult->m_pkNext = pNewNode;
                                        pResult->m_item = pSpell;
                                    }
                                    else
                                    {
                                        pResult->m_item = pSpell;
                                    }
                                }
                            }
                        }
                    }

            }
        }
    }
    else
    {
        TESForm* pCurrentForm = nullptr;
        unsigned short usLevel;
        CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);

        if (pCurrentForm != nullptr)
        {
            SpellItem* pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
            if (pSpell != nullptr)
            {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                void* pMemory = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                if (pMemory != nullptr)
                {
                    pResult = (BSSimpleList<SpellItem*>*)pMemory;
                    pResult->m_item = nullptr;
                    pResult->m_pkNext = nullptr;
                }
                else
                {
                    pResult = nullptr;
                }

                if (pResult->m_item != nullptr)
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    void* pMemory2 = MemoryManager_Allocate(DAT_1438cc980, 0x10, 0, false);
                    BSSimpleList<SpellItem*>* pNewNode = (BSSimpleList<SpellItem*>*)pMemory2;
                    if (pNewNode != nullptr)
                    {
                        pNewNode->m_item = pResult->m_item;
                        pNewNode->m_pkNext = nullptr;
                    }
                    pNewNode->m_pkNext = pResult->m_pkNext;
                    pResult->m_pkNext = pNewNode;
                    pResult->m_item = pSpell;
                }
                else
                {
                    pResult->m_item = pSpell;
                }
            }
        }
    }

    return pResult;
}
}   // namespace f4m_14031e7d0

// @f4 0x14031eb10
// TESLevSpell::GetLeveledSpells   teslevspell.cpp:264
namespace f4m_14031eb20 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 TESLevSpell_GetLeveledSpells(__int64, int, int);
void BSSimpleList_dtor(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESLevSpell_GetLeveledSpells_2(__int64 a0)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1020;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned int v1047;
    __int64 v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1079;
    __int64 v1080;
    unsigned int v1081;
    unsigned int v1082;
    __int64 v1087;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1130;
    unsigned int v1131;
    __int64 v1132;
    __int64 v1146;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    unsigned int v1176;
    __int64 v1177;
    __int64 v1194;
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a0));
    v1011 = (unsigned int)((unsigned int)(v1009));
    v1012 = (unsigned int)((unsigned int)(v1009));
    do {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (unsigned int)(v1012);
        v1015 = (__int64)(v1010);
        v1020 = (__int64)TESLevSpell_GetLeveledSpells((__int64)(v1015), (int)((int)(v1014)), (int)((int)(v1013)));
        v1029 = (__int64)(v1020);
        v1030 = (__int64)(v1020);
        if (v1020 != (__int64)0) {
            do {
                v1031 = (__int64)(*(__int64*)((char*)(v1029)));
                if (v1031 != (__int64)0) {
                    bool notFound;
                    if (v1011 == (__int64)0) {
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1032 = (__int64)((__int64)DAT_1438cce00);
                            v1033 = (__int64)((__int64)DAT_1438cc980);
                            MemoryManager_UpdateInitState((__int64)(v1033), (__int64)(v1032));
                        }
                        v1047 = (unsigned int)((unsigned int)0);
                        v1048 = (__int64)((__int64)DAT_1438cc980);
                        v1049 = (unsigned int)((unsigned int)0);
                        v1050 = (unsigned int)(v1047 + (unsigned int)16);
                        v1020 = (__int64)MemoryManager_Allocate((__int64)(v1048), (int)((int)(v1050)), (int)((int)(v1049)), (int)((int)(v1047)));
                        v1011 = (__int64)(v1020);
                        if (v1020 != (__int64)0) {
                            *(__int64*)((char*)(v1020)) = (__int64)(v1009);
                            *(__int64*)((char*)(v1020) + 8) = (__int64)(v1009);
                        } else {
                            v1011 = (__int64)(v1009);
                        }
                        notFound = true;
                    } else {
                        v1063 = (__int64)(v1011);
                        L14031ebd0:;
                        if ((__int64)*(__int64*)((char*)(v1063)) != v1031) {
                            v1063 = (__int64)(*(__int64*)((char*)(v1063) + 8));
                            if (v1063 != (__int64)0) goto L14031ebd0;
                        }
                        notFound = (v1063 == (__int64)0);
                    }
                    if (!notFound) goto L14031ec45;
                    if ((__int64)*(__int64*)((char*)(v1011)) != v1009) {
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1064 = (__int64)((__int64)DAT_1438cce00);
                            v1065 = (__int64)((__int64)DAT_1438cc980);
                            MemoryManager_UpdateInitState((__int64)(v1065), (__int64)(v1064));
                        }
                        v1079 = (unsigned int)((unsigned int)0);
                        v1080 = (__int64)((__int64)DAT_1438cc980);
                        v1081 = (unsigned int)((unsigned int)0);
                        v1082 = (unsigned int)(v1079 + (unsigned int)16);
                        v1087 = (__int64)MemoryManager_Allocate((__int64)(v1080), (int)((int)(v1082)), (int)((int)(v1081)), (int)((int)(v1079)));
                        v1096 = (__int64)(v1087);
                        if (v1087 != (__int64)0) {
                            v1097 = (__int64)(*(__int64*)((char*)(v1011)));
                            *(__int64*)((char*)(v1096) + 8) = (__int64)(v1009);
                            *(__int64*)((char*)(v1096)) = (__int64)(v1097);
                        } else {
                            v1096 = (__int64)(v1009);
                        }
                        v1020 = (__int64)(*(__int64*)((char*)(v1011) + 8));
                        *(__int64*)((char*)(v1096) + 8) = (__int64)(v1020);
                        *(__int64*)((char*)(v1011) + 8) = (__int64)(v1096);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1031);
                }
                L14031ec45:;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 8));
            } while (v1029 != (__int64)0);
            if ((__int64)*(__int64*)((char*)(v1030) + 8) != v1009) {
                do {
                    v1098 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    v1099 = (__int64)(*(__int64*)((char*)(v1098) + 8));
                    *(__int64*)((char*)(v1098) + 8) = (__int64)(v1009);
                    v1100 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    if (v1100 != (__int64)0) {
                        v1101 = (__int64)(v1100);
                        BSSimpleList_dtor((__int64)(v1101));
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1115 = (__int64)((__int64)DAT_1438cce00);
                            v1116 = (__int64)((__int64)DAT_1438cc980);
                            MemoryManager_UpdateInitState((__int64)(v1116), (__int64)(v1115));
                        }
                        v1130 = (__int64)((__int64)DAT_1438cc980);
                        v1131 = (unsigned int)((unsigned int)0);
                        v1132 = (__int64)(v1100);
                        MemoryManager_Deallocate((__int64)(v1130), (__int64)(v1132), (int)((int)(v1131)));
                    }
                    *(__int64*)((char*)(v1030) + 8) = (__int64)(v1099);
                } while (v1099 != (__int64)0);
            }
            v1146 = (__int64)(v1030);
            *(__int64*)((char*)(v1030)) = (__int64)(v1009);
            BSSimpleList_dtor((__int64)(v1146));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1160 = (__int64)((__int64)DAT_1438cce00);
                v1161 = (__int64)((__int64)DAT_1438cc980);
                MemoryManager_UpdateInitState((__int64)(v1161), (__int64)(v1160));
            }
            v1175 = (__int64)((__int64)DAT_1438cc980);
            v1176 = (unsigned int)((unsigned int)0);
            v1177 = (__int64)(v1030);
            MemoryManager_Deallocate((__int64)(v1175), (__int64)(v1177), (int)((int)(v1176)));
        }
        v1012 = (unsigned int)(v1012 + (unsigned int)1);
    } while ((int)(v1012) < (int)5);
    v1194 = (__int64)(v1011);
    return (__int64)(v1194);
}
}   // namespace f4m_14031eb20

// @f4 0x14031ed10
// TESLevSpell::GetCanContainFormsOfType   teslevspell.cpp:241
namespace f4m_14031ed20 {
// TESLevSpell virtual slot 11: recognized spell category check. // src: RTTI (owner in pack.json)

struct TESLevSpell {
    bool IsSpecialCategory(unsigned int value);
};

bool TESLevSpell::IsSpecialCategory(unsigned int value)
{
    return value == 0x19 || value == 0x55;
}
}   // namespace f4m_14031ed20

// @f4 0x14031ed30
// TESLevSpell::SaveGame   teslevspell.cpp:307
namespace f4m_14031ed40 {
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevSpell_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ed40

// @f4 0x14031ed70
// TESLevSpell::LoadGame   teslevspell.cpp:315
namespace f4m_14031ed80 {
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevSpell_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ed80

// @f4 0x14031edb0
// TESLevSpell::Revert   teslevspell.cpp:323
namespace f4m_14031edc0 {
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevSpell_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031edc0

// @f4 0x14031edf0
// TESLevSpell::CalculateCurrentForm   teslevspell.cpp:97
namespace f4m_14031ee00 {
class ActorValueInfo;
class TESBoundObject : public TESForm {
  char objectState[0x68 - sizeof(TESForm)];
};
namespace MagicSystem {
enum School : int;
}
class MagicItem : public TESForm {
public:
  const ActorValueInfo *GetAssociatedSkill() const {
    struct Virtuals {
      void *formMethods[122];
      const ActorValueInfo *(*getAssociatedSkill)(const MagicItem *);
    };
    return (*reinterpret_cast<Virtuals *const *>(this))
        ->getAssociatedSkill(this);
  }
};
struct LEVELED_OBJECT {
  TESForm *form;
  struct ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
};
class BaseFormComponent;
class TESLeveledList {
public:
  virtual ~TESLeveledList();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent(TESForm *);
  virtual void CopyComponent(BaseFormComponent *);
  virtual void CopyComponent(BaseFormComponent *, TESForm *);
  virtual unsigned char GetChanceNone();

public:
  bool GetCalcAllBelow();

protected:
  struct TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *entries;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, entryCount, chanceNone, listFlags,
      maxUseAllCount;
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
  void CalculateCurrentForm(MagicSystem::School, unsigned short, TESForm *&,
                            unsigned short &, bool);
};
extern unsigned int BSRandom_UnsignedInt(unsigned int aMax);
extern MagicSystem::School MagicSystem_MagicSkillToSchool(ActorValueInfo const *apSkill);

// src: PC_PDB_2019 0x14031ee00
void TESLevSpell::CalculateCurrentForm(MagicSystem::School aeSchool,
                                       unsigned short asLevel,
                                       TESForm *&apOutForm,
                                       unsigned short &asOutCount,
                                       bool abRecurse) {
  apOutForm = 0;
  asOutCount = 0;
  unsigned char chance = GetChanceNone();
  if (chance && static_cast<int>(BSRandom_UnsignedInt(-1) % 100) < chance)
    return;
  unsigned first = -1;
  unsigned short level = 0;
  unsigned char choices = 1;
  LEVELED_OBJECT *objects = entries;
  for (unsigned i = 0; i < entryCount; ++i) {
    LEVELED_OBJECT &entry = objects[i];
    MagicItem *spell = dynamic_cast<MagicItem *>(entry.form);
    unsigned short entryLevel = entry.level;
    if (entryLevel > asLevel ||
        (spell && MagicSystem_MagicSkillToSchool(spell->GetAssociatedSkill()) != aeSchool))
      break;
    if (entryLevel > level && (!level || !GetCalcAllBelow())) {
      choices = 1;
      first = i;
      level = entryLevel;
    } else {
      ++choices;
    }
  }
  if (first > 255)
    return;
  LEVELED_OBJECT &choice = objects[first + BSRandom_UnsignedInt(-1) % choices];
  TESForm *result = choice.form;
  unsigned short count = choice.count;
  TESLevSpell *nested = dynamic_cast<TESLevSpell *>(result);
  if (nested && abRecurse) {
    TESForm *psubform = 0;
    unsigned short ussubcount = 0;
    nested->CalculateCurrentForm(aeSchool, asLevel, psubform, ussubcount,
                                 abRecurse);
    result = psubform;
    count *= ussubcount;
  }
  apOutForm = result;
  asOutCount = count;
}
}   // namespace f4m_14031ee00

// @f4 0x14031f020
// <lambda_8a81a20c6d05610e4e53e6409b501f57>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031f030 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8a81a20c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f030

// @f4 0x14031f0a0
// <lambda_82da6c9b390c34baca4586e02ae03c93>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031f0b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_82da6c9b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f0b0

// @f4 0x14031f120
// <lambda_c7053dbf817b0eba9a311892d1c38b4b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14031f130 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c7053dbf_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031f130

// @f4 0x14031f1b0
// <lambda_9af65224e08d314f2d12f2e524821813>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031f1c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9af65224_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031f1c0

// @f4 0x14031f200
// <lambda_9af65224e08d314f2d12f2e524821813>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14031f210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9af65224(ManagedObject* const& object)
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
}   // namespace f4m_14031f210

// @f4 0x14031f280
// <lambda_30832dc71c718fccf78129ec61a65079>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031f290 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_30832dc7_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14031f290

// @f4 0x14031f2a0
// <lambda_30832dc71c718fccf78129ec61a65079>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14031f2b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_30832dc7(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14031f2b0

// @f4 0x14031f2d0
// <lambda_480acfb0f890f3164d85127a7e0125f9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14031f2e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_480acfb0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14031f2e0

// @f4 0x14031f320
// <lambda_480acfb0f890f3164d85127a7e0125f9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14031f330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_480acfb0(ManagedObject* const& object)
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
}   // namespace f4m_14031f330

// @f4 0x14031f3b0
// ConcreteFormFactory<TESLevSpell,85>::ConcreteFormFactory<TESLevSpell,85>   tesform.h:206
namespace f4m_14031f3c0 {
class TESForm;
class TESLevSpell;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevSpell, 85>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(85, this);
}
}   // namespace f4m_14031f3c0

// @f4 0x14031f420
// BSSimpleList<SpellItem *>::~BSSimpleList<SpellItem *>   bssimplelist.inl:40
namespace f4m_14031f430 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14031f430

// @f4 0x14031f4c0
// ConcreteFormFactory<TESLevSpell,85>::~ConcreteFormFactory<TESLevSpell,85>   tesform.h:207
namespace f4m_14031f4d0 {
class TESForm;
class TESLevSpell;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(85);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031f4d0

// @f4 0x14031f530
// BSSimpleList<SpellItem *>::`scalar deleting destructor'
namespace f4m_14031f540 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSSimpleList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSSimpleList_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031f540

// @f4 0x14031f590
// ConcreteFormFactory<TESLevSpell,85>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f5a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevSpell, 85>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f5a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f600
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031f610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevSpell;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevSpell, 85>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESLevSpell, 85>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevSpell, 85>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031f610
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031f670
// TESLevSpell::`scalar deleting destructor'
namespace f4m_14031f680 {
extern "C" void* DAT_142c78b28;
extern "C" void* DAT_142c78e68;
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESLeveledList_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* TESLevSpell_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142c78b28;
    *reinterpret_cast<void**>(p + 0x68) = &DAT_142c78e68;
    TESForm_ClearData(p);
    TESLeveledList_dtor(p + 0x68);
    TESBoundObject_dtor(p);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_14031f680

// @f4 0x14031f700
// BSSimpleList<SpellItem *>::AddHead   bssimplelist.inl:93
namespace f4m_14031f710 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_14031f710

// @f4 0x14031f7a0
// ConcreteFormFactory<TESLevSpell,85>::Create   tesform.h:210
namespace f4m_14031f7b0 {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void TESBoundObject_ctor(void* form) throw();
void TESLeveledList_ctor(void* member) throw();
void TESForm_SetInitialized(void* form, bool flag) throw();

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c78e68;

class __declspec(novtable) TESLevSpellBase {
public:
    TESLevSpellBase() throw()
    {
        TESBoundObject_ctor(this);
    }

    virtual void Slot0();

    char unknown8[0x12];
    uint8_t formType;
    char unknown1B[0x4d];
};

struct TESLevSpellList {
    TESLevSpellList() throw()
    {
        TESLeveledList_ctor(this);
    }

    const void* vtable;
    char unknown8[0x28];
};

class TESLevSpell : public TESLevSpellBase, public TESLevSpellList {
public:
    TESLevSpell() throw()
    {
        vtable = &DAT_142c78e68;
        formType = 0x55;
        TESForm_SetInitialized(this, true);
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot0();
};

// src: RTTI (TESLevSpell vtable)
// Creates a leveled spell form from the pool, or returns null when the allocation fails.
TESLevSpell* ConcreteFormFactory_Create()
{
    return new TESLevSpell;
}
}   // namespace f4m_14031f7b0

// @f4 0x14031f830
// ConcreteFormFactory<TESLevSpell,85>::GetFormID   tesform.h:219
namespace f4m_14031f840 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevSpellFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x55);
}
}   // namespace f4m_14031f840

// @f4 0x14031f840
// ConcreteFormFactory<TESLevSpell,85>::GetFormName   tesform.h:215
namespace f4m_14031f850 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f850

// @f4 0x14031f850
// BSSimpleList<SpellItem *>::GetItem   bssimplelist.inl:80
namespace f4m_14031f860 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14031f860

// @f4 0x14031f860
// BSSimpleList<SpellItem *>::GetNext   bssimplelist.inl:86
namespace f4m_14031f870 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f870

// @f4 0x14031f870
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectCategory   tesform.h:235
namespace f4m_14031f880 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevSpellFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14031f880

// @f4 0x14031f880
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectName   tesform.h:233
namespace f4m_14031f890 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031f890

// @f4 0x14031f890
// ConcreteObjectFormFactory<TESLevSpell,85,27,2>::GetObjectType   tesform.h:234
namespace f4m_14031f8a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevSpell factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevSpellFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1b);
}
}   // namespace f4m_14031f8a0

// @f4 0x14031f8a0
// BSSimpleList<SpellItem *>::IsInList   bssimplelist.inl:52
namespace f4m_14031f8b0 {
struct ListNode
{
    uint64_t value;
    ListNode* next;
};

bool BSSimpleList_IsInList(ListNode* node, const uint64_t& value)
{
    while (node != NULL && node->value != value)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_14031f8b0

// @f4 0x14031f8c0
// BSSimpleList<SpellItem *>::RemoveAll   bssimplelist.inl:19
namespace f4m_14031f8d0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_scalar_deleting_destructor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_scalar_deleting_destructor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14031f8d0

// @f4 0x1429c40c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c40d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c40d0

// @f4 0x1429c40e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c40f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c40f0

// @f4 0x1429c4100
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c4110 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c4110

// @f4 0x1429c4110
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c4120 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c4120

// @f4 0x1429c4130
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c4140 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c4140

// @f4 0x1429c4150
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c4160 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c4160

// @f4 0x1429c4170
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c4180 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c4180

// @f4 0x1429c4190
// `anonymous namespace'::`dynamic initializer for 'sLeveledSpellFactory''   teslevspell.cpp:30
namespace f4m_1429c41a0 {
extern void* sLeveledSpellFactory_f;
extern void* DAT_142c78f28[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLeveledSpellFactory();
int atexit_f(void (*apFunc)());

void init_sLeveledSpellFactory()
{
	IFormFactory_RegisterFormFactory(0x55, &sLeveledSpellFactory_f);
	sLeveledSpellFactory_f = DAT_142c78f28;
	atexit_f(destroy_sLeveledSpellFactory);
}
}   // namespace f4m_1429c41a0

// @f4 0x1429c41c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c41d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3724;
extern "C" float DAT_1458e3728;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3724 = v;
    DAT_1458e3728 = v;
}
}   // namespace f4m_1429c41d0

// @f4 0x1429c41f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c4200 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3714;
extern "C" float DAT_1458e3718;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3714 = v;
    DAT_1458e3718 = v;
}
}   // namespace f4m_1429c4200

// @f4 0x142b64240
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b64250 {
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
void DestroyNiPtrArray_142b64250() {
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
}   // namespace f4m_142b64250
