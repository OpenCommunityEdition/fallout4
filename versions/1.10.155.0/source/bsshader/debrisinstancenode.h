#pragma once
#include "bsmain/bsninode.h"
#include "bsshader/debrisinstancedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiUpdateData;
namespace NVFlex { class DebrisInstanceNode; }

namespace NVFlex {

class DebrisInstanceNode : public BSNiNode {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & cloneData);
    void CopyMembers(NVFlex::DebrisInstanceNode * dest, NiCloningProcess & cloneData);
private:
    DebrisInstanceNode(unsigned __int64 key, BSGeometry * geom);
    DebrisInstanceNode();
public:
    DebrisInstanceNode(NiNode * node);
    virtual ~DebrisInstanceNode();
    static NiPointer<NVFlex::DebrisInstanceNode> Interpose(BSGeometry * geom);
    unsigned __int64 QKey() const { return m_key; }
    BSGeometry * QGeom() const { return m_geom; }
    const NVFlex::DebrisData & QData() const { return m_data; }
    virtual void UpdateDownwardPass(NiUpdateData & data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & data, unsigned int flags);
    virtual void UpdateWorldData(NiUpdateData * data);
private:
    void CacheProperties();
    void CachePreviousWorldTransform();
    void CacheWorldTransform();
public:
    static const NiRTTI ms_RTTI;
private:
    unsigned __int64 m_key;  // 0x140
    NiPointer<BSGeometry> m_geom;  // 0x148
    NVFlex::DebrisData m_data;  // 0x150
    bool m_initialUpdate;  // 0x1e0
};

}  // namespace NVFlex
