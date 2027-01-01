#pragma once
#include <new>
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memoryutils.h"

namespace hkbInternal { struct HksObject; struct hksInstruction; struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaObject; }}
namespace hkbInternal { namespace hks { class InternString; class MemoryManager; class StringTable; class StructInst; class StructProto; class UpValue; struct ApiStack; struct HashTable; struct HksGlobal; struct Metatable; struct ProtoList; struct ResumeData_CClosure; struct ResumeData_Closure; struct ResumeData_State; struct ResumeData_Table; struct ResumeData_Userdata; struct UserData; struct WeakStack_Entry; struct cclosure; union ResumeData_Entry; }}

namespace hkbInternal {

namespace hks {

class Visitor {
public:
    class Node {
    public:
        Node(const void * object) : obj(object), left(0), right(0) {}

        void destroy(hkbInternal::lua_State * state) {
            if (left) {
                left->destroy(state);
                left = 0;
            }
            if (right) {
                right->destroy(state);
                right = 0;
            }
            freeMemoryExternal(state, this, sizeof(Node));
        }

        void insert(Node * node) {
            if (node->obj < obj) {
                if (left)
                    left->insert(node);
                else
                    left = node;
            } else if (node->obj > obj) {
                if (right)
                    right->insert(node);
                else
                    right = node;
            }
        }

        bool contains(const void * object) {
            if (object < obj) {
                if (left)
                    return left->contains(object);
            } else if (object > obj) {
                if (right)
                    return right->contains(object);
            }
            return object == obj;
        }

        const void * obj;  // 0x0
        hkbInternal::hks::Visitor::Node * left;  // 0x8
        hkbInternal::hks::Visitor::Node * right;  // 0x10
    };
    virtual void reset();
    virtual ~Visitor() { reset(); }
protected:
    virtual void visit_children(hkbInternal::lua_State *);
    virtual void visit_children(hkbInternal::hks::UpValue *);
    virtual void visit_children(hkbInternal::hks::InternString *);
    virtual void visit_children(hkbInternal::hks::HashTable *);
    virtual void visit_children(hkbInternal::hks::UserData *);
    virtual void visit_children(hkbInternal::hks::cclosure *);
    virtual void visit_children(hkbInternal::hks::HksClosure *);
    virtual void visit_children(hkbInternal::hks::Method *);
    virtual void visit_children(hkbInternal::hks::WeakStack_Entry *);
    virtual void visit_children(hkbInternal::hks::GarbageCollector::WeakStack &);
    virtual void visit_children(hkbInternal::hks::GarbageCollector::GreyStack &);
    virtual void visit_children(hkbInternal::hks::StructInst *);
    virtual void visit_children(hkbInternal::hks::HksGlobal *);
    virtual void visit_children(hkbInternal::LuaPlus::LuaObject *);
    virtual void visit_children(hkbInternal::hks::MemoryManager &);
    virtual void visit_children(hkbInternal::hks::GarbageCollector &);
    virtual void visit_children(hkbInternal::hks::ApiStack &);
    virtual void visit_children(hkbInternal::HksObject &);
    virtual void visit_children(hkbInternal::hks::StringTable &);
    virtual void visit_children(hkbInternal::hks::HksClosure::MethodCache &);
    virtual void visit_children(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> &);
    virtual void visit_children(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &);
    virtual void visit_children(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &);
    virtual void visit_children(hkbInternal::hks::CallStack &);
    virtual void visit_children(hkbInternal::hks::CallStack::ActivationRecord &);
    virtual void visit_children(hkbInternal::hks::GarbageCollector::ResumeStack &);
    virtual void visit_children(hkbInternal::hks::ResumeData_Entry &);
    virtual void visit_children(hkbInternal::hks::ResumeData_State &);
    virtual void visit_children(hkbInternal::hks::ResumeData_Table &);
    virtual void visit_children(hkbInternal::hks::ResumeData_Closure &);
    virtual void visit_children(hkbInternal::hks::ResumeData_CClosure &);
    virtual void visit_children(hkbInternal::hks::ResumeData_Userdata &);
    virtual void visit_children(hkbInternal::hks::Method::DebugInfo *);
    virtual void visit_children(hkbInternal::hks::Method::Array<unsigned int> &);
    virtual void visit_children(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &);
    virtual void visit_children(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &);
    virtual void visit_children(hkbInternal::hks::Method::LocalInfo &);
    virtual void visit_children(hkbInternal::hks::StructProto *&);
    virtual void visit_children(hkbInternal::hks::ProtoList &);
    virtual void target(hkbInternal::lua_State *) {}
    virtual void target(hkbInternal::hks::UpValue *) {}
    virtual void target(hkbInternal::hks::InternString *) {}
    virtual void target(hkbInternal::hks::HashTable *) {}
    virtual void target(hkbInternal::hks::StructInst *) {}
    virtual void target(hkbInternal::hks::UserData *) {}
    virtual void target(hkbInternal::hks::cclosure *) {}
    virtual void target(hkbInternal::hks::HksClosure *) {}
    virtual void target(hkbInternal::hks::Method *) {}
    virtual void target(hkbInternal::hks::WeakStack_Entry *) {}
    virtual void target(hkbInternal::hks::GarbageCollector::WeakStack &) {}
    virtual void target(hkbInternal::hks::GarbageCollector::GreyStack &) {}
    virtual void target(hkbInternal::hks::HksGlobal *) {}
    virtual void target(hkbInternal::LuaPlus::LuaObject *) {}
    virtual void target(hkbInternal::hks::MemoryManager &) {}
    virtual void target(hkbInternal::hks::GarbageCollector &) {}
    virtual void target(hkbInternal::hks::ApiStack &) {}
    virtual void target(hkbInternal::HksObject &) {}
    virtual void target(hkbInternal::hks::StringTable &) {}
    virtual void target(hkbInternal::hks::HksClosure::MethodCache &) {}
    virtual void target(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> &) {}
    virtual void target(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &) {}
    virtual void target(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &) {}
    virtual void target(hkbInternal::hks::CallStack &) {}
    virtual void target(hkbInternal::hks::CallStack::ActivationRecord &) {}
    virtual void target(hkbInternal::hks::GarbageCollector::ResumeStack &) {}
    virtual void target(hkbInternal::hks::ResumeData_Entry &) {}
    virtual void target(hkbInternal::hks::ResumeData_State &) {}
    virtual void target(hkbInternal::hks::ResumeData_Table &) {}
    virtual void target(hkbInternal::hks::ResumeData_Closure &) {}
    virtual void target(hkbInternal::hks::ResumeData_CClosure &) {}
    virtual void target(hkbInternal::hks::ResumeData_Userdata &) {}
    virtual void target(hkbInternal::hks::Method::DebugInfo *) {}
    virtual void target(hkbInternal::hks::Method::Array<unsigned int> &) {}
    virtual void target(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &) {}
    virtual void target(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &) {}
    virtual void target(hkbInternal::hks::Method::LocalInfo &) {}
    virtual void target(hkbInternal::hks::StructProto *&) {}
    virtual void target(hkbInternal::hks::ProtoList &) {}
    virtual void pre(hkbInternal::lua_State *) {}
    virtual void pre(hkbInternal::hks::UpValue *) {}
    virtual void pre(hkbInternal::hks::InternString *) {}
    virtual void pre(hkbInternal::hks::HashTable *) {}
    virtual void pre(hkbInternal::hks::StructInst *) {}
    virtual void pre(hkbInternal::hks::UserData *) {}
    virtual void pre(hkbInternal::hks::cclosure *) {}
    virtual void pre(hkbInternal::hks::HksClosure *) {}
    virtual void pre(hkbInternal::hks::Method *) {}
    virtual void pre(hkbInternal::hks::WeakStack_Entry *) {}
    virtual void pre(hkbInternal::hks::GarbageCollector::WeakStack &) {}
    virtual void pre(hkbInternal::hks::GarbageCollector::GreyStack &) {}
    virtual void pre(hkbInternal::hks::HksGlobal *) {}
    virtual void pre(hkbInternal::LuaPlus::LuaObject *) {}
    virtual void pre(hkbInternal::hks::MemoryManager &) {}
    virtual void pre(hkbInternal::hks::GarbageCollector &) {}
    virtual void pre(hkbInternal::hks::ApiStack &) {}
    virtual void pre(hkbInternal::HksObject &) {}
    virtual void pre(hkbInternal::hks::StringTable &) {}
    virtual void pre(hkbInternal::hks::HksClosure::MethodCache &) {}
    virtual void pre(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> &) {}
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &) {}
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &) {}
    virtual void pre(hkbInternal::hks::CallStack &) {}
    virtual void pre(hkbInternal::hks::CallStack::ActivationRecord &) {}
    virtual void pre(hkbInternal::hks::GarbageCollector::ResumeStack &) {}
    virtual void pre(hkbInternal::hks::ResumeData_Entry &) {}
    virtual void pre(hkbInternal::hks::ResumeData_State &) {}
    virtual void pre(hkbInternal::hks::ResumeData_Table &) {}
    virtual void pre(hkbInternal::hks::ResumeData_Closure &) {}
    virtual void pre(hkbInternal::hks::ResumeData_CClosure &) {}
    virtual void pre(hkbInternal::hks::ResumeData_Userdata &) {}
    virtual void pre(hkbInternal::hks::Method::DebugInfo *) {}
    virtual void pre(hkbInternal::hks::Method::Array<unsigned int> &) {}
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &) {}
    virtual void pre(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &) {}
    virtual void pre(hkbInternal::hks::Method::LocalInfo &) {}
    virtual void pre(hkbInternal::hks::StructProto *&) {}
    virtual void pre(hkbInternal::hks::ProtoList &) {}
    virtual void post(hkbInternal::lua_State *) {}
    virtual void post(hkbInternal::hks::UpValue *) {}
    virtual void post(hkbInternal::hks::InternString *) {}
    virtual void post(hkbInternal::hks::HashTable *) {}
    virtual void post(hkbInternal::hks::StructInst *) {}
    virtual void post(hkbInternal::hks::UserData *) {}
    virtual void post(hkbInternal::hks::cclosure *) {}
    virtual void post(hkbInternal::hks::HksClosure *) {}
    virtual void post(hkbInternal::hks::Method *) {}
    virtual void post(hkbInternal::hks::WeakStack_Entry *) {}
    virtual void post(hkbInternal::hks::GarbageCollector::WeakStack &) {}
    virtual void post(hkbInternal::hks::GarbageCollector::GreyStack &) {}
    virtual void post(hkbInternal::hks::HksGlobal *) {}
    virtual void post(hkbInternal::LuaPlus::LuaObject *) {}
    virtual void post(hkbInternal::hks::MemoryManager &) {}
    virtual void post(hkbInternal::hks::GarbageCollector &) {}
    virtual void post(hkbInternal::hks::ApiStack &) {}
    virtual void post(hkbInternal::HksObject &) {}
    virtual void post(hkbInternal::hks::StringTable &) {}
    virtual void post(hkbInternal::hks::HksClosure::MethodCache &) {}
    virtual void post(hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction> &) {}
    virtual void post(hkbInternal::hks::Method::Array<hkbInternal::HksObject> &) {}
    virtual void post(hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> &) {}
    virtual void post(hkbInternal::hks::CallStack &) {}
    virtual void post(hkbInternal::hks::CallStack::ActivationRecord &) {}
    virtual void post(hkbInternal::hks::GarbageCollector::ResumeStack &) {}
    virtual void post(hkbInternal::hks::ResumeData_Entry &) {}
    virtual void post(hkbInternal::hks::ResumeData_State &) {}
    virtual void post(hkbInternal::hks::ResumeData_Table &) {}
    virtual void post(hkbInternal::hks::ResumeData_Closure &) {}
    virtual void post(hkbInternal::hks::ResumeData_CClosure &) {}
    virtual void post(hkbInternal::hks::ResumeData_Userdata &) {}
    virtual void post(hkbInternal::hks::Method::DebugInfo *) {}
    virtual void post(hkbInternal::hks::Method::Array<unsigned int> &) {}
    virtual void post(hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *> &) {}
    virtual void post(hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo> &) {}
    virtual void post(hkbInternal::hks::Method::LocalInfo &) {}
    virtual void post(hkbInternal::hks::StructProto *&) {}
    virtual void post(hkbInternal::hks::ProtoList &) {}

    bool onVisitedList(const void * object) { return visited && visited->contains(object); }

    void addToVisitedList(const void * object) {
        Node * node = new (getMemoryExternal(m_state, sizeof(Node))) Node(object);
        if (visited)
            visited->insert(node);
        else
            visited = node;
    }

public:
    Visitor(hkbInternal::lua_State * state) : visited(0), m_state(state) {}
    void visit(hkbInternal::lua_State *);
protected:

    // The lowest bit of a metatable tells a structure from a table.
    void visit_item(hkbInternal::hks::Metatable * metatable) {
        if (metatable) {
            unsigned __int64 bits = reinterpret_cast<unsigned __int64>(metatable);
            if (bits & 1)
                visit_item(reinterpret_cast<hkbInternal::hks::StructInst *>(bits & ~1ull));
            else
                visit_item(reinterpret_cast<hkbInternal::hks::HashTable *>(metatable));
        }
    }

    template <class T>
    void visit_item(T * item) {
        target(item);
        if (item && !onVisitedList(item)) {
            addToVisitedList(item);
            pre(item);
            visit_children(item);
            post(item);
        }
    }

    template <class T>
    void visit_item(T & item) {
        target(item);
        pre(item);
        visit_children(item);
        post(item);
    }

    hkbInternal::hks::Visitor::Node * visited;  // 0x8
    hkbInternal::lua_State * m_state;  // 0x10
};

}  // namespace hks

}  // namespace hkbInternal
