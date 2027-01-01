#pragma once
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "shared/tesforms/objects/tesgrass.h"

class BSInstanceTriShape;
class GrassParam;
class NiNode;
class NiPoint3;
class TESObjectLAND;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

namespace `anonymous-namespace' {

class NameContext : public BSResource::NameContext {
    NameContext(const `anonymous-namespace'::NameContext &);
    NameContext();
public:
    NameContext(const char *);
    ~NameContext();
private:
    `anonymous-namespace'::NameContext & operator=(const `anonymous-namespace'::NameContext &);
};

}  // namespace `anonymous-namespace'

struct GrassType {
    BSInstanceTriShape * pTriShape;  // 0x0
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hCellGrassModel;  // 0x8
};

struct CreateGrassParams {
    int iCellx;  // 0x0
    int iCelly;  // 0x4
    int iBlock;  // 0x8
    const TESObjectLAND * pLand;  // 0x10
    const NiPoint3 * pCoord;  // 0x18
    const GrassParam * pGrassParam;  // 0x20
    const float * pfDensityA;  // 0x28
    float fHeightLimit;  // 0x30
    TESGrass::GRASS_WATER_STATE eWaterState;  // 0x34
    float fCellWaterHeight;  // 0x38
    unsigned int uiMinSlope;  // 0x3c
    unsigned int uiMaxSlope;  // 0x40
    unsigned int RandomSeed;  // 0x44
};
