#include "f4_common.h"


// @f4 0x1400ba180
// ExtraLinkedRef::InitItem   extradataobjects.cpp:1943
namespace f4m_1400ba180 {
class TESForm;
class ExtraLinkedRef;

struct RemoveLinkedReference
{
    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

RemoveLinkedReference* lambda_72dbd5e1_ctor(RemoveLinkedReference* apThis, ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

class LinkedReferenceArray
{
public:
    void ConditionalRemove(const RemoveLinkedReference& arFunctor, bool abCompact);

    uint8_t unk00[0x20];
};

class ExtraLinkedRef
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t unk00[0x18];
    LinkedReferenceArray LinkedRefsA;
    bool bTransientRefs;
};

// src: PC_PDB_2019 0x1400ba180
void ExtraLinkedRef::InitItem(TESForm* apOwner)
{
    uint32_t uiUnused = 0;
    RemoveLinkedReference kFunctor;
    LinkedRefsA.ConditionalRemove(*lambda_72dbd5e1_ctor(&kFunctor, this, &apOwner), true);
}
}   // namespace f4m_1400ba180

// @f4 0x1400c96b0
// <lambda_72dbd5e1d520cd50fe0b8a2a1e9d6779>::<lambda_72dbd5e1d520cd50fe0b8a2a1e9d6779>   extradataobjects.cpp:1987
namespace f4m_1400c96b0 {
class TESForm;
class ExtraLinkedRef;

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    RemoveLinkedReference* lambda_72dbd5e1_ctor(ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
RemoveLinkedReference* RemoveLinkedReference::lambda_72dbd5e1_ctor(ExtraLinkedRef* apLinkedRef, TESForm** appOwner)
{
    pLinkedRef = apLinkedRef;
    ppOwner = appOwner;
    return this;
}
}   // namespace f4m_1400c96b0

// @f4 0x1400c96f0
// <lambda_72dbd5e1d520cd50fe0b8a2a1e9d6779>::operator()   extradataobjects.cpp:1955
namespace f4m_1400c96f0 {
class TESFile;
class TESObjectREFR;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    template <class T>
    static bool InitItemT(T*& aprForm, unsigned int& aiFormID, TESForm* apOwner);
};

void noop();

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        bool IsTransient() const;

        void* pKeyword;
        TESObjectREFR* pRef;
    };

    uint8_t unk00[0x38];
    bool bTransientRefs;
};

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    uint32_t lambda_72dbd5e1_op_call(ExtraLinkedRef::LinkedRef& arRef, bool& abRemove);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
uint32_t RemoveLinkedReference::lambda_72dbd5e1_op_call(ExtraLinkedRef::LinkedRef& arRef, bool& abRemove)
{
    uint32_t uiFormID = 0;
    TESObjectREFR* pRef = arRef.pRef;
    bool bLoad = !pLinkedRef->bTransientRefs && !arRef.IsTransient();
    if (bLoad)
    {
        if (!TESForm::InitItemT<TESObjectREFR>(pRef, uiFormID, *ppOwner))
            noop();
    }
    else if (pRef)
    {
        uiFormID = (uint32_t)(uintptr_t)pRef;
        TESForm::AddCompileIndex(uiFormID, (*ppOwner)->GetFile(-1));
        pRef = (TESObjectREFR*)(uintptr_t)uiFormID;
    }
    if (pRef)
        arRef.pRef = pRef;
    else
        abRemove = true;
    return 1;
}
}   // namespace f4m_1400c96f0
