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
    virtual bool ParseTextKey(const NiTextKey * apTextKey);
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSAnimNote * pDest, NiCloningProcess & arCloneData);
protected:
    BSAnimNote(BSAnimNote::AnimNoteType aeType, float afTime);
public:
    BSAnimNote();
    virtual ~BSAnimNote() = 0;
    BSAnimNote::AnimNoteType QType() const;
    float QTime() const;
    static const NiRTTI ms_RTTI;
protected:
    BSAnimNote::AnimNoteType eType;  // 0x10
    float fTime;  // 0x14
};

class BSAnimNotes : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    virtual NiObject * CreateClone(NiCloningProcess &);
    void CopyMembers(BSAnimNotes * pDest, NiCloningProcess & arCloneData);
    BSAnimNotes();
    virtual ~BSAnimNotes();
    void SetAnimNotes(BSAnimNote ** apNoteA, unsigned short ausNumNotes);
    BSAnimNote * GetNoteAt(unsigned short ausIdx);
    unsigned int GetNumNotes();
    static const NiRTTI ms_RTTI;
protected:
    BSAnimNote ** NoteA;  // 0x10
    unsigned short usNumNotes;  // 0x18
};
