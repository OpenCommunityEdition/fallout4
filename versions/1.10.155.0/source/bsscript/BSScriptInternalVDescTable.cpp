#include "bsscript/bsscriptinternalvdesctable.h"

namespace BSScript { namespace Internal { namespace {

unsigned short CheckedConvert32(unsigned int auiValue) {
    return auiValue;
}

}}}  // namespace BSScript::Internal

namespace BSScript { namespace Internal {

StackIndexMap::Slot::~Slot() {}

StackIndexMap::StackIndexMap() : pkSlots(0), uiSize(0) {}

}}  // namespace BSScript::Internal
