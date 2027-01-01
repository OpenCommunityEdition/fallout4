#pragma once
#include "bsdevices/bsinputenablemanager.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesformdef.h"

namespace GameScript {
namespace Internal {
struct BSInputEnableLayerWrapper;
}}

namespace GameScript {

namespace Internal {

struct BSInputEnableLayerWrapper : public BSInputEnableLayer {
private:
    BSInputEnableLayerWrapper(const BSInputEnableLayerWrapper &);
    BSInputEnableLayerWrapper(unsigned int);
    BSInputEnableLayerWrapper &operator=(const BSInputEnableLayerWrapper &);
public:
    static const unsigned int uiTypeID = INPUT_ENABLE_LAYER_ID;
};

}  // namespace Internal

}  // namespace GameScript

namespace BSScript {

// Scripts know a BSInputEnableLayer by the type of its wrapper.
template <>
struct TypeTraits<BSInputEnableLayer *> {
    typedef TypeTraits<GameScript::Internal::BSInputEnableLayerWrapper *> WrapperTraits;

    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return WrapperTraits::QTypeInfo(arVM);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return WrapperTraits::TypeMatches(akVar, arVM);
    }

    static BSInputEnableLayer *ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        return WrapperTraits::ExtractFromVariable(akVar, arVM);
    }

    static BSInputEnableLayer *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                 IVirtualMachine &arVM) {
        return WrapperTraits::GetFromStackFrame(akFrame, auiIndex, auiPageHint, arVM);
    }

    static Variable CreateVarFromValue(BSInputEnableLayer *akValue, IVirtualMachine &arVM) {
        return WrapperTraits::CreateVarFromValue(static_cast<GameScript::Internal::BSInputEnableLayerWrapper *>(akValue), arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, BSInputEnableLayer *akCObj, IVirtualMachine &arVM) {
        WrapperTraits::BindCObject(apScriptObj, static_cast<GameScript::Internal::BSInputEnableLayerWrapper *>(akCObj), arVM);
    }
};

template <>
struct TypeTraits<const BSInputEnableLayer *> {
    typedef TypeTraits<const GameScript::Internal::BSInputEnableLayerWrapper *> WrapperTraits;

    static TypeInfo QTypeInfo(IVirtualMachine &arVM) {
        return WrapperTraits::QTypeInfo(arVM);
    }

    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM) {
        return WrapperTraits::TypeMatches(akVar, arVM);
    }

    static const BSInputEnableLayer *ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM) {
        return WrapperTraits::ExtractFromVariable(akVar, arVM);
    }

    static const BSInputEnableLayer *GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                       IVirtualMachine &arVM) {
        return WrapperTraits::GetFromStackFrame(akFrame, auiIndex, auiPageHint, arVM);
    }

    static Variable CreateVarFromValue(const BSInputEnableLayer *akValue, IVirtualMachine &arVM) {
        return WrapperTraits::CreateVarFromValue(static_cast<const GameScript::Internal::BSInputEnableLayerWrapper *>(akValue), arVM);
    }

    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const BSInputEnableLayer *akCObj, IVirtualMachine &arVM) {
        WrapperTraits::BindCObject(apScriptObj, static_cast<const GameScript::Internal::BSInputEnableLayerWrapper *>(akCObj), arVM);
    }
};

template <>
struct TypeTraits<BSInputEnableLayer &> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM);
    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM);
    static BSInputEnableLayer &ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM);
    static BSInputEnableLayer &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                 IVirtualMachine &arVM);
    static Variable CreateVarFromValue(BSInputEnableLayer &akValue, IVirtualMachine &arVM);
    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, BSInputEnableLayer &akCObj, IVirtualMachine &arVM);
};

template <>
struct TypeTraits<const BSInputEnableLayer &> {
    static TypeInfo QTypeInfo(IVirtualMachine &arVM);
    static bool TypeMatches(const Variable &akVar, IVirtualMachine &arVM);
    static const BSInputEnableLayer &ExtractFromVariable(const Variable &akVar, IVirtualMachine &arVM);
    static const BSInputEnableLayer &GetFromStackFrame(const StackFrame &akFrame, unsigned int auiIndex, unsigned int auiPageHint,
                                                       IVirtualMachine &arVM);
    static Variable CreateVarFromValue(const BSInputEnableLayer &akValue, IVirtualMachine &arVM);
    static void BindCObject(const BSTSmartPointer<Object> &apScriptObj, const BSInputEnableLayer &akCObj, IVirtualMachine &arVM);
};

}  // namespace BSScript
