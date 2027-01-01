#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsaddonnode.local.h"

namespace {

MPSNodeFindFunc::MPSNodeFindFunc(unsigned int auiSearchIndex) : pFound(0), uiSearchIndex(auiSearchIndex) {}

BGSAddonNode *MPSNodeFindFunc::QFound() const {
    return pFound;
}

}  // namespace
