// The inline functions and templates of headers that the original's compiler wrote out for hkbScriptInternal.cxx, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkbInternal { namespace hks { class __declspec(dllexport) ChunkVisitor; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CompilerToken; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) HksOpcodeDesc; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) InternString; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaAutoBlock; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaObject; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaPluaApiStackCheck; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaStackObject; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaTableIterator; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) MemoryAllocationsByType; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) ReachableChunksAreValid; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) Serializer; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) SimpleCompilerState; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StringPinner; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StructInst; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StructProto; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StructSlot; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) Visitor; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CompilerParseAcceptor; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CompilerStateInterface; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) DebugInstance_restorePC; } }
namespace hkbInternal { namespace LuaPlus { class __declspec(dllexport) LuaState; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) DebugInstance; } }
namespace hkbInternal { struct __declspec(dllexport) HksCompilerSettings; }
namespace hkbInternal { namespace hks { class __declspec(dllexport) Breakpoint; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) ChunkList; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CallStack; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) MemoryManager; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) ApiStack; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) Method; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StringTable; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) UserData; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) HashTable; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CodeGenerator; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) CompilerLexer; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) LookaheadReader; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) ChunkHeader; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) StaticStringCache; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) GenericChunkHeader; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) Debugger; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) GarbageCollector; } }
namespace hkbInternal { namespace hks { struct __declspec(dllexport) Metatable; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) Preprocessor; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) MemoryBuffer; } }
namespace hkbInternal { namespace hks { class __declspec(dllexport) netTransport; } }

#include <new>
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/havokenums.h"
#include "havok/script/vm/debugger/breakpoint.h"
#include "havok/script/vm/debugger/debugger.h"
#include "havok/script/vm/debugger/debuginstance.h"
#include "havok/script/vm/debugger/nettransport.h"
#include "havok/script/vm/luaplus/luaautoblock.h"
#include "havok/script/vm/luaplus/luafunction.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luastackobject.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/luaplus/luastate_dumpobject.local.h"
#include "havok/script/vm/luaplus/luatableiterator.h"
#include "havok/script/vm/platform/hksutil.h"
#include "havok/script/vm/platform/timers/hkstimerswin.inl"
#include "havok/script/vm/virtualmachine/compiler/bytecodereader.h"
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"
#include "havok/script/vm/virtualmachine/compiler/preprocessor.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/instruction.h"
#include "havok/script/vm/virtualmachine/kernel/interpreter.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/kernel/upvalue.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/lib/lib-io.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/memory/memorymanager.h"
#include "havok/script/vm/virtualmachine/memoryutils.h"
#include "havok/script/vm/virtualmachine/metamethod.h"
#include "havok/script/vm/virtualmachine/serialization/serializer.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/string/staticstring.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/visitors/chunkvisitor.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"
#include "havok/script/vm/virtualmachine/visitors/memoryallocationsbytype.h"
#include "havok/script/vm/virtualmachine/visitors/reachablechunksarevalid.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

unsigned int (*phkbInternal_hks_GET_OPERAND_B)(unsigned int) = &hkbInternal::hks::GET_OPERAND_B;
unsigned int (*phkbInternal_hks_GET_OPERAND_BK)(unsigned int) = &hkbInternal::hks::GET_OPERAND_BK;
unsigned int (*phkbInternal_hks_GET_OPERAND_C)(unsigned int) = &hkbInternal::hks::GET_OPERAND_C;
unsigned int (*phkbInternal_hks_GET_OPERAND_CK)(unsigned int) = &hkbInternal::hks::GET_OPERAND_CK;
unsigned __int64 (*phkbInternal_hks_getPerfCounter)() = &hkbInternal::hks_getPerfCounter;
double (*phkbInternal_hks_getPerfCounterFreq)() = &hkbInternal::hks_getPerfCounterFreq;
void (*phkbInternal_hks_pushstrerror)(hkbInternal::lua_State *, const char *) = &hkbInternal::hks::pushstrerror;
template void hkbInternal::LuaPlus::LuaFunction<void>::operator()<hkbInternal::LuaPlus::LuaObject>(hkbInternal::LuaPlus::LuaObject);
template void hkbInternal::LuaPlus::LuaFunction<void>::operator()<hkbInternal::LuaPlus::LuaObject, int>(hkbInternal::LuaPlus::LuaObject, int);
template void hkbInternal::LuaPlus::LuaFunction<void>::operator()<hkbInternal::LuaPlus::LuaObject, int, hkbInternal::LuaPlus::LuaObject>(hkbInternal::LuaPlus::LuaObject, int, hkbInternal::LuaPlus::LuaObject);
template void hkbInternal::LuaPlus::LuaFunction<void>::operator()<hkbInternal::LuaPlus::LuaObject, hkbInternal::LuaPlus::LuaObject>(hkbInternal::LuaPlus::LuaObject, hkbInternal::LuaPlus::LuaObject);
template hkbInternal::HksObject * hkbInternal::hks::CallStack::cFunctionReturn<1>(hkbInternal::lua_State *, int);
template hkbInternal::HksObject * hkbInternal::hks::CallStack::cFunctionReturn<0>(hkbInternal::lua_State *, int);
template hkbInternal::HksObject * hkbInternal::hks::CallStack::functionCall<1>(hkbInternal::lua_State *, int, hkbInternal::HksObject *, hkbInternal::HksObject *, hkbInternal::hksInstruction const *);
template hkbInternal::HksObject * hkbInternal::hks::CallStack::functionCall<0>(hkbInternal::lua_State *, int, hkbInternal::HksObject *, hkbInternal::HksObject *, hkbInternal::hksInstruction const *);
template void hkMemHeapBlockFree<char>(char *, int);
template void hkbInternal::ktl::hksSwap<unsigned int>(unsigned int &, unsigned int &);
template void hkbInternal::ktl::hksSwap<hkbInternal::hks::InternString *>(hkbInternal::hks::InternString *&, hkbInternal::hks::InternString *&);
template void hkbInternal::ktl::hksSwap<hkbInternal::hks::UpValue *>(hkbInternal::hks::UpValue *&, hkbInternal::hks::UpValue *&);
template void hkbInternal::ktl::hksSwap<hkbInternal::hks::ApiStack>(hkbInternal::hks::ApiStack &, hkbInternal::hks::ApiStack &);
template void hkbInternal::ktl::hksSwap<hkbInternal::HksObject>(hkbInternal::HksObject &, hkbInternal::HksObject &);
template void hkbInternal::ktl::hksSwap<hkbInternal::hks::CallStack>(hkbInternal::hks::CallStack &, hkbInternal::hks::CallStack &);
template float hkbInternal::ktl::kmax<float>(float, float);
template unsigned __int64 hkbInternal::ktl::kmax<unsigned __int64>(unsigned __int64, unsigned __int64);
template unsigned int hkbInternal::ktl::kmin<unsigned int>(unsigned int, unsigned int);
template unsigned int hkbInternal::ktl::kmin<unsigned int>(unsigned int, unsigned int, unsigned int);
template float hkbInternal::ktl::kmin<float>(float, float);
template unsigned __int64 hkbInternal::ktl::kmin<unsigned __int64>(unsigned __int64, unsigned __int64);
template void hkbInternal::ktl::kreverse<hkbInternal::HksObject>(hkbInternal::HksObject *, int);
template void hkbInternal::ktl::krotate<hkbInternal::HksObject>(hkbInternal::HksObject *, int, int);
template void hkbInternal::hks::StructInst::setHksObjectPosOffset<1>(hkbInternal::lua_State *, unsigned int, hkbInternal::HksObject const *);
template void hkbInternal::hks::StructInst::setHksObjectPosOffset<0>(hkbInternal::lua_State *, unsigned int, hkbInternal::HksObject const *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_Entry>(hkbInternal::hks::ResumeData_Entry &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<hkbInternal::hksInstruction const>>(hkbInternal::hks::Method::Array<hkbInternal::hksInstruction const> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<unsigned int>>(hkbInternal::hks::Method::Array<unsigned int> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<hkbInternal::hks::Method *>>(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *>>(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<hkbInternal::HksObject>>(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo>>(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::CallStack::ActivationRecord>(hkbInternal::hks::CallStack::ActivationRecord &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ApiStack>(hkbInternal::hks::ApiStack &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::DebugInfo>(hkbInternal::hks::Method::DebugInfo *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::GarbageCollector::GreyStack>(hkbInternal::hks::GarbageCollector::GreyStack &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::HashTable>(hkbInternal::hks::HashTable *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::HksClosure>(hkbInternal::hks::HksClosure *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::HksGlobal>(hkbInternal::hks::HksGlobal *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::HksObject>(hkbInternal::HksObject &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method::LocalInfo>(hkbInternal::hks::Method::LocalInfo &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::Method>(hkbInternal::hks::Method *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::HksClosure::MethodCache>(hkbInternal::hks::HksClosure::MethodCache &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ProtoList>(hkbInternal::hks::ProtoList &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_CClosure>(hkbInternal::hks::ResumeData_CClosure &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_Closure>(hkbInternal::hks::ResumeData_Closure &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_State>(hkbInternal::hks::ResumeData_State &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_Table>(hkbInternal::hks::ResumeData_Table &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::ResumeData_Userdata>(hkbInternal::hks::ResumeData_Userdata &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::GarbageCollector::ResumeStack>(hkbInternal::hks::GarbageCollector::ResumeStack &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::UserData>(hkbInternal::hks::UserData *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::GarbageCollector::WeakStack>(hkbInternal::hks::GarbageCollector::WeakStack &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::WeakStack_Entry>(hkbInternal::hks::WeakStack_Entry *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::cclosure>(hkbInternal::hks::cclosure *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::lua_State>(hkbInternal::lua_State *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::CallStack>(hkbInternal::hks::CallStack &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::GarbageCollector>(hkbInternal::hks::GarbageCollector &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::InternString>(hkbInternal::hks::InternString *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::LuaPlus::LuaObject>(hkbInternal::LuaPlus::LuaObject *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::MemoryManager>(hkbInternal::hks::MemoryManager &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::StringTable>(hkbInternal::hks::StringTable &);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::StructInst>(hkbInternal::hks::StructInst *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::StructProto>(hkbInternal::hks::StructProto *);
template void hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::UpValue>(hkbInternal::hks::UpValue *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::HksDynamicDestructVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::HksDynamicVector(hkbInternal::lua_State *);
template hkbInternal::hks::HksStaticVector<unsigned char, 16>::HksStaticVector();
template hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::HksStaticVector();
template hkbInternal::LuaPlus::LuaFunction<void>::LuaFunction(hkbInternal::LuaPlus::LuaObject &);
template hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::SimpleList();
template hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode::CNode(hkbInternal::LuaPlus::KeyValue &);
template hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::Node::Node(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::Node *);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::Node::Node();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::Node *, hkbInternal::hks::Method **, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::Node *, hkbInternal::hks::Preprocessor::Action *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::Node *, hkbInternal::hks::Method::LocalInfo *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::NamePart *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::Node *, hkbInternal::hks::Preprocessor::Statement *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::Node *, hkbInternal::hks::CodeGenerator::BlockState *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::ConstructorState *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::ExpDescription *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::Node *, hkbInternal::hks::CodeGenerator::ExpDescription *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::Node *, hkbInternal::hks::CodeGenerator::FunctionGenerationState *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::LoopState *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::Node *, hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::Node *, hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo *, unsigned int);
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::iterator::iterator(hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2> *, hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::Node *, hkbInternal::hks::CodeGenerator::UpvalueDescription *, unsigned int);
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::~HksDynamicDestructVector();
template hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::~HksDynamicVector();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::~HksDynamicVector();
template hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::~SimpleList();
template hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::CNode::~CNode();
template hkbInternal::hks::HksStaticVector<unsigned char, 16> & hkbInternal::hks::HksStaticVector<unsigned char, 16>::operator=(hkbInternal::hks::HksStaticVector<unsigned char, 16> const &);
template unsigned short & hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::operator[](unsigned int) const;
template hkbInternal::hks::Preprocessor::Action & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::operator[](unsigned int) const;
template hkbInternal::HksObject & hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::operator[](unsigned int) const;
template hkbInternal::hks::Method::LocalInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::operator[](unsigned int) const;
template hkbInternal::hks::Preprocessor::Statement & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::operator[](unsigned int) const;
template hkbInternal::hksInstruction & hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::operator[](unsigned int) const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::operator[](unsigned int) const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::operator[](unsigned int) const;
template hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry const & hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::operator[](unsigned int) const;
template void hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::AddTail(hkbInternal::LuaPlus::KeyValue &);
template void * hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::GetHeadPosition() const;
template hkbInternal::LuaPlus::KeyValue & hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::GetNext(void *&);
template int hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::canPush() const;
template struct Emit<bool (hkbInternal::hks::Visitor::Node::*)(const void *), &hkbInternal::hks::Visitor::Node::contains>;
template void hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::copyOut(unsigned int *, unsigned __int64);
template void hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::copyOut(hkbInternal::HksObject *, unsigned __int64);
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::copyOut(hkbInternal::hks::Method::LocalInfo *, unsigned __int64);
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::copyOut(hkbInternal::hksInstruction *, unsigned __int64);
template void hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::decrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::decrement();
template void hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::decrement();
template struct Emit<void (hkbInternal::hks::Visitor::Node::*)(hkbInternal::lua_State *), &hkbInternal::hks::Visitor::Node::destroy>;
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::destructDecrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::destructDecrement();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::destructDecrement();
template struct Emit<int (hkbInternal::hks::CodeGenerator::ExpDescription::*)() const, &hkbInternal::hks::CodeGenerator::ExpDescription::getAux>;
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::getEndIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::getEndIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::getEndIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getEndIterator();
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::iterator::getIndex() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::iterator::getIndex() const;
template struct Emit<int (hkbInternal::hks::CodeGenerator::ExpDescription::*)() const, &hkbInternal::hks::CodeGenerator::ExpDescription::getInfo>;
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getKeyAsObject>;
template struct Emit<float (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getKeyNumber>;
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getKeyOfValidNode>;
template struct Emit<hkbInternal::HksObjectType (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getKeyType>;
template struct Emit<hkbInternal::HksObjectType (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getKeyTypeOfValidNode>;
template struct Emit<hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2> & (hkbInternal::hks::CodeGenerator::*)() const, &hkbInternal::hks::CodeGenerator::getLHS>;
template struct Emit<hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2> & (hkbInternal::hks::CodeGenerator::*)() const, &hkbInternal::hks::CodeGenerator::getLoopStack>;
template hkbInternal::hks::Method::LocalInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::getNextPlace() const;
template hkbInternal::hksInstruction * hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::getNextPlace() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::getNextPlace() const;
template hkbInternal::hks::CodeGenerator::UpvalueDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::getNextPlace() const;
template struct Emit<float (hkbInternal::hks::CodeGenerator::ExpDescription::*)() const, &hkbInternal::hks::CodeGenerator::ExpDescription::getNumericValue>;
template struct Emit<const hkbInternal::hks::StructProto * (hkbInternal::hks::CodeGenerator::ExpDescription::*)() const, &hkbInternal::hks::CodeGenerator::ExpDescription::getProto>;
template unsigned int hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::getSize() const;
template unsigned int hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::getSize() const;
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::getStartIterator();
template hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::iterator hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::getStartIterator();
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::CodeGenerator::ExpDescription::*)() const, &hkbInternal::hks::CodeGenerator::ExpDescription::getStructIndex>;
template unsigned int & hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::getTop() const;
template hkbInternal::hks::Preprocessor::Action & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::getTop() const;
template hkbInternal::hks::Preprocessor::Statement & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::getTop() const;
template hkbInternal::hks::CodeGenerator::BlockState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::ConstructorState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::ExpDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::ExpDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::getTop() const;
template hkbInternal::hks::CodeGenerator::LoopState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getTop() const;
template hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry & hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::getTop() const;
template struct Emit<hkbInternal::HksObjectType (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getValType>;
template struct Emit<hkbInternal::HksObjectType (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getValTypeOfValidNode>;
template hkbInternal::hks::Method ** hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::iterator::getValue() const;
template hkbInternal::hks::Preprocessor::Action * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::iterator::getValue() const;
template hkbInternal::hks::Method::LocalInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::NamePart * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::Preprocessor::Statement * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::BlockState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::ConstructorState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::ExpDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::ExpDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::LoopState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::iterator::getValue() const;
template hkbInternal::hks::CodeGenerator::UpvalueDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::iterator::getValue() const;
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::getValueOfValidNode>;
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::get_key>;
template struct Emit<hkbInternal::HksObject (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::get_value>;
template unsigned short & hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::increment();
template unsigned int & hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::increment();
template hkbInternal::hks::Method *& hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::increment();
template hkbInternal::hks::Preprocessor::Action & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::increment();
template hkbInternal::HksObject & hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::increment();
template hkbInternal::hks::Method::LocalInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::increment();
template hkbInternal::hks::CodeGenerator::NamePart & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::increment();
template hkbInternal::hks::Preprocessor::Statement & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::increment();
template hkbInternal::hksInstruction & hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::increment();
template hkbInternal::hks::CodeGenerator::BlockState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::increment();
template hkbInternal::hks::CodeGenerator::ConstructorState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::increment();
template hkbInternal::hks::CodeGenerator::ExpDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::increment();
template hkbInternal::hks::CodeGenerator::ExpDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::increment();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::increment();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::increment();
template hkbInternal::hks::CodeGenerator::LoopState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::increment();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::increment();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::increment();
template hkbInternal::hks::CodeGenerator::UpvalueDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::increment();
template struct Emit<void (hkbInternal::hks::Visitor::Node::*)(hkbInternal::hks::Visitor::Node *), &hkbInternal::hks::Visitor::Node::insert>;
template struct Emit<bool (hkbInternal::hks::HashTable::Node::*)() const, &hkbInternal::hks::HashTable::Node::isValidNode>;
template hkbInternal::hks::Method ** hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::iterator::next();
template hkbInternal::hks::Preprocessor::Action * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::iterator::next();
template hkbInternal::hks::Method::LocalInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::NamePart * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::iterator::next();
template hkbInternal::hks::Preprocessor::Statement * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::iterator::next();
template hkbInternal::hks::CodeGenerator::BlockState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::ConstructorState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::ExpDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::ExpDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator::next();
template hkbInternal::hks::CodeGenerator::LoopState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::UpvalueDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::UpvalueDescription, 8, 2>::iterator::next();
template hkbInternal::hks::CodeGenerator::BlockState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::pop();
template hkbInternal::hks::CodeGenerator::ConstructorState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ConstructorState, 4, 2>::pop();
template hkbInternal::hks::CodeGenerator::ExpDescription & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 8, 2>::pop();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::pop();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::pop();
template hkbInternal::hks::CodeGenerator::LoopState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::LoopState, 4, 2>::pop();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::pop();
template hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry & hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::pop();
template hkbInternal::hks::CodeGenerator::BlockState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::BlockState, 16, 2>::iterator::prev();
template hkbInternal::hks::CodeGenerator::ExpDescription * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::iterator::prev();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::iterator::prev();
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo * hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator::prev();
template unsigned int hkbInternal::hks::HksDynamicVector<unsigned int, 256, 2>::push(unsigned int const &);
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method *, 8, 2>::push(hkbInternal::hks::Method *const &);
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::push(hkbInternal::hks::Preprocessor::Action const &);
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::push(hkbInternal::HksObject const &);
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::ExpDescription, 4, 2>::push(hkbInternal::hks::CodeGenerator::ExpDescription const &);
template unsigned int hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::push(hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo const &);
template unsigned int hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::push(hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry const &);
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::NamePart, 4, 2>::reset();
template void hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::reset();
template struct Emit<void (hkbInternal::hks::CodeGenerator::ExpDescription::*)(int), &hkbInternal::hks::CodeGenerator::ExpDescription::setAux>;
template struct Emit<void (hkbInternal::hks::CodeGenerator::ExpDescription::*)(int), &hkbInternal::hks::CodeGenerator::ExpDescription::setInfo>;
template struct Emit<void (hkbInternal::hks::HashTable::Node::*)(hkbInternal::HksObject), &hkbInternal::hks::HashTable::Node::setKey>;
template struct Emit<void (hkbInternal::hks::CodeGenerator::ExpDescription::*)(float), &hkbInternal::hks::CodeGenerator::ExpDescription::setNumericValue>;
template struct Emit<void (hkbInternal::hks::Preprocessor::PreprocessorStateProxy::*)(hkbInternal::hks::Preprocessor *), &hkbInternal::hks::Preprocessor::PreprocessorStateProxy::setOwner>;
template struct Emit<void (hkbInternal::hks::CodeGenerator::ExpDescription::*)(const hkbInternal::hks::StructProto *), &hkbInternal::hks::CodeGenerator::ExpDescription::setProto>;
template struct Emit<void (hkbInternal::hks::CodeGenerator::ExpDescription::*)(hkbInternal::HksObject &), &hkbInternal::hks::CodeGenerator::ExpDescription::setStructIndex>;
template struct Emit<void (hkbInternal::hks::HashTable::Node::*)(hkbInternal::HksObject), &hkbInternal::hks::HashTable::Node::setValue>;
template struct Emit<void (hkbInternal::hks::HashTable::Node::*)(hkbInternal::HksObject), &hkbInternal::hks::HashTable::Node::setValueObject>;
template unsigned short & hkbInternal::hks::HksDynamicVector<unsigned short, 16, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::Preprocessor::Action & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Action, 32, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::HksObject & hkbInternal::hks::HksDynamicVector<hkbInternal::HksObject, 32, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::Method::LocalInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Method::LocalInfo, 16, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::Preprocessor::Statement & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::Preprocessor::Statement, 4, 1>::unsafeIndex(unsigned int) const;
template hkbInternal::hksInstruction & hkbInternal::hks::HksDynamicVector<hkbInternal::hksInstruction, 256, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState, 4, 4>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo & hkbInternal::hks::HksDynamicVector<hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::unsafeIndex(unsigned int) const;
template hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry const & hkbInternal::hks::HksStaticVector<hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry, 15>::unsafeIndex(unsigned int) const;

template char * hkMemHeapBlockAlloc<char>(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0, unsigned short a1) { ::new (p) hkbInternal::hks::CodeGenerator::BlockState(a0, a1); }
void EmitCall2(void *p, hkbInternal::hks::CodeGenerator::ExpDescription * a0, unsigned int a1) { ::new (p) hkbInternal::hks::CodeGenerator::ConstructorState(a0, a1); }
void EmitCall3(void *p, const hkbInternal::hks::StructProto * a0, const hkbInternal::hks::StructSlot * a1, int a2) { ::new (p) hkbInternal::hks::CodeGenerator::StructResolutionChain::Entry(a0, a1, a2); }
void EmitCall4(void *p, float a0) { ::new (p) hkbInternal::hks::CodeGenerator::ExpDescription(a0); }
void EmitCall5(void *p, hkbInternal::hks::CodeGenerator::ExpressionKind a0) { ::new (p) hkbInternal::hks::CodeGenerator::ExpDescription(a0); }
void EmitCall6(void *p, hkbInternal::hks::CodeGenerator::ExpressionKind a0, int a1, hkbInternal::HksObjectType a2, const hkbInternal::hks::StructProto * a3) { ::new (p) hkbInternal::hks::CodeGenerator::ExpDescription(a0, a1, a2, a3); }
void EmitCall7(void *p) { ::new (p) hkbInternal::hks::CodeGenerator::ExpDescription(); }
void EmitCall8(void *p, hkbInternal::lua_State * a0) { ::new (p) hkbInternal::hks::CodeGenerator::FunctionGenerationState::ExpListEntry(a0); }
void EmitCall9(void *p, hkbInternal::hks::CodeGenerator::LoopState::LoopKind a0) { ::new (p) hkbInternal::hks::CodeGenerator::LoopState(a0); }
void EmitCall10(void *p, hkbInternal::hks::InternString * a0, hkbInternal::hks::CodeGenerator::NamePart::Type a1) { ::new (p) hkbInternal::hks::CodeGenerator::NamePart(a0, a1); }
void EmitCall11(void *p, const void * a0) { ::new (p) hkbInternal::hks::Visitor::Node(a0); }
void EmitCall12(void *p, hkbInternal::lua_State * a0, hkbInternal::hks::CompilerStateInterface * a1) { ::new (p) hkbInternal::hks::Preprocessor::PreprocessorStateProxy(a0, a1); }
void EmitCall13(void *p, hkbInternal::lua_State * a0) { ::new (p) hkbInternal::hks::Preprocessor::Statement(a0); }
void EmitCall14(void *p) { ::new (p) hkbInternal::hks::Preprocessor::StrippableAssertMatcher(); }
void EmitCall15(void *p) { ::new (p) hkbInternal::hks::CodeGenerator::StructResolutionChain(); }
void EmitCall16(void *p, const hkbInternal::hks::StructProto * a0) { ::new (p) hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo(a0); }
void EmitCall17(void *p, hkbInternal::HksObjectType a0) { ::new (p) hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo(a0); }
void EmitCall18(void *p) { ::new (p) hkbInternal::hks::CodeGenerator::FunctionGenerationState::TypeInfo(); }
void EmitCall19(void *p, hkbInternal::hks::InternString * a0, int a1, unsigned int a2) { ::new (p) hkbInternal::hks::CodeGenerator::UpvalueDescription(a0, a1, a2); }
void EmitCall20(void *p) { ::new (p) hkbInternal::hks::netTransport::packetHeader(); }
void EmitCall21(void *p, __int64 a0) { ::new (p) hkbInternal::hks::netTransport::packetHeader(a0); }
void EmitCall22(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::getCurrentLine(); }
void EmitCall23(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::getCurrentToken(); }
void EmitCall24(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::getLastLine(); }
void EmitCall25(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::getSourceName(); }
void EmitCall26(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p, hkbInternal::hks::CompilerLexer * a0) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::setLexer(a0); }
void EmitCall27(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p, const char * a0) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::signalError(a0); }
void EmitCall28(hkbInternal::hks::Preprocessor::PreprocessorStateProxy *p, const char * a0, const hkbInternal::hks::CompilerToken & a1) { p->hkbInternal::hks::Preprocessor::PreprocessorStateProxy::signalError(a0, a1); }
#pragma inline_depth()
