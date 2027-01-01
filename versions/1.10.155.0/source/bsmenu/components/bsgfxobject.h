#pragma once
#include <memory>
#include "bscore/bsstring.h"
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
    static Scaleform::GFx::Value ToGFxValue(float aValue) { return Scaleform::GFx::Value(static_cast<double>(aValue)); }
    static Scaleform::GFx::Value ToGFxValue(bool aValue) { return Scaleform::GFx::Value(aValue); }
    static Scaleform::GFx::Value ToGFxValue(int aValue) { return Scaleform::GFx::Value(static_cast<long>(aValue)); }
    static Scaleform::GFx::Value ToGFxValue(unsigned int aValue) { return Scaleform::GFx::Value(static_cast<unsigned long>(aValue)); }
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

    // Puts a new T into the pointer. T takes its parent and maybe a path to its Flash object.
    template <class T, class Base, class P1>
    static void make_unique_ptr(std::unique_ptr<Base> &arPointer, P1 &arParam1) {
        arPointer = std::unique_ptr<Base>(new T(arParam1));
    }

    template <class T, class P1>
    static void make_unique_ptr(std::unique_ptr<T> &arPointer, P1 &arParam1) {
        arPointer = std::unique_ptr<T>(new T(arParam1));
    }

    template <class T, class P1, class P2>
    static void make_unique_ptr(std::unique_ptr<T> &arPointer, P1 &arParam1, P2 &arParam2) {
        arPointer = std::unique_ptr<T>(new T(arParam1, arParam2));
    }

    // Makes the T for a part of this object.
    template <class T, class P1>
    std::unique_ptr<T> AcquireMember(P1 &arParam1) {
        return std::unique_ptr<T>(new T(AsGFxValue(), arParam1));
    }

    // The same for a part that the Flash object may not have: then the pointer is empty.
    template <class T>
    std::unique_ptr<T> AcquireOptionalMember(const char *apMemberName) {
        std::unique_ptr<T> spMember;
        if (!BSstrempty(apMemberName) && HasMember(apMemberName))
            spMember = std::unique_ptr<T>(new T(GetMember(apMemberName)));
        return spMember;
    }

    template <class A0>
    void InvokeT(const char *apMemberName, A0 aArg0) {
        Scaleform::GFx::Value argsA[] = {ToGFxValue(aArg0)};
        Invoke(apMemberName, nullptr, argsA, 1);
    }

    template <class A0, class A1>
    void InvokeT(const char *apMemberName, A0 aArg0, A1 aArg1) {
        Scaleform::GFx::Value argsA[] = {ToGFxValue(aArg0), ToGFxValue(aArg1)};
        Invoke(apMemberName, nullptr, argsA, 2);
    }

    template <class R>
    R InvokeAndReturnT(const char *apMemberName) {
        BSGFxObject gfxReturn;
        Invoke(apMemberName, &gfxReturn);
        return static_cast<R>(gfxReturn);
    }

    template <class R, class A0>
    R InvokeAndReturnT(const char *apMemberName, A0 aArg0) {
        Scaleform::GFx::Value argsA[] = {ToGFxValue(aArg0)};
        BSGFxObject gfxReturn;
        Invoke(apMemberName, &gfxReturn, argsA, 1);
        return static_cast<R>(gfxReturn);
    }

    Scaleform::GFx::Value CreateManagedString(const char * apInputString);
    const Scaleform::GFx::Value & AsGFxValue() const { return *this; }
    Scaleform::GFx::Value & AsGFxValue() { return *this; }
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
    operator float() const { return static_cast<float>(GetNumber()); }
    operator bool() const { return GetBool(); }
    operator int() const { return GetInt(); }
    operator unsigned int() const { return GetUInt(); }
    operator const char *() const { return GetString(); }
    Scaleform::GFx::Value GetElement(unsigned int aIndex) const;
    Scaleform::GFx::Movie & GetParentMovie();
    BSGFxObject & operator=(const BSGFxObject &);
protected:
    static Scaleform::GFx::Value AcquireFlashObjectByMemberName(const Scaleform::GFx::Value & arFlashObject, const char * apRelativePathToMember);
    static Scaleform::GFx::Value AcquireFlashObjectByPath(const Scaleform::GFx::Movie & arParentMovie, const char * arAbsolutePathToMember);
#ifdef BETAVERSION
protected:
    const char *TypeToString() const;
#endif
};
