#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1413faba0
// GameScript::`anonymous namespace'::mem_MiscObject_GetObjectComponentCount   bgstesobjectmiscbindings.cpp:27
namespace f4m_1413fabb0 {
// src: PC_PDB_2019 0x1413fabb0

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSComponent : public TESForm
{
public:
    enum { kTypeID = 8 };
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T>
class ComponentArray
{
public:
    struct const_iterator
    {
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        const T& operator*() const { return *pEntry; }
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : pData + size); }

    template <class F>
    void ForEach(const F& arFunctor) const
    {
        for (const_iterator it = begin(), last = end(); it != last; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                break;
        }
    }

    T* pData;
    uint64_t uiCapacity;
    uint32_t size;
};

class TESObjectMISC
{
public:
    template <class F>
    void ForEachComponent(F&& arFunctor) const
    {
        if (pComponentDataA)
        {
            pComponentDataA->ForEach(
                [&](const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arEntry) -> BSContainer::ForEachResult
                {
                    if (arEntry.first->cFormType == BGSComponent::kTypeID)
                    {
                        return arFunctor(static_cast<BGSComponent*>(arEntry.first), arEntry.second.i);
                    }
                    return BSContainer::kContinue;
                });
        }
    }

    uint8_t pad00[0x158];
    ComponentArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pComponentDataA;
};

namespace BSScript
{
    namespace ErrorLogger { enum Severity { kInfo = 0, kWarning = 1, kError = 2 }; }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T apMsg) : pMsg(apMsg) {}
            virtual void GetErrorMsg(BSFixedString& arMsg) const;
            T pMsg;
            BSFixedString kCached;
        };
    }

    class IVirtualMachine
    {
    public:
        virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
        virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
        virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
        virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
        virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
        virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
        virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
        virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
        virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
        virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
        virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
        virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
        virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
        virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
        virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
        virtual void PostError(const ICachedErrorMessage& arMsg, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

unsigned int GameScript_mem_MiscObject_GetObjectComponentCount(
    BSScript::IVirtualMachine* apVM,
    unsigned int auiStackID,
    TESObjectMISC* apSelf,
    BGSComponent* apComponent)
{
    unsigned int retVal = 0;
    if (apComponent)
    {
        apSelf->ForEachComponent(
            [&](BGSComponent* apEntryComponent, uint32_t auiCount) -> BSContainer::ForEachResult
            {
                if (apEntryComponent == apComponent)
                    retVal = auiCount;
                return BSContainer::kContinue;
            });
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot check for a None component");
        apVM->PostError(msg, auiStackID, BSScript::ErrorLogger::kError);
    }
    return retVal;
}
}   // namespace f4m_1413fabb0
