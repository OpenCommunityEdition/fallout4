#pragma once
#include "bssystem/bstsmartpointer.h"

class BSGUIOverlay;

namespace {

struct OverlayMatchFunctor {
    bool operator()(const BSTSmartPointer<BSGUIOverlay> &, const char *) const;
    bool operator()(const BSTSmartPointer<BSGUIOverlay> &, const BSTSmartPointer<BSGUIOverlay> &) const;
};

}  // namespace
