#pragma once
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class NiAVObject;
class NiPoint3;
class NiQuaternion;
class TESObjectCELL;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
namespace NVFlex { class DebrisNode; class DebrisRenderer; class Simulation; struct DebrisTemplate; }

namespace NVFlex {

class DebrisRenderer : public NiRefObject {
public:
    typedef NiRefObject SuperType;
    typedef BSTHashMap<TESObjectCELL *, NiPointer<NVFlex::DebrisNode>, BSTDefaultScatterTable> DebrisNodeMap;
private:
    DebrisRenderer(const NVFlex::DebrisRenderer & sim);
public:
    DebrisRenderer(NVFlex::Simulation & sim);
    virtual ~DebrisRenderer();
    void BeginUpdateDebris(TESObjectCELL *);
    void Frame(float);
    NiPointer<NiAVObject> AddDebris(TESObjectCELL * cell, const NiPoint3 & position, const NiQuaternion & orientation, const NVFlex::DebrisTemplate & debris);
    void RemoveDebris(NiAVObject * node);
    void EndUpdateDebris(TESObjectCELL *);
private:
    NVFlex::DebrisRenderer & operator=(const NVFlex::DebrisRenderer &);
    BSTHashMap<TESObjectCELL *, NiPointer<NVFlex::DebrisNode>, BSTDefaultScatterTable> m_debrisNodes;  // 0x10
    NVFlex::Simulation & m_sim;  // 0x40
};

}  // namespace NVFlex
