#include "bscore/memorymanager.h"
#include "bsmain/bswarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

const BSFixedString BSWArray::TagS("BSW");

BSWArray::BSWArray() {
    SetName(TagS);
}

BSWArray::BSWArray(unsigned int aiSize, const int *apArray) : NiIntegersExtraData(aiSize, apArray) {
    SetName(TagS);
}

BSWArray::~BSWArray() {}

NiObject *BSWArray::CreateClone(NiCloningProcess &arCloningProcess) {
    return this;
}

void BSWArray::CopyMembers(BSWArray *pDest, NiCloningProcess &arCloneData) {
    NiIntegersExtraData::CopyMembers(pDest, arCloneData);
}

void BSWArray::LoadBinary(NiStream &arStream) {
    NiIntegersExtraData::LoadBinary(arStream);
}

void BSWArray::LinkObject(NiStream &arStream) {
    NiIntegersExtraData::LinkObject(arStream);
}

bool BSWArray::RegisterStreamables(NiStream &arStream) {
    return !NiIntegersExtraData::RegisterStreamables(arStream);
}

void BSWArray::SaveBinary(NiStream &arStream) {
    NiIntegersExtraData::SaveBinary(arStream);
}

bool BSWArray::IsEqual(NiObject *apObject) {
    return NiIntegersExtraData::IsEqual(apObject);
}

NiObject *BSWArray::CreateObject() {
    BSWArray *pf = new BSWArray;
    pf->SetName(BSFixedString::QEmptyString());
    return pf;
}

namespace CreateNS_BSWArray {

NiObject *Create() {
    return BSWArray::CreateObject();
}

}  // namespace CreateNS_BSWArray

void BSWArray::Init() {
    SetName(TagS);
}
