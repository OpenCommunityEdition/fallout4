#pragma once

class ObjectListItem;
class TESObjectREFR;

struct ObjectListValidTargetFunctor {
    bool operator()(const ObjectListItem & arArrayElement, const TESObjectREFR & arRef) const;
};
