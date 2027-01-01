#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "BSScriptVariable.cpp"
static BSFixedString sInvalidStringValueC;

const BSFixedString *BSScript::Variable::AsStringPointer() const {
    if (VarType.GetRawType() == TypeInfo::STRING)
        return reinterpret_cast<const BSFixedString *>(&uiValue);
    return 0;
}

const BSFixedString &BSScript::Variable::AsStringReference() const {
    if (VarType.GetRawType() == TypeInfo::STRING && uiValue)
        return *reinterpret_cast<const BSFixedString *>(&uiValue);
    return sInvalidStringValueC;
}

void BSScript::Variable::FromObject(const BSTSmartPointer<BSScript::Object> &apValue) {
    if (VarType.GetRawType() == TypeInfo::OBJECT) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, false, BS_FILE, 142);
        Cleanup();
        if (&uiValue) {
            uiValue = reinterpret_cast<unsigned __int64>(apValue.GetPtr());
            if (apValue.GetPtr())
                apValue->IncRef();
        }
    }
}

void BSScript::Variable::FromVar(const BSScript::Variable &apValue) {
    Variable *pnewVar = this;
    const Variable *pVariable = &apValue;
    TypeInfo::RawType RVar = pnewVar->VarType.GetRawType();
    if (RVar == TypeInfo::VAR && (RVar = pVariable->VarType.GetRawType(), RVar != TypeInfo::VAR)) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 202);
        pnewVar->Cleanup();
        RVar = pVariable->VarType.GetRawType();
        if (!RVar) {
            pnewVar->uiValue = 0;
        } else {
            Variable *pOtherVariable;
            Variable *mem = static_cast<Variable *>(MemoryManager::Instance().Allocate(16));
            if (mem) {
                mem->VarType.MakeNone();
                mem->uiValue = 0;
                mem->Assign(*pVariable);
                pOtherVariable = mem;
            } else {
                pOtherVariable = 0;
            }
            pnewVar->uiValue = reinterpret_cast<unsigned __int64>(pOtherVariable);
        }
    }
}
