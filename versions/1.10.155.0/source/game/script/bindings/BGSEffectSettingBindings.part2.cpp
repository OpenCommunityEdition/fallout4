#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413becd0
// GameScript::`anonymous namespace'::latentMem_MagicEffect_GetAssociatedSkill   bgseffectsettingbindings.cpp:27
namespace f4m_1413bece0 {
extern const char DAT_142c4bb83[];

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};

namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo(uint32_t t)
        {
            raw = 0;
            type = t;
        }
    };

    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable(TypeInfo t) : type(t), value(0) {}
        ~Variable() { Cleanup(); }

        void FromString(const BSFixedString& str);

    private:
        void Cleanup();
    };

    class IVirtualMachine
    {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual void v28();
        virtual void v29();
        virtual void v30();
        virtual void v31();
        virtual void v32();
        virtual void v33();
        virtual void v34();
        virtual void v35();
        virtual void v36();
        virtual void v37();
        virtual void v38();
        virtual void v39();
        virtual void v40();
        virtual void v41();
        virtual void v42();
        virtual void v43();
        virtual void v44();
        virtual void v45();
        virtual void v46();
        virtual void v47();
        virtual void v48();
        virtual void ReturnFromLatent(unsigned int stackID, const Variable& value); // +0x188
    };
}

class ActorValueInfo
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetFormEditorID() const; // +0x1d0
};

class EffectSetting
{
public:
    uint8_t unk00[0x80];
    ActorValueInfo* associatedSkill; // 0x80
};

bool GameScript_latentMem_MagicEffect_GetAssociatedSkill(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, EffectSetting* apSelf)
{
    const char* skillName = apSelf->associatedSkill ? apSelf->associatedSkill->GetFormEditorID() : DAT_142c4bb83;
    BSFixedString name(skillName);
    BSScript::Variable result(BSScript::TypeInfo(2));
    result.FromString(name);
    apVM->ReturnFromLatent(auiStackID, result);
    return true;
}
}   // namespace f4m_1413bece0
