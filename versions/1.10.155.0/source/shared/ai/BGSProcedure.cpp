#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"

unsigned int BGSProcedureDone::GetNumParamsExpected() const {
    return 0;
}

void BGSProcedureBase::Load(TESFile *apFile) {
    AutoMemContext tempMemContext(MC_AI_PROCESS, false, __FILE__, __LINE__);
    if (apFile->GetTESChunk() == FNAM_ID) {
        apFile->GetChunkData(&uiFlags, 4);
        apFile->NextChunk();
    }
    unsigned int uinumParams = GetNumParamsExpected();
    Parameters.Load(apFile, uinumParams);
    if (apFile->GetTESChunk() == PFO2_ID) {
        pFlagOverrides = new BGSPackageFlagOverrides;
        pFlagOverrides->Load(apFile);
    } else if (apFile->GetTESChunk() == PFOR_ID) {
        pFlagOverrides = new BGSPackageFlagOverrides;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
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
    return BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>::Create(QType());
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
