#pragma once
#include "bshavokmigration/bhkshape.h"
#include "havok/physics2012/collide/shape/compound/collection/hkpshapecollection.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiRTTI;
class NiStream;
class hkpShape;
struct hkpShapeBufferStorage;
template <class T> class NiTPrimitiveArray;

struct hkShapeCollectionCinfo : public hkShapeCinfo {
    hkShapeCollectionCinfo() {}
    void WriteCInfo(NiStream &arStream) const { hkShapeCinfo::WriteCInfo(arStream); }
};

class bhkShapeCollection : public bhkShape {
public:
    virtual unsigned int QSubMaterial(unsigned int) const = 0;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkShapeCollection() { ++iCount; }
    virtual ~bhkShapeCollection();
    hkpShapeCollection *Gethk() const { return static_cast<hkpShapeCollection *>(phkObject); }
    hkpShapeCollection *operator*() const { return Gethk(); }
    hkShapeCollectionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkShapeCollectionCinfo &>(CreateCinfo(bc));
    }
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    int GetNumChildShapes() const;
    unsigned int GetFirstKey() const;
    unsigned int GetNextKey(unsigned int aiOldKey) const;
    const hkpShape *GetChildhkShape(const unsigned int aiKey, hkpShapeBufferStorage &arBuffer) const;
    bhkShape *GetChildShape(const unsigned int aiKey, hkpShapeBufferStorage &arBuffer) const;
    static bhkShapeCollection *Getbhk(const hkpShape *apShape) {
        if (apShape)
            return reinterpret_cast<bhkShapeCollection *>(apShape->m_userData);
        return 0;
    }
    virtual bhkShapeCollection *FindShapeCollection() { return this; }
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
