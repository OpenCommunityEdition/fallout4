#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class NiTextKeyMatch : public NiRefObject {
public:
    virtual bool IsKeyMatch(const BSFixedString &kTextKey);
    NiTextKeyMatch(const BSFixedString &kMatchKey);
    virtual ~NiTextKeyMatch();
    operator const char *();
    const BSFixedString &GetLastMatchedKey() const;
protected:
    void SetLastMatchedKey(const BSFixedString &kTextKey);
private:
    BSFixedString m_kLastKeyMatched;
protected:
    BSFixedString m_kMatchKey;
};

#include "gamebryo/corelibs/nianimation/nitextkeymatch.inl"
