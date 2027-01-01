#pragma once

class TESBoundObject;
struct LoadedInventoryModel;

namespace `anonymous-namespace' {

class ModelSearchFunctor {
    ModelSearchFunctor(const `anonymous-namespace'::ModelSearchFunctor &);
public:
    ModelSearchFunctor(unsigned __int64);
    bool operator()(const LoadedInventoryModel &, TESBoundObject *) const;
private:
    `anonymous-namespace'::ModelSearchFunctor & operator=(const `anonymous-namespace'::ModelSearchFunctor &);
    unsigned __int64 ItemHash;  // 0x0
};

}  // namespace `anonymous-namespace'
