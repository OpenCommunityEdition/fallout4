#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSAnimNote;
class BSAnimNotes;
class NiCloningProcess;
class NiRTTI;
class NiStream;
class NiTextKey;

class BSAnimNote : public NiObject {
public:
    enum AnimNoteType {
        BS_ANT_INVALID,
        BS_ANT_GRABIK,
        BS_ANT_LOOKIK,
    };
    virtual bool ParseTextKey(const NiTextKey *apTextKey);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSAnimNote *pDest, NiCloningProcess &arCloneData);
protected:
    BSAnimNote(AnimNoteType aeType, float afTime) : eType(aeType), fTime(afTime) {}
public:
    BSAnimNote();
    virtual ~BSAnimNote() = 0;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    AnimNoteType QType() const { return eType; }
    float QTime() const { return fTime; }
    static const NiRTTI ms_RTTI;
protected:
    AnimNoteType eType;
    float fTime;
};

class BSAnimNotes : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSAnimNotes *pDest, NiCloningProcess &arCloneData);
    BSAnimNotes();
    virtual ~BSAnimNotes();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetAnimNotes(BSAnimNote **apNoteA, unsigned short ausNumNotes);
    BSAnimNote *GetNoteAt(unsigned short ausIdx);
    unsigned int GetNumNotes();
    static const NiRTTI ms_RTTI;
protected:
    BSAnimNote **NoteA;
    unsigned short usNumNotes;
};
