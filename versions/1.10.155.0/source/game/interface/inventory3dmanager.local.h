#pragma once

class TESBoundObject;
struct LoadedInventoryModel;

namespace {

class ModelSearchFunctor {
    ModelSearchFunctor(const ModelSearchFunctor &);
public:
    ModelSearchFunctor(unsigned __int64);
    bool operator()(const LoadedInventoryModel &, TESBoundObject *) const;
private:
    ModelSearchFunctor & operator=(const ModelSearchFunctor &);
    unsigned __int64 ItemHash;  // 0x0
};

}  // namespace
