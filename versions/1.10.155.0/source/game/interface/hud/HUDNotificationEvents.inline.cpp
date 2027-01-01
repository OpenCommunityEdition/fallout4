// The inline functions and templates of headers that the original's compiler wrote out for HUDNotificationEvents.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstoptional.h"
#include "game/interface/hud/xpchangedata.h"

template BSTOptional<XPChangeData>::BSTOptional(XPChangeData const &);
template BSTOptional<XPChangeData>::BSTOptional<XPChangeData>();
template BSTOptional<XPChangeData>::~BSTOptional<XPChangeData>();
template void BSTOptional<XPChangeData>::ClearValue();
template void BSTOptional<XPChangeData>::Create(XPChangeData const &);
template void BSTOptional<XPChangeData>::DestructValue();
template void BSTOptional<XPChangeData>::OnCreated();
template void BSTOptional<XPChangeData>::OnDestructed();
template void * BSTOptional<XPChangeData>::QBuffer();
template bool BSTOptional<XPChangeData>::QHasValue() const;
template XPChangeData & BSTOptional<XPChangeData>::QValue();
