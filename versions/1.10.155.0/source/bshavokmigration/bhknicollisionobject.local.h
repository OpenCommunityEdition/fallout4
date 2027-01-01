#pragma once

class NiAVObject;

namespace {

class ResetSimFunctor {
public:
    ResetSimFunctor(bool);
    bool operator()(NiAVObject *);
private:
    bool bContinue;
};

}  // namespace `anonymous-namespace'
