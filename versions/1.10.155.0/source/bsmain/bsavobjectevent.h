#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiAVObject;

class BSAVObjectEvent {
public:
    enum EVENT_TYPE {
        PARTICLE_UPDATE,
        MPS_UPDATE,
        TOTAL,
    };
private:
    BSAVObjectEvent(const BSAVObjectEvent &);
public:
    BSAVObjectEvent(const NiPointer<NiAVObject> &arspObject, BSAVObjectEvent::EVENT_TYPE aeType, void *apPayload) :
        spObject(arspObject),
        eType(aeType),
        pPayload(apPayload) {
    }
    BSAVObjectEvent::EVENT_TYPE QType() const { return eType; }
    const NiPointer<NiAVObject> &QObject() const { return spObject; }
    void *QPayload() const;
private:
    const BSAVObjectEvent &operator=(const BSAVObjectEvent &);
protected:
    const NiPointer<NiAVObject> &spObject;
    BSAVObjectEvent::EVENT_TYPE eType;
    void *pPayload;
};
