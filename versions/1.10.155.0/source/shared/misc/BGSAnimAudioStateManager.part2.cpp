#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include <string.h>
#include <new>

// @f4 0x14016d480
// `anonymous namespace'::GetDescriptorForTag   bgsanimaudiostatemanager.cpp:195
namespace f4m_14016d490 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSSoundDescriptorForm;
class TESActorBase;
class EquippedItem;

// src: PC_PDB_2019 (TESBoundObject: GetSoundForTag in vtable slot 93)
class TESBoundObject : public TESForm
{
public:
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
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& arTag) const;   // slot 93 (+0x2e8)
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaTemplate(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, spExtraList at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cBases[0xe0 - sizeof(TESForm)];
    TESBoundObject* pObjectReference;
    char cData[0x18];
    ExtraDataList* spExtraList;
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActor[0x300 - sizeof(TESObjectREFR)];
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    AIProcess* pCurrentProcess;
};

namespace
{
    // The sound lookup run on each equipped weapon.
    struct SoundForTagFunctor
    {
        BGSSoundDescriptorForm*& rpSound;
        const BSFixedString& rTag;
    };

}

// Passes the equipped items of one form type to the functor.
template <class F>
struct EquippedTypeFilter
{
    const unsigned char& rcType;
    const F* const& rpFunctor;
};

void BSTArray_ForEach(BSTArray<EquippedItem>* apItems, const EquippedTypeFilter<SoundForTagFunctor>& arFilter);   // BSTArray<EquippedItem>::ForEach<lambda>

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();                  // AIProcess::GetEquippedItemArray (its lock)
    BSTArray<EquippedItem>* AIProcess_GetEquippedItemArray();      // AIProcess::GetEquippedItemArray

    // Runs the functor on the equipped items of a form type, under the equipped items' lock.
    template <class F>
    void ForEachEquippedItemOfType(unsigned char acType, const F& arFunctor)
    {
        const F* const pFunctor = &arFunctor;
        BSAutoLock<BSSpinLock> kLock(AIProcess_GetEquippedItemArrayLock());
        BSTArray<EquippedItem>* pItems = AIProcess_GetEquippedItemArray();
        if (pItems)
        {
            const EquippedTypeFilter<F> kFilter = { acType, pFunctor };
            BSTArray_ForEach(pItems, kFilter);
        }
    }
};

namespace
{
    // The sound for the tag: from the actor's equipped weapon, else from its base object, else the sound named by the tag.
    // src: PC_PDB_2019 0x14016d490
    BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& arRef, const BSFixedString& arTag)
    {
        BGSSoundDescriptorForm* psound = 0;
        Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
        AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : 0;
        if (pProcess)
        {
            const SoundForTagFunctor kFunctor = { psound, arTag };
            pProcess->ForEachEquippedItemOfType(0x2b, kFunctor);
        }
        if (!psound)
        {
            TESBoundObject* pObject = arRef.spExtraList->GetLevCreaTemplate(0);
            if (!pObject)
                pObject = arRef.pObjectReference;
            psound = pObject ? pObject->GetSoundForTag(arTag) : 0;
            if (!psound)
                psound = BGSAudio::GetSoundDescriptor(arTag.QString());
        }
        return psound;
    }
}
}   // namespace f4m_14016d490

// @f4 0x14016ec00
// BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>   bsstringutilities.h:33
namespace f4m_14016ec10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14016ec10Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The empty string.
extern const char DAT_142c4bb83[];

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown14016ec10Array {
    // BSTArray<BSFixedString,BSScrapArrayAllocator>::Add, out of line.  src: PC_PDB_2019 0x140039980
    uint32_t BSTArray_Add(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown14016ec10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x14016ec10 (BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>)
void BSStringUtilities_Split(const char* apString, const char* apSplitOn, Unknown14016ec10Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_Add(BSFixedString(DAT_142c4bb83));
    }
}
}   // namespace f4m_14016ec10
