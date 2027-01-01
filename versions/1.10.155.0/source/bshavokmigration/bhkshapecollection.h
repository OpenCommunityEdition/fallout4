#pragma once
#include "bshavokmigration/bhkshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiRTTI;
class NiStream;
class hkpShape;
class hkpShapeCollection;
struct hkpShapeBufferStorage;
template <class T> class NiTPrimitiveArray;

struct hkShapeCollectionCinfo : public hkShapeCinfo {
    hkShapeCollectionCinfo();
    void WriteCInfo(NiStream &arStream) const;
};

class bhkShapeCollection : public bhkShape {
public:
    virtual unsigned int QSubMaterial(unsigned int) const = 0;
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkShapeCollection();
    virtual ~bhkShapeCollection();
    hkpShapeCollection *Gethk() const;
    hkpShapeCollection *operator*() const;
    hkShapeCollectionCinfo &GetCinfo();
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    int GetNumChildShapes() const;
    unsigned int GetFirstKey() const;
    unsigned int GetNextKey(unsigned int aiOldKey) const;
    const hkpShape *GetChildhkShape(const unsigned int aiKey, hkpShapeBufferStorage &arBuffer) const;
    bhkShape *GetChildShape(const unsigned int aiKey, hkpShapeBufferStorage &arBuffer) const;
    static bhkShapeCollection *Getbhk(const hkpShape *apShape);
    virtual bhkShapeCollection *FindShapeCollection();
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
