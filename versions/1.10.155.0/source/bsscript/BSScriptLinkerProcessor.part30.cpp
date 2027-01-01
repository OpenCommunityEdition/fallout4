#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x142799180
// BSScript::Internal::LinkedType::~LinkedType   bsscriptlinkerprocessor.cpp:1379
namespace f4m_142799190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object5* m8;
    uint8_t pad10[0x8];
    unsigned char m18;
    uint8_t pad19[0x27];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
    uint8_t pad51[0x2f];
    unsigned char m80;
    uint8_t pad81[0x2f];
    unsigned char mb0;
    uint8_t padb1[0x2f];
    unsigned char me0;
    uint8_t pade1[0x2f];
    unsigned char m110;
    uint8_t pad111[0x2f];
    unsigned char m140;
    uint8_t pad141[0x2f];
    unsigned char m170;
    uint8_t pad171[0x2f];
    unsigned char m1a0;
    uint8_t pad1a1[0x27];
    unsigned char m1c8;
    uint8_t pad1c9[0x17];
    unsigned char m1e0;
    uint8_t pad1e1[0x7];
    unsigned char m1e8;
    uint8_t pad1e9[0xf];
    unsigned char m1f8;
};

struct Object2
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8;
    void* m10;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object5
{
    virtual void* vf0(int);
    int m8;
};

void BSTScatterTableBase_dtor(void*);
void BSTScatterTableBase_dtor_2(void*);
void BSTArrayBase_dtor(void*);
void ScrapHeap_Deallocate(void*, void*);
void BSFixedString_dtor(void*);
void BSTScatterTableBase_dtor_3(void*);
void BSTScatterTableBase_dtor_4(void*);
void BSTScatterTableBase_KillTable(void*, void*, unsigned char);
void BSTScatterTableBase_dtor_5(Object2*);
void BSTScatterTableBase_dtor_6(void*);
void BSTScatterTableBase_dtor_7(void*);
void BSTArray_Clear(void*, unsigned char);
void BSTScatterTableKernel_NoOpFunctor();

void Internal_LinkedType_dtor(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1 + 0x1a0);
    Object3* cur = (Object3*)sub->m20;
    uint32_t count;
    void* zero;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            zero = 0;
            do
            {
                count--;
                if (cur->m10 != zero)
                {
                    Object4* value6 = cur->m8;
                    if (value6 != 0)
                    {
                        BSTScatterTableBase_dtor_6(&((Object4*)((uint8_t*)value6 - 0x8))->m10);
                        ScrapHeap_Deallocate(((Object4*)((uint8_t*)value6 - 0x8))->m0, (uint8_t*)value6 - 8);
                    }
                    cur->m10 = zero;
                    BSFixedString_dtor(cur);
                }
                cur = (Object3*)((uint8_t*)cur + 0x18);
            } while (count != 0);
        }
        else
        {
            zero = 0;
        }
    }
    else
    {
        zero = 0;
        sub->m4 = (uint32_t)zero;
    }
    uint32_t result = sub->m4;
    sub->m8 = result;
    sub->mc = result;
    BSTScatterTableBase_dtor((uint8_t*)apArg1 + 0x1f8);
    BSFixedString_dtor((uint8_t*)apArg1 + 0x1e8);
    BSTArray_Clear((uint8_t*)apArg1 + 0x1c8, 1);
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x1e0);
    BSTScatterTableBase_dtor_5(sub);
    BSTScatterTableBase_dtor_6((uint8_t*)apArg1 + 0x170);
    BSTScatterTableBase_dtor_6((uint8_t*)apArg1 + 0x140);
    BSTScatterTableBase_KillTable((uint8_t*)apArg1 + 0x110, BSTScatterTableKernel_NoOpFunctor, 1);
    BSTScatterTableBase_dtor_3((uint8_t*)apArg1 + 0xe0);
    BSTScatterTableBase_dtor_2((uint8_t*)apArg1 + 0xb0);
    BSTScatterTableBase_dtor_3((uint8_t*)apArg1 + 0x80);
    BSTScatterTableBase_dtor_7((uint8_t*)apArg1 + 0x50);
    BSFixedString_dtor((uint8_t*)apArg1 + 0x40);
    BSTScatterTableBase_dtor_4((uint8_t*)apArg1 + 0x18);
    if (apArg1->m8 != 0)
    {
        Object5* value28 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value28->vf0(1);
        }
    }
    BSFixedString_dtor(apArg1);
}
}   // namespace f4m_142799190

// @f4 0x142799300
// BSScript::LinkerProcessor::LinkerProcessor   bsscriptlinkerprocessor.cpp:68
namespace f4m_142799310 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4];
    unsigned char m68; // +0x68
    uint8_t pad69[0x7];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_1430828c8[];
void BSTArrayBase_ctor(void*);

Object* BSScript_LinkerProcessor_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_1430828c8;
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    BSTArrayBase_ctor(&apArg1->m48);
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    BSTArrayBase_ctor(&apArg1->m68);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    BSTArrayBase_ctor(&apArg1->m88);
    apArg1->m90 = apArg3;
    apArg1->m98 = apArg4;
    return apArg1;
}
}   // namespace f4m_142799310

// @f4 0x142799b40
// BSScript::LinkerProcessor::SetLoader   bsscriptlinkerprocessor.cpp:84
namespace f4m_142799b50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSScript_LinkerProcessor_SetLoader(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_142799b50

// @f4 0x14279abe0
// BSScript::LinkerProcessor::ConvertProperties   bsscriptlinkerprocessor.cpp:423
namespace f4m_14279abf0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> class BSTScatterTableScrapAllocator;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the free count at 0x08, the entries at 0x20; entry =
// key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    unsigned int size() const { return uiCapacity - uiFree; }
    void reserve(unsigned int auiCount) { ReserveImpl(auiCount); }

    // Calls the functor on every entry until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->kKey, it->kValue);
    }

protected:
    void ReserveImpl(unsigned int auiCount);

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BSTScrapHashMap<Key, Value>: its scatter table at 0x08, over the scrap allocator with a minimum
// size of 8)
template <class Key, class Value>
class BSTScrapHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    unsigned int size() const { return kTable.size(); }
    void reserve(unsigned int auiCount) { kTable.reserve(auiCount); }
    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const { kTable.ForEach(arFunctor); }

    char cData00[0x8];
    Table kTable;   // 0x08
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::PropertyTypeInfo, 8 bytes as a hash map value; the member name assumed)
    class PropertyTypeInfo
    {
    public:
        void* pData;
    };

    namespace UnlinkedTypes
    {
        struct Property;

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::Object, 576 bytes: Properties at 0x110)
        struct Object
        {
            char cData00[0x110];
            BSTScrapHashMap<BSFixedString, Property*> Properties;   // 0x110
        };
    }

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::LinkedType, 552 bytes: Properties at 0x108)
        struct LinkedType
        {
            char cData00[0x108];
            BSTScrapHashMap<BSFixedString, PropertyTypeInfo> Properties;   // 0x108
        };
    }

    class LinkerProcessor
    {
    protected:
        bool ConvertProperties(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
    };

    namespace
    {
        // The captures of the lambda that converts one unlinked property into the linked type, clearing the success
        // flag on failure.
        struct PropertyConverter;
    }
}

// The body of that lambda, compiled by the game as its own function.
BSContainer::ForEachResult lambda_7271a864_op_call(const BSScript::PropertyConverter* apClosure, const BSFixedString& arName, BSScript::UnlinkedTypes::Property* apProperty);

namespace BSScript
{
    namespace
    {
        struct PropertyConverter
        {
            BSContainer::ForEachResult operator()(const BSFixedString& arName, UnlinkedTypes::Property* apProperty) const
            {
                return lambda_7271a864_op_call(this, arName, apProperty);
            }

            LinkerProcessor* pProcessor;
            const UnlinkedTypes::Object* pUnlinkedClass;
            bool* pbPropsValid;
            Internal::LinkedType* pLinkerOutput;
        };
    }

    // Converts every property of the unlinked class into the linker output; false when any of them fails.
    // src: PC_PDB_2019 0x14279abf0
    bool LinkerProcessor::ConvertProperties(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput)
    {
        arLinkerOutput.Properties.reserve(aUnlinkedClass.Properties.size());
        bool bpropsValid = true;
        PropertyConverter kConverter = { this, &aUnlinkedClass, &bpropsValid, &arLinkerOutput };
        aUnlinkedClass.Properties.ForEach(kConverter);
        return bpropsValid;
    }
}
}   // namespace f4m_14279abf0

// @f4 0x14279ace0
// BSScript::LinkerProcessor::ConvertStaticFunctions   bsscriptlinkerprocessor.cpp:515
namespace f4m_14279acf0 {
namespace BSScript
{
	namespace UnlinkedTypes { struct Function; }

	// One slot of a scrap scatter table: name, mapped value, chain link (null = empty slot).
	// src: PDB 1.10.155
	struct ScatterEntry
	{
		BSFixedString sName;
		UnlinkedTypes::Function* pFunc;
		ScatterEntry* pNext;
	};

	// src: PDB 1.10.155
	class ScrapScatterTable
	{
	public:
		char pad000[0xc];
		unsigned int uiSize;
		unsigned int uiFree;
		char pad014[0x14];
		ScatterEntry* pTable;
	};

	namespace UnlinkedTypes
	{
		// src: PDB 1.10.155
		struct Object
		{
			char pad000[0x140];
			ScrapScatterTable StaticFunctions;
		};
	}

	namespace Internal
	{
		// src: PDB 1.10.155
		struct LinkedType
		{
			char pad000[0x140];
			ScrapScatterTable StaticFunctions;
		};
	}

	class LinkerProcessor
	{
	public:
		bool ConvertStaticFunctions(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arLinkerOutput);
	};

	// What the per-function conversion step needs from this loop.
	struct StaticFunctionContext
	{
		LinkerProcessor* pProcessor;
		const UnlinkedTypes::Object* pUnlinkedClass;
		bool* pbFuncsValid;
		Internal::LinkedType* pLinkedType;
	};
}

// Reserves room for auiCount entries in a scrap scatter table.
extern "C" void BSTScatterTableBase_ReserveImpl(BSScript::ScrapScatterTable* pTable, unsigned int auiCount);

// Converts and links one static function of the class.
extern "C" int lambda_61338f74_op_call(BSScript::StaticFunctionContext* pContext, const BSFixedString& arName, BSScript::UnlinkedTypes::Function* pFunc);

// src: PC_PDB_2019 0x14279acf0
bool BSScript::LinkerProcessor::ConvertStaticFunctions(const BSScript::UnlinkedTypes::Object& aUnlinkedClass, BSScript::Internal::LinkedType& arLinkerOutput)
{
	BSTScatterTableBase_ReserveImpl(&arLinkerOutput.StaticFunctions, aUnlinkedClass.StaticFunctions.uiSize - aUnlinkedClass.StaticFunctions.uiFree);

	bool bfuncsValid = true;

	BSScript::StaticFunctionContext context;
	context.pProcessor = this;
	context.pUnlinkedClass = &aUnlinkedClass;
	context.pbFuncsValid = &bfuncsValid;
	context.pLinkedType = &arLinkerOutput;

	BSScript::ScatterEntry* pTable = aUnlinkedClass.StaticFunctions.pTable;
	BSScript::ScatterEntry* pEnd = nullptr;
	BSScript::ScatterEntry* pCurr = nullptr;
	BSScript::ScatterEntry* pLast = nullptr;

	if (pTable != nullptr)
	{
		pCurr = aUnlinkedClass.StaticFunctions.pTable;
		pLast = &pTable[aUnlinkedClass.StaticFunctions.uiSize];

		while (pCurr < pLast ? pCurr->pNext == nullptr : false)
			++pCurr;
	}

	if (aUnlinkedClass.StaticFunctions.pTable != nullptr)
		pEnd = &pTable[aUnlinkedClass.StaticFunctions.uiSize];

	int result = 1;
	while (pCurr != pEnd)
	{
		if (result != 1)
			break;

		result = lambda_61338f74_op_call(&context, pCurr->sName, pCurr->pFunc);

		do
		{
			++pCurr;
		} while (pCurr < pLast && pCurr->pNext == nullptr);
	}

	return bfuncsValid;
}
}   // namespace f4m_14279acf0

// @f4 0x14279b600
// BSScript::LinkerProcessor::ConvertChildStructs   bsscriptlinkerprocessor.cpp:863
namespace f4m_14279b610 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer;
namespace BSContainer { enum ForEachResult { Stop, Continue }; }

namespace BSScript {
class ObjectTypeInfo;
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ParentTypePtr;
namespace UnlinkedTypes {
struct ObjStruct;
struct ChildStructTable {
    struct Entry {
        BSFixedString key;
        ObjStruct* value;
        Entry* next;
    };
    void* scrapHeap;
    unsigned int policy, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
struct Iterator {
  enum Position { First, Last };
  const Entry *current, *limit;
  Iterator(unsigned capacity, const Entry *data, Position pos)
      : current(0), limit(0) {
    if (pos == First) {
      if (data) {
        limit = data + capacity;
        current = data;
        while (!atOccupiedOrEnd())
          ++current;
      }
    } else {
      current = data ? data + capacity : 0;
      limit = current;
    }
  }
  bool atOccupiedOrEnd() const { return current >= limit || current->next != 0; }
  Iterator &operator++() {
    do {
      ++current;
    } while (current < limit && !current->next);
    return *this;
  }
  bool operator!=(const Iterator &other) const {
    return current != other.current;
  }
};
    template<class Visitor>
    __forceinline void ForEach(const Visitor& visitor) const {
        Iterator it(capacity, entries, Iterator::First);
        Iterator end(capacity, entries, Iterator::Last);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end && result == BSContainer::Continue) {
            result = visitor(it.current->key, it.current->value);
            ++it;
        }
    }
};
struct Object {
    unsigned char objectMetadataAndMembers[0x170];
    ChildStructTable ChildStructs;
};
}
class LinkerProcessor {
protected:
    void ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                             const ParentTypePtr& apParentType, bool abForceReload);
};
struct CreateChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    const ParentTypePtr& parent;
    bool& forceReload;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
struct LinkChildStruct {
    const UnlinkedTypes::Object& object;
    LinkerProcessor* linker;
    BSContainer::ForEachResult operator()(const BSFixedString&, UnlinkedTypes::ObjStruct*) const;
};
}
extern BSContainer::ForEachResult lambda_d6df150a_op_call(const BSScript::CreateChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
extern BSContainer::ForEachResult lambda_686b088d_op_call(const BSScript::LinkChildStruct*, const BSFixedString&, BSScript::UnlinkedTypes::ObjStruct*);
namespace BSScript {
inline BSContainer::ForEachResult CreateChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return lambda_d6df150a_op_call(this, key, child);
}
inline BSContainer::ForEachResult LinkChildStruct::operator()(const BSFixedString& key, UnlinkedTypes::ObjStruct* child) const {
    return lambda_686b088d_op_call(this, key, child);
}
// src: PC_PDB_2019 0x14279b610
void LinkerProcessor::ConvertChildStructs(const UnlinkedTypes::Object& aUnlinkedClass,
                                         const ParentTypePtr& apParentType, bool abForceReload) {
    {
        CreateChildStruct create = {aUnlinkedClass, this, apParentType, abForceReload};
        aUnlinkedClass.ChildStructs.ForEach(create);
    }
    {
        LinkChildStruct link = {aUnlinkedClass, this};
        aUnlinkedClass.ChildStructs.ForEach(link);
    }
}
}
}   // namespace f4m_14279b610

// @f4 0x14279bb60
// BSScript::LinkerProcessor::TypeCheckObjects   bsscriptlinkerprocessor.cpp:1066
namespace f4m_14279bb70 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

namespace BSScript {
// A script object type being linked.  src: modding community (Buffout 4 PDB)
class ObjectTypeInfo;

// Links the script types the virtual machine loads.  src: modding community (Buffout 4 PDB)
class LinkerProcessor {
public:
    // The check run on each object type (a lambda of the game, called as its own function).  src: reasoned
    struct TypeCheck {
        // _lambda_adca726c99bbb16ae76c37c241f2092b_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t lambda_adca726c_op_call(ObjectTypeInfo*& type);

        LinkerProcessor* processor;
    };

    // BSScript::LinkerProcessor::TypeCheckObjects  // src: modding community (Buffout 4 PDB)
    void TypeCheckObjects();

    uint8_t pad000[0x58];  // src: reasoned (the loaded types start at +0x58)
    PointerArray<ObjectTypeInfo> loadedTypes;
};

// Checks every loaded type, until a check does not ask to go on.
void LinkerProcessor::TypeCheckObjects()
{
    TypeCheck check = { this };
    for (ObjectTypeInfo*& type : loadedTypes) {
        if (check.lambda_adca726c_op_call(type) != 1) {
            break;
        }
    }
}
}
}   // namespace f4m_14279bb70

// @f4 0x14279bbc0
// BSScript::LinkerProcessor::TypeCheckProperties   bsscriptlinkerprocessor.cpp:1099
namespace f4m_14279bbd0 {
// src: PC_PDB_2019 0x14279bbd0
// BSScript::LinkerProcessor::TypeCheckProperties (BSScript/BSScriptLinkerProcessor.cpp): type checks every property of
// the object type and of its parents (ObjectTypeInfo::ForEachProperty, parents last, inlined for the top level).

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class LinkerProcessor;
    class ObjectTypeInfo;

    // src: PC_PDB_2019 (BSScript::PropertyTypeInfo, reduced)
    struct PropertyTypeInfo
    {
        char kData[0x40];
    };

    // src: PC_PDB_2019 (ObjectTypeInfo::PropertyInfo)
    struct PropertyInfo
    {
        BSFixedString sName;            // 00
        PropertyTypeInfo kInfo;         // 08
    };

    struct UserFlagInfo { void* pData; };                       // 08 bytes
    struct VariableInfo { void* pData[3]; };                    // 18 bytes
    struct InitialValueInfo { void* pData[3]; };                // 18 bytes

    // The lambda of TypeCheckProperties: [this, &aObjectType, &bsuccess]
    struct TypeCheckPropertyFunctor
    {
        BSContainer::ForEachResult lambda_3283f7c2_op_call(const BSFixedString& asPropName, const PropertyTypeInfo& aPropInfo) const;

        LinkerProcessor* pThis;
        const ObjectTypeInfo* pObjectType;
        bool* pSuccess;
    };

    enum ParentOrder
    {
        kParentsFirst = 0,
        kParentsNone = 1,
        kParentsLast = 2
    };

    // src: PC_PDB_2019 (BSScript::ObjectTypeInfo, reduced)
    class ObjectTypeInfo
    {
    public:
        BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachProperty(TypeCheckPropertyFunctor& aFunctor, ParentOrder aeOrder) const;

        const PropertyInfo* GetPropertyIter() const
        {
            const UserFlagInfo* pUserFlags = (const UserFlagInfo*)pData;
            const VariableInfo* pVariables = (const VariableInfo*)(pUserFlags + uiUserFlagCount);
            const InitialValueInfo* pInitialValues = (const InitialValueInfo*)(pVariables + uiVariableCount);
            return (const PropertyInfo*)(pInitialValues + uiInitialValueCount);
        }

        void* pVTable;                                  // 00
        unsigned int uiRefCount;                        // 08
        BSFixedString sName;                            // 10
        ObjectTypeInfo* pParentTypeInfo;                // 18 BSTSmartPointer
        BSFixedString sDocString;                       // 20
        char kPropertyGroups[0x18];                     // 28
        unsigned int eLinkedValid : 2;                  // 40
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;          // 44
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;  // 48
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;                                    // 50
    };

    // src: PC_PDB_2019 (BSScript::LinkerProcessor, reduced)
    class LinkerProcessor
    {
    protected:
        bool TypeCheckProperties(const ObjectTypeInfo& aObjectType);
    };

    bool LinkerProcessor::TypeCheckProperties(const ObjectTypeInfo& aObjectType)
    {
        bool bsuccess = true;
        TypeCheckPropertyFunctor kFunctor = { this, &aObjectType, &bsuccess };

        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (aObjectType.eLinkedValid == 3)
        {
            const PropertyInfo* pIter = aObjectType.GetPropertyIter();
            const PropertyInfo* pEnd = pIter + aObjectType.uiPropertyCount;
            for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter)
            {
                eResult = kFunctor.lambda_3283f7c2_op_call(pIter->sName, pIter->kInfo);
            }
            if (aObjectType.pParentTypeInfo && eResult == BSContainer::kContinue)
            {
                aObjectType.pParentTypeInfo->BSScript_ObjectTypeInfo_ForEachProperty(kFunctor, kParentsLast);
            }
        }
        return bsuccess;
    }
}
}   // namespace f4m_14279bbd0

// @f4 0x14279bd50
// BSScript::LinkerProcessor::TypeCheckStates   bsscriptlinkerprocessor.cpp:1208
namespace f4m_14279bd60 {
// The argument block handed to the traversal helper.  src: reasoned name
struct VisitContext
{
    void*    m_pFirst;    // +0x00
    void*    m_pSecond;   // +0x08
    uint8_t* m_pFlag;     // +0x10
};

extern "C" void BSScript_ObjectTypeInfo_ForEachState(void* self, VisitContext** ppContext, uint32_t uiMode);

// Builds a context with the "keep going" flag set and visits the object with it.
// src: reasoned name
uint8_t BSScript_LinkerProcessor_TypeCheckStates(void* pFirst, void* pSecond)
{
    uint8_t ucFlag = 1;

    VisitContext context;
    context.m_pFirst = pFirst;
    context.m_pSecond = pSecond;
    context.m_pFlag = &ucFlag;

    VisitContext* pContext = &context;
    BSScript_ObjectTypeInfo_ForEachState(pSecond, &pContext, 2);

    return ucFlag;
}
}   // namespace f4m_14279bd60

// @f4 0x14279c450
// BSScript::`anonymous namespace'::GetStructOrderInfo   bsscriptlinkerprocessor.cpp:42
namespace f4m_14279c460 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        // The declared order of one struct's members (as written in the compiled script's debug info).
        struct StructOrderInfo
        {
            BSFixedString sObjectName;   // 0x00
            BSFixedString sStructName;   // 0x08
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::DebugInfo, 0x68 bytes)
        struct DebugInfo
        {
            char cDebugInfo[0x50];
            BSTArray<StructOrderInfo*> StructOrder;   // 0x50
        };

        // src: PC_PDB_2019 (BSScript::UnlinkedTypes::Object, 0x240 bytes)
        struct Object
        {
            BSFixedString sSourceFilename;   // 0x00
            __int64 CompilationTime;         // 0x08
            BSFixedString sUsername;         // 0x10
            BSFixedString sComputerName;     // 0x18
            bool bHasDebugInfo;              // 0x20
            DebugInfo ObjDebugInfo;          // 0x28
            char cObjectData[0xc0 - 0x28 - sizeof(DebugInfo)];
            BSFixedString sName;             // 0xc0
        };
    }

    namespace
    {
        // Finds the order info of a struct declared in an object.
        struct FindStructOrderFunctor
        {
            BSContainer::ForEachResult operator()(UnlinkedTypes::StructOrderInfo* apInfo)
            {
                if (apInfo->sObjectName.pData == rsObjectName.pData && apInfo->sStructName.pData == rsStructName.pData)
                {
                    rpFound = apInfo;
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            }

            const BSFixedString& rsObjectName;
            const BSFixedString& rsStructName;
            UnlinkedTypes::StructOrderInfo*& rpFound;
        };

        // Returns the member order of a struct of the class, if the class was compiled with debug info.
        // src: PC_PDB_2019 0x14279c460
        const UnlinkedTypes::StructOrderInfo* GetStructOrderInfo(const UnlinkedTypes::Object& aUnlinkedClass, const BSFixedString& arsName)
        {
            UnlinkedTypes::StructOrderInfo* pFound = 0;
            if (aUnlinkedClass.bHasDebugInfo)
            {
                FindStructOrderFunctor kFind = { aUnlinkedClass.sName, arsName, pFound };
                aUnlinkedClass.ObjDebugInfo.StructOrder.ForEach(kFind);
            }
            return pFound;
        }
    }
}
}   // namespace f4m_14279c460

// @f4 0x14279c4c0
// <lambda_f8c6829c8d83527dfafc572013580dd8>::<lambda_f8c6829c8d83527dfafc572013580dd8>   bsscriptlinkerprocessor.cpp:51
namespace f4m_14279c4d0 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_f8c6829c_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_14279c4d0

// @f4 0x14279c4e0
// <lambda_f8c6829c8d83527dfafc572013580dd8>::operator()   bsscriptlinkerprocessor.cpp:47
namespace f4m_14279c4f0 {
struct Key_14279c4f0 {
    uint64_t a;  // 00
    uint64_t b;  // 08
};
struct Owner_14279c4f0 {
    char pad00[0xc0];
    uint64_t a;  // C0
};
struct Context_14279c4f0 {
    Owner_14279c4f0* owner;    // 00
    uint64_t* b;               // 08
    Key_14279c4f0** found;     // 10
};

// Records the key when both parts match; true while nothing has been found.
bool lambda_f8c6829c_op_call(Context_14279c4f0* context, Key_14279c4f0* key)
{
    if (key->a == context->owner->a && key->b == *context->b) {
        *context->found = key;
    }
    return *context->found == 0;
}
}   // namespace f4m_14279c4f0

// @f4 0x14279c520
// <lambda_5fc1c9001ae0709cbafcd7e84095aa10>::<lambda_5fc1c9001ae0709cbafcd7e84095aa10>   bsscriptlinkerprocessor.cpp:111
namespace f4m_14279c530 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_5fc1c900_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14279c530

// @f4 0x14279c540
// <lambda_5fc1c9001ae0709cbafcd7e84095aa10>::operator()   bsscriptlinkerprocessor.cpp:107
namespace f4m_14279c550 {
extern "C" void* BSFixedString_QString(void* value);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The message fragments and the format string.
// src: string literals in the executable
extern "C" char DAT_142dc9d20[];  // "struct"
extern "C" char DAT_142dc6658[];  // "object"
extern "C" char DAT_143082910[];  // the format

// The engine's interned string; its text assignment lives in the shared map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString& operator=(const char* text);
};

// The object being linked.
// src: reasoned name
struct LinkTarget {
    char* text;    // +0x00
    void* value;   // +0x08
};

// Formats the missing-loader error into the output string.
// src: reasoned name
void ReportLinkError(LinkTarget* self, BSFixedString* output)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, DAT_143082910,
                     *self->text != 0 ? DAT_142dc9d20 : DAT_142dc6658,
                     BSFixedString_QString(self->value));
    *output = buffer;
}
}   // namespace f4m_14279c550

// @f4 0x14279c5e0
// <lambda_5e79cd6789a791a08dcc9e1705dd2b3b>::operator()   bsscriptlinkerprocessor.cpp:260
namespace f4m_14279c5f0 {
struct Target_14279c5f0 {
    char pad00[0x224];
    bool flag;  // 224
};
struct Context_14279c5f0 {
    void* a;                   // 00
    void* b;                   // 08
    Target_14279c5f0* target;  // 10
};
bool BSScript_LinkerProcessor_ConvertState(void* a, void* b, void* item, Target_14279c5f0* target);

// Clears the target's flag when BSScript_LinkerProcessor_ConvertState fails for the item; always continues (1).
uint32_t lambda_5e79cd67_op_call(Context_14279c5f0* context, void* item)
{
    if (!BSScript_LinkerProcessor_ConvertState(context->a, context->b, item, context->target)) {
        context->target->flag = false;
    }
    return 1;
}
}   // namespace f4m_14279c5f0

// @f4 0x14279c640
// <lambda_2d49c3f20eef6392e512606a35c2020a>::operator()   bsscriptlinkerprocessor.cpp:299
namespace f4m_14279c650 {
extern char DAT_143082940[];
struct Context_14279c650 {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void lambda_2d49c3f2_op_call(Context_14279c650* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082940, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279c650

// @f4 0x14279c6e0
// <lambda_681e88a3bb9be38d24e78de7a09841a4>::operator()   bsscriptlinkerprocessor.cpp:326
namespace f4m_14279c6f0 {
extern char DAT_1430829b0[];
struct Context_14279c6f0 {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x1430829b0) for the context's two names.
void lambda_681e88a3_op_call(Context_14279c6f0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_1430829b0, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279c6f0

// @f4 0x14279cb10
// <lambda_02c80cdd305b2a89f7f301e3d56ba40b>::operator()   bsscriptlinkerprocessor.cpp:411
namespace f4m_14279cb20 {
const char* BSFixedString_QString(void*);

int lambda_02c80cdd_op_call(void*, void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace f4m_14279cb20

// @f4 0x14279cb50
// <lambda_02c80cdd305b2a89f7f301e3d56ba40b>::<helper_func_cdecl>   bsscriptlinkerprocessor.cpp:411
namespace f4m_14279cb60 {
const char* BSFixedString_QString(void*);

int lambda_02c80cdd(void* object, void* object2)
{
    return _stricmp(BSFixedString_QString(object), BSFixedString_QString(object2));
}
}   // namespace f4m_14279cb60

// @f4 0x14279cbc0
// <lambda_193429bc9a476f2b0613b82566cacb70>::operator()   bsscriptlinkerprocessor.cpp:370
namespace f4m_14279cbd0 {
extern uint8_t DAT_1430829e8[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_ctor(uint64_t, uint64_t);

uint64_t lambda_193429bc_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[1] + 0xc0));
  value2 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_1430829e8),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_ctor((uint64_t)(argument2),(uint64_t)(value3));
  return argument2;
}
}   // namespace f4m_14279cbd0

// @f4 0x14279cc60
// <lambda_ca49331d2cc52b9f965b03489a2f0e95>::operator()   bsscriptlinkerprocessor.cpp:380
namespace f4m_14279cc70 {
extern char DAT_143082a00[];
struct Owner_14279cc70 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279cc70 {
    void* name;            // 00
    Owner_14279cc70* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void lambda_ca49331d_op_call(Context_14279cc70* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082a00, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279cc70

// @f4 0x14279d340
// <lambda_45e5f2e4702e33dfe0df9c61190b85ba>::operator()   bsscriptlinkerprocessor.cpp:436
namespace f4m_14279d350 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Inner_14279d350
{
    char pad00[0xc0];
    char name[8];       // 0xc0 BSFixedString
};

const char* BSFixedString_QString(const void* fixedString) throw();
extern const char DAT_143082a68[];

struct Ctx_14279d350
{
    const void* first;          // 0x00
    Inner_14279d350* second;    // 0x08

    void lambda_45e5f2e4_op_call(BSFixedString* out);
};

void Ctx_14279d350::lambda_45e5f2e4_op_call(BSFixedString* out)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143082a68, BSFixedString_QString(first), BSFixedString_QString(second->name));
    *out = buffer;
}
}   // namespace f4m_14279d350

// @f4 0x14279d3e0
// <lambda_aff48f6caec89405f450186898b26347>::operator()   bsscriptlinkerprocessor.cpp:459
namespace f4m_14279d3f0 {
extern uint8_t DAT_143082ab0[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_aff48f6c_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(*(int64_t *)argument1[2] + 0x20));
  value2 = BSFixedString_QString((uint64_t)(argument1[1] + 0xc0));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082ab0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279d3f0

// @f4 0x14279d4a0
// <lambda_2282147843dd6ff975050bb419e25637>::operator()   bsscriptlinkerprocessor.cpp:472
namespace f4m_14279d4b0 {
extern uint8_t DAT_143082b20[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_22821478_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(*(int64_t *)argument1[2] + 0x20));
  value2 = BSFixedString_QString((uint64_t)(argument1[1] + 0xc0));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082b20),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279d4b0

// @f4 0x14279d560
// <lambda_d95749bda0293c08d3cc0b7b0e246d73>::operator()   bsscriptlinkerprocessor.cpp:497
namespace f4m_14279d570 {
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct ScriptObjectType
{
    uint8_t typeData[0xc0];
    FixedString name;
};

struct UnlinkedPropertyError
{
    const FixedString* property;
    const ScriptObjectType* objectType;
};

const char* BSFixedString_QString(const FixedString* string);
int BSsprintf(char* output, size_t capacity, const char* format, ...);
void BSFixedString_op_shift_left(FixedString* output, const char* text);

void lambda_d95749bd_op_call(const UnlinkedPropertyError* error, FixedString* output)
{
    char message[1024];
    const char* objectName = BSFixedString_QString(&error->objectType->name);
    const char* propertyName = BSFixedString_QString(error->property);
    BSsprintf(message, sizeof(message), "Error: Property \"%s\" missing on unlinked object \"%s\".",
                  propertyName, objectName);
    BSFixedString_op_shift_left(output, message);
}
}   // namespace f4m_14279d570

// @f4 0x14279d7c0
// <lambda_1b434c7e9dc9658fa97fc97f1aa10ffe>::operator()   bsscriptlinkerprocessor.cpp:526
namespace f4m_14279d7d0 {
extern char DAT_143082bb0[];
struct Owner_14279d7d0 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279d7d0 {
    void* name;            // 00
    Owner_14279d7d0* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082bb0) for the context's name and its owner's name.
void lambda_1b434c7e_op_call(Context_14279d7d0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082bb0, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279d7d0

// @f4 0x14279d860
// <lambda_71dece7077f4cb78d95bfd5d70b34a6d>::operator()   bsscriptlinkerprocessor.cpp:560
namespace f4m_14279d870 {
const char* BSFixedString_QString(const BSFixedString* string);
void BSFixedString_op_shift_left(BSFixedString* string, const char* text);
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Script state; its name comes first.
struct ScriptState
{
    BSFixedString name;
};

// Script class; only its name is used here.
struct ScriptClass
{
    uint8_t pad00[0xc0];
    BSFixedString name;  // 0xc0
};

// Attempt to define a state in a class.
struct StateDefinition
{
    ScriptState* state;   // 0x00
    ScriptClass* owner;   // 0x08

    void lambda_71dece70_op_call(BSFixedString& message);
};

// Builds the error reported when the owning class is still unlinked and const.
void StateDefinition::lambda_71dece70_op_call(BSFixedString& message)
{
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer),
        "Error: State \"%s\" cannot be defined in unlinked class \"%s\" because the class is const.",
        BSFixedString_QString(&state->name), BSFixedString_QString(&owner->name));
    BSFixedString_op_shift_left(&message, buffer);
}
}   // namespace f4m_14279d870

// @f4 0x14279d900
// <lambda_216c63ee93f90c18ae2eb9b0ceb0da1e>::operator()   bsscriptlinkerprocessor.cpp:574
namespace f4m_14279d910 {
extern char DAT_143082c68[];
struct Owner_14279d910 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279d910 {
    void* name;            // 00
    Owner_14279d910* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082c68) for the context's name and its owner's name.
void lambda_216c63ee_op_call(Context_14279d910* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082c68, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279d910

// @f4 0x14279d9b0
// <lambda_0ab67797c4ab6f588294c434ebbe7fff>::operator()   bsscriptlinkerprocessor.cpp:602
namespace f4m_14279d9c0 {
extern const unsigned char DAT_143083370[];

struct BSScript_IFunction;
struct BSScript_LinkerProcessorType;
struct BSScript_UnlinkedTypes_Object;
struct BSScript_ErrorLogger;

// src: PDB 1.10.155
struct BSScript_UnlinkedTypes_Function
{
    BSFixedString sReturnType;
};

// src: PDB 1.10.155
struct BSScript_LinkerProcessorType
{
    char pad[0x10];
    BSScript_ErrorLogger* pErrorLogger;
};

// src: PDB 1.10.155
struct LambdaCapture
{
    BSScript_LinkerProcessorType* pLinker;
    BSScript_UnlinkedTypes_Object* pUnlinkedClass;
    const BSFixedString* pStateName;
    const char* pLinkedType;
    bool* pbFuncsValid;
};

// src: PDB 1.10.155
struct SmartPointer_IFunction
{
    BSScript_IFunction* pPtr;
};

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage
{
    const void* pVftable;
    void* pMessages;
};

// src: PDB 1.10.155
struct BSScript_IFunctionType
{
    void** pVftable;
    volatile long refCount;
};

// src: PDB 1.10.155
struct ScrapAllocation
{
    void* pHeap;
};

// src: PDB 1.10.155
struct ErrorContext
{
    BSScript_ICachedErrorMessage error;
    BSFixedString emptyName;
    void* messageArgs[3];
};

extern "C"
{
    bool BSScript_LinkerProcessor_ConvertFunction(BSScript_LinkerProcessorType* pLinker,
                       const BSScript_UnlinkedTypes_Object* pUnlinkedClass,
                       BSScript_UnlinkedTypes_Function* pFunc,
                       BSFixedString* pReturnType,
                       const BSFixedString* pStateName,
                       const void* pHashMap,
                       SmartPointer_IFunction* pOutFunc);

    void BSScript_LinkerProcessor_AddFunction(BSScript_LinkerProcessorType* pLinker,
                       SmartPointer_IFunction* pFunc,
                       const void* pLinkedType);

    void BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage* pMsg);
    void BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage* pMsg);

    void BSFixedString_ctor_2(BSFixedString* pString);
    void BSFixedString_dtor(BSFixedString* pString);

    void BSScript_ErrorLogger_PostCachedError(BSScript_ErrorLogger* pLogger,
                       BSScript_ICachedErrorMessage* pMsg,
                       int severity);

    void UnlinkedTypes_Function_dtor(BSScript_UnlinkedTypes_Function* pFunc);
    void ScrapHeap_Deallocate(void* pHeap, void* pBlock);
}

// <lambda_0ab67797c4ab6f588294c434ebbe7fff>::operator()  // src: PC_PDB_2019 0x14279d9c0
__int64 lambda_0ab67797_op_call(LambdaCapture* pCapture,
                      BSScript_UnlinkedTypes_Function* pUnlinkedFunc,
                      BSScript_UnlinkedTypes_Function* pFunc)
{
    if (pFunc)
    {
        SmartPointer_IFunction func;
        func.pPtr = nullptr;

        if (!BSScript_LinkerProcessor_ConvertFunction(pCapture->pLinker,
                           pCapture->pUnlinkedClass,
                           pFunc,
                           &pUnlinkedFunc->sReturnType,
                           pCapture->pStateName,
                           pCapture->pLinkedType + 0xd8,
                           &func))
        {
            ErrorContext ctx;
            ctx.messageArgs[0] = pUnlinkedFunc;
            ctx.messageArgs[1] = (void*)pCapture->pStateName;
            ctx.messageArgs[2] = (void*)pCapture->pUnlinkedClass;

            BSScript_ErrorLogger* pLogger = pCapture->pLinker->pErrorLogger;
            BSScript_ICachedErrorMessage_ctor(&ctx.error);
            ctx.error.pVftable = DAT_143083370;
            ctx.error.pMessages = ctx.messageArgs;

            BSFixedString_ctor_2(&ctx.emptyName);
            BSScript_ErrorLogger_PostCachedError(pLogger, &ctx.error, 2);
            BSFixedString_dtor(&ctx.emptyName);
            BSScript_ICachedErrorMessage_dtor(&ctx.error);

            *pCapture->pbFuncsValid = false;
        }

        if (*pCapture->pbFuncsValid)
            BSScript_LinkerProcessor_AddFunction(pCapture->pLinker, &func, pCapture->pLinkedType);

        UnlinkedTypes_Function_dtor(pFunc);

        ScrapAllocation* allocation =
            (ScrapAllocation*)((char*)pFunc - sizeof(ScrapAllocation));
        ScrapHeap_Deallocate(allocation->pHeap, allocation);

        BSScript_IFunctionType* pFunction = (BSScript_IFunctionType*)func.pPtr;
        if (pFunction && _InterlockedDecrement(&pFunction->refCount) == 0)
        {
            void(__fastcall* pDestructor)(BSScript_IFunctionType*, int) =
                (void(__fastcall*)(BSScript_IFunctionType*, int))pFunction->pVftable[0];
            pDestructor(pFunction, 1);
        }
    }
    return 1;
}
}   // namespace f4m_14279d9c0

// @f4 0x14279db10
// <lambda_86f5c4639a23a24428b5166ae9993007>::operator()   bsscriptlinkerprocessor.cpp:610
namespace f4m_14279db20 {
extern uint8_t DAT_143082ca0[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_86f5c463_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[2] + 0xc0));
  value2 = BSFixedString_QString((uint64_t)(argument1[1]));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082ca0),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279db20

// @f4 0x14279dbc0
// <lambda_3b52457278db75f91a603b72a0e7728b>::operator()   bsscriptlinkerprocessor.cpp:642
namespace f4m_14279dbd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BSTBTreePolicy_SetAtImpl(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_3b524572_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BSTBTreePolicy_SetAtImpl(apThis->u0, auiArg1, auiArg1);
	return 1;
}
}   // namespace f4m_14279dbd0

// @f4 0x14279df30
// <lambda_3798780af0a1a3ccf54bb4dd78de72f8>::operator()   bsscriptlinkerprocessor.cpp:714
namespace f4m_14279df40 {
extern "C" {
void BSTArray_Add(void* target, void* arg);
void BSFixedString_ctor_2(void* guard);
void BSFixedString_dtor(void* guard);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSScript_ICachedErrorMessage_dtor(void* message);
void BSScript_ErrorLogger_PostCachedError(void* receiver, void* message, uint32_t count);
extern char DAT_1430833a0;
}

struct ScriptCallContext { void* holders; void* receiverHolder; void* capture; };
struct Holder { void* value; };
struct ReceiverHolder { void* padding0; void* padding1; void* receiver; };
struct MessageCapture { void* argument; void* captured; };
struct CachedMessage { void* vtable; MessageCapture* capture; };
struct MessageGuard { void* owner; void* reserved; };

struct CallFrame {
    MessageCapture capture;
    CachedMessage message;
    MessageGuard guard;
};

int lambda_3798780a_op_call(ScriptCallContext* context, void* argument)
{
    Holder* holder = (Holder*)context->holders;
    BSTArray_Add((char*)holder->value + 0x20, argument);

    CallFrame frame;
    frame.capture.argument = argument;
    frame.capture.captured = context->capture;

    ReceiverHolder* receiverHolder = (ReceiverHolder*)context->receiverHolder;
    void* receiver = receiverHolder->receiver;

    BSScript_ICachedErrorMessage_ctor(&frame.message);
    frame.message.vtable = &DAT_1430833a0;
    frame.message.capture = &frame.capture;
    BSFixedString_ctor_2(&frame.guard);

    BSScript_ErrorLogger_PostCachedError(receiver, &frame.message, 1);
    BSFixedString_dtor(&frame.guard);
    BSScript_ICachedErrorMessage_dtor(&frame.message);
    return 1;
}
}   // namespace f4m_14279df40

// @f4 0x14279e000
// <lambda_ce12eb3e8de69dd7ab071311d04efad4>::operator()   bsscriptlinkerprocessor.cpp:665
namespace f4m_14279e010 {
// src: PC_PDB_2019 0x14279e010
// BSScript linker lambda (BSScript/BSScriptLinkerProcessor.cpp): for each property name, a name the type knows is
// moved from the pending set into the resolved list; an unknown one is reported as a warning.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSScript_ICachedErrorMessage_ctor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

// BSTScatterTableBase<...BSFixedString, BSScript::PropertyTypeInfo...>::QContainsKeyImpl
bool BSTScatterTableBase_QContainsKeyImpl(const void* apTable, const BSFixedString& arKey) throw();
// BSTBTreePolicy<BSFixedString, ..., BSTScrapSet<BSFixedString>::Entry, ...>::RemoveImpl
bool BSTBTreePolicy_RemoveImpl(void* apSet, const BSFixedString& arKey) throw();

// src: modding community (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray
{
public:
    unsigned int Add(const T& arItem) throw();
};

class BSTArrayHeapAllocator;

namespace BSScript
{
    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            BSScript_ICachedErrorMessage_ctor(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable)
        extern const void* const DAT_1430833b8[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(DAT_1430833b8), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

// Reasoned: the object type being linked (its property table at +0x110).
struct LinkerTypeInfo
{
    char unk000[0x110];
    char kPropertyTable[0x30];   // 110 (BSTHashMap<BSFixedString, PropertyTypeInfo>)
};

// Reasoned: the owner of the resolved-name list (+0x20).
struct LinkerNameList
{
    char unk00[0x20];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kNames;   // 20
};

// Reasoned: the linker's error-log holder (+0x10).
struct LinkerLog
{
    char unk00[0x10];
    BSScript::ErrorLogger* pErrorLogger;   // 10
};

// Reasoned: the inner lambda that formats the warning (name and two outer values, all by reference).
struct UnknownPropertyMessage
{
    const BSFixedString& rName;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

// Reasoned: the lambda's captures (all by reference).
struct LinkPropertyCaptures
{
    LinkerTypeInfo& rTypeInfo;
    LinkerNameList*& rpResolved;
    void* rPending;
    LinkerLog*& rpLog;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x14279e010 (<lambda>::operator())
BSContainer::ForEachResult lambda_ce12eb3e_op_call(const LinkPropertyCaptures* apCaptures, const BSFixedString& arName)
{
    if (BSTScatterTableBase_QContainsKeyImpl(apCaptures->rTypeInfo.kPropertyTable, arName)) {
        apCaptures->rpResolved->kNames.Add(arName);
        BSTBTreePolicy_RemoveImpl(apCaptures->rPending, arName);
    } else {
        UnknownPropertyMessage kMessage = { arName, apCaptures->rObjectName, apCaptures->rScriptName };
        apCaptures->rpLog->pErrorLogger->PostError(kMessage, BSScript::ErrorLogger::kWarning);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14279e010

// @f4 0x14279e100
// <lambda_4d412be8a66137c852932ad039c81099>::operator()   bsscriptlinkerprocessor.cpp:691
namespace f4m_14279e110 {
extern uint8_t DAT_143082cf8[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_4d412be8_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[1] + 0xc0));
  value2 = BSFixedString_QString((uint64_t)(*(int64_t *)*argument1 + 8));
  BSsprintf((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_143082cf8),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value3));
  return;
}
}   // namespace f4m_14279e110

// @f4 0x14279e1a0
// <lambda_f5d7b5b7b64384a8f89a3ceaff2862d3>::operator()   bsscriptlinkerprocessor.cpp:718
namespace f4m_14279e1b0 {
extern char DAT_143082d30[];
struct Owner_14279e1b0 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279e1b0 {
    void* name;            // 00
    Owner_14279e1b0* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082d30) for the context's name and its owner's name.
void lambda_f5d7b5b7_op_call(Context_14279e1b0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082d30, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279e1b0

// @f4 0x14279e240
// <lambda_af63e1f76755fad3d19db80fe8ff61a5>::operator()   bsscriptlinkerprocessor.cpp:674
namespace f4m_14279e250 {
extern uint8_t DAT_143082d80[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_op_shift_left(uint64_t, uint64_t);

void lambda_af63e1f7_op_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = BSFixedString_QString((uint64_t)(argument1[2] + 0xc0));
  value2 = BSFixedString_QString((uint64_t)(*(int64_t *)argument1[1] + 8));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082d80),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_op_shift_left((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279e250

// @f4 0x14279ebd0
// <lambda_1ce07dc835c3d8282c9d1dae0f777154>::operator()   bsscriptlinkerprocessor.cpp:932
namespace f4m_14279ebe0 {
struct Error_142796a40;
struct RefSlot;
struct String_142796a40;

struct Object_14279ebe0 {
    void* data;
};

struct Slot_14279ebe0;

struct HashTable_14279ebe0 {
    uint64_t unk00;                    
    uint32_t unk08;                    
    uint32_t size;                     
    uint64_t unk10;                    
    Slot_14279ebe0* end;               
    uint64_t unk20;                    
    Slot_14279ebe0* slots;             
};

struct Slot_14279ebe0 {
    uint64_t key;                      
    Object_14279ebe0 name;      
    uint32_t data;                     
    uint8_t flag;                      
    uint8_t unk15[3];                  
    Slot_14279ebe0* next;              
};

struct Value_14279ebe0 {
    Object_14279ebe0 name;      
    uint32_t data;                     
    uint8_t flag;                      
};

struct Key_14279ebe0 {
    uint64_t key;                      
};

struct LoggerHolder_14279ebe0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    void* logger;                      
};

struct LoggerOwner_14279ebe0 {
    LoggerHolder_14279ebe0* holder;    
};

struct Context_14279ebe0 {
    HashTable_14279ebe0** tableHolder; 
    void* target;                      
    void* set;                         
    LoggerOwner_14279ebe0* loggerOwner;
    void* errorText;                   
};

struct ErrorMessage_14279ebe0 {
    void* vtable;                      
    void** args;                       
    Object_14279ebe0 text;      
};

extern void* DAT_1430833d0;
void BSFixedString_dtor(RefSlot*);
extern "C" void BSFixedString_ctor_2(String_142796a40*);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_op_assign(Object_14279ebe0* dest, const Object_14279ebe0* src);
void lambda_084677c3_op_call(void* target, Key_14279ebe0* key, const Value_14279ebe0* value);
bool BSTBTreePolicy_SetAtImpl(void* set, const Key_14279ebe0* key, const Key_14279ebe0* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(Error_142796a40*);
extern "C" void BSScript_ErrorLogger_PostCachedError(void*,Error_142796a40*,int);
extern "C" void BSScript_ICachedErrorMessage_dtor(Error_142796a40*);

static inline bool Find_14279ebe0(HashTable_14279ebe0* table, Key_14279ebe0* key, uint32_t hash, Slot_14279ebe0** result)
{
    Slot_14279ebe0* found = 0;
    if (table->slots) {
        Slot_14279ebe0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key->key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }
    bool any = found != 0;
    if (any)
        *result = found;
    return any;
}

int lambda_1ce07dc8_op_call(Context_14279ebe0* context, Key_14279ebe0* key)
{
    Value_14279ebe0 value;
    BSFixedString_ctor_2((String_142796a40*)&value.name);

    HashTable_14279ebe0** holder = context->tableHolder;
    Slot_14279ebe0* found;
    value.data = 0;
    value.flag = 0;
    HashTable_14279ebe0* table = holder[0];

    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key->key, 0);

    if (Find_14279ebe0(table, key, hash, &found)) {
        BSFixedString_op_assign(&value.name, &found->name);
        value.data = found->data;
        value.flag = found->flag;
        lambda_084677c3_op_call(context->target, key, &value);
        BSTBTreePolicy_SetAtImpl(context->set, key, key);
    } else {
        void* args[2];
        args[0] = key;
        args[1] = context->errorText;

        LoggerHolder_14279ebe0* loggerHolder = context->loggerOwner->holder;
        void* logger = loggerHolder->logger;

        ErrorMessage_14279ebe0 message;
        BSScript_ICachedErrorMessage_ctor((Error_142796a40*)&message);
        message.vtable = &DAT_1430833d0;
        message.args = args;
        BSFixedString_ctor_2((String_142796a40*)&message.text);
        BSScript_ErrorLogger_PostCachedError(logger, (Error_142796a40*)&message, 1);
        BSFixedString_dtor((RefSlot*)&message.text);
        BSScript_ICachedErrorMessage_dtor((Error_142796a40*)&message);
    }

    BSFixedString_dtor((RefSlot*)&value.name);
    return 1;
}
}   // namespace f4m_14279ebe0

// @f4 0x14279ed60
// <lambda_0683644a3d73d87a1036e302abeb14fe>::operator()   bsscriptlinkerprocessor.cpp:957
namespace f4m_14279ed70 {
struct LookupTable;

struct ContainerNode {
    void* unused0;
    void* unused8;
    LookupTable* lookupTable;
};

struct Owner {
    ContainerNode* node;
    void* handler;
};

bool BSTBTreePolicy_Search(LookupTable* table, const void* key, void* outValue);
void lambda_084677c3_op_call(void* handler, const void* key, void* data);

int lambda_0683644a_op_call(Owner* owner, const void* key, void* data)
{
    if (owner->node->lookupTable) {
        void* foundValue;
        if (BSTBTreePolicy_Search(owner->node->lookupTable, key, &foundValue))
            return 1;
    }
    lambda_084677c3_op_call(owner->handler, key, data);
    return 1;
}
}   // namespace f4m_14279ed70

// @f4 0x14279ede0
// <lambda_42508bb0ea655875a10b84da51e7510d>::operator()   bsscriptlinkerprocessor.cpp:915
namespace f4m_14279edf0 {
struct FixedString
{
    const char* text;
};

struct StructMemberName
{
    const char* memberName;
    const char* structName;
};

const char* BSFixedString_QString(const char* name);
int BSsprintf(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_ctor(FixedString* result, const char* text);

FixedString* lambda_42508bb0_op_call(const StructMemberName* name, FixedString* result)
{
    char description[1024];
    const char* owner = BSFixedString_QString(name->structName);
    const char* member = BSFixedString_QString(name->memberName);
    BSsprintf(description, sizeof(description), "\"%s\" on struct \"%s\"", member, owner);
    BSFixedString_ctor(result, description);
    return result;
}
}   // namespace f4m_14279edf0

// @f4 0x14279ee80
// <lambda_a2400baec1235fdf245727167c1e5776>::operator()   bsscriptlinkerprocessor.cpp:942
namespace f4m_14279ee90 {
extern char DAT_143082de0[];
struct Context_14279ee90 {
    void* name;   // 00
    void* other;  // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082de0) for the context's two names.
void lambda_a2400bae_op_call(Context_14279ee90* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082de0, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279ee90

// @f4 0x14279ef10
// <lambda_cd1bdde020ea07c36fdc2ff171544eb5>::operator()   bsscriptlinkerprocessor.cpp:985
namespace f4m_14279ef20 {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char DAT_143082e20[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(BSFixedString* s);

struct CallImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void lambda_cd1bdde0_op_call(BSFixedString* out);
};

void Formatter::lambda_cd1bdde0_op_call(BSFixedString* out)
{
    char buffer[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(buffer, 0x400, DAT_143082e20, BSFixedString_QString(name));
    name->~BSFixedString();
    *out = buffer;
}
}   // namespace f4m_14279ef20

// @f4 0x14279efa0
// <lambda_a7eab2658a19a22342af0331061b8163>::operator()   bsscriptlinkerprocessor.cpp:1034
namespace f4m_14279efb0 {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char DAT_143082e50[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(BSFixedString* s);

struct CallImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void lambda_a7eab265_op_call(BSFixedString* out);
};

void Formatter::lambda_a7eab265_op_call(BSFixedString* out)
{
    char buffer[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(buffer, 0x400, DAT_143082e50, BSFixedString_QString(name));
    name->~BSFixedString();
    *out = buffer;
}
}   // namespace f4m_14279efb0

// @f4 0x14279f030
// <lambda_4c8747d988f348c15af1c28c3695be48>::operator()   bsscriptlinkerprocessor.cpp:1049
namespace f4m_14279f040 {
struct String_142796a40;

struct Object_14279f040
{
    void* data;                              
};

struct Callable_14279f040
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(Object_14279f040& result);
};

struct Impl_14279f040
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    Callable_14279f040* callable;            
};

struct Holder_14279f040
{
    Impl_14279f040* impl;                    
};

extern char DAT_143082e90;
extern void (*DAT_142c178d0)();

const char* BSFixedString_QString(const Object_14279f040* str);
extern "C" void BSFixedString_dtor(String_142796a40* str);
void BSFixedString_op_shift_left(Object_14279f040* str, const char* text);
void BSsprintf(char* buffer, uint64_t size, const char* format, ...);

void lambda_4c8747d9_op_call(Holder_14279f040* holder, Object_14279f040& out)
{
    Impl_14279f040* impl = holder->impl;
    Callable_14279f040* callable = impl->callable;
    if (!callable)
    {
        DAT_142c178d0();
        __debugbreak();
        __assume(0);
    }

    Object_14279f040 temp;
    char buffer[0x400];
    callable->unk10(temp);
    BSsprintf(buffer, 0x400, &DAT_143082e90, BSFixedString_QString(&temp));
    BSFixedString_dtor((String_142796a40*)&temp);
    BSFixedString_op_shift_left(&out, buffer);
}
}   // namespace f4m_14279f040

// @f4 0x14279f810
// <lambda_e0106635372c160d3c8ac07fe697b203>::operator()   bsscriptlinkerprocessor.cpp:1121
namespace f4m_14279f820 {
extern char DAT_143082ee0[];
struct Owner_14279f820 {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context_14279f820 {
    void* name;            // 00
    Owner_14279f820* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082ee0) for the context's name and its owner's name.
void lambda_e0106635_op_call(Context_14279f820* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082ee0, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279f820

// @f4 0x14279f8b0
// <lambda_d33580e7b03fb1257999455455c3c503>::operator()   bsscriptlinkerprocessor.cpp:1150
namespace f4m_14279f8c0 {
extern char DAT_143082f40[];
struct Owner_14279f8c0 {
    char pad00[0x10];
    char name[8];  // 10
};
struct Context_14279f8c0 {
    void* name;            // 00
    Owner_14279f8c0* owner;       // 08
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143082f40) for the context's name and its owner's name.
void lambda_d33580e7_op_call(Context_14279f8c0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143082f40, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279f8c0

// @f4 0x14279f950
// <lambda_16150e0f0bc3630bb48841f86bf208f5>::operator()   bsscriptlinkerprocessor.cpp:1180
namespace f4m_14279f960 {
struct ErrorHandler_14279f960
{
    void* unk00;
    void* unk08;
    void* dispatcher;
};

struct Context_14279f960
{
    ErrorHandler_14279f960* handler;
    void** source;
    uint64_t unk10;
    uint8_t* status;
};

struct FixedString_14279f960
{
    void* data;
};

struct Lambda_14279f960
{
    void** flagAddress;
    uint64_t unk08;
    void** source;
};

struct ErrorMessage_14279f960
{
    const void* vtbl;
    Lambda_14279f960* capture;
    FixedString_14279f960 text;
    Lambda_14279f960 lambda;
};

extern "C" const void* const DAT_143083460[1];

extern "C" bool BSScript_LinkerProcessor_InheritedFunctionMatch(ErrorHandler_14279f960* handler, void* flag, void* sourceData, uint32_t flags);
extern "C" void BSScript_ICachedErrorMessage_ctor(ErrorMessage_14279f960* message);
extern "C" void BSFixedString_ctor_2(FixedString_14279f960* text);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* dispatcher, ErrorMessage_14279f960* message, uint32_t severity);
extern "C" void BSFixedString_dtor(FixedString_14279f960* text);
extern "C" void BSScript_ICachedErrorMessage_dtor(ErrorMessage_14279f960* message);

int lambda_16150e0f_op_call(Context_14279f960* ctx, void* flag)
{
    if (flag == 0)
        return 1;

    void* sourceData = *ctx->source;
    if (BSScript_LinkerProcessor_InheritedFunctionMatch(ctx->handler, flag, sourceData, 0))
        return 1;

    ErrorMessage_14279f960 message;
    message.lambda.flagAddress = &flag;
    message.lambda.unk08 = ctx->unk10;
    message.lambda.source = ctx->source;

    void* dispatcher = ctx->handler->dispatcher;

    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtbl = DAT_143083460;
    message.capture = &message.lambda;
    BSFixedString_ctor_2(&message.text);
    BSScript_ErrorLogger_PostCachedError(dispatcher, &message, 2);
    BSFixedString_dtor(&message.text);
    BSScript_ICachedErrorMessage_dtor(&message);
    *ctx->status = 0;
    return 1;
}
}   // namespace f4m_14279f960

// @f4 0x14279fa40
// <lambda_75b591447b162a3fe7151ea50e1b3f23>::operator()   bsscriptlinkerprocessor.cpp:1187
namespace f4m_14279fa50 {
// An interned string: the pointer names a shared, reference-counted string block.
// src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);

    void* data;  // 0x00
};

// A script object descriptor; the declared type name sits at offset 0x10.
// src: reasoned name (Papyrus type descriptor used in signature checks)
struct ScriptObjectInfo
{
    uint8_t padding[0x10];
    BSFixedString typeName;  // 0x10
};

// A wrapper that holds a pointer to a script object descriptor.
// src: reasoned name
struct ScriptObjectRef
{
    ScriptObjectInfo* object;  // 0x00
};

// A script function descriptor; its declared name is fetched virtually.
// src: reasoned name
class ScriptFunction
{
public:
    virtual void reservedSlot();
    virtual const BSFixedString* getName();
};

// The context captured when the loader detects an overridden function with a
// mismatched signature: the override, the defining object and the parent object.
// src: reasoned name
struct SignatureMismatchContext
{
    ScriptFunction** overrideFunction;  // 0x00
    ScriptObjectInfo* thisObject;       // 0x08
    ScriptObjectRef* parentObject;      // 0x10
};

// Returns the C string held by an interned string block.  src: modding community
extern "C" const char* BSFixedString_QString(const BSFixedString* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Formats the loader's "overridden function has a different signature" diagnostic
// into outMessage.  src: STRING "Error: Overridden function"
void BSScript_LogOverriddenSignatureMismatch(SignatureMismatchContext* self, BSFixedString& outMessage)
{
    char buffer[0x400];
    const char* parent = BSFixedString_QString(&self->parentObject->object->typeName);
    const char* object = BSFixedString_QString(&self->thisObject->typeName);
    FormatTextBuffer(buffer, sizeof(buffer),
        "Error: Overridden function \"%s\" in object \"%s\" does not have the same signature as in parent object \"%s\".",
        BSFixedString_QString((*self->overrideFunction)->getName()),
        object, parent);
    outMessage = buffer;
}
}   // namespace f4m_14279fa50

// @f4 0x14279fb10
// <lambda_38be38868f15f676545081975fdbd7eb>::operator()   bsscriptlinkerprocessor.cpp:1211
namespace f4m_14279fb20 {
struct IFunction_14279fb20;
struct ObjectTypeInfo_14279fb20;
struct ErrorLogger_14279fb20;

struct LinkerProcessor_14279fb20
{
    uint8_t pad00[0x10];
    ErrorLogger_14279fb20* errorLogger;
};

struct FormatLambda_14279fb20
{
    const IFunction_14279fb20** function;
    ObjectTypeInfo_14279fb20* objectType;
};

struct BSFixedString_14279fb20
{
    const char* data;
};

struct CachedError_14279fb20
{
    const void* const* vptr;
    FormatLambda_14279fb20* lambda;
    BSFixedString_14279fb20 string;
};

struct Capture_14279fb20
{
    LinkerProcessor_14279fb20* processor;
    ObjectTypeInfo_14279fb20* objectType;
    bool* result;
};

extern const void* const DAT_143083478[];

bool BSScript_LinkerProcessor_InheritedFunctionMatch(LinkerProcessor_14279fb20* processor, const IFunction_14279fb20* function, const ObjectTypeInfo_14279fb20* objectType, bool flag);
void BSScript_ICachedErrorMessage_ctor(CachedError_14279fb20* error);
void BSScript_ErrorLogger_PostCachedError(ErrorLogger_14279fb20* logger, const CachedError_14279fb20* error, uint32_t severity);
void BSScript_ICachedErrorMessage_dtor(CachedError_14279fb20* error);
void BSFixedString_ctor_2(BSFixedString_14279fb20* string);
void BSFixedString_dtor(BSFixedString_14279fb20* string);

// src: PC_PDB_2019 0x14279fb20
int lambda_38be3886_op_call(Capture_14279fb20* self, const IFunction_14279fb20* apFunction)
{
    if (apFunction != 0 && !BSScript_LinkerProcessor_InheritedFunctionMatch(self->processor, apFunction, self->objectType, true))
    {
        FormatLambda_14279fb20 lambda;
        lambda.function = &apFunction;
        lambda.objectType = self->objectType;
        ErrorLogger_14279fb20* logger = self->processor->errorLogger;
        CachedError_14279fb20 error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vptr = DAT_143083478;
        error.lambda = &lambda;
        BSFixedString_ctor_2(&error.string);
        BSScript_ErrorLogger_PostCachedError(logger, &error, 2);
        BSFixedString_dtor(&error.string);
        BSScript_ICachedErrorMessage_dtor(&error);
        *self->result = false;
    }
    return 1;
}
}   // namespace f4m_14279fb20

// @f4 0x14279fbf0
// <lambda_dbe18e55a6256ed6c7cd3a93774ec955>::operator()   bsscriptlinkerprocessor.cpp:1218
namespace f4m_14279fc00 {
struct BSFixedString_14279fc00 {
    void* data;
};

struct Inner_14279fc00 {
    virtual void Unk00();
    virtual void* GetA();
    virtual void Unk02();
    virtual void* GetB();
};

struct Outer_14279fc00 {
    Inner_14279fc00** unk00;
    void* unk08;
};

void* BSFixedString_QString(void* object);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
BSFixedString_14279fc00& BSFixedString_op_shift_left(BSFixedString_14279fc00* self, const char* text);

extern const char DAT_143083010;

void lambda_dbe18e55_op_call(Outer_14279fc00* outer, BSFixedString_14279fc00* result)
{
    void* a = BSFixedString_QString((char*)outer->unk08 + 0x10);

    Inner_14279fc00* inner = *outer->unk00;
    void* b = BSFixedString_QString(inner->GetB());

    Inner_14279fc00* inner2 = *outer->unk00;
    void* c = BSFixedString_QString(inner2->GetA());

    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, &DAT_143083010, c, b, a);
    BSFixedString_op_shift_left(result, buffer);
}
}   // namespace f4m_14279fc00

// @f4 0x14279fcc0
// <lambda_edce4f9930ddee0aee4120368aa010f0>::operator()   bsscriptlinkerprocessor.cpp:1305
namespace f4m_14279fcd0 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* name);
extern const char DAT_143083080[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Object_14279fcd0
{
    void* first;    // 0x00
    void* second;   // 0x08
    void* third;    // 0x10

    void lambda_edce4f99_op_call(BSFixedString* out);
};

void Object_14279fcd0::lambda_edce4f99_op_call(BSFixedString* out)
{
    char buffer[0x400];
    const char* c = BSFixedString_QString(third);
    const char* b = BSFixedString_QString(second);
    const char* a = BSFixedString_QString(first);
    FormatTextBuffer(buffer, sizeof(buffer), DAT_143083080, a, b, c);
    *out = buffer;
}
}   // namespace f4m_14279fcd0

// @f4 0x14279fd70
// <lambda_ca150dd403904a82a6dbf37155ce2367>::operator()   bsscriptlinkerprocessor.cpp:1324
namespace f4m_14279fd80 {
extern char DAT_1430830c0[];
struct Context_14279fd80 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x1430830c0) for the context's three names.
void lambda_ca150dd4_op_call(Context_14279fd80* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_1430830c0, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279fd80

// @f4 0x14279fe20
// <lambda_1ab215191a5b2d792f6892cc57f2e7a6>::operator()   bsscriptlinkerprocessor.cpp:1337
namespace f4m_14279fe30 {
extern char DAT_143083130[];
struct Context_14279fe30 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x143083130) for the context's three names.
void lambda_1ab21519_op_call(Context_14279fe30* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_143083130, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279fe30

// @f4 0x14279fed0
// <lambda_e8d4e30e0e52d536051cc32bac3eeaca>::operator()   bsscriptlinkerprocessor.cpp:1353
namespace f4m_14279fee0 {
extern char DAT_1430831a0[];
struct Context_14279fee0 {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
void* BSFixedString_QString(void* name);
void BSsprintf(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Builds the message (format at 0x1430831a0) for the context's three names.
void lambda_e8d4e30e_op_call(Context_14279fee0* context, void* message)
{
    char text[0x400];
    BSsprintf(text, 0x400, DAT_1430831a0, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_op_shift_left(message, text);
}
}   // namespace f4m_14279fee0

// @f4 0x1427a0490
// ArrayPartitionRecursive<BSFixedString,<lambda_02c80cdd305b2a89f7f301e3d56ba40b>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1427a04a0 {
// A string from the global string pool: one pointer to its pool entry.
class BSFixedString {
public:
    const char* QString() const;

    void* pData;
};

// The engine's dynamic array: the allocator's block at +0, the element count at +0x10.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

// Exchanges two 8-byte elements bit for bit, without copying them as objects.
template <class T>
inline void ArraySwap(T& arA, T& arB) {
    static_assert(sizeof(T) == sizeof(uint64_t), "ArraySwap exchanges 8-byte elements");
    uint64_t* pA = reinterpret_cast<uint64_t*>(&arA);
    uint64_t* pB = reinterpret_cast<uint64_t*>(&arB);
    uint64_t temp = *pA;
    *pA = *pB;
    *pB = temp;
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex,
                                     unsigned int aiHighIndex);

// BSScriptObjectTypeInfo sorts names case-insensitively.
static auto CompareNames = [](const BSFixedString& arA, const BSFixedString& arB) {
    return _stricmp(arA.QString(), arB.QString());
};

// src: PC_PDB_2019 0x1427a04a0
template <>
unsigned int ArrayPartitionRecursive<BSFixedString, decltype(CompareNames), BSScrapArrayAllocator>(
    BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const decltype(CompareNames)& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex) {
    const BSFixedString& pivot = arArray[aiLowIndex];
    unsigned int low = aiLowIndex;
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && arFunctor(arArray[high], pivot) > 0) {
            --high;
        }
        while (low < high && arFunctor(arArray[low], pivot) <= 0) {
            ++low;
        }
        if (low < high) {
            ArraySwap(arArray[low], arArray[high]);
        }
    }
    ArraySwap(arArray[aiLowIndex], arArray[high]);
    return high;
}
}   // namespace f4m_1427a04a0

// @f4 0x1427a0590
// ArrayQuickSortRecursive<BSFixedString,<lambda_02c80cdd305b2a89f7f301e3d56ba40b>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1427a05a0 {
struct CaseInsensitiveStringArray {
    const void* unknown00;
    const void* strings;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t size;
};

uint32_t ArrayPartitionRecursive_f(CaseInsensitiveStringArray* strings, void* sortContext,
                      uint32_t first, uint32_t last);

// src: reasoned name from the partition and its case-insensitive string comparison.
void QuickSortCaseInsensitiveStrings(CaseInsensitiveStringArray* strings, void* sortContext,
                                     uint32_t first, uint32_t last)
{
    while (first < last) {
        uint32_t pivot = ArrayPartitionRecursive_f(strings, sortContext, first, last);
        if (pivot != 0) {
            QuickSortCaseInsensitiveStrings(strings, sortContext, first, pivot - 1);
        }
        if (pivot >= strings->size - 1) {
            break;
        }
        first = pivot + 1;
    }
}
}   // namespace f4m_1427a05a0

// @f4 0x1427a06e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned char,BSTDefaultScrapScatterTable<BSFixedString,unsigned char> > >::CopyTo<BSTHashMapTraits<BSFixedString,unsigned char,BSTDefaultScrapScatterTabl   bsthashmap.inl:35
namespace f4m_1427a06f0 {
// Private stand-ins for the engine types the shared headers do not carry yet.
// The owning object holds a name table at offset 0x08.

class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// One 24-byte entry of the table.
struct NameEntry {
    BSFixedString name;   // 0x00
    uint32_t      unk08;  // 0x08
    uint32_t      unk0c;  // 0x0c
    void*         ptr10;  // 0x10
};

struct NameTable {
    uint32_t   unk08;    // 0x08
    uint32_t   count;    // 0x0c
    uint32_t   unk10;    // 0x10
    uint32_t   unk14;    // 0x14
    void*      unk18;    // 0x18
    void*      heap;     // 0x20
    NameEntry* entries;  // 0x28
};

struct NameOwner {
    uint64_t  unk00;  // 0x00
    NameTable table;  // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_2(NameEntry* entry, void* value);
void ScrapHeap_Deallocate(void* heap, void* memory);
void BSTScatterTableBase_ForEachImpl(NameTable* table, NameOwner** owner);

// src: BSTHashMapBase_CopyTo
void BSTHashMapBase_CopyTo(NameOwner* self, NameOwner* other)
{
    if (self == other)
        return;

    NameEntry* entry = other->table.entries;
    if (entry != 0) {
        uint32_t count = other->table.count;
        while (count > 0) {
            --count;
            if (entry->ptr10 != 0) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->unk08);
                entry->ptr10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        ScrapHeap_Deallocate(other->table.heap, other->table.entries);
        other->table.count = 0;
        other->table.entries = 0;
    } else {
        other->table.count = 0;
    }

    other->table.unk10 = 0;
    other->table.unk14 = 0;
    NameOwner* source = other;
    BSTScatterTableBase_ForEachImpl(&self->table, &source);
}
}   // namespace f4m_1427a06f0

// @f4 0x1427a0790
// BSCore::CreateThreadScrapFunction<BSFixedString __cdecl(void),<lambda_193429bc9a476f2b0613b82566cacb70> >   bstscrapfunction.h:51
namespace f4m_1427a07a0 {
// Installs the stored callback of a script functor.  src: RTTI (the target's
// vtable is std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>,
// BSTThreadScrapSTLAllocator<void>, BSFixedString, ...>).

extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_1430834f8[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, unsigned int bytes, unsigned int align);
}

// The per-thread scrap allocator for the stored callable.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// The two words captured by the lambda.
struct CapturedState {
    void* first;
    void* second;
};

// One allocated _Func_impl: vptr, the captured lambda and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(DAT_1430834f8), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

// The owning functor; the installed callback lives at offset 0x18.
struct ScriptFunctor {
    void* eventSource;
    void* argumentList;
    void* resultSlot;
    StoredCallback* callback;
};

// src: RTTI (lambda_193429bc9a476f2b0613b82566cacb70)
ScriptFunctor* BindScriptCallback(ScriptFunctor* self, const CapturedState* captured)
{
    __declspec(align(16)) CapturedState value = *captured;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980),
                                 (unsigned int)sizeof(StoredCallback),
                                 (unsigned int)__alignof(StoredCallback));
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace f4m_1427a07a0

// @f4 0x1427a0900
// BSTArray<BSFixedString,BSScrapArrayAllocator>::ForEach<<lambda_1ce07dc835c3d8282c9d1dae0f777154> >   bstarray.h:712
namespace f4m_1427a0910 {
struct VisitedItema0910;

// The visitor call for one element; it returns 1 to go on.
int lambda_1ce07dc8_op_call(void* a_visitor, VisitedItema0910** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0910
{
	void*               unk00;       // 00
	VisitedItema0910**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0910** begin() { return empty() ? 0 : m_data; }
	VisitedItema0910** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0910::BSTArray_ForEach(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0910*& item : *this) {
		result = lambda_1ce07dc8_op_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0910

// @f4 0x1427a0b60
// BSTArray<BSFixedString,BSScrapArrayAllocator>::ForEach<<lambda_ce12eb3e8de69dd7ab071311d04efad4> >   bstarray.h:712
namespace f4m_1427a0bf0 {
struct VisitedItema0bf0;

// The visitor call for one element; it returns 1 to go on.
int lambda_ce12eb3e_op_call(void* a_visitor, VisitedItema0bf0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArraya0bf0
{
	void*               unk00;       // 00
	VisitedItema0bf0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItema0bf0** begin() { return empty() ? 0 : m_data; }
	VisitedItema0bf0** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach_2(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArraya0bf0::BSTArray_ForEach_2(void* a_visitor)
{
	int result = 1;
	for (VisitedItema0bf0*& item : *this) {
		result = lambda_ce12eb3e_op_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_1427a0bf0

// @f4 0x1427a0cf0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1505
namespace f4m_1427a0d00 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash(state);
        } while (!BSTScatterTableKernel_SetAt(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_1427a0d00

// @f4 0x1427a0e10
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1505
namespace f4m_1427a0e20 {
// BSFixedString: an interned string, one pointer wide.  src: PDB 1.10.155
struct BSFixedString {
    const void* pData;
};

// An entry in the scatter table.  src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    uint8_t Value[0x10];
    void* pNext;
};

// The scatter table header.  src: PDB 1.10.155
struct ScatterTable {
    uint8_t pad0[4];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    ScatterEntry* pTable;
};

// A node of the B-tree used by the already-handled set.  src: PDB 1.10.155
struct HandledNode {
    BSFixedString Entries[1];
    uint8_t pad0[0x28];
    HandledNode* pNodes[1];
    uint8_t pad1[0x30];
    uint32_t uiUsedEntries;
};

// The already-handled set wrapper.  src: PDB 1.10.155
struct HandledSet {
    uint8_t pad0[0x10];
    HandledNode* pRoot;
};

// The functor passed to ForEach.  src: PDB 1.10.155
struct ForEachFunctor {
    HandledSet* alreadyHandledVars;
    void* addVarFunctor;
};

extern "C" const char* BSFixedString_QString(const BSFixedString* str);  // BSFixedString::QString
extern "C" void lambda_084677c3_op_call(void* addVar, const BSFixedString* key, const void* value);

// BSTScatterTableBase::ForEachImpl  src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_2(ScatterTable* table, ForEachFunctor* functor)
{
    ForEachFunctor* aFunctor = functor;
    ScatterEntry* pTable = table->pTable;
    ScatterEntry* end;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        HandledNode* pRoot = aFunctor->alreadyHandledVars->pRoot;
        if (pRoot == nullptr)
            goto call_add;

        while (true)
        {
            uint32_t used = pRoot->uiUsedEntries;
            uint32_t low = 0;
            uint32_t high = used;
            if (used != 0)
            {
                do
                {
                    uint32_t mid = (low + high) >> 1;
                    const char* keyStr = BSFixedString_QString(&current->Key);
                    const char* elemStr = BSFixedString_QString(&pRoot->Entries[mid]);
                    if (keyStr <= elemStr)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);
                if (high < used && pRoot->Entries[high].pData == current->Key.pData)
                    goto advance;
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                goto call_add;
        }

    call_add:
        lambda_084677c3_op_call(aFunctor->addVarFunctor, &current->Key, &current->Value);
    advance:
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_1427a0e20

// @f4 0x1427a0f60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScat   bstscattertable.h:1505
namespace f4m_1427a0f70 {
// BSTScatterTableBase_ForEachImpl_3
// Iterates occupied entries in a scatter table and inserts each BSFixedString key into a BSTScrapSet B-tree.
// src: PC_PDB_2019 0x1427a0f70


extern "C" {
    void* BSTObjectArenaScrapAlloc_Allocate(const void* alloc, uint32_t size);
    void BSFixedString_ctor_2(BSFixedString* self);
    void BSFixedString_ctor_3(BSFixedString* self, const BSFixedString* other);
    void BSFixedString_dtor(BSFixedString* self);
    bool BSTBTreePolicy_InsertEntry(
        void* tree,
        void* node,
        uint32_t* split,
        void* accum,
        const BSFixedString* key,
        const BSFixedString* val,
        void* detect,
        bool replace);
}

struct ScatterEntry {
    BSFixedString key;
    uint8_t value[0x40];
    ScatterEntry* next;
};

struct BTreeNode {
    BSFixedString entries[6];
    BTreeNode* children[7];
    uint32_t count;
    uint8_t pad6C[0x14];
};

struct EntryAccum {
    BSFixedString entry;
    BTreeNode* rightChild;
};

struct NoOpFunctor {
    uint8_t dummy;
};

struct PreviousValueInvokedDetect {
    NoOpFunctor* functor;
    uint32_t added;
};

struct BTree {
    uint64_t allocBase;
    uint32_t size;
    uint32_t capacity;
    BTreeNode* root;
    BTreeNode* freeList;

    BTreeNode* AllocNode()
    {
        BTreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = static_cast<BTreeNode*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x80));
            capacity += 6;
        }
        return node;
    }

    void Insert(const BSFixedString& key, const BSFixedString& val)
    {
        if (!root) {
            BTreeNode* node = AllocNode();
            node->count = 0;
            root = node;
            node->children[0] = NULL;
        }
        EntryAccum accum;
        BSFixedString_ctor_2(&accum.entry);
        BTreeNode* oldRoot = root;
        NoOpFunctor noOp;
        PreviousValueInvokedDetect detect;
        detect.functor = &noOp;
        accum.rightChild = NULL;
        uint32_t split = 0;
        detect.added = 1;
        BSTBTreePolicy_InsertEntry(this, oldRoot, &split, &accum, &key, &val, &detect, false);
        if (split) {
            BTreeNode* newRoot = AllocNode();
            newRoot->children[0] = NULL;
            newRoot->count = 1;
            newRoot->children[0] = oldRoot;
            BSFixedString_ctor_3(&newRoot->entries[0], &accum.entry);
            newRoot->children[1] = accum.rightChild;
            root = newRoot;
        }
        size += detect.added;
        BSFixedString_dtor(&accum.entry);
    }
};

struct InsertFunctor {
    BTree* tree;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    ScatterEntry* entries;

    void ForEachImpl_1427a0f70(InsertFunctor* functor);
};

void ScatterTable::ForEachImpl_1427a0f70(InsertFunctor* functor)
{
    ScatterEntry* cur = NULL;
    ScatterEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    ScatterEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        functor->tree->Insert(cur->key, cur->key);
        ++cur;
        bool go2 = true;
        while (go2) {
            if (cur >= end || cur->next) {
                go2 = false;
            } else {
                ++cur;
            }
        }
    }
}
}   // namespace f4m_1427a0f70

// @f4 0x1427a1120
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function *> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1505
namespace f4m_1427a1130 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash map kept on a scrap heap.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
class BSTScrapHashMap;

namespace BSScript {
namespace UnlinkedTypes {
// A script function before linking.  src: modding community (Buffout 4 PDB, name)
struct Function;
// A script object type before linking.  src: modding community (Buffout 4 PDB, name)
class Object;
}

namespace Internal {
// A script type after linking.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a flag at +0x224)
class LinkedType {
public:
    uint8_t pad000[0x224];
    bool flag224;
};
}

// Links the scripts that were loaded.  src: modding community (Buffout 4 PDB, name)
class LinkerProcessor {
public:
    // BSScript::LinkerProcessor::ConvertState  // src: modding community (Buffout 4 PDB)
    bool BSScript_LinkerProcessor_ConvertState(UnlinkedTypes::Object& object, BSFixedString& stateName, Internal::LinkedType& linked);
};
}

// A hash table: state names to their functions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_5e79cd6789a791a08dcc9e1705dd2b3b_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5e79cd6789a791a08dcc9e1705dd2b3b_: converts each state, and clears the flag of the linked type when one fails (its type has no name in C++).
struct ConvertStates {
    BSContainer::ForEachResult operator()(BSFixedString& stateName, BSTScrapHashMap<BSFixedString, BSScript::UnlinkedTypes::Function*>*& functions)
    {
        if (!processor->BSScript_LinkerProcessor_ConvertState(object, stateName, linked)) {
            linked.flag224 = false;
        }
        return BSContainer::kContinue;
    }

    BSScript::LinkerProcessor* processor;
    BSScript::UnlinkedTypes::Object& object;
    BSScript::Internal::LinkedType& linked;
};

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::BSTScatterTableBase_ForEachImpl_4<ConvertStates>(ConvertStates& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1427a1130

// @f4 0x1427a11d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1505
namespace f4m_1427a11e0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_61338f74_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_5(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_61338f74_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a11e0

// @f4 0x1427a1270
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1505
namespace f4m_1427a1280 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_686b088d_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_6(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_686b088d_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a1280

// @f4 0x1427a1310
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::Property *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocato   bstscattertable.h:1505
namespace f4m_1427a1320 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_7271a864_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_7(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_7271a864_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a1320

// @f4 0x1427a13b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjStruct *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1505
namespace f4m_1427a13c0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_d6df150a_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_8(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_d6df150a_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_1427a13c0

// @f4 0x1427a1450
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::UnlinkedTypes::ObjVariable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocat   bstscattertable.h:1505
namespace f4m_1427a1460 {
struct HashEntry_1408c2910_1427a1460 {
    uint64_t key;
    uint64_t value[2];
    HashEntry_1408c2910_1427a1460* next;
};

struct HashIterator_1408c2910_1427a1460 {
    typedef HashEntry_1408c2910_1427a1460 Entry;

    HashIterator_1408c2910_1427a1460(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator_1408c2910_1427a1460& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable_1408c2910_1427a1460 {
    typedef HashEntry_1408c2910_1427a1460 Entry;
    typedef HashIterator_1408c2910_1427a1460 Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

int lambda_ee10085e_op_call(void* visitor, HashEntry_1408c2910_1427a1460* entry, uint64_t* value);

// Hands every occupied entry to the visitor until it stops returning 1.
void BSTScatterTableBase_ForEachImpl_9(HashTable_1408c2910_1427a1460* table, void* visitor)
{
    HashTable_1408c2910_1427a1460::Iterator it = table->begin();
    HashEntry_1408c2910_1427a1460* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        result = lambda_ee10085e_op_call(visitor, it.current, it.current->value);
    }
}
}   // namespace f4m_1427a1460

// @f4 0x1427a1500
// BSScript::ObjectTypeInfo::ForEachProperty<<lambda_3283f7c2ca1eac06dd5e8bbfdab583fa> >   bsscriptobjecttypeinfo.h:633
namespace f4m_1427a1510 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();

    private:
        unsigned int uiRefCount;
    };

    class PropertyTypeInfo
    {
        __declspec(align(8)) unsigned char TypeData[64];
    };

    class LinkPropertyFunctor;

    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder { kParentFirst, kThisTypeOnly, kParentLast };
        enum { kLinkedValid = 3 };

        struct PropertyInfo
        {
            BSFixedString sName;
            PropertyTypeInfo TypeInfo;
        };

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase {} kPropertyGroups;
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int : 8;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int : 3;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };
}

BSContainer::ForEachResult lambda_3283f7c2_op_call(BSScript::LinkPropertyFunctor& arFunctor,
    const BSFixedString& arName, const BSScript::PropertyTypeInfo& arTypeInfo);

// src: PC_PDB_2019 0x1427a1510
BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachProperty(const BSScript::ObjectTypeInfo* apType,
    BSScript::LinkPropertyFunctor& arFunctor, BSScript::ObjectTypeInfo::ParentTraversalOrder aeTraverseParents)
{
    using namespace BSScript;
    using namespace BSContainer;

    ForEachResult result = kContinue;
    if (apType->eLinkedValid != ObjectTypeInfo::kLinkedValid)
        return result;

    if (aeTraverseParents == ObjectTypeInfo::kParentFirst && apType->pParentTypeInfo)
        result = BSScript_ObjectTypeInfo_ForEachProperty(apType->pParentTypeInfo, arFunctor, aeTraverseParents);

    // Variable and initial-value records occupy three words each. User flags occupy one.
    const size_t propertyOffset =
        (static_cast<size_t>(apType->uiVariableCount) + apType->uiInitialValueCount) * 3 + apType->uiUserFlagCount;
    const ObjectTypeInfo::PropertyInfo* entry = reinterpret_cast<const ObjectTypeInfo::PropertyInfo*>(
        static_cast<const uintptr_t*>(apType->pData) + propertyOffset);
    const ObjectTypeInfo::PropertyInfo* end = entry + apType->uiPropertyCount;
    for (; entry != end && result == kContinue; ++entry)
        result = lambda_3283f7c2_op_call(arFunctor, entry->sName, entry->TypeInfo);

    if (aeTraverseParents == ObjectTypeInfo::kParentLast && apType->pParentTypeInfo && result == kContinue)
    {
        // Q14: Keep the recursive return in its own scope.
        const ForEachResult parentResult = BSScript_ObjectTypeInfo_ForEachProperty(apType->pParentTypeInfo, arFunctor, aeTraverseParents);
        return parentResult;
    }

    return result;
}
}   // namespace f4m_1427a1510

// @f4 0x1427a1620
// BSScript::ObjectTypeInfo::ForEachState<<lambda_dfe4efeb2506a5f826865d39b34d8840> >   bsscriptobjecttypeinfo.h:706
namespace f4m_1427a1630 {
struct Source_1427a1630
{
    void* value;                     
};

struct Node_1427a1630
{
    uint8_t unk00[0x18];             
    Node_1427a1630* pParentTypeInfo;          
    uint8_t unk20[0x20];             
    uint32_t unk40;                  
    uint32_t unk44;                  
    uint32_t unk48;                  
    uint8_t unk4c[0x04];             
    uint8_t* pData;                
};

extern uint8_t sEmptyStateNameC_f;

int BSScript_ObjectTypeInfo_ForEachStateFunction(Node_1427a1630* apThis, void* target, void* value, int aeTraverseParents);

// Q14: the game's final call re-enters this function through its full entry (a tail jump, prologue run again),
// not the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is this function, at this address.
namespace reenter { int BSScript_ObjectTypeInfo_ForEachState(Node_1427a1630* apThis, Source_1427a1630* arFunctor, int aeTraverseParents); }

// src: PC_PDB_2019 0x1427a1630
// BSScript::ObjectTypeInfo::ForEachState<lambda>(lambda& arFunctor, ParentTraversalOrder aeTraverseParents) const
int BSScript_ObjectTypeInfo_ForEachState(Node_1427a1630* apThis, Source_1427a1630* arFunctor, int aeTraverseParents)
{
    if ((apThis->unk40 & 3) == 3)
    {
        if (aeTraverseParents == 0 && apThis->pParentTypeInfo != 0)
            BSScript_ObjectTypeInfo_ForEachState(apThis->pParentTypeInfo, arFunctor, aeTraverseParents);

        int result = BSScript_ObjectTypeInfo_ForEachStateFunction(apThis, &sEmptyStateNameC_f, arFunctor->value, 1);

        uint64_t f44 = apThis->unk44;
        uint64_t f40 = apThis->unk40;
        uint64_t f48 = apThis->unk48;

        uint64_t a = (f44 >> 10) & 0x3ff;
        uint64_t e = (f40 >> 3) & 0x1f;
        uint64_t b = (f40 >> 8) & 0x3ff;
        uint64_t low = a * 3 + b;
        uint64_t c = f44 & 0x3ff;
        uint64_t d = (f44 >> 20) & 0x1ff;
        low += c;
        uint64_t f = f48 & 0x7ff;
        uint64_t count = (f48 >> 11) & 0x7f;
        uint64_t index = low * 3 + d + e + f;

        uint8_t* current = apThis->pData + index * 8;
        uint8_t* end = current + count * 16;

        while (current != end && result == 1)
        {
            result = BSScript_ObjectTypeInfo_ForEachStateFunction(apThis, current, arFunctor->value, result);
            current += 16;
        }

        if (aeTraverseParents != 2 || apThis->pParentTypeInfo == 0 || result != 1)
            return result;

        return reenter::BSScript_ObjectTypeInfo_ForEachState(apThis->pParentTypeInfo, arFunctor, result + 1);
    }
    return 1;
}
}   // namespace f4m_1427a1630

// @f4 0x1427a1780
// BSScript::ObjectTypeInfo::ForEachStateFunction<<lambda_16150e0f0bc3630bb48841f86bf208f5> >   bsscriptobjecttypeinfo.h:747
namespace f4m_1427a1790 {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry_1427a1790;

// Interned string handle: one pointer to the pool entry.
struct ScriptString_1427a1790
{
	void* m_entry;
};

// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState_1427a1790
{
	ScriptString_1427a1790 m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry_1427a1790** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry_1427a1790**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry_1427a1790** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor_1427a1790;

const char* BSFixedString_QString(const ScriptString_1427a1790* a_string);
int lambda_16150e0f_op_call(ScriptFunctionVisitor_1427a1790* a_visitor, ScriptFunctionEntry_1427a1790* a_function);

extern void* sEmptyStateNameC_f;

struct ScriptVariableEntry_1427a1790 { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry_1427a1790 { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry_1427a1790 { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry_1427a1790 { void* m_name; };
struct ScriptStaticFunctionEntry_1427a1790 { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ScriptTypeInfo_1427a1790
{
	void* m_vtable;
	void* m_refCount;
	ScriptString_1427a1790 m_name;
	ScriptTypeInfo_1427a1790* m_parent;
	void* m_20;
	void* m_28;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* m_data;

	ScriptUserFlagEntry_1427a1790* UserFlags() { return static_cast<ScriptUserFlagEntry_1427a1790*>(m_data); }
	ScriptVariableEntry_1427a1790* Variables() { return reinterpret_cast<ScriptVariableEntry_1427a1790*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry_1427a1790* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry_1427a1790*>(Variables() + m_variableCount); }
	ScriptPropertyEntry_1427a1790* Properties() { return reinterpret_cast<ScriptPropertyEntry_1427a1790*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry_1427a1790* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry_1427a1790*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry_1427a1790** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry_1427a1790**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry_1427a1790** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState_1427a1790* BSScript_ObjectTypeInfo_FindLinkedState(const char* a_stateName);
	int BSScript_ObjectTypeInfo_ForEachStateFunction_2(const ScriptString_1427a1790* a_stateName, ScriptFunctionVisitor_1427a1790* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ScriptTypeInfo_1427a1790::BSScript_ObjectTypeInfo_ForEachStateFunction_2(const ScriptString_1427a1790* a_stateName, ScriptFunctionVisitor_1427a1790* a_visitor, int a_order)
{
	int result = 1;
	if (m_linkState == 3) {
		if (a_order == 0 && m_parent) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_2(a_stateName, a_visitor, a_order);
		}
		if (a_stateName->m_entry == sEmptyStateNameC_f) {
			ScriptFunctionEntry_1427a1790** it = MemberFunctionsBegin();
			ScriptFunctionEntry_1427a1790** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = lambda_16150e0f_op_call(a_visitor, *it);
			}
		} else {
			ScriptNamedState_1427a1790* state = BSScript_ObjectTypeInfo_FindLinkedState(BSFixedString_QString(a_stateName));
			if (state) {
				ScriptFunctionEntry_1427a1790** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry_1427a1790** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = lambda_16150e0f_op_call(a_visitor, *it);
				}
			}
		}
		if (a_order == 2 && m_parent && result == 1) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction_2(a_stateName, a_visitor, 2);
		}
	}
	return result;
}
}   // namespace f4m_1427a1790

// @f4 0x1427a1920
// BSScript::ObjectTypeInfo::ForEachStateFunction<<lambda_38be38868f15f676545081975fdbd7eb> >   bsscriptobjecttypeinfo.h:800
namespace f4m_1427a1930 {
// Second argument points at an 8-byte value the callee reads.
void BSScript_ObjectTypeInfo_ForEachState(void* owner, void* value);

void BSScript_ObjectTypeInfo_ForEachStateFunction_3(void* owner, void* value)
{
    void* saved = value;
    BSScript_ObjectTypeInfo_ForEachState(owner, &saved);
}
}   // namespace f4m_1427a1930

// @f4 0x1427a1940
// BSScript::ObjectTypeInfo::ForEachStateFunction<<lambda_38be38868f15f676545081975fdbd7eb> >   bsscriptobjecttypeinfo.h:790
namespace f4m_1427a1950 {
// Second argument points at an 8-byte value the callee reads.
void BSScript_ObjectTypeInfo_ForEachState(void* owner, void* value);

void BSScript_ObjectTypeInfo_ForEachStateFunction_4(void* owner, void* value)
{
    void* saved = value;
    BSScript_ObjectTypeInfo_ForEachState(owner, &saved);
}
}   // namespace f4m_1427a1950

// @f4 0x1427a1960
// BSScript::ObjectTypeInfo::ForEachStateFunction<<lambda_38be38868f15f676545081975fdbd7eb> >   bsscriptobjecttypeinfo.h:747
namespace f4m_1427a1970 {
// A script function entry (one pointer each in the type's packed table).
struct ScriptFunctionEntry_1427a1970;

// Interned string handle: one pointer to the pool entry.
struct ScriptString_1427a1970
{
	void* m_entry;
};

// A named state of a script type: its member functions sit at an offset from the state itself.
struct ScriptNamedState_1427a1970
{
	ScriptString_1427a1970 m_name;
	unsigned int m_memberFunctionCount : 9;
	unsigned int m_memberFunctionOffset : 23;

	ScriptFunctionEntry_1427a1970** MemberFunctionsBegin()
	{
		return reinterpret_cast<ScriptFunctionEntry_1427a1970**>(reinterpret_cast<char*>(this) + m_memberFunctionOffset);
	}
	ScriptFunctionEntry_1427a1970** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }
};

struct ScriptFunctionVisitor_1427a1970;

const char* BSFixedString_QString(const ScriptString_1427a1970* a_string);
int lambda_38be3886_op_call(ScriptFunctionVisitor_1427a1970* a_visitor, ScriptFunctionEntry_1427a1970* a_function);

extern void* sEmptyStateNameC_f;

struct ScriptVariableEntry_1427a1970 { void* m_name; void* m_type; void* m_extra; };
struct ScriptInitialValueEntry_1427a1970 { void* m_index; void* m_type; void* m_value; };
struct ScriptPropertyEntry_1427a1970 { void* m_0; void* m_8; void* m_10; void* m_18; void* m_20; void* m_28; void* m_30; void* m_38; void* m_40; };
struct ScriptUserFlagEntry_1427a1970 { void* m_name; };
struct ScriptStaticFunctionEntry_1427a1970 { void* m_function; };

// A script type's link information: counts packed in bitfields, one table holding every kind of entry in turn.
struct ScriptTypeInfo_1427a1970
{
	void* m_vtable;
	void* m_refCount;
	ScriptString_1427a1970 m_name;
	ScriptTypeInfo_1427a1970* m_parent;
	void* m_20;
	void* m_28;
	void* m_30;
	void* m_38;
	unsigned int m_linkState : 2;
	unsigned int m_isConst : 1;
	unsigned int m_userFlagCount : 5;
	unsigned int m_variableCount : 10;
	unsigned int m_variableUserFlagCount : 10;
	unsigned int m_initialValueCount : 10;
	unsigned int m_propertyCount : 10;
	unsigned int m_staticFunctionCount : 9;
	unsigned int m_memberFunctionCount : 11;
	unsigned int m_namedStateCount : 7;
	unsigned int m_initialState : 7;
	void* m_data;

	ScriptUserFlagEntry_1427a1970* UserFlags() { return static_cast<ScriptUserFlagEntry_1427a1970*>(m_data); }
	ScriptVariableEntry_1427a1970* Variables() { return reinterpret_cast<ScriptVariableEntry_1427a1970*>(UserFlags() + m_userFlagCount); }
	ScriptInitialValueEntry_1427a1970* InitialValues() { return reinterpret_cast<ScriptInitialValueEntry_1427a1970*>(Variables() + m_variableCount); }
	ScriptPropertyEntry_1427a1970* Properties() { return reinterpret_cast<ScriptPropertyEntry_1427a1970*>(InitialValues() + m_initialValueCount); }
	ScriptStaticFunctionEntry_1427a1970* StaticFunctions() { return reinterpret_cast<ScriptStaticFunctionEntry_1427a1970*>(Properties() + m_propertyCount); }
	ScriptFunctionEntry_1427a1970** MemberFunctionsBegin() { return reinterpret_cast<ScriptFunctionEntry_1427a1970**>(StaticFunctions() + m_staticFunctionCount); }
	ScriptFunctionEntry_1427a1970** MemberFunctionsEnd() { return MemberFunctionsBegin() + m_memberFunctionCount; }

	ScriptNamedState_1427a1970* BSScript_ObjectTypeInfo_FindLinkedState(const char* a_stateName);
	int BSScript_ObjectTypeInfo_ForEachStateFunction(const ScriptString_1427a1970* a_stateName, ScriptFunctionVisitor_1427a1970* a_visitor, int a_order);
};

// Visits the member functions of one state of this script type (the empty state when the name is the empty string),
// stopping once the visitor returns anything but 1; parents are visited first for order 0 and after for order 2.
int ScriptTypeInfo_1427a1970::BSScript_ObjectTypeInfo_ForEachStateFunction(const ScriptString_1427a1970* a_stateName, ScriptFunctionVisitor_1427a1970* a_visitor, int a_order)
{
	int result = 1;
	if (m_linkState == 3) {
		if (a_order == 0 && m_parent) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction(a_stateName, a_visitor, a_order);
		}
		if (a_stateName->m_entry == sEmptyStateNameC_f) {
			ScriptFunctionEntry_1427a1970** it = MemberFunctionsBegin();
			ScriptFunctionEntry_1427a1970** end = it + m_memberFunctionCount;
			for (; it != end && result == 1; ++it) {
				result = lambda_38be3886_op_call(a_visitor, *it);
			}
		} else {
			ScriptNamedState_1427a1970* state = BSScript_ObjectTypeInfo_FindLinkedState(BSFixedString_QString(a_stateName));
			if (state) {
				ScriptFunctionEntry_1427a1970** it = state->MemberFunctionsBegin();
				ScriptFunctionEntry_1427a1970** end = it + state->m_memberFunctionCount;
				for (; it != end && result == 1; ++it) {
					result = lambda_38be3886_op_call(a_visitor, *it);
				}
			}
		}
		if (a_order == 2 && m_parent && result == 1) {
			result = m_parent->BSScript_ObjectTypeInfo_ForEachStateFunction(a_stateName, a_visitor, 2);
		}
	}
	return result;
}
}   // namespace f4m_1427a1970

// @f4 0x1427a1af0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:342
namespace f4m_1427a1b00 {
struct Entry
{
    const char* key;
    uintptr_t valueStorage[8];
    Entry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const char* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            Entry* entry = buckets + (size_t(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                }
                while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt(const EntryTable* table, Entry* buckets, uint32_t hash, const char* const& key)
{
    return table->Find(buckets, hash, key) ? true : false;
}
}   // namespace f4m_1427a1b00

// @f4 0x1427a1d70
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<BSFixedString>::SetForEachConstShimFunctor<<lambda_3798780af0a1a3c   bstbtree.h:1018
namespace f4m_1427a1d80 {
struct Visitor_1427a1d80 {
    void* context;
};

struct Node_1427a1d80 {
    int BSTBTreePolicy_IterateNode(Visitor_1427a1d80* visitor);

    uint64_t keys[6];
    Node_1427a1d80* children[7];
    uint32_t count;
};

int lambda_3798780a_op_call(void* context, uint64_t* key);

int Node_1427a1d80::BSTBTreePolicy_IterateNode(Visitor_1427a1d80* visitor)
{
    uint32_t n = count;
    if (n != 0) {
        int result;
        Node_1427a1d80** it = children;
        uint64_t* key = keys;
        do {
            if (*it) {
                result = (*it)->BSTBTreePolicy_IterateNode(visitor);
                if (result != 1)
                    return result;
            }
            result = lambda_3798780a_op_call(visitor->context, key);
            if (result != 1)
                return result;
            ++it;
            ++key;
            --n;
        } while (n != 0);
        result = 1;
        if (*it)
            result = (*it)->BSTBTreePolicy_IterateNode(visitor);
        return result;
    }
    return 1;
}
}   // namespace f4m_1427a1d80

// @f4 0x1427a1f70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScat   bstscattertable.h:962
namespace f4m_1427a1f80 {
// Reference-counted object: virtual destructor first, then the count.
struct RefCountedObject {
    virtual ~RefCountedObject();
    long refCount;
};

struct StringKey {
    const char* data;
};

void BSFixedString_dtor(StringKey* key);
void ScrapHeap_Deallocate(void* allocator, void* block);

// Releases one reference and deletes the object when it was the last.
inline void ReleaseRef(RefCountedObject* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}

struct EntryValue {
    StringKey name;
    StringKey path;
    char pad18[0x10];
    RefCountedObject* first;
    RefCountedObject* second;
    char pad38[8];
    StringKey extra;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    EntryValue value;
    ScatterEntry* next;
};

typedef void (*EntryVisitor)(StringKey* key, EntryValue* value);

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_KillTable(EntryVisitor visit, bool freeMemory);
};

// Visits and destroys every used slot, optionally frees the slot array, then marks all slots free.
void ScatterTable::BSTScatterTableBase_KillTable(EntryVisitor visit, bool freeMemory)
{
    ScatterEntry* entry = entries;
    if (entry) {
        unsigned int count = capacity;
        while (count) {
            --count;
            EntryValue& value = entry->value;
            if (entry->next) {
                visit(&entry->key, &value);
                entry->next = 0;
                BSFixedString_dtor(&value.extra);
                ReleaseRef(value.second);
                ReleaseRef(value.first);
                BSFixedString_dtor(&value.path);
                BSFixedString_dtor(&value.name);
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        if (freeMemory) {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1427a1f80

// @f4 0x1427a23a0
// BSScript::ErrorLogger::PostError<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >   bsscripterrorlogger.h:236
namespace f4m_1427a23b0 {
extern char DAT_1430834c0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430834c0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a23b0

// @f4 0x1427a2420
// BSScript::ErrorLogger::PostError<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >   bsscripterrorlogger.h:236
namespace f4m_1427a2430 {
extern char DAT_143083328;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083328;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2430

// @f4 0x1427a24a0
// BSScript::ErrorLogger::PostError<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >   bsscripterrorlogger.h:236
namespace f4m_1427a24b0 {
extern char DAT_143083358;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083358;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a24b0

// @f4 0x1427a2520
// BSScript::ErrorLogger::PostError<<lambda_2282147843dd6ff975050bb419e25637> >   bsscripterrorlogger.h:236
namespace f4m_1427a2530 {
extern char DAT_1430832f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_4(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430832f8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2530

// @f4 0x1427a25a0
// BSScript::ErrorLogger::PostError<<lambda_2d49c3f20eef6392e512606a35c2020a> >   bsscripterrorlogger.h:236
namespace f4m_1427a25b0 {
extern char DAT_143083280;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_5(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083280;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a25b0

// @f4 0x1427a2620
// BSScript::ErrorLogger::PostError<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >   bsscripterrorlogger.h:236
namespace f4m_1427a2630 {
extern char DAT_1430832c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_6(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430832c8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2630

// @f4 0x1427a26a0
// BSScript::ErrorLogger::PostError<<lambda_4c8747d988f348c15af1c28c3695be48> >   bsscripterrorlogger.h:236
namespace f4m_1427a26b0 {
extern char DAT_143083418;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_7(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083418;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a26b0

// @f4 0x1427a2720
// BSScript::ErrorLogger::PostError<<lambda_4d412be8a66137c852932ad039c81099> >   bsscripterrorlogger.h:236
namespace f4m_1427a2730 {
struct ScriptErrorLogger;
struct ErrorDetails;

struct FixedString
{
    const void* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* details;
    FixedString message;
};

extern const void* const DAT_143083388[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage*);
void BSFixedString_ctor_2(FixedString*);
void BSScript_ErrorLogger_PostCachedError(ScriptErrorLogger*, CachedErrorMessage*, uint32_t severity);
void BSFixedString_dtor(FixedString*);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);

void BSScript_ErrorLogger_PostError_8(ScriptErrorLogger* logger, const ErrorDetails* details, uint32_t severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.dispatch = DAT_143083388;
    error.details = details;
    BSFixedString_ctor_2(&error.message);

    BSScript_ErrorLogger_PostCachedError(logger, &error, severity);

    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_1427a2730

// @f4 0x1427a27a0
// BSScript::ErrorLogger::PostError<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >   bsscripterrorlogger.h:236
namespace f4m_1427a27b0 {
extern char DAT_143083268;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_9(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083268;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a27b0

// @f4 0x1427a2820
// BSScript::ErrorLogger::PostError<<lambda_681e88a3bb9be38d24e78de7a09841a4> >   bsscripterrorlogger.h:236
namespace f4m_1427a2830 {
extern char DAT_143083298;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_10(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083298;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2830

// @f4 0x1427a28a0
// BSScript::ErrorLogger::PostError<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >   bsscripterrorlogger.h:236
namespace f4m_1427a28b0 {
extern char DAT_143083340;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_11(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083340;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a28b0

// @f4 0x1427a2920
// BSScript::ErrorLogger::PostError<<lambda_75b591447b162a3fe7151ea50e1b3f23> >   bsscripterrorlogger.h:236
namespace f4m_1427a2930 {
extern char DAT_143083460;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_12(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083460;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2930

// @f4 0x1427a29a0
// BSScript::ErrorLogger::PostError<<lambda_86f5c4639a23a24428b5166ae9993007> >   bsscripterrorlogger.h:236
namespace f4m_1427a29b0 {
// Pooled string handle held by a cached error message.
struct CachedString {
    const char* data;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda> (src: RTTI): the error text is
// produced on demand by the captured lambda and cached in the string.
struct CachedErrorMessageImpl {
    const void* const* vtable;
    const void* capture;
    CachedString message;
};

// CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007> vtable (src: RTTI)
extern const void* DAT_143083370[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageImpl* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* object);
void BSFixedString_ctor_2(CachedString* string);
void BSFixedString_dtor(CachedString* string);

struct ErrorLog {
    void BSScript_ErrorLogger_PostCachedError(CachedErrorMessageImpl* error, uint32_t severity);
    void BSScript_ErrorLogger_PostError_13(const void* capture, uint32_t severity);
};

// Builds a lazily formatted error message on the stack, logs it, then destroys it.
void ErrorLog::BSScript_ErrorLogger_PostError_13(const void* capture, uint32_t severity)
{
    CachedErrorMessageImpl error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = DAT_143083370;
    error.capture = capture;
    BSFixedString_ctor_2(&error.message);
    BSScript_ErrorLogger_PostCachedError(&error, severity);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_1427a29b0

// @f4 0x1427a2a20
// BSScript::ErrorLogger::PostError<<lambda_a2400baec1235fdf245727167c1e5776> >   bsscripterrorlogger.h:236
namespace f4m_1427a2a30 {
extern char DAT_1430833d0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_14(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430833d0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2a30

// @f4 0x1427a2aa0
// BSScript::ErrorLogger::PostError<<lambda_a7eab2658a19a22342af0331061b8163> >   bsscripterrorlogger.h:236
namespace f4m_1427a2ab0 {
extern char DAT_143083400;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_15(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083400;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2ab0

// @f4 0x1427a2b20
// BSScript::ErrorLogger::PostError<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >   bsscripterrorlogger.h:236
namespace f4m_1427a2b30 {
extern char DAT_1430833b8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_16(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430833b8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2b30

// @f4 0x1427a2ba0
// BSScript::ErrorLogger::PostError<<lambda_aff48f6caec89405f450186898b26347> >   bsscripterrorlogger.h:236
namespace f4m_1427a2bb0 {
extern char DAT_1430832e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_17(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430832e0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2bb0

// @f4 0x1427a2c20
// BSScript::ErrorLogger::PostError<<lambda_ca150dd403904a82a6dbf37155ce2367> >   bsscripterrorlogger.h:236
namespace f4m_1427a2c30 {
extern char DAT_1430834a8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_18(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430834a8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2c30

// @f4 0x1427a2ca0
// BSScript::ErrorLogger::PostError<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >   bsscripterrorlogger.h:236
namespace f4m_1427a2cb0 {
extern char DAT_1430832b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_19(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430832b0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2cb0

// @f4 0x1427a2d20
// BSScript::ErrorLogger::PostError<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >   bsscripterrorlogger.h:236
namespace f4m_1427a2d30 {
extern char DAT_1430833e8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_20(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430833e8;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2d30

// @f4 0x1427a2da0
// BSScript::ErrorLogger::PostError<<lambda_d33580e7b03fb1257999455455c3c503> >   bsscripterrorlogger.h:236
namespace f4m_1427a2db0 {
extern char DAT_143083448;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_21(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083448;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2db0

// @f4 0x1427a2e20
// BSScript::ErrorLogger::PostError<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >   bsscripterrorlogger.h:236
namespace f4m_1427a2e30 {
extern char DAT_143083310;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_22(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083310;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2e30

// @f4 0x1427a2ea0
// BSScript::ErrorLogger::PostError<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >   bsscripterrorlogger.h:236
namespace f4m_1427a2eb0 {
extern char DAT_143083478;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_23(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083478;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2eb0

// @f4 0x1427a2f20
// BSScript::ErrorLogger::PostError<<lambda_e0106635372c160d3c8ac07fe697b203> >   bsscripterrorlogger.h:236
namespace f4m_1427a2f30 {
extern char DAT_143083430;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_24(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_143083430;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a2f30

// @f4 0x1427a2fa0
// BSScript::ErrorLogger::PostError<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >   bsscripterrorlogger.h:236
namespace f4m_1427a2fb0 {
// BSScript::ErrorLogger::PostError<<lambda_e8d4e30e0e52d536051cc32bac3eeaca>>  // src: PDB 1.10.155
void BSScript_ErrorLogger_PostError_25();

extern const unsigned char DAT_1430834d8[];

// BSScript::ICachedErrorMessage::ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_ctor(void* obj);
// BSFixedString::BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_ctor_2(void* obj);
// BSScript::ErrorLogger::PostCachedError  // src: PDB 1.10.155
extern void BSScript_ErrorLogger_PostCachedError(void* self, void* error, int severity);
// BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern void BSFixedString_dtor(void* obj);
// BSScript::ICachedErrorMessage::~ICachedErrorMessage  // src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void* obj);

// Lambda captured by LinkerProcessor::AddFunction  // src: PDB 1.10.155
struct AddFunctionFunctor
{
    const BSFixedString* sname;
    const BSFixedString* sstateName;
    void* arObjectTypeInfo;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const unsigned char* vftable;
    const AddFunctionFunctor* functor;
    BSFixedString cachedValue;
};

void BSScript_ErrorLogger_PostError_25(void* self, const AddFunctionFunctor* functor, int severity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.functor = functor;
    error.vftable = DAT_1430834d8;
    BSFixedString_ctor_2(&error.cachedValue);
    BSScript_ErrorLogger_PostCachedError(self, &error, severity);
    BSFixedString_dtor(&error.cachedValue);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace f4m_1427a2fb0

// @f4 0x1427a3020
// BSScript::ErrorLogger::PostError<<lambda_edce4f9930ddee0aee4120368aa010f0> >   bsscripterrorlogger.h:236
namespace f4m_1427a3030 {
struct ScriptLogger;

struct FixedString
{
    const char* data;
};

struct CachedErrorMessage
{
    const void* vtable;
    const char* messageText;
    FixedString cachedText;
};

extern const void* DAT_143083490[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSFixedString_ctor_2(FixedString* string);
void BSScript_ErrorLogger_PostCachedError(ScriptLogger* logger, CachedErrorMessage* message, uint32_t severity);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

void BSScript_ErrorLogger_PostError_26(ScriptLogger* logger, const char* text, uint32_t severity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.messageText = text;
    message.vtable = DAT_143083490;
    BSFixedString_ctor_2(&message.cachedText);

    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);

    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a3030

// @f4 0x1427a30a0
// BSScript::ErrorLogger::PostError<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >   bsscripterrorlogger.h:236
namespace f4m_1427a30b0 {
extern char DAT_1430833a0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_27(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_1430833a0;
    message.lambda = lambda;
    BSFixedString_ctor_2(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1427a30b0

// @f4 0x1427a3120
// QuickSort<BSFixedString,<lambda_02c80cdd305b2a89f7f301e3d56ba40b>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1427a3130 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1427a3130

// @f4 0x1427a33a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> > *,BSTScatterTableDefaultKVStorage,BSTSca   bstscattertable.h:438
namespace f4m_1427a33b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1427a33b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1427a33b0* m_next;     // 10

	ScatterEntry_1427a33b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1427a33b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1427a33b0* a_entry, ScatterEntry_1427a33b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1427a33b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1427a33b0* m_eolPtr;   // 10

	ScatterEntry_1427a33b0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1427a33b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1427a33b0* Find(ScatterEntry_1427a33b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1427a33b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_1427a33b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1427a33b0::BSTScatterTableKernel_SetAt_2(ScatterEntry_1427a33b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1427a33b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1427a33b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1427a33b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1427a33b0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1427a33b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1427a33b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1427a33b0), entry, sizeof(ScatterEntry_1427a33b0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1427a33b0

// @f4 0x1427a3510
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixed   bstscattertable.h:438
namespace f4m_1427a3520 {
struct FixedStr_1427a3520 {
    const void* pData;
};

extern "C" void BSFixedString_ctor_3(FixedStr_1427a3520* dst, const FixedStr_1427a3520* src);

struct RefObj_1427a3520 {
    virtual ~RefObj_1427a3520();
    volatile long refCount;
};

struct SmartPtr_1427a3520 {
    RefObj_1427a3520* ptr;

    __forceinline void InitFrom(const SmartPtr_1427a3520& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1427a3520& o) {
        RefObj_1427a3520* old = ptr;
        RefObj_1427a3520* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1427a3520;
struct ScatterTable_1427a3520;

extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_1427a3520* dst, ScatterEntry_1427a3520* next, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value);
extern ScatterEntry_1427a3520* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1427a3520* table, ScatterEntry_1427a3520* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a3520 {
    FixedStr_1427a3520 key;
    SmartPtr_1427a3520 value;
    ScatterEntry_1427a3520* next;

    __forceinline ScatterEntry_1427a3520(ScatterEntry_1427a3520* nextEntry, const FixedStr_1427a3520& newKey, const SmartPtr_1427a3520& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1427a3520 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a3520* sentinel;

    bool SetAt(ScatterEntry_1427a3520* entries, uint32_t hash, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value);
};

// src: PC_PDB_2019 0x1427a3520
bool ScatterTable_1427a3520::SetAt(ScatterEntry_1427a3520* entries, uint32_t hash, const FixedStr_1427a3520* key, const SmartPtr_1427a3520* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a3520* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a3520(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a3520* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a3520* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a3520* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a3520), entry, sizeof(ScatterEntry_1427a3520));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a3520

// @f4 0x1427a36c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:438
namespace f4m_1427a36d0 {
struct FixedStr_1427a36d0 {
    const void* pData;
};

extern "C" void BSFixedString_ctor_3(FixedStr_1427a36d0* dst, const FixedStr_1427a36d0* src);

struct RefObj_1427a36d0 {
    virtual ~RefObj_1427a36d0();
    volatile long refCount;
};

struct SmartPtr_1427a36d0 {
    RefObj_1427a36d0* ptr;

    __forceinline void InitFrom(const SmartPtr_1427a36d0& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_1427a36d0& o) {
        RefObj_1427a36d0* old = ptr;
        RefObj_1427a36d0* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_1427a36d0;
struct ScatterTable_1427a36d0;

extern "C" void BSTScatterTableKernel_ConstructEntry_3(ScatterEntry_1427a36d0* dst, ScatterEntry_1427a36d0* next, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value);
extern ScatterEntry_1427a36d0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_1427a36d0* table, ScatterEntry_1427a36d0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a36d0 {
    FixedStr_1427a36d0 key;
    SmartPtr_1427a36d0 value;
    ScatterEntry_1427a36d0* next;

    __forceinline ScatterEntry_1427a36d0(ScatterEntry_1427a36d0* nextEntry, const FixedStr_1427a36d0& newKey, const SmartPtr_1427a36d0& newValue) {
        BSFixedString_ctor_3(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1427a36d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a36d0* sentinel;

    bool SetAt(ScatterEntry_1427a36d0* entries, uint32_t hash, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value);
};

// src: PC_PDB_2019 0x1427a36d0
bool ScatterTable_1427a36d0::SetAt(ScatterEntry_1427a36d0* entries, uint32_t hash, const FixedStr_1427a36d0* key, const SmartPtr_1427a36d0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a36d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a36d0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a36d0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a36d0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a36d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a36d0), entry, sizeof(ScatterEntry_1427a36d0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_3(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a36d0

// @f4 0x1427a3870
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:438
namespace f4m_1427a3880 {
struct FixedStr_1427a3880 { const void* pData; };
struct PropInfo_1427a3880 { uint64_t unk00[8]; };
extern "C" {
void BSFixedString_ctor_3(FixedStr_1427a3880* dst, const FixedStr_1427a3880* src);
void BSScript_PropertyTypeInfo_ctor(PropInfo_1427a3880* dst, const PropInfo_1427a3880* src);
void BSScript_PropertyTypeInfo_op_assign(PropInfo_1427a3880* dst, const PropInfo_1427a3880* src);
}
struct ScatterEntry_1427a3880;
struct ScatterTable_1427a3880;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_4(ScatterEntry_1427a3880* dst, ScatterEntry_1427a3880* next, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value);
}
extern ScatterEntry_1427a3880* BSTScatterTableKernel_GetNewEntry_4(ScatterTable_1427a3880* table, ScatterEntry_1427a3880* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1427a3880 {
    FixedStr_1427a3880 key;
    PropInfo_1427a3880 value;
    ScatterEntry_1427a3880* next;

    __forceinline ScatterEntry_1427a3880(ScatterEntry_1427a3880* nextEntry, const FixedStr_1427a3880& newKey, const PropInfo_1427a3880& newValue) {
        BSFixedString_ctor_3(&key, &newKey); BSScript_PropertyTypeInfo_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_1427a3880 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a3880* sentinel;

    bool SetAt(ScatterEntry_1427a3880* entries, uint32_t hash, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value);
};

// src: PC_PDB_2019 0x1427a3880
bool ScatterTable_1427a3880::SetAt(ScatterEntry_1427a3880* entries, uint32_t hash, const FixedStr_1427a3880* key, const PropInfo_1427a3880* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a3880* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a3880(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a3880* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSScript_PropertyTypeInfo_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a3880* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a3880* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_4(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a3880), entry, sizeof(ScatterEntry_1427a3880));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_4(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a3880

// @f4 0x1427a39e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::TypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_1427a39f0 {
struct KeyObj_1427a39f0;
extern "C" void BSFixedString_ctor_3(KeyObj_1427a39f0* dst, const KeyObj_1427a39f0* src);
struct KeyObj_1427a39f0 {
    void* pData;
    __forceinline KeyObj_1427a39f0(const KeyObj_1427a39f0& o) { BSFixedString_ctor_3(this, &o); }
};
struct ValWrap_1427a39f0 {
    uint64_t raw;
    ValWrap_1427a39f0() : raw(0) {}
    ValWrap_1427a39f0(const ValWrap_1427a39f0& o) : raw(o.raw) {}
};
struct ScatterEntry_1427a39f0;
extern "C" void BSTScatterTableKernel_ConstructEntry_5(ScatterEntry_1427a39f0* dst, ScatterEntry_1427a39f0* next, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value);
struct ScatterEntry_1427a39f0 {
    KeyObj_1427a39f0 key;
    ValWrap_1427a39f0 value;
    ScatterEntry_1427a39f0* next;
    __forceinline ScatterEntry_1427a39f0(ScatterEntry_1427a39f0* nextEntry, const KeyObj_1427a39f0& newKey, const ValWrap_1427a39f0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};
struct ScatterTable_1427a39f0;
extern ScatterEntry_1427a39f0* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_1427a39f0* table, ScatterEntry_1427a39f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);
struct ScatterTable_1427a39f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427a39f0* sentinel;
    bool SetAt(ScatterEntry_1427a39f0* entries, uint32_t hash, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value);
};
// src: PC_PDB_2019 0x1427a39f0
bool ScatterTable_1427a39f0::SetAt(ScatterEntry_1427a39f0* entries, uint32_t hash, const KeyObj_1427a39f0* key, const ValWrap_1427a39f0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427a39f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427a39f0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427a39f0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427a39f0* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427a39f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_5(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427a39f0), entry, sizeof(ScatterEntry_1427a39f0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_5(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427a39f0

// @f4 0x1427a3b50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> > *,BSTScatterTableDefaultKVStorage,BSTScatt   bstscattertable.h:1058
namespace f4m_1427a3b60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1427a3b60

// @f4 0x1427a3be0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedSt   bstscattertable.h:1058
namespace f4m_1427a3bf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1427a3bf0

// @f4 0x1427a3c70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1058
namespace f4m_1427a3c80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_1427a3c80

// @f4 0x1427a3d00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_1427a3d10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_1427a3d10

// @f4 0x1427a3d90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::TypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_1427a3da0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_1427a3da0

// @f4 0x1427a3e20
// std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>::_ApplyX<BSFixedString>   xrefwrap:431
namespace f4m_1427a3e30 {
void lambda_193429bc_op_call(void*, void*);

void* std_Callable_obj_ApplyX(void* apArg1, void* apArg2)
{
    lambda_193429bc_op_call(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1427a3e30

// @f4 0x1427a3e40
// std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>::_ApplyX<BSFixedString>   xrefwrap:431
namespace f4m_1427a3e50 {
void lambda_42508bb0_op_call(void*, void*);

void* std_Callable_obj_ApplyX_2(void* apArg1, void* apArg2)
{
    lambda_42508bb0_op_call(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1427a3e50

// @f4 0x1427a4390
// BSTArray<BSScript::StructTypeInfo::StructVar,BSTArrayHeapAllocator>::BSTArray<BSScript::StructTypeInfo::StructVar,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427a43a0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427a43a0

// @f4 0x1427a5620
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >::CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >   bsscripterrorlogger.h:159
namespace f4m_1427a5630 {
extern void* DAT_1430834c0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834c0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5630

// @f4 0x1427a5660
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >::CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >   bsscripterrorlogger.h:159
namespace f4m_1427a5670 {
extern void* DAT_143083328[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_2(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083328;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5670

// @f4 0x1427a56a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >::CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >   bsscripterrorlogger.h:159
namespace f4m_1427a56b0 {
extern void* DAT_143083358[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_3(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083358;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a56b0

// @f4 0x1427a56e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >::CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >   bsscripterrorlogger.h:159
namespace f4m_1427a56f0 {
extern void* DAT_1430832f8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_4(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832f8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a56f0

// @f4 0x1427a5720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >::CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >   bsscripterrorlogger.h:159
namespace f4m_1427a5730 {
extern void* DAT_143083280[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_5(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083280;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5730

// @f4 0x1427a5760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >::CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >   bsscripterrorlogger.h:159
namespace f4m_1427a5770 {
extern void* DAT_1430832c8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_6(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832c8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5770

// @f4 0x1427a57a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >::CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >   bsscripterrorlogger.h:159
namespace f4m_1427a57b0 {
extern void* DAT_143083418[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_7(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083418;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a57b0

// @f4 0x1427a57e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >::CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >   bsscripterrorlogger.h:159
namespace f4m_1427a57f0 {
extern void* DAT_143083388[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_8(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083388;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a57f0

// @f4 0x1427a5820
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >::CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >   bsscripterrorlogger.h:159
namespace f4m_1427a5830 {
extern void* DAT_143083268[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_9(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083268;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5830

// @f4 0x1427a5860
// BSScript::Internal::CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >::CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >   bsscripterrorlogger.h:159
namespace f4m_1427a5870 {
extern void* DAT_143083298[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_10(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083298;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5870

// @f4 0x1427a58a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >::CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >   bsscripterrorlogger.h:159
namespace f4m_1427a58b0 {
extern void* DAT_143083340[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_11(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083340;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a58b0

// @f4 0x1427a58e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >::CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >   bsscripterrorlogger.h:159
namespace f4m_1427a58f0 {
extern void* DAT_143083460[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_12(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083460;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a58f0

// @f4 0x1427a5920
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >::CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >   bsscripterrorlogger.h:159
namespace f4m_1427a5930 {
extern void* DAT_143083370[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_13(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083370;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5930

// @f4 0x1427a5960
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >::CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >   bsscripterrorlogger.h:159
namespace f4m_1427a5970 {
extern void* DAT_1430833d0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_14(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833d0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5970

// @f4 0x1427a59a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >::CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >   bsscripterrorlogger.h:159
namespace f4m_1427a59b0 {
extern void* DAT_143083400[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_15(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083400;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a59b0

// @f4 0x1427a59e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >::CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >   bsscripterrorlogger.h:159
namespace f4m_1427a59f0 {
extern void* DAT_1430833b8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_16(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833b8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a59f0

// @f4 0x1427a5a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >::CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >   bsscripterrorlogger.h:159
namespace f4m_1427a5a30 {
extern void* DAT_1430832e0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_17(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832e0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5a30

// @f4 0x1427a5a60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >::CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >   bsscripterrorlogger.h:159
namespace f4m_1427a5a70 {
extern void* DAT_1430834a8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_18(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834a8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5a70

// @f4 0x1427a5aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >::CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >   bsscripterrorlogger.h:159
namespace f4m_1427a5ab0 {
extern void* DAT_1430832b0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_19(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430832b0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5ab0

// @f4 0x1427a5ae0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >::CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >   bsscripterrorlogger.h:159
namespace f4m_1427a5af0 {
extern void* DAT_1430833e8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_20(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833e8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5af0

// @f4 0x1427a5b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >::CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >   bsscripterrorlogger.h:159
namespace f4m_1427a5b30 {
extern void* DAT_143083448[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_21(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083448;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5b30

// @f4 0x1427a5b60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >::CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >   bsscripterrorlogger.h:159
namespace f4m_1427a5b70 {
extern void* DAT_143083310[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_22(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083310;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5b70

// @f4 0x1427a5ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >::CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >   bsscripterrorlogger.h:159
namespace f4m_1427a5bb0 {
extern void* DAT_143083478[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_23(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083478;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5bb0

// @f4 0x1427a5be0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >::CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >   bsscripterrorlogger.h:159
namespace f4m_1427a5bf0 {
extern void* DAT_143083430[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_24(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083430;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5bf0

// @f4 0x1427a5c20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >::CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >   bsscripterrorlogger.h:159
namespace f4m_1427a5c30 {
extern void* DAT_1430834d8[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_25(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430834d8;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5c30

// @f4 0x1427a5c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >::CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >   bsscripterrorlogger.h:159
namespace f4m_1427a5c70 {
extern void* DAT_143083490[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_26(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143083490;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5c70

// @f4 0x1427a5ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >::CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >   bsscripterrorlogger.h:159
namespace f4m_1427a5cb0 {
extern void* DAT_1430833a0[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_2(void* apMember);

void** Internal_CachedErrorMessageImpl_ctor_27(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430833a0;
	BSFixedString_ctor_2(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427a5cb0

// @f4 0x1427a5de0
// BSScript::UnlinkedTypes::DebugInfo::DebugInfo   bsscriptunlinkedtypes.h:500
namespace f4m_1427a5df0 {
// Initialises one array base object.  src: reasoned name (BSTArrayBase
// constructor at 0x141b10d00)
extern "C" void BSTArrayBase_ctor(void* arrayBase);

// The first array holder of the object.  src: reasoned name
struct FirstHolder
{
    uint64_t field00;   // 0x00
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
};

// The other array holders: a base object and three fields after it.
// src: reasoned name
struct ArrayHolder
{
    uint32_t size;      // 0x00
    uint32_t pad04;     // 0x04
    void* data;         // 0x08
    void* field10;      // 0x10
    uint32_t capacity;  // 0x18
    uint32_t pad1c;     // 0x1c
};

// The object holding the four arrays.  src: reasoned name
struct ArrayOwner
{
    FirstHolder first;    // 0x00
    ArrayHolder second;   // 0x20
    ArrayHolder third;    // 0x40
    ArrayHolder fourth;   // 0x60
};

// Builds the empty arrays.  src: reasoned name
ArrayOwner* UnlinkedTypes_DebugInfo_ctor(ArrayOwner* self)
{
    self->first.field00 = 0;
    self->first.data = 0;
    self->first.field10 = 0;
    self->first.capacity = 0;

    BSTArrayBase_ctor(&self->second);
    self->second.data = 0;
    self->second.field10 = 0;
    self->second.capacity = 0;

    BSTArrayBase_ctor(&self->third);
    self->third.data = 0;
    self->third.field10 = 0;
    self->third.capacity = 0;

    BSTArrayBase_ctor(&self->fourth);

    return self;
}
}   // namespace f4m_1427a5df0

// @f4 0x1427a5e50
// BSScript::Internal::LinkedType::LinkedType   bsscriptlinkerprocessor.h:60
namespace f4m_1427a5e60 {
extern void BSTArrayBase_ctor(BSTArrayBase *);

struct ScrapHeap;
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
static ScrapHeap *currentHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
struct FixedString {
  const char *text;
  void BSFixedString_ctor_2();
  FixedString() { BSFixedString_ctor_2(); }
};
struct Storage {
  ScrapHeap *heap;
  void *entries;
  Storage() {}
  explicit Storage(ScrapHeap *h) : heap(h), entries(0) {}
};
struct ScrapTable {
  void *policyState;
  unsigned policy, capacity, available, lastFree;
  const unsigned *sentinel;
  Storage storage;
  ScrapTable(const unsigned &end)
      : capacity(0), available(0), lastFree(0), sentinel(&end) {
    storage = Storage(currentHeap());
  }
};
extern unsigned DAT_1438c31a8, DAT_1438c31ac, DAT_1438bd5b8, DAT_14382b664;
extern unsigned DAT_1438c31b0, DAT_1438c31b4, DAT_1438c31b8, DAT_14380e1f4;
struct ArrayCount : BSTArrayBase {
  ArrayCount() { BSTArrayBase_ctor(this); }
};
struct ScriptLinkState {
  FixedString name;
  void *owner;
  ScrapTable nameTable;
  FixedString scope;
  ScrapTable scopeTable;
  ScrapTable types;
  ScrapTable variables;
  ScrapTable resolvedTypes;
  ScrapTable functions;
  ScrapTable expressions;
  ScrapTable statements;
  ScrapTable symbols;
  void *context;
  void *buffer;
  unsigned capacity;
  unsigned allocatorPadding;
  ArrayCount array;
  FixedString source;
  ScrapTable sourceTable;
  unsigned line;
  unsigned short flags;
  ScriptLinkState();
};
// src: reasoned from the script linker call chain and its scrap tables
ScriptLinkState::ScriptLinkState()
    : owner(0), nameTable(DAT_1438c31a8), scopeTable(DAT_1438c31ac),
      types(DAT_1438bd5b8), variables(DAT_14382b664),
      resolvedTypes(DAT_1438bd5b8), functions(DAT_1438c31b0),
      expressions(DAT_1438c31b4), statements(DAT_1438c31b4),
      symbols(DAT_1438c31b8), context(0), buffer(0), capacity(0),
      sourceTable(DAT_14380e1f4), line(0), flags(0) {}
}   // namespace f4m_1427a5e60

// @f4 0x1427a61c0
// BSScript::UnlinkedTypes::Object::Object   bsscriptunlinkedtypes.h:520
namespace f4m_1427a61d0 {
extern unsigned char DAT_1438be1a4[];
extern unsigned char DAT_1438be1a8[];
extern unsigned char DAT_1438be1ac[];
extern unsigned char DAT_1438be1b0[];
extern unsigned char DAT_1438be1b4[];
extern unsigned char DAT_1438be1b8[];
extern unsigned char DAT_1438c31a8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern const char DAT_142c4bb83[];
void QEmptyString_2_destroy_empty(void);

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSFixedString_ctor_2(void*);
void BSFixedString_ctor(void*, const char*);
void BSFixedString_ctor_3(void*, void*);

static inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
}

struct ScrapArray
{
    uint64_t m0;
    uint64_t m8;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;

    void Init()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
        BSTArrayBase_ctor(&m18);
    }
};

struct DebugInfo
{
    uint64_t m0;
    ScrapArray a1;
    ScrapArray a2;
    ScrapArray a3;

    void Init()
    {
        m0 = 0;
        a1.Init();
        a2.Init();
        a3.Init();
    }
};

struct ScrapHashMap
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mc;
    uint32_t m10;
    uint32_t m14;
    void* m18;
    void* volatile m20;
    void* volatile m28;

    void Init(void* sentinel)
    {
        mc = 0;
        m10 = 0;
        m14 = 0;
        m18 = sentinel;
        m20 = GetScrapHeap();
        m28 = 0;
    }
};

struct Object
{
    void* sSourceFilename;
    uint64_t CompilationTime;
    void* sUsername;
    void* sComputerName;
    uint8_t bHasDebugInfo;
    uint8_t pad21[7];
    DebugInfo ObjDebugInfo;
    ScrapHashMap UserFlagInfo;
    void* sName;
    void* sParentClass;
    void* sDocString;
    uint8_t bConst;
    uint8_t pad_d9[3];
    uint32_t uiUserFlags;
    ScrapHashMap Variables;
    ScrapHashMap Properties;
    ScrapHashMap StaticFunctions;
    ScrapHashMap ChildStructs;
    ScrapHashMap EmptyState;
    ScrapHashMap States;
    uint32_t uiTotalStateFunctions;
    uint32_t pad204;
    ScrapHashMap InitialValues;
    void* sAutoState;
};

Object* UnlinkedTypes_Object_ctor(Object* apArg1)
{
    BSFixedString_ctor_2(&apArg1->sSourceFilename);
    apArg1->CompilationTime = 0;
    BSFixedString_ctor_2(&apArg1->sUsername);
    BSFixedString_ctor_2(&apArg1->sComputerName);
    apArg1->bHasDebugInfo = 0;
    apArg1->ObjDebugInfo.Init();
    apArg1->UserFlagInfo.Init(DAT_1438c31a8);
    BSFixedString_ctor_2(&apArg1->sName);
    BSFixedString_ctor_2(&apArg1->sParentClass);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    BSFixedString_ctor_3(&apArg1->sDocString, DAT_1458d4170);
    apArg1->bConst = 0;
    apArg1->uiUserFlags = 0;
    apArg1->Variables.Init(DAT_1438be1a4);
    apArg1->Properties.Init(DAT_1438be1ac);
    apArg1->StaticFunctions.Init(DAT_1438be1b0);
    apArg1->ChildStructs.Init(DAT_1438be1b4);
    apArg1->EmptyState.Init(DAT_1438be1b0);
    apArg1->States.Init(DAT_1438be1b8);
    apArg1->uiTotalStateFunctions = 0;
    apArg1->InitialValues.Init(DAT_1438be1a8);
    BSFixedString_ctor_2(&apArg1->sAutoState);
    return apArg1;
}
}   // namespace f4m_1427a61d0

// @f4 0x1427a6650
// BSScript::StructTypeInfo::StructTypeInfo   bsscriptstructtypeinfo.h:171
namespace f4m_1427a6660 {
extern "C" const unsigned char DAT_14307bf38[];
extern "C" unsigned char DAT_1438469f4[];

void BSFixedString_ctor_3(void* self, const void* arSource);
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);

// Object type information the smart pointer may refer to; only the
// intrusive reference count is touched here.  src: PDB 1.10.155
struct BSScriptObjectTypeInfo
{
    const void* __vftable;  // 0x00
    long uiRefCount;        // 0x08
};

// Intrusive smart pointer: one raw pointer.  src: PDB 1.10.155
struct BSTSmartPointerObjectTypeInfo
{
    BSScriptObjectTypeInfo* pPtr;
};

// The element buffer of a struct's variable array.  src: PDB 1.10.155
struct BSScriptStructVarArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Variable-name to index scatter table.  src: PDB 1.10.155
struct BSTVarNameIndexMap
{
    unsigned char pad00[8];   // 0x00
    int32_t pad08;            // 0x08
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    uint32_t uiLastFree;      // 0x14
    const void* pTerminator;  // 0x18
    unsigned char pad20[8];   // 0x20
    void* pTable;             // 0x28
};

// Type information of a script struct.  src: PDB 1.10.155
struct BSScriptStructTypeInfo
{
    const void* __vftable;                        // 0x00
    long uiRefCount;                              // 0x08
    BSFixedString sName;                          // 0x10
    BSTSmartPointerObjectTypeInfo pContainingObjTypeInfo;  // 0x18
    BSScriptStructVarArray VariablesA;            // 0x20
    BSTVarNameIndexMap VarNameIndexMap;           // 0x38
    int32_t eLinkedValid;                         // 0x68
};

// BSScript::StructTypeInfo::StructTypeInfo  src: PDB 1.10.155
BSScriptStructTypeInfo* BSScript_StructTypeInfo_ctor(BSScriptStructTypeInfo* self, const BSFixedString* asName, const BSTSmartPointerObjectTypeInfo* apContainingObjType)
{
    long* pRefCount = &self->uiRefCount;
    const void** ppVtbl = &self->__vftable;
    *pRefCount = 0;
    *ppVtbl = DAT_14307bf38;
    BSFixedString_ctor_3(&self->sName, asName);
    self->pContainingObjTypeInfo.pPtr = apContainingObjType->pPtr;
    if (apContainingObjType->pPtr != nullptr)
        _InterlockedIncrement(&apContainingObjType->pPtr->uiRefCount);
    BSTArrayHeapAllocator_ctor(&self->VariablesA.allocator);
    BSTArrayBase_ctor(&self->VariablesA.base);
    self->VarNameIndexMap.pTerminator = DAT_1438469f4;
    self->VarNameIndexMap.uiSize = 0;
    self->VarNameIndexMap.uiFree = 0;
    self->VarNameIndexMap.uiLastFree = 0;
    self->VarNameIndexMap.pTable = nullptr;
    self->eLinkedValid = 0;
    return self;
}
}   // namespace f4m_1427a6660

// @f4 0x1427a6bc0
// BSTThreadScrapFunction<BSFixedString __cdecl(void)>::~BSTThreadScrapFunction<BSFixedString __cdecl(void)>   bstscrapfunction.h:95
namespace f4m_1427a6bd0 {
void BSTThreadScrapFunction_dtor(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace f4m_1427a6bd0

// @f4 0x1427a6c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >::~CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >
namespace f4m_1427a6c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6c50

// @f4 0x1427a6c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >::~CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >
namespace f4m_1427a6c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6c70

// @f4 0x1427a6c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >::~CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >
namespace f4m_1427a6c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6c90

// @f4 0x1427a6ca0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >::~CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >
namespace f4m_1427a6cb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6cb0

// @f4 0x1427a6cc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >::~CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >
namespace f4m_1427a6cd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6cd0

// @f4 0x1427a6ce0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >::~CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >
namespace f4m_1427a6cf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6cf0

// @f4 0x1427a6d00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >::~CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >
namespace f4m_1427a6d10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6d10

// @f4 0x1427a6d20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >::~CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >
namespace f4m_1427a6d30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6d30

// @f4 0x1427a6d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >::~CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >
namespace f4m_1427a6d50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6d50

// @f4 0x1427a6d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >::~CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >
namespace f4m_1427a6d70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_10();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_10()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6d70

// @f4 0x1427a6d80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >::~CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >
namespace f4m_1427a6d90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_11();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_11()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6d90

// @f4 0x1427a6da0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >::~CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >
namespace f4m_1427a6db0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_12();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_12()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6db0

// @f4 0x1427a6dc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >::~CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >
namespace f4m_1427a6dd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_13();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_13()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6dd0

// @f4 0x1427a6de0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >::~CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >
namespace f4m_1427a6df0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_14();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_14()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6df0

// @f4 0x1427a6e00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >::~CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >
namespace f4m_1427a6e10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_15();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_15()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6e10

// @f4 0x1427a6e20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >::~CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >
namespace f4m_1427a6e30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_16();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_16()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6e30

// @f4 0x1427a6e40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >::~CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >
namespace f4m_1427a6e50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_17();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_17()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6e50

// @f4 0x1427a6e60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >::~CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >
namespace f4m_1427a6e70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_18();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_18()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6e70

// @f4 0x1427a6e80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >::~CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >
namespace f4m_1427a6e90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_19();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_19()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6e90

// @f4 0x1427a6ea0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >::~CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >
namespace f4m_1427a6eb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_20();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_20()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6eb0

// @f4 0x1427a6ec0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >::~CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >
namespace f4m_1427a6ed0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_21();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_21()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6ed0

// @f4 0x1427a6ee0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >::~CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >
namespace f4m_1427a6ef0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_22();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_22()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6ef0

// @f4 0x1427a6f00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >::~CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >
namespace f4m_1427a6f10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_23();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_23()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6f10

// @f4 0x1427a6f20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >::~CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >
namespace f4m_1427a6f30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_24();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_24()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6f30

// @f4 0x1427a6f40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >::~CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >
namespace f4m_1427a6f50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_25();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_25()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6f50

// @f4 0x1427a6f60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >::~CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >
namespace f4m_1427a6f70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_26();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_26()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6f70

// @f4 0x1427a6f80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >::~CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >
namespace f4m_1427a6f90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_27();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_27()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1427a6f90

// @f4 0x1427a7090
// BSTScrapHashMap<BSFixedString,BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount> >::operator new   bstscraphashmap.h:75
namespace f4m_1427a70a0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* BSTScrapHashMap_op_new(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_1427a70a0

// @f4 0x1427a7560
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >::`scalar deleting destructor'
namespace f4m_1427a7570 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_1ab215191a5b2d792f6892cc57f2e7a6>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_1ab21519 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_1ab21519* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_1ab21519...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_1ab21519* CachedErrorMessageImpl_1ab21519::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_1ab21519::~CachedErrorMessageImpl_1ab21519();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7570

// @f4 0x1427a75d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >::`scalar deleting destructor'
namespace f4m_1427a75e0 {
void BSFixedString_dtor(void* messageData);
void BSScript_ICachedErrorMessage_dtor(void* message);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* memory, bool aligned);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;

// src: RTTI CachedErrorMessageImpl; REASONED deleting-destructor behavior.
void* DeleteCachedErrorMessage(void* message, unsigned int flags) {
    BSFixedString_dtor(static_cast<unsigned char*>(message) + 0x10);
    BSScript_ICachedErrorMessage_dtor(message);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, message, false);
    }
    return message;
}
}   // namespace f4m_1427a75e0

// @f4 0x1427a7640
// BSScript::Internal::CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >::`scalar deleting destructor'
namespace f4m_1427a7650 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_216c63ee : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_216c63ee* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_216c63ee...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_216c63ee* CachedErrorMessageImpl_216c63ee::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_216c63ee::~CachedErrorMessageImpl_216c63ee();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7650

// @f4 0x1427a76b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >::`scalar deleting destructor'
namespace f4m_1427a76c0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_2282147843dd6ff975050bb419e25637>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_22821478 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_22821478* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_22821478...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_22821478* CachedErrorMessageImpl_22821478::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_22821478::~CachedErrorMessageImpl_22821478();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a76c0

// @f4 0x1427a7720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >::`scalar deleting destructor'
namespace f4m_1427a7730 {
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* vtable;
    void* messageContext;
    FixedString message;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

CachedErrorMessage* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(CachedErrorMessage* message, uint32_t deleteFlags)
{
    BSFixedString_dtor(&message->message);
    BSScript_ICachedErrorMessage_dtor(message);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, message, false);
    }
    return message;
}
}   // namespace f4m_1427a7730

// @f4 0x1427a7790
// BSScript::Internal::CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >::`scalar deleting destructor'
namespace f4m_1427a77a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_45e5f2e4702e33dfe0df9c61190b85ba>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_45e5f2e4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_45e5f2e4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_45e5f2e4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_45e5f2e4* CachedErrorMessageImpl_45e5f2e4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_45e5f2e4::~CachedErrorMessageImpl_45e5f2e4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a77a0

// @f4 0x1427a7800
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >::`scalar deleting destructor'
namespace f4m_1427a7810 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4c8747d988f348c15af1c28c3695be48>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4c8747d9 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4c8747d9* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4c8747d9...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4c8747d9* CachedErrorMessageImpl_4c8747d9::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4c8747d9::~CachedErrorMessageImpl_4c8747d9();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7810

// @f4 0x1427a7870
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >::`scalar deleting destructor'
namespace f4m_1427a7880 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_4d412be8a66137c852932ad039c81099>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_4d412be8 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_4d412be8* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_4d412be8...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_4d412be8* CachedErrorMessageImpl_4d412be8::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_4d412be8::~CachedErrorMessageImpl_4d412be8();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7880

// @f4 0x1427a78e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >::`scalar deleting destructor'
namespace f4m_1427a78f0 {
// Vector deleting destructor for CachedErrorMessageImpl<lambda>. // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSFixedString
{
    const char* data;
    unsigned int refCount;
    unsigned int pad;
};

// src: PDB 1.10.155
struct CachedErrorMessageImpl
{
    void* vtable;
    __int64 baseReserved;
    BSFixedString sCachedValue;
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void BSFixedString_dtor(BSFixedString* p);                    // BSFixedString::~BSFixedString
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl* p);           // ICachedErrorMessage::~ICachedErrorMessage
extern void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence); // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(unsigned char* cbuffer, void* p, bool freeMem); // MemoryManager::Deallocate

CachedErrorMessageImpl* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_2(CachedErrorMessageImpl* self, int flags)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1427a78f0

// @f4 0x1427a7950
// BSScript::Internal::CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >::`scalar deleting destructor'
namespace f4m_1427a7960 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct FixedString1427a7960 {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString1427a7960* string);

// Stand-in for BSScript::Internal::CachedErrorMessageImpl<lambda>.
struct CachedErrorMessage1427a7960 {
    void* vftable;                 // 00
    char pad08[8];
    FixedString1427a7960 message;  // 10

    CachedErrorMessage1427a7960* Internal_CachedErrorMessageImpl_scalar_deleting_destructor_3(uint32_t flags);
};
// ICachedErrorMessage destructor.
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage1427a7960* message);

// src: RTTI - BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual function slot 0: scalar deleting destructor.
CachedErrorMessage1427a7960* CachedErrorMessage1427a7960::Internal_CachedErrorMessageImpl_scalar_deleting_destructor_3(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427a7960

// @f4 0x1427a79c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >::`scalar deleting destructor'
namespace f4m_1427a79d0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_71dece7077f4cb78d95bfd5d70b34a6d>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_71dece70 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_71dece70* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_71dece70...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_71dece70* CachedErrorMessageImpl_71dece70::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_71dece70::~CachedErrorMessageImpl_71dece70();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a79d0

// @f4 0x1427a7a30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >::`scalar deleting destructor'
namespace f4m_1427a7a40 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_75b591447b162a3fe7151ea50e1b3f23>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_75b59144 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_75b59144* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_75b59144...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_75b59144* CachedErrorMessageImpl_75b59144::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_75b59144::~CachedErrorMessageImpl_75b59144();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7a40

// @f4 0x1427a7aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >::`scalar deleting destructor'
namespace f4m_1427a7ab0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_86f5c4639a23a24428b5166ae9993007>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_86f5c463 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_86f5c463* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_86f5c463...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_86f5c463* CachedErrorMessageImpl_86f5c463::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_86f5c463::~CachedErrorMessageImpl_86f5c463();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ab0

// @f4 0x1427a7b10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >::`scalar deleting destructor'
namespace f4m_1427a7b20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a2400baec1235fdf245727167c1e5776>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a2400bae : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a2400bae* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a2400bae...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a2400bae* CachedErrorMessageImpl_a2400bae::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a2400bae::~CachedErrorMessageImpl_a2400bae();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7b20

// @f4 0x1427a7b80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >::`scalar deleting destructor'
namespace f4m_1427a7b90 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_a7eab2658a19a22342af0331061b8163>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_a7eab265 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_a7eab265* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_a7eab265...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_a7eab265* CachedErrorMessageImpl_a7eab265::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_a7eab265::~CachedErrorMessageImpl_a7eab265();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7b90

// @f4 0x1427a7bf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >::`scalar deleting destructor'
namespace f4m_1427a7c00 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_af63e1f76755fad3d19db80fe8ff61a5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_af63e1f7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_af63e1f7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_af63e1f7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_af63e1f7* CachedErrorMessageImpl_af63e1f7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_af63e1f7::~CachedErrorMessageImpl_af63e1f7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7c00

// @f4 0x1427a7c60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >::`scalar deleting destructor'
namespace f4m_1427a7c70 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_aff48f6caec89405f450186898b26347>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_aff48f6c : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_aff48f6c* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_aff48f6c...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_aff48f6c* CachedErrorMessageImpl_aff48f6c::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_aff48f6c::~CachedErrorMessageImpl_aff48f6c();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7c70

// @f4 0x1427a7cd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >::`scalar deleting destructor'
namespace f4m_1427a7ce0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca150dd403904a82a6dbf37155ce2367>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca150dd4 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca150dd4* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca150dd4...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca150dd4* CachedErrorMessageImpl_ca150dd4::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca150dd4::~CachedErrorMessageImpl_ca150dd4();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ce0

// @f4 0x1427a7d40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >::`scalar deleting destructor'
namespace f4m_1427a7d50 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_ca49331d2cc52b9f965b03489a2f0e95>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_ca49331d : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_ca49331d* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_ca49331d...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_ca49331d* CachedErrorMessageImpl_ca49331d::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_ca49331d::~CachedErrorMessageImpl_ca49331d();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7d50

// @f4 0x1427a7db0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >::`scalar deleting destructor'
namespace f4m_1427a7dc0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_cd1bdde020ea07c36fdc2ff171544eb5>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_cd1bdde0 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_cd1bdde0* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_cd1bdde0...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_cd1bdde0* CachedErrorMessageImpl_cd1bdde0::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_cd1bdde0::~CachedErrorMessageImpl_cd1bdde0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7dc0

// @f4 0x1427a7e20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >::`scalar deleting destructor'
namespace f4m_1427a7e30 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d33580e7b03fb1257999455455c3c503>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d33580e7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d33580e7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d33580e7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d33580e7* CachedErrorMessageImpl_d33580e7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d33580e7::~CachedErrorMessageImpl_d33580e7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7e30

// @f4 0x1427a7e90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >::`scalar deleting destructor'
namespace f4m_1427a7ea0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_d95749bda0293c08d3cc0b7b0e246d73>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_d95749bd : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_d95749bd* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_d95749bd...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_d95749bd* CachedErrorMessageImpl_d95749bd::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_d95749bd::~CachedErrorMessageImpl_d95749bd();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ea0

// @f4 0x1427a7f00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >::`scalar deleting destructor'
namespace f4m_1427a7f10 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_dbe18e55a6256ed6c7cd3a93774ec955>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_dbe18e55 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_dbe18e55* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_dbe18e55...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_dbe18e55* CachedErrorMessageImpl_dbe18e55::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_dbe18e55::~CachedErrorMessageImpl_dbe18e55();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7f10

// @f4 0x1427a7f70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >::`scalar deleting destructor'
namespace f4m_1427a7f80 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e0106635372c160d3c8ac07fe697b203>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e0106635 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e0106635* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e0106635...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e0106635* CachedErrorMessageImpl_e0106635::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e0106635::~CachedErrorMessageImpl_e0106635();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7f80

// @f4 0x1427a7fe0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >::`scalar deleting destructor'
namespace f4m_1427a7ff0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_e8d4e30e0e52d536051cc32bac3eeaca>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_e8d4e30e : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_e8d4e30e* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_e8d4e30e...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_e8d4e30e* CachedErrorMessageImpl_e8d4e30e::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_e8d4e30e::~CachedErrorMessageImpl_e8d4e30e();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a7ff0

// @f4 0x1427a8050
// BSScript::Internal::CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >::`scalar deleting destructor'
namespace f4m_1427a8060 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_edce4f9930ddee0aee4120368aa010f0>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_edce4f99 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_edce4f99* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_edce4f99...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_edce4f99* CachedErrorMessageImpl_edce4f99::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_edce4f99::~CachedErrorMessageImpl_edce4f99();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a8060

// @f4 0x1427a80c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >::`scalar deleting destructor'
namespace f4m_1427a80d0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_f5d7b5b7 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_f5d7b5b7* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_f5d7b5b7...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_f5d7b5b7* CachedErrorMessageImpl_f5d7b5b7::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_f5d7b5b7::~CachedErrorMessageImpl_f5d7b5b7();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427a80d0

// @f4 0x1427a8180
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`
namespace f4m_1427a8190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143083228[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143083228;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a8190

// @f4 0x1427a81d0
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`
namespace f4m_1427a81e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143083228[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_143083228;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a81e0

// @f4 0x1427a8220
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil
namespace f4m_1427a8230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b5b8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_14307b5b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1427a8230

// @f4 0x1427a8270
// BSScript::LinkerProcessor::`scalar deleting destructor'
namespace f4m_1427a8280 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_LinkerProcessor_dtor(void*, int);

void* BSScript_LinkerProcessor_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSScript_LinkerProcessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427a8280

// @f4 0x1427a8380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1427a8390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427a8390

// @f4 0x1427a8790
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:209
namespace f4m_1427a87a0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_3(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1427a87a0

// @f4 0x1427a8f40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1ab215191a5b2d792f6892cc57f2e7a6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a8f50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_1ab21519_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_1ab21519_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a8f50

// @f4 0x1427a8fc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_1b434c7e9dc9658fa97fc97f1aa10ffe> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a8fd0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_1b434c7e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_2(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_1b434c7e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a8fd0

// @f4 0x1427a9040
// BSScript::Internal::CachedErrorMessageImpl<<lambda_216c63ee93f90c18ae2eb9b0ceb0da1e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9050 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_216c63ee_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_216c63ee_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9050

// @f4 0x1427a90c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2282147843dd6ff975050bb419e25637> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a90d0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);
void lambda_22821478_op_call(const ErrorFormatter* formatter, FixedString* output);
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_4(FixedString* output);
};

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_4(FixedString* output)
{
    if (message.text == EmptyMessage().text)
        lambda_22821478_op_call(formatter, &message);

    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_1427a90d0

// @f4 0x1427a9140
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2d49c3f20eef6392e512606a35c2020a> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9150 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_2d49c3f2_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_2d49c3f2_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9150

// @f4 0x1427a91c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_45e5f2e4702e33dfe0df9c61190b85ba> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a91d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_45e5f2e4_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_6(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_45e5f2e4_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a91d0

// @f4 0x1427a9240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4c8747d988f348c15af1c28c3695be48> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9250 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_4c8747d9_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_4c8747d9_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9250

// @f4 0x1427a92c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4d412be8a66137c852932ad039c81099> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a92d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_4d412be8_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_8(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_4d412be8_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a92d0

// @f4 0x1427a9340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5fc1c9001ae0709cbafcd7e84095aa10> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9350 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_5fc1c900_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_5fc1c900_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9350

// @f4 0x1427a93c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_681e88a3bb9be38d24e78de7a09841a4> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a93d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_681e88a3_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_681e88a3_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a93d0

// @f4 0x1427a9440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_71dece7077f4cb78d95bfd5d70b34a6d> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9450 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_71dece70_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_11(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_71dece70_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9450

// @f4 0x1427a94c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_75b591447b162a3fe7151ea50e1b3f23> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a94d0 {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor(FixedString* destination, const char* text);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);
void lambda_75b59144_op_call(const ErrorFormatter* formatter, FixedString* output);
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    const ErrorFormatter* formatter;
    FixedString message;

    FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_12(FixedString* output);
};

FixedString* CachedErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_12(FixedString* output)
{
    if (message.text == EmptyMessage().text)
        lambda_75b59144_op_call(formatter, &message);

    return BSFixedString_op_assign(output, &message);
}
}   // namespace f4m_1427a94d0

// @f4 0x1427a9540
// BSScript::Internal::CachedErrorMessageImpl<<lambda_86f5c4639a23a24428b5166ae9993007> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9550 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_86f5c463_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_13(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_86f5c463_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9550

// @f4 0x1427a95c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a2400baec1235fdf245727167c1e5776> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a95d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_a2400bae_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_14(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_a2400bae_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a95d0

// @f4 0x1427a9640
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a7eab2658a19a22342af0331061b8163> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9650 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_a7eab265_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_15(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_a7eab265_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9650

// @f4 0x1427a96c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_af63e1f76755fad3d19db80fe8ff61a5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a96d0 {
// The error object this cache reads its message parts from. Only the members this function
// touches are named; the rest of its layout is unknown.
struct ErrorInfo {
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
};

// A lazily formatted script error message. src: RTTI
// (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript, virtual function slot 1).
struct CachedErrorMessageImpl {
    void* m_unk00;                 // +0x00
    ErrorInfo* m_errorInfo;        // +0x08 the error whose parts fill the message
    BSFixedString m_message;       // +0x10 cached message text
};

extern uint32_t DAT_1458d4178;     // guard for the shared empty-string sentinel
extern BSFixedString DAT_1458d4170;  // the empty string every fresh cache starts from
extern const char DAT_142c4bb83;   // ""
extern "C" void QEmptyString_2_destroy_empty();   // release of the sentinel at exit

BSFixedString* BSFixedString_ctor(BSFixedString* self, const char* text);
int atexit_f(void (*fn)());
void lambda_af63e1f7_op_call(ErrorInfo* info, BSFixedString* result);
BSFixedString* BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* source);

// Returns the cached warning text, formatting it on first use, and copies it to the caller's string.
BSFixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_16(CachedErrorMessageImpl* self, BSFixedString* result)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    if (self->m_message.pData == DAT_1458d4170.pData)
        lambda_af63e1f7_op_call(self->m_errorInfo, &self->m_message);
    return BSFixedString_op_assign(result, &self->m_message);
}
}   // namespace f4m_1427a96d0

// @f4 0x1427a9740
// BSScript::Internal::CachedErrorMessageImpl<<lambda_aff48f6caec89405f450186898b26347> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9750 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_aff48f6c_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_17(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_aff48f6c_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9750

// @f4 0x1427a97c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca150dd403904a82a6dbf37155ce2367> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a97d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ca150dd4_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_18(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ca150dd4_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a97d0

// @f4 0x1427a9840
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ca49331d2cc52b9f965b03489a2f0e95> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9850 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ca49331d_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_19(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ca49331d_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9850

// @f4 0x1427a98c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cd1bdde020ea07c36fdc2ff171544eb5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a98d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_cd1bdde0_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_20(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_cd1bdde0_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a98d0

// @f4 0x1427a9940
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d33580e7b03fb1257999455455c3c503> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9950 {
// BSScript error-message plumbing.  src: RTTI
// ICachedErrorMessage@BSScript is the abstract base every cached error message derives from.

struct BSFixedString
{
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

// Context the error text is formatted from.  src: RTTI (class key)
struct CachedErrorSource;

class ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out) = 0;
};

// Holds a formatter's context and the message it produced the first time it ran.
// src: RTTI (?$CachedErrorMessageImpl@V<lambda_...>@@@Internal@BSScript)
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    virtual BSFixedString& GetErrorMessage(BSFixedString& out);

    CachedErrorSource* source;   // +0x08
    BSFixedString message;       // +0x10
};

extern BSFixedString DAT_1458d4170;   // the interned empty string every message is compared against
extern uint32_t DAT_1458d4178;        // set once DAT_1458d4170 has been built

void QEmptyString_2_destroy_empty();                 // releases the interned empty string at shutdown
void BSFixedString_ctor(BSFixedString* text, const char* chars);
int atexit_f(void (*release)());
void lambda_d33580e7_op_call(CachedErrorSource* source, BSFixedString& out);
BSFixedString& BSFixedString_op_assign(BSFixedString& dst, const BSFixedString& src);

// Builds the error text once, then hands back the cached copy.  src: symbol CachedErrorMessageImpl_GetErrorMessage
BSFixedString& CachedErrorMessageImpl::GetErrorMessage(BSFixedString& out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (message == DAT_1458d4170)
        lambda_d33580e7_op_call(source, message);

    return BSFixedString_op_assign(out, message);
}
}   // namespace f4m_1427a9950

// @f4 0x1427a99c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_d95749bda0293c08d3cc0b7b0e246d73> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a99d0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_d95749bd_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_21(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_d95749bd_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a99d0

// @f4 0x1427a9a40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_dbe18e55a6256ed6c7cd3a93774ec955> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9a50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_dbe18e55_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_22(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_dbe18e55_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9a50

// @f4 0x1427a9ac0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e0106635372c160d3c8ac07fe697b203> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9ad0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_e0106635_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_23(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_e0106635_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9ad0

// @f4 0x1427a9b40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_e8d4e30e0e52d536051cc32bac3eeaca> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9b50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_e8d4e30e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_24(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_e8d4e30e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9b50

// @f4 0x1427a9bc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_edce4f9930ddee0aee4120368aa010f0> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9bd0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_edce4f99_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_25(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_edce4f99_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9bd0

// @f4 0x1427a9c40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f5d7b5b7b64384a8f89a3ceaff2862d3> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427a9c50 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f5d7b5b7_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_26(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f5d7b5b7_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427a9c50

// @f4 0x1427a9d90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:236
namespace f4m_1427a9da0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_3(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_3(BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_StructTypeInfoBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1427a9da0

// @f4 0x1427a9df0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:236
namespace f4m_1427a9e00 {
namespace BSStringPool { class Entry; }

class BSFixedString {
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefPolicy> class BSTSmartPointer {
    T* ptr;
};

namespace BSScript {
class IFunction;
class TypeInfo {
    uintptr_t typeAndFlags;
};

class PropertyTypeInfo {
    enum Permissions : int;
    BSFixedString parentObjectName;
    BSFixedString propertyName;
    TypeInfo type;
    Permissions permissions;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
    BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
    unsigned autoVarIndex;
    unsigned userFlags;
    BSFixedString docString;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> class BSTScatterTableScrapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BSScript::PropertyTypeInfo,
                             BSTScatterTableDefaultKVStorage> PropertyEntry;
typedef BSTScatterTableTraits<BSFixedString, BSScript::PropertyTypeInfo,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<PropertyEntry>, 8> PropertyTraits;

// src: PC_PDB_2019 0x1427a9e00
template <> PropertyEntry* BSTScatterTableKernel<PropertyTraits>::GetNewEntry(PropertyEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1427a9e00

// @f4 0x1427a9f10
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::HandleUnderflow   bstbtree.h:800
namespace f4m_1427a9f20 {
struct ScriptStringEntry;
struct ScriptStringKey { ScriptStringEntry *entry; };

struct ScriptStringTreeNode {
    ScriptStringKey entries[6];
    ScriptStringTreeNode *branches[7];
    unsigned count;

    void copy(unsigned dest, const ScriptStringTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(ScriptStringKey) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(ScriptStringTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct ScriptStringTree {
    void *storage;
    unsigned size;
    ScriptStringTreeNode *root;
    ScriptStringTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the script string search tree.
    void BSTBTreePolicy_HandleUnderflow(ScriptStringTreeNode *parent, ScriptStringTreeNode *node, unsigned &underflow, unsigned index);
};

void ScriptStringTree::BSTBTreePolicy_HandleUnderflow(ScriptStringTreeNode *parent, ScriptStringTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        ScriptStringTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 2) / 2;
        node->copy(2, parent, index, 1);
        node->branches[3] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 3, (transfer - 1) * sizeof(ScriptStringKey),
                         right->entries, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(node->branches + 4, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(ScriptStringKey),
                         right->entries + transfer, remain * sizeof(ScriptStringKey));
                memmove_s(right->branches + 1, remain * sizeof(ScriptStringTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(ScriptStringTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 2;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(3, right, 0, 3);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(ScriptStringKey),
                         parent->entries + index + 1, (count - index) * sizeof(ScriptStringKey));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(ScriptStringTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(ScriptStringTreeNode *));
            }
            parent->count = count;
            node->count = 6;
            underflow = count < 3;
        }
    } else {
        --index;
        ScriptStringTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 2) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 2);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(ScriptStringKey),
                         left->entries + firstMoved, (transfer - 1) * sizeof(ScriptStringKey));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(ScriptStringTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(ScriptStringTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 2;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(3, parent, index, 1);
            left->copy(4, node, 0, 2);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 6;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 3;
        }
    }
}
}   // namespace f4m_1427a9f20

// @f4 0x1427aaa00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:916
namespace f4m_1427aaa10 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_4(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_9(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1427aaa10

// @f4 0x1427ab5d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BS   bstscattertable.h:370
namespace f4m_1427ab5e0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1427ab5e0

// @f4 0x1427ab720
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSScript::PropertyTypeInfo,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:370
namespace f4m_1427ab730 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _1427ab730_Entry {
    uint64_t key;
    uint8_t data[0x40];
    _1427ab730_Entry* next;
};


class _1427ab730_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _1427ab730_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_1427ab730_Entry* entries, uint32_t hash, const _1427ab730_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _1427ab730_Table::InsertEntry(_1427ab730_Entry* entries, uint32_t hash, const _1427ab730_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _1427ab730_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _1427ab730_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _1427ab730_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC(&bh, slot->key, 0);
        _1427ab730_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _1427ab730_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1427ab730

// @f4 0x1427abb30
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFi   bstscattertable.h:1077
namespace f4m_1427abb40 {
struct HashMap_1427abb40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1427abb40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_1427abb40* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_1427abb40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_1427abb40

// @f4 0x1427abf00
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427abf10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_1430834f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_1430834f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427abf10

// @f4 0x1427abf80
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427abf90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083578;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143083578;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427abf90

// @f4 0x1427ac000
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac010 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083538;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143083538;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1427ac010

// @f4 0x1427ac080
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_193429bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda193429bcFuncImpl
{
    virtual Lambda193429bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda193429bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda193429bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda193429bcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac090

// @f4 0x1427ac0e0
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac0f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_42508bb0...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda42508bb0FuncImpl
{
    virtual Lambda42508bb0FuncImpl* _Copy(void* where) = 0;
    virtual Lambda42508bb0FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda42508bb0FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda42508bb0FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac0f0

// @f4 0x1427ac140
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac150 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba854661...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaba854661FuncImpl
{
    virtual Lambdaba854661FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba854661FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba854661FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba854661FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1427ac150

// @f4 0x1427ac1a0
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac1b0 {
void lambda_193429bc_op_call(void*, void*);

void* std_Func_impl_Do_call(void* apArg1, void* apArg2)
{
    lambda_193429bc_op_call(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1427ac1b0

// @f4 0x1427ac1c0
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac1d0 {
void lambda_42508bb0_op_call(void*, void*);

void* std_Func_impl_Do_call_2(void* apArg1, void* apArg2)
{
    lambda_42508bb0_op_call(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1427ac1d0

// @f4 0x1427ac1e0
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac1f0 {
class PinnedArrayAllocator;
void BSScript_LinkerProcessor_ConvertVariableType(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void std_Func_impl_Do_call_3();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::std_Func_impl_Do_call_3()
{
    BSScript_LinkerProcessor_ConvertVariableType(allocator);
}
}   // namespace f4m_1427ac1f0

// @f4 0x1427ac1f0
// std::_Callable_base<<lambda_193429bc9a476f2b0613b82566cacb70>,0>::_Get   xrefwrap:326
namespace f4m_1427ac200 {
struct Holder;

Holder* std_Callable_base_Get(Holder* self)
{
    return self;
}
}   // namespace f4m_1427ac200

// @f4 0x1427ac200
// std::_Callable_base<<lambda_193429bc9a476f2b0613b82566cacb70>,0>::_Get   xrefwrap:321
namespace f4m_1427ac210 {
// std_Callable_base_Get_2: hands its argument back unchanged.
void* std_Callable_base_Get_2(void* self)
{
    return self;
}
}   // namespace f4m_1427ac210

// @f4 0x1427ac210
// std::_Callable_base<<lambda_42508bb0ea655875a10b84da51e7510d>,0>::_Get   xrefwrap:326
namespace f4m_1427ac220 {
void* std_Callable_base_Get_3(void* self) {
    return self;
}
}   // namespace f4m_1427ac220

// @f4 0x1427ac220
// std::_Callable_base<<lambda_42508bb0ea655875a10b84da51e7510d>,0>::_Get   xrefwrap:321
namespace f4m_1427ac230 {
void* std_Callable_base_Get_4(void* self) {
    return self;
}
}   // namespace f4m_1427ac230

// @f4 0x1427ac230
// std::_Callable_base<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>::_Get   xrefwrap:326
namespace f4m_1427ac240 {
// std_Callable_base_Get_5: hands its argument back unchanged.
void* std_Callable_base_Get_5(void* self)
{
    return self;
}
}   // namespace f4m_1427ac240

// @f4 0x1427ac240
// std::_Callable_base<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>::_Get   xrefwrap:321
namespace f4m_1427ac250 {
void* std_Callable_base_Get_6(void* self) {
    return self;
}
}   // namespace f4m_1427ac250

// @f4 0x1427ac250
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac260

// @f4 0x1427ac260
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac270

// @f4 0x1427ac270
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac280 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427ac280

// @f4 0x1427ac290
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac2a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_1430834f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_1430834f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427ac2a0

// @f4 0x1427ac310
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac320 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083578;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143083578;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427ac320

// @f4 0x1427ac390
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac3a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083538;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_ba854661_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143083538;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1427ac3a0

// @f4 0x1427ac420
// std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac430 {
// src: reasoned name

extern unsigned char DAT_1438c31c0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438c31c0;
}
}   // namespace f4m_1427ac430

// @f4 0x1427ac430
// std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_   functional:239
namespace f4m_1427ac440 {
// src: reasoned name

extern unsigned char DAT_1438c3240[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438c3240;
}
}   // namespace f4m_1427ac440

// @f4 0x1427ac440
// std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   functional:239
namespace f4m_1427ac450 {
// src: reasoned name

extern unsigned char DAT_1438c3200[];

void* std_Func_impl_Target_type_3()
{
    return DAT_1438c3200;
}
}   // namespace f4m_1427ac450

// @f4 0x1427ac480
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   bstscrapstlallocator.h:105
namespace f4m_1427ac490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427ac490

// @f4 0x1427ac4d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   bstscrapstlallocator.h:105
namespace f4m_1427ac4e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427ac4e0

// @f4 0x1427ac520
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,st   bstscrapstlallocator.h:105
namespace f4m_1427ac530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1427ac530

// @f4 0x1427ac5f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_193429bc9a476f2b0613b82566cacb70>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   bstscrapstlallocator.h:114
namespace f4m_1427ac600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1427ac600

// @f4 0x1427ac640
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_42508bb0ea655875a10b84da51e7510d>,0>,BSTThreadScrapSTLAllocator<void>,BSFixedString,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_   bstscrapstlallocator.h:114
namespace f4m_1427ac650 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1427ac650

// @f4 0x1427ac690
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ba8546611bc871ec2a1ca3d14ab7b49a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSFixedString const &,BSScript::TypeInfo &,std::_Nil,st   bstscrapstlallocator.h:114
namespace f4m_1427ac6a0 {
struct MemoryManager;
struct Heap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
Heap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(Heap* heap, void* allocation);

struct HeapAllocator
{
    void BSTThreadScrapSTLAllocator_deallocate_3(void* allocation);
};

void HeapAllocator::BSTThreadScrapSTLAllocator_deallocate_3(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Heap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Deallocate(heap, allocation);
}
}   // namespace f4m_1427ac6a0

// @f4 0x142b495d0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sBoolTypeC''   bsscriptlinkerprocessor.cpp:32
namespace f4m_142b495e0 {
class BSFixedString;

extern BSFixedString sBoolTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sBoolTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sBoolTypeC()
{
    BSFixedString_ctor(&sBoolTypeC_f, "BOOL");
    atexit_f(BSScript_destroy_sBoolTypeC);
}
}   // namespace f4m_142b495e0

// @f4 0x142b49630
// BSScript::`anonymous namespace'::`dynamic initializer for 'sFloatTypeC''   bsscriptlinkerprocessor.cpp:31
namespace f4m_142b49640 {
class BSFixedString;

extern BSFixedString sFloatTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sFloatTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sFloatTypeC()
{
    BSFixedString_ctor(&sFloatTypeC_f, "FLOAT");
    atexit_f(BSScript_destroy_sFloatTypeC);
}
}   // namespace f4m_142b49640

// @f4 0x142b49660
// BSScript::`anonymous namespace'::`dynamic initializer for 'sIntTypeC''   bsscriptlinkerprocessor.cpp:30
namespace f4m_142b49670 {
extern unsigned char sIntTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sIntTypeC();

void BSScript_init_sIntTypeC()
{
    BSFixedString_ctor(sIntTypeC_f, "INT");
    atexit_f(BSScript_destroy_sIntTypeC);
}
}   // namespace f4m_142b49670

// @f4 0x142b49690
// BSScript::`anonymous namespace'::`dynamic initializer for 'sNoneTypeC''   bsscriptlinkerprocessor.cpp:28
namespace f4m_142b496a0 {
class BSFixedString;

extern BSFixedString sNoneTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sNoneTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sNoneTypeC()
{
    BSFixedString_ctor(&sNoneTypeC_f, "NONE");
    atexit_f(BSScript_destroy_sNoneTypeC);
}
}   // namespace f4m_142b496a0

// @f4 0x142b496c0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sPropertyAutoArg1C''   bsscriptlinkerprocessor.cpp:35
namespace f4m_142b496d0 {
class BSFixedString;

extern BSFixedString sPropertyAutoArg1C_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_destroy_sPropertyAutoArg1C();

// src: The initializer's string literal supplies the name.
void InitializeArg1FixedString()
{
    BSFixedString_ctor(&sPropertyAutoArg1C_f, "arg1");
    atexit_f(BSScript_destroy_sPropertyAutoArg1C);
}
}   // namespace f4m_142b496d0

// @f4 0x142b49750
// BSScript::`anonymous namespace'::`dynamic initializer for 'sStringTypeC''   bsscriptlinkerprocessor.cpp:29
namespace f4m_142b49760 {
class BSFixedString;

extern BSFixedString sStringTypeC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_destroy_sStringTypeC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sStringTypeC()
{
    BSFixedString_ctor(&sStringTypeC_f, "STRING");
    atexit_f(BSScript_destroy_sStringTypeC);
}
}   // namespace f4m_142b49760

// @f4 0x142b497b0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sVarTypeC''   bsscriptlinkerprocessor.cpp:33
namespace f4m_142b497c0 {
extern unsigned char sVarTypeC_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSScript_destroy_sVarTypeC();

void BSScript_init_sVarTypeC()
{
    BSFixedString_ctor(sVarTypeC_f, "VAR");
    atexit_f(BSScript_destroy_sVarTypeC);
}
}   // namespace f4m_142b497c0

// @f4 0x142c07d20
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sBoolTypeC''
namespace f4m_142c07d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBoolTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sBoolTypeC() { BSFixedString_dtor(&sBoolTypeC_f); }
}   // namespace f4m_142c07d30

// @f4 0x142c07d40
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sFloatTypeC''
namespace f4m_142c07d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFloatTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sFloatTypeC() { BSFixedString_dtor(&sFloatTypeC_f); }
}   // namespace f4m_142c07d50

// @f4 0x142c07d50
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sIntTypeC''
namespace f4m_142c07d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sIntTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sIntTypeC() { BSFixedString_dtor(&sIntTypeC_f); }
}   // namespace f4m_142c07d60

// @f4 0x142c07d60
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sNoneTypeC''
namespace f4m_142c07d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sNoneTypeC() { BSFixedString_dtor(&sNoneTypeC_f); }
}   // namespace f4m_142c07d70

// @f4 0x142c07d70
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sPropertyAutoArg1C''
namespace f4m_142c07d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sPropertyAutoArg1C_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sPropertyAutoArg1C() { BSFixedString_dtor(&sPropertyAutoArg1C_f); }
}   // namespace f4m_142c07d80

// @f4 0x142c07da0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sStringTypeC''
namespace f4m_142c07db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStringTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sStringTypeC() { BSFixedString_dtor(&sStringTypeC_f); }
}   // namespace f4m_142c07db0

// @f4 0x142c07dc0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sVarTypeC''
namespace f4m_142c07dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sVarTypeC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sVarTypeC() { BSFixedString_dtor(&sVarTypeC_f); }
}   // namespace f4m_142c07dd0
