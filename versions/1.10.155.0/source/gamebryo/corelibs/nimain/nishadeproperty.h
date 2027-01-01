#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niproperty.h"

class BSGeometry;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiShadeProperty;
class NiStream;

class NiShadeProperty : public NiProperty {
public:
    virtual bool SetupGeometry(BSGeometry *);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiShadeProperty *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiShadeProperty();
    virtual int Type() const { return 1; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static int GetType();
    static NiShadeProperty *GetDefault();
    static void _SDMInit();
    static void _SDMShutdown();
    static const NiRTTI ms_RTTI;
protected:
    static NiPointer<NiShadeProperty> ms_spDefault;
};

#include "gamebryo/corelibs/nimain/nishadeproperty.inl"
