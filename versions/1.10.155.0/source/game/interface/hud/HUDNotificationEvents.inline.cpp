// The inline functions and templates of headers that the original's compiler wrote out for HUDNotificationEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstoptional.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/xpchangedata.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"

template BSTOptional<XPChangeData>::BSTOptional(XPChangeData const &);
template BSTOptional<XPChangeData>::BSTOptional();
template BSTOptional<XPChangeData>::~BSTOptional();
template void BSTOptional<XPChangeData>::ClearValue();
template void BSTOptional<XPChangeData>::Create(XPChangeData const &);
template void BSTOptional<XPChangeData>::DestructValue();
template void BSTOptional<XPChangeData>::OnCreated();
template void BSTOptional<XPChangeData>::OnDestructed();
template void * BSTOptional<XPChangeData>::QBuffer();
template bool BSTOptional<XPChangeData>::QHasValue() const;
template XPChangeData & BSTOptional<XPChangeData>::QValue();
