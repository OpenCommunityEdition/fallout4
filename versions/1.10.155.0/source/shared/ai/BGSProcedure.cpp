#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/formcomponents/tesform.h"

unsigned int BGSProcedureDone::GetNumParamsExpected() const {
    return 0;
}

void BGSProcedureBase::InitItem(TESForm *) {
}

void BGSProcedureBase::SetParameterListToPointerMode(const BGSPackageDataList &aPackageDataList, bool bmode) {
    if (bmode)
        Parameters.SetPointerMode(aPackageDataList);
    else
        Parameters.SetIndexMode(aPackageDataList);
}

IProcedureTreeExecState *BGSProcedureBase::CreateExecState() const {
    const BSFixedString &kType = QType();
    const IBSTCreator<IProcedureTreeExecState> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
        IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
    if (pFactory)
        return pFactory->Create();
    return 0;
}

bool BGSProcedureBase::ValidateExecState(const IProcedureTreeExecState &arState) const {
    const BSFixedString &kType = arState.QType();
    return QType() == kType;
}

void BGSProcedureBase::SetFlagOverrides(BGSPackageFlagOverrides *apOverrides) {
    BGSPackageFlagOverrides *oldPtr = pFlagOverrides;
    if (oldPtr)
        MemoryManager::Instance().Deallocate(oldPtr);
    pFlagOverrides = apOverrides;
}

void BGSProcedureBase::ParameterArray::SetParamByUID(unsigned int aiIndex, unsigned char aucUID) {
    if (ParametersA.QSize() <= aiIndex)
        ParametersA.SetSize(aiIndex + 1);
    ParametersA[aiIndex].ucUID = aucUID;
}

void BGSProcedureBase::ParameterArray::SetParam(unsigned int aiIndex, IPackageData *apData) {
    if (ParametersA.QSize() <= aiIndex)
        ParametersA.SetSize(aiIndex + 1);
    ParametersA[aiIndex].pPointer = apData;
}

void BGSProcedureBase::ParameterArray::PresizeAndNull(unsigned int aiSize) {
    ParametersA.SetSize(aiSize);
    if (bPointerMode) {
        for (unsigned int i = 0; i < aiSize; ++i)
            ParametersA[i].pPointer = 0;
    } else {
        for (unsigned int j = 0; j < aiSize; ++j)
            ParametersA[j].ucUID = 255;
    }
}

unsigned int BGSProcedureBase::ParameterArray::QNumParams() const {
    return ParametersA.QSize();
}

void BGSProcedureBase::ParameterArray::Copy(const BGSProcedureBase::ParameterArray &apSource) {
    ParametersA.SetSize(apSource.ParametersA.QSize());
    unsigned int uiSize = apSource.ParametersA.QSize();
    for (unsigned int i = 0; i < uiSize; ++i)
        ParametersA[i].ucUID = apSource.ParametersA[i].ucUID;
}
