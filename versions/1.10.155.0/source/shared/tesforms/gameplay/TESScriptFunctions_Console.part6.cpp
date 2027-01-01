#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "TESForm.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <intrin.h>

// @f4 0x14051ccd0
// Script::PickClosestActorFunction   tesscriptfunctions_console.cpp:6825
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14051cce0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C"
{
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c49db8[];
extern const char DAT_142c4ffe0[];
extern const char DAT_142c9de98[];
extern unsigned __int64 DAT_1458cee98;
extern unsigned __int64 DAT_1458e0ae0;
extern unsigned __int64 pPlayer;

void BSPointerHandleManagerInterface_GetSmartPointer(const void* handle, void* out);
void BSPointerHandleManagerInterface_GetSmartPointer_2(const void* handle, void* out);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* object, TESObjectREFR* reference, bool useDistance, bool use2D, bool useLOS);
void Script_PutNumericIDInFloat(float* id, float* result);
unsigned int ArrayPartitionRecursive(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void ArrayQuickSortRecursive(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void Console_SetTargetREFR(void* targetMessage);
void ConsoleLog_PrintLine(void* consoleLog, const char* format, const char* editorId, unsigned int formId);
void BSTArrayBase_ctor(void* arrayBase);
bool BSTArrayBase_InitialReserve(void* arrayBase, const void* allocator, unsigned int count, unsigned int itemSize);
unsigned int BSTArrayBase_AddUninitialized(void* arrayBase, const void* allocator, unsigned int capacity, unsigned int itemSize);
void BSTArrayBase_dtor(void* arrayBase);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
}

extern __declspec(thread) TESObjectREFR* Script_pScopeRef;

// src: PDB 1.10.155
template<class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef BSTTuple<float, ReferenceHandle> DistanceTuple;
extern "C" { extern ReferenceHandle Console_hPickRef; }
inline ReferenceHandle GetSelectedRefHandle() { return Console_hPickRef; }

struct SortedActorArray
{
    void* heap;
    void* data;
    unsigned int capacity;
    unsigned int sizeStorage;
    unsigned int size;

    SortedActorArray() : heap(nullptr), data(nullptr), capacity(0) {}
};

struct SortingFunctorStorage
{
    unsigned int reserved;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void** p_pBuffer;
};

union TargetReferenceMessage
{
    void* m_pObject;
    unsigned int handleBits;
};

struct PickClosestActorLocals
{
    SortingFunctorStorage sortingFunctor;
    ActorHandle href;
    SortedActorArray sortedActorArray;
    unsigned int irefID;
    ReferenceHandle aHandle;
    TargetReferenceMessage spref;
    TESObjectREFR* selectedSmartPointer;
    Actor* actorSmartPointer;
    AllocatorFunctorStorage appendFunctor;
    AllocatorFunctorStorage reserveFunctor;
};

struct HighActorHandleArray
{
    void* data;
    unsigned int capacity;
    unsigned int pad_000c;
    unsigned int size;

    ActorHandle* begin() { ActorHandle* p = nullptr; if (size) p = reinterpret_cast<ActorHandle*>(data); return p; }
    ActorHandle* end() { if (!size) return nullptr; return reinterpret_cast<ActorHandle*>(data) + size; }
};

struct ProcessLists
{
    unsigned char pad_0000[0x20];
    unsigned int iNumberHighActors;
    unsigned char pad_0024[0x1c];
    HighActorHandleArray HighActorHandleArray;
};

// src: PC_PDB_2019 0x14051cce0
class Script : public TESForm
{
public:
    static bool PickClosestActorFunction(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

bool Script::PickClosestActorFunction(
    SCRIPT_PARAMETER const* apParameters,
    char const* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    unsigned int numberHighActors = reinterpret_cast<ProcessLists*>(DAT_1458cee98)->iNumberHighActors;

    PickClosestActorLocals locals;
    BSTArrayBase_ctor(&locals.sortedActorArray.size);
    locals.reserveFunctor.vftable = DAT_142c49db8;
    locals.reserveFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
    BSTArrayBase_InitialReserve(&locals.sortedActorArray.size, &locals.reserveFunctor, numberHighActors, 8);

    HighActorHandleArray& highActors = reinterpret_cast<ProcessLists*>(DAT_1458cee98)->HighActorHandleArray;
    for (ActorHandle hrefCopy : highActors)
    {
        locals.href = hrefCopy;
        locals.actorSmartPointer = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_2(&locals.href, &locals.actorSmartPointer);

        Actor* actor = static_cast<Actor*>(locals.actorSmartPointer);
        if (actor)
        {
            float distance = TESObjectREFR_GetDistanceSqFromReference(
                actor,
                reinterpret_cast<TESObjectREFR*>(pPlayer),
                false,
                false,
                true);

            locals.appendFunctor.vftable = DAT_142c49db8;
            locals.appendFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
            unsigned int index = BSTArrayBase_AddUninitialized(
                &locals.sortedActorArray.size,
                &locals.appendFunctor,
                locals.sortedActorArray.capacity,
                8);
            locals.appendFunctor.vftable = DAT_142c496c8;

            if (index != 0xffffffff)
            {
                DistanceTuple* element =
                    reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data) + index;
                if (element)
                {
                    element->second.iBits = locals.href.iBits;
                    element->first = distance;
                }
            }

            static_cast<BSHandleRefObject*>(actor)->DecRefCount();
        }
    }

    if (locals.sortedActorArray.size != 0)
    {
        if (locals.sortedActorArray.size > 1)
        {
            unsigned int lastIndex = locals.sortedActorArray.size - 1;
            if (lastIndex != 0)
            {
                unsigned int partitionIndex = ArrayPartitionRecursive(
                    &locals.sortedActorArray,
                    &locals.sortingFunctor,
                    0,
                    lastIndex);
                if (partitionIndex != 0)
                {
                    ArrayQuickSortRecursive(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        0,
                        partitionIndex - 1);
                }
                if (partitionIndex < locals.sortedActorArray.size - 1)
                {
                    ArrayQuickSortRecursive(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        partitionIndex + 1,
                        lastIndex);
                }
            }
        }

        unsigned int selectedIndex = 0xffffffff;
        for (int index = 0; static_cast<unsigned int>(index) < locals.sortedActorArray.size && selectedIndex == 0xffffffff; ++index)
        {
            if (GetSelectedRefHandle().iBits == reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data)[index].second.iBits)
                selectedIndex = static_cast<unsigned int>(index);
        }
        unsigned int sortedCount = locals.sortedActorArray.size;

        unsigned int nextIndex;
        if (selectedIndex >= sortedCount - 1)
            nextIndex = 0;
        else
            nextIndex = selectedIndex + 1;

        DistanceTuple* tuples = reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data);
        locals.aHandle = tuples[nextIndex].second;
        locals.spref.handleBits = locals.aHandle.iBits;
        Console_SetTargetREFR(&locals.spref);

        locals.selectedSmartPointer = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&locals.aHandle, &locals.selectedSmartPointer);
        TESObjectREFR* selectedReference = static_cast<TESObjectREFR*>(locals.selectedSmartPointer);

        unsigned int formId;
        char const* editorId;
        if (selectedReference)
        {
            formId = selectedReference->iFormID;
            editorId = selectedReference->GetFormEditorID();
        }
        else
        {
            formId = 0;
            editorId = DAT_142c4ffe0;
        }

        ConsoleLog_PrintLine(
            reinterpret_cast<void*>(DAT_1458e0ae0),
            DAT_142c9de98,
            editorId,
            formId);

        Script_pScopeRef = selectedReference;

        unsigned int resultId;
        if (selectedReference)
            resultId = selectedReference->iFormID;
        else
            resultId = 0;
        locals.irefID = resultId;
        Script_PutNumericIDInFloat(reinterpret_cast<float*>(&locals.irefID), &afReturnValue);

        if (selectedReference)
            static_cast<BSHandleRefObject*>(selectedReference)->DecRefCount();
    }

    if (locals.sortedActorArray.data)
    {
        BSScrapArrayAllocator_Deallocate(
            reinterpret_cast<BSScrapArrayAllocator*>(&locals.sortedActorArray));
        locals.sortedActorArray.size = 0;
    }
    BSTArrayBase_dtor(&locals.sortedActorArray.size);

    return true;
}
}   // namespace f4m_14051cce0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
