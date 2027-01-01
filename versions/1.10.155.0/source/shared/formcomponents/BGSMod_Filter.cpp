#include "bscore/bststaticprimitivearray.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsmod_filter.local.h"

namespace BGSMod { namespace Filter {

Data *Data::Create(unsigned int auiSize, const char *apSource) {
    return static_cast<Data *>(BSTStaticPrimitiveArray<char>::Create(auiSize, apSource));
}

Reader::Reader() : pData(0), uiDataPos(0) {}

}}  // namespace BGSMod::Filter

bool BGSMod::Filter::Reader::HasData() const {
    return pData ? uiDataPos < pData->QSize() : false;
}

namespace BGSMod { namespace Filter {

void Reader::Init(const Data *apData) {
    pData = apData;
    uiDataPos = 0;
}

Tester::Tester(const TestInput &arInput) : rInput(arInput) {}

void Source::InitializeDataComponent() {
    cBuffer.Set("", 0);
}

void Source::ClearDataComponent() {
    cBuffer.Set("", 0);
}

void Source::CopyComponent(BaseFormComponent *apCompareFC) {
    cBuffer.Set(static_cast<Source *>(apCompareFC)->cBuffer.QString(), 0);
}

}}  // namespace BGSMod::Filter
