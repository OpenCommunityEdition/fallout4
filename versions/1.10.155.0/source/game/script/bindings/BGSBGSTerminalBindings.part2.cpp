#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1413b8560
// GameScript::BindBGSTerminalToScript   bgsbgsterminalbindings.cpp:45
namespace f4m_1413b8570 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext_1413b8570
{
    explicit ScopedMemoryContext_1413b8570(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1413b8570() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BGSTerminal;
extern const char DAT_142d9bd10[];
extern const char DAT_142c745d8[];

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) throw() : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;
        TypeInfo type;
    };

    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount) throw();
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void (*function)(void*)) throw()
            : NativeFunctionBase_FUN_14270da50(name, className, false, 0), callback(function)
        {
            ScopedMemoryContext_1413b8570 context(0x12);
            returnType = TypeInfo(0);
        }
        virtual ~NativeFunction0();

        void (*callback)(void*);     // 0x50
    };
}

class IVirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void RegisterFunction(BSScript::NativeFunctionBase_FUN_14270da50* fn);
};

void GameScript_mem_Terminal_ShowOnPipboy(void* self);

void GameScript_BindBGSTerminalToScript(IVirtualMachine** vm)
{
    ScopedMemoryContext_1413b8570 scope(0x17);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x58, 0, false);
    BSScript::NativeFunction0<BGSTerminal, void>* fn;
    if (memory)
        fn = new (memory) BSScript::NativeFunction0<BGSTerminal, void>(DAT_142d9bd10, DAT_142c745d8, GameScript_mem_Terminal_ShowOnPipboy);
    else
        fn = 0;
    (*vm)->RegisterFunction(fn);
}
}   // namespace f4m_1413b8570
