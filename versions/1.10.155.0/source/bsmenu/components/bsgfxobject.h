#pragma once
#include "bsmenu/components/bsgfxfunctionhandler.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxObject;
namespace Scaleform { namespace GFx { class Movie; }}

class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    struct BSGFxObjectInit {
        BSGFxObjectInit(const char * apActionScriptClass, Scaleform::GFx::Value * apConstructorParamsA, unsigned int aConstructorParamsCount);
        BSFixedStringCS ActionScriptClass;  // 0x0
        Scaleform::GFx::Value * pConstructorParamsA;  // 0x8
        unsigned int ConstructorParamsCount;  // 0x10
    };
    static Scaleform::GFx::Value ToGFxValue(float aValue);
    static Scaleform::GFx::Value ToGFxValue(bool aValue);
    static Scaleform::GFx::Value ToGFxValue(int aValue);
    static Scaleform::GFx::Value ToGFxValue(unsigned int aValue);
    static Scaleform::GFx::Value ToGFxValue(const char * aValue);
    static Scaleform::GFx::Value ToGFxValue(const Scaleform::GFx::Value & aValue);
    BSGFxObject(const BSGFxObject & arValue);
    BSGFxObject(const BSFixedStringCS & arValue);
    BSGFxObject(const Scaleform::GFx::Value & arParentMovie, const char * arObjectInit);
    BSGFxObject(const Scaleform::GFx::Movie & arParentMovie, const char * arObjectInit);
    BSGFxObject(const Scaleform::GFx::Value & arValue);
    BSGFxObject(Scaleform::GFx::Movie & arParentMovie, const BSGFxObject::BSGFxObjectInit & arObjectInit);
    BSGFxObject(float arValue);
    BSGFxObject(bool arValue);
    BSGFxObject(int arValue);
    BSGFxObject(unsigned int arValue);
    BSGFxObject(const char * arValue);
    BSGFxObject();
    Scaleform::GFx::Value CreateManagedString(const char * apInputString);
    const Scaleform::GFx::Value & AsGFxValue() const;
    Scaleform::GFx::Value & AsGFxValue();
    bool Invoke(const char * name, Scaleform::GFx::Value * presult);
    bool Invoke(const char * name, Scaleform::GFx::Value * presult, const Scaleform::GFx::Value * pargs, unsigned int nargs);
    bool HasMember(const char * name) const;
    Scaleform::GFx::Value GetMember(const char * apMemberName) const;
    bool GetMember(const char * name, Scaleform::GFx::Value * pval) const;
    bool SetMember(const char * name, const BSGFxObject & val);
    bool SetMember(const char * name, const Scaleform::GFx::Value & val);
    unsigned int GetArraySize() const;
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value & arValue);
    void SetElement(unsigned int idx, const Scaleform::GFx::Value & val);
    Scaleform::GFx::Value GetMemberObjectByPath(const char * apMemberName) const;
    const char * GetMemberString(const char * apMemberName) const;
    bool GetMemberBool(const char * apMemberName) const;
    int GetMemberInt(const char * apMemberName) const;
    unsigned int GetMemberUInt(const char * apMemberName) const;
    float GetMemberFloat(const char * apMemberName) const;
    void SetMemberString(const char * apMemberName, const char * apValue);
    void SetMemberBool(const char * apMemberName, bool aValue);
    void SetMemberInt(const char * apMemberName, int aValue);
    void SetMemberUInt(const char * apMemberName, unsigned int aValue);
    void SetMemberFloat(const char * apMemberName, float aValue);
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    Scaleform::GFx::Value GetElement(unsigned int aIndex) const;
    Scaleform::GFx::Movie & GetParentMovie();
    BSGFxObject & operator=(const BSGFxObject &);
protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value & arFlashObject, const char * apRelativePathToMember);
    static Scaleform::GFx::Value AcquireFlashObjectByPath(const Scaleform::GFx::Movie & arParentMovie, const char * arAbsolutePathToMember);
};
