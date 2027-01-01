// The inline functions and templates of headers that the original's compiler wrote out for HUDQuestNotifications.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "game/interface/menus/hudtypes.h"

template BSTOptional<nsHUDTypes::ObjectiveData>::BSTOptional(BSTOptional<nsHUDTypes::ObjectiveData> const &);
template BSTOptional<nsHUDTypes::ObjectiveData> & BSTOptional<nsHUDTypes::ObjectiveData>::operator=(BSTOptional<nsHUDTypes::ObjectiveData> const &);
template void const * BSTOptional<nsHUDTypes::ObjectiveData>::QBuffer() const;
template BSTOptional<nsHUDTypes::ObjectiveData> const & BSTValueEvent<nsHUDTypes::ObjectiveData>::QEventValue() const;
template nsHUDTypes::ObjectiveData const & BSTOptional<nsHUDTypes::ObjectiveData>::QValue() const;
