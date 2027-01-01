#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1407f1d70
// BGSStoryManagerNodeBase::InitializeData   bgsstorymanagernodebase.cpp:31
namespace f4m_1407f1d80 {
// Sets a story manager node's data to its defaults: the form's own defaults, then no parent or previous sibling, no
// quest limit and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class TESForm
{
public:
    void TESForm_InitializeData();                // TESForm::InitializeData

    unsigned char unknown000[0x20];
};

class BGSStoryManagerBranchNode;

// src: RTTI (BGSStoryManagerNodeBase)
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void BGSStoryManagerNodeBase_InitializeData();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    BGSStoryManagerNodeBase* prevSibling;
    uint32_t maxQuests;
    uint32_t flags;
};

void BGSStoryManagerNodeBase::BGSStoryManagerNodeBase_InitializeData()
{
    TESForm::TESForm_InitializeData();
    parent = 0;
    prevSibling = 0;
    maxQuests = 0;
    flags = 0;
}
}   // namespace f4m_1407f1d80

// @f4 0x1407f1da0
// BGSStoryManagerNodeBase::ClearData   bgsstorymanagernodebase.cpp:45
namespace f4m_1407f1db0 {
// Clears a story manager node's data: the form's own data and its conditions, then, unless the data handler is
// clearing all data, detaches an initialized node from its parent branch.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return DAT_1458cf080; }   // src: CommonLibF4 TESDataHandler.h

    unsigned char unknown000[0x100D];
    bool clearingData;                   // src: CommonLibF4 TESDataHandler.h
};

class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void TESForm_ClearData();                // TESForm::ClearData

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

class TESCondition
{
public:
    void TESCondition_ClearAllConditionItems();

    void* head;                          // src: CommonLibF4 TESCondition.h
};

class BGSStoryManagerNodeBase;

class BGSStoryManagerBranchNode
{
public:
    void BGSStoryManagerBranchNode_RemoveChild(BGSStoryManagerNodeBase* child, uint32_t option);
};

// src: RTTI (BGSStoryManagerNodeBase); fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void BGSStoryManagerNodeBase_ClearData();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    unsigned char unknown030[0x10];
    TESCondition conditions;
};

void BGSStoryManagerNodeBase::BGSStoryManagerNodeBase_ClearData()
{
    TESForm::TESForm_ClearData();
    conditions.TESCondition_ClearAllConditionItems();
    if (!TESDataHandler::GetSingleton()->clearingData && TestFlag(3) && parent)
        parent->BGSStoryManagerBranchNode_RemoveChild(this, 0);
}
}   // namespace f4m_1407f1db0

// @f4 0x1407f20a0
// BGSStoryManagerNodeBase::InitItemImpl   bgsstorymanagernodebase.cpp:180
namespace f4m_1407f20b0 {
struct TESFile;
struct BGSStoryManagerBranchNode;

struct BGSStoryManagerNodeBase
{
    uint8_t pad0[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x6];
    uint8_t formType;
    uint8_t pad1b[0xd];
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    uint8_t Conditions;

    void BGSStoryManagerNodeBase_InitItemImpl();
};

struct BGSStoryManagerBranchNode
{
    uint8_t pad0[0x48];
    BSTArrayHeapAllocator ChildrenAlloc;
    BSTArrayBase ChildrenBase;
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d5680[];
extern unsigned char DAT_1436d56b0[];

void TESCondition_InitItem(void*, BGSStoryManagerNodeBase*);
void TESForm_SetInitialized(void*, unsigned char);
extern "C" TESFile* TESForm_GetFile(void*, int);
void TESForm_AddCompileIndex(uint32_t&, TESFile*);
void* TESForm_GetFormByNumericID(uint32_t);
void TESForm_InitItem(void*);
void BGSStoryManagerBranchNode_AddChild(BGSStoryManagerBranchNode*, BGSStoryManagerNodeBase*, int, bool);
bool TESForm_IsDefaultForm(void*);

void BGSStoryManagerNodeBase::BGSStoryManagerNodeBase_InitItemImpl()
{
    if (((uint8_t)(this->formFlags >> 3) & 1) == 0)
    {
        TESCondition_InitItem(&this->Conditions, this);
        TESForm_SetInitialized(this, 1);

        uint32_t iparentID = *(uint32_t*)&this->pParent;
        uint32_t isiblingID = *(uint32_t*)&this->pPrevSibling;

        if (iparentID != 0)
        {
            TESFile* file = TESForm_GetFile(this, -1);
            TESForm_AddCompileIndex(iparentID, file);
            void* form = TESForm_GetFormByNumericID(iparentID);
            this->pParent = (BGSStoryManagerBranchNode*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d5680, 0);
        }

        if (isiblingID != 0)
        {
            TESFile* file = TESForm_GetFile(this, -1);
            TESForm_AddCompileIndex(isiblingID, file);
            void* form = TESForm_GetFormByNumericID(isiblingID);
            this->pPrevSibling = (BGSStoryManagerNodeBase*)__RTDynamicCast(form, 0, DAT_1436cb140, DAT_1436d56b0, 0);
        }

        if (this->pParent != 0)
        {
            TESForm_InitItem(this->pParent);
        }

        if (this->pPrevSibling != 0)
        {
            TESForm_InitItem(this->pPrevSibling);
        }

        BGSStoryManagerBranchNode* parent = this->pParent;
        if (parent != 0)
        {
            if (this->formType != 0x76)
            {
                int idx = -1;
                uint32_t i = 0;
                do
                {
                    if (i >= parent->ChildrenBase.size)
                    {
                        break;
                    }
                    BGSStoryManagerNodeBase** items = (BGSStoryManagerNodeBase**)parent->ChildrenAlloc.data;
                    if (this->pPrevSibling == items[i])
                    {
                        idx = (int)(i + 1);
                    }
                    ++i;
                } while (idx == -1);

                if (idx == -1)
                {
                    BGSStoryManagerBranchNode_AddChild(parent, this, -1, false);
                }
                else
                {
                    BGSStoryManagerBranchNode_AddChild(parent, this, idx, false);
                }
            }
        }
        else if (iparentID == 0)
        {
            TESForm_IsDefaultForm(this);
        }
    }
}
}   // namespace f4m_1407f20b0

// @f4 0x1407f2230
// <lambda_4ddb3f5390e5cb87a2c078df735d1bcc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407f2240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4ddb3f53_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407f2240

// @f4 0x1407f22c0
// <lambda_922721bf4de4c7c67ed29c02cd76f6c0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407f22d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_922721bf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407f22d0

// @f4 0x1407f22e0
// <lambda_922721bf4de4c7c67ed29c02cd76f6c0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407f22f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_922721bf(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407f22f0
