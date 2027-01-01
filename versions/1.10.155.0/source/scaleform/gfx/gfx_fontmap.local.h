#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/kernel/sf_stringhash.h"

namespace Scaleform { template <class T, class U> class HashsetCachedNodeEntry; }

namespace Scaleform {

namespace GFx {

class FontMapImpl : public Scaleform::NewOverrideBase<2> {
public:
    Scaleform::StringHashLH<Scaleform::GFx::FontMap::MapEntry, 2, Scaleform::String::NoCaseHashFunctor, Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>, Scaleform::HashsetCachedNodeEntry<Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>, Scaleform::StringLH_HashNode<Scaleform::GFx::FontMap::MapEntry, Scaleform::String::NoCaseHashFunctor>::NodeHashF> > FontMapValue;  // 0x0
};

}  // namespace GFx

}  // namespace Scaleform
