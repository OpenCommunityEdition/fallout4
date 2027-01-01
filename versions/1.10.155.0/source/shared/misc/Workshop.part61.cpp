#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x1402024c0
// <lambda_26acf42a64e37b7a60df70318ae2ea4b>::operator()   workshop.cpp:2597
namespace f4m_1402024d0 {
struct FormProcessingContext {
  TESForm **cachedForm;
  bool *cachedResult;
  void *target;
};
extern bool PowerUtils_ItemInterruptsPower(TESForm *form);
extern void lambda_58352a7c_op_call(void *target, TESForm *form);
// src: reasoned — reuses the cached processing decision for the same form
// identifier.
void ProcessUncachedForm(FormProcessingContext *context, TESForm *form) {
  TESForm *cached = *context->cachedForm;
  bool processed;
  if (cached && cached->iFormID == form->iFormID)
    processed = *context->cachedResult;
  else
    processed = PowerUtils_ItemInterruptsPower(form);
  if (!processed)
    lambda_58352a7c_op_call(context->target, form);
}
}   // namespace f4m_1402024d0

// @f4 0x1402029b0
// <lambda_5067e6c8fd51c7001eb0ce0bf29ff504>::operator()   workshop.cpp:2956
namespace f4m_1402029c0 {
struct ActorValue;
struct BSScrapArrayRefr;
struct BSTScrapSetRefr;

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_QInstance();
// src: PDB 1.10.155 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
// src: PDB 1.10.155 PowerUtils::ItemIsPowerReceiver
bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* apRefr);
// src: PDB 1.10.155 PowerUtils::IsConnectedToOutput
bool PowerUtils_IsConnectedToOutput(TESObjectREFR* apSource, TESObjectREFR* apTarget);
// src: PDB 1.10.155 AddUnique<TESObjectREFR *, BSScrapArrayAllocator>
void AddUnique_2(BSScrapArrayRefr* pArray, TESObjectREFR** ppItem);

// src: PDB 1.10.155
struct ActorValue
{
    unsigned char pad0[0x408];
    ActorValueInfo* pLOGIC_OPERATION;
};

// src: PDB 1.10.155 the B-tree of BSTScrapSet<TESObjectREFR *>
struct BSTScrapSetRefr
{
    struct Node
    {
        TESObjectREFR* pEntries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    void* pArena;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

namespace PowerUtils
{
// src: PDB 1.10.155
struct GridConnection
{
    unsigned int uiConnection;
    unsigned int uiConnector;
};
}

// src: PDB 1.10.155 the lambda inside PowerUtils::PowerGrid::GatherPowered
struct lambda_5067e6c8fd51c7001eb0ce0bf29ff504
{
    __int64 operator()(const PowerUtils::GridConnection* apConnection);

    TESObjectREFR** prefr;
    BSTScrapSetRefr* processedNodeSet;
    BSScrapArrayRefr* nodeQueue;
};

// src: PC_PDB_2019 0x1402029c0
__int64 lambda_5067e6c8fd51c7001eb0ce0bf29ff504::operator()(const PowerUtils::GridConnection* apConnection)
{
    TESObjectREFR* pForm = (TESObjectREFR*)TESForm_GetFormByNumericID(apConnection->uiConnection);
    TESObjectREFR* pconnection = pForm;

    if (pconnection)
    {
        TESObjectREFR* prefr = *this->prefr;
        int iRefPower;
        if (prefr != nullptr)
        {
            ActorValue* pRefActorValues = BSTSingletonImplicit_QInstance();
            iRefPower = (int)prefr->GetActorValue(*pRefActorValues->pLOGIC_OPERATION);
        }
        else
        {
            iRefPower = 0;
        }

        bool bRefHasPower = iRefPower != 0;

        ActorValue* pActorValues = BSTSingletonImplicit_QInstance();
        int iPower = (int)pForm->GetActorValue(*pActorValues->pLOGIC_OPERATION);
        bool bHasPower = iPower != 0;

        bool bConnected;
        if (bRefHasPower)
            bConnected = PowerUtils_IsConnectedToOutput(*this->prefr, pForm);
        else if (bHasPower)
            bConnected = !PowerUtils_IsConnectedToOutput(pForm, *this->prefr);
        else
            bConnected = false;

        BSTScrapSetRefr::Node* pNode = this->processedNodeSet->pRoot;
        while (pNode != nullptr)
        {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLower = 0;
            unsigned int uiUpper = uiUsed;
            while (uiLower < uiUpper)
            {
                unsigned int uiMiddle = (uiLower + uiUpper) >> 1;
                if (pForm <= pNode->pEntries[uiMiddle])
                    uiUpper = uiMiddle;
                else
                    uiLower = uiMiddle + 1;
            }
            if (uiUpper < uiUsed && pNode->pEntries[uiUpper] == pForm)
                return 1;
            pNode = pNode->pNodes[uiUpper];
        }

        if ((bRefHasPower || bHasPower) && !bConnected)
            return 1;

        if (PowerUtils_ItemIsPowerReceiver(*this->prefr))
            return 1;

        AddUnique_2(this->nodeQueue, &pconnection);

        return 1;
    }
    return 1;
}
}   // namespace f4m_1402029c0
