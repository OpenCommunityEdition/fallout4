#pragma once
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"

class bhkNPCollisionObject;

// These call a functor for the objects of one kind below an object, that object included, until it returns Stop. SkipChildren leaves out what is below the
// object that the functor just had.
namespace BSVisit {

template <class T>
BSVisitControl TraverseScenegraphNodes(NiAVObject *ap3D, T &visitor) {
    BSVisitControl econtrol = Continue;
    if (ap3D) {
        NiNode *pnode = ap3D->IsNode();
        if (pnode) {
            econtrol = visitor(pnode);
            if (econtrol == SkipChildren) {
                econtrol = Continue;
            } else {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i) {
                    NiAVObject *pthing = pnode->GetAt(i);
                    if (pthing)
                        econtrol = TraverseScenegraphNodes(pthing, visitor);
                }
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphNodes(NiAVObject *ap3D, const T &visitor) {
    BSVisitControl econtrol = Continue;
    if (ap3D) {
        NiNode *pnode = ap3D->IsNode();
        if (pnode) {
            econtrol = visitor(pnode);
            if (econtrol == SkipChildren) {
                econtrol = Continue;
            } else {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i) {
                    NiAVObject *pthing = pnode->GetAt(i);
                    if (pthing)
                        econtrol = TraverseScenegraphNodes(pthing, visitor);
                }
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject *apAVObject, T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        BSGeometry *pgeom = apAVObject->IsGeometry();
        if (pgeom) {
            econtrol = visitor(pgeom);
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphGeometries(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphGeometries(NiAVObject *apAVObject, const T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        BSGeometry *pgeom = apAVObject->IsGeometry();
        if (pgeom) {
            econtrol = visitor(pgeom);
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphGeometries(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphCollision(NiAVObject *apAVObject, const T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        NiCollisionObject *pcolObj = apAVObject->GetCollisionObject();
        if (pcolObj)
            econtrol = visitor(pcolObj);

        if (econtrol == SkipChildren) {
            econtrol = Continue;
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphCollision(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

// The functor gets a bhkNPCollisionObject: include its header where these are used.
template <class T>
BSVisitControl TraverseScenegraphNPCollision(NiAVObject *apAVObject, const T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        NiCollisionObject *pcolObj = apAVObject->GetCollisionObject();
        if (pcolObj && pcolObj->IsbhkNPCollisionObject())
            econtrol = visitor(static_cast<bhkNPCollisionObject *>(pcolObj));

        if (econtrol == SkipChildren) {
            econtrol = Continue;
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphNPCollision(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphNPCollision(NiAVObject *apAVObject, T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        NiCollisionObject *pcolObj = apAVObject->GetCollisionObject();
        if (pcolObj && pcolObj->IsbhkNPCollisionObject())
            econtrol = visitor(static_cast<bhkNPCollisionObject *>(pcolObj));

        if (econtrol == SkipChildren) {
            econtrol = Continue;
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphNPCollision(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphAVObjects(NiAVObject *apAVObject, T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        econtrol = visitor(apAVObject);
        if (econtrol == SkipChildren) {
            econtrol = Continue;
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphAVObjects(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphAVObjects(NiAVObject *apAVObject, const T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        econtrol = visitor(apAVObject);
        if (econtrol == SkipChildren) {
            econtrol = Continue;
        } else {
            NiNode *pnode = apAVObject->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                    econtrol = TraverseScenegraphAVObjects(pnode->GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}

template <class T>
BSVisitControl TraverseScenegraphAVObjectsPostOrder(NiAVObject *apAVObject, T &visitor) {
    BSVisitControl econtrol = Continue;
    if (apAVObject) {
        NiNode *pnode = apAVObject->IsNode();
        if (pnode) {
            unsigned int icount = pnode->GetArrayCount();
            for (unsigned int i = 0; i < icount && econtrol != Stop; ++i)
                econtrol = TraverseScenegraphAVObjectsPostOrder(pnode->GetAt(i), visitor);
        }

        if (econtrol != Stop)
            econtrol = visitor(apAVObject);
    }
    return econtrol;
}

}  // namespace BSVisit
