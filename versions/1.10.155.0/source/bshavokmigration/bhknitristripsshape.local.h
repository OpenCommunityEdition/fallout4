#pragma once
#include "bssystem/bsfixedstring.h"

class NiAVObject;
class bhkNiTriStripsShape;

namespace {

class AddObjectFunctor {
    AddObjectFunctor(const AddObjectFunctor &);
public:
    AddObjectFunctor(bhkNiTriStripsShape &, int, const BSFixedString &);
    bool QWasAdded() const;
    bool operator()(NiAVObject *);
private:
    AddObjectFunctor &operator=(const AddObjectFunctor &);
    bool IsSubGeometryName(const BSFixedString &) const;
    bhkNiTriStripsShape &rAddToShape;
    int iFilter;
    bool bWasAdded;
    BSFixedString ParentName;
};

}  // namespace `anonymous-namespace'
