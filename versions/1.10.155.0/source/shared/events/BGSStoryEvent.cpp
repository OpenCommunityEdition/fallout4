#include "shared/events/bgsstoryeventmember.h"

namespace {

unsigned int GetDataSize(BGSStoryEventMember::DATA_TYPE aeType) {
    return aeType != BGSStoryEventMember::REF && aeType != BGSStoryEventMember::VALUE ? 8 : 4;
}

}  // namespace
