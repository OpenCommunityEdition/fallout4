#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/havokenums.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

class hkClassNameRegistry;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class T, int U, class V> struct hkHandle;
namespace hkSerializeUtil { struct FormatDetails; struct LoadOptions; struct SaveOptions; }

namespace hkSerializeUtil {

struct ErrorDetails {
    enum ErrorID {
        ERRORID_NONE,
        ERRORID_READ_FAILED,
        ERRORID_UNSUPPORTED_FORMAT,
        ERRORID_PACKFILE_PLATFORM,
        ERRORID_VERSIONING_FAILED,
        ERRORID_NONHEAP_OBJECT,
        ERRORID_LOAD_FAILED,
        ERRORID_DEPRECATED_NOT_INITIALIZED,
        ERRORID_MAX_ID,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ErrorDetails();
    void raiseError(hkSerializeUtil::ErrorDetails::ErrorID, const char *);
    hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int> id;  // 0x0
    hkStringPtr defaultMessage;  // 0x8
};

enum SaveOptionBits {
    SAVE_DEFAULT,
    SAVE_TEXT_FORMAT,
    SAVE_SERIALIZE_IGNORED_MEMBERS,
    SAVE_WRITE_ATTRIBUTES = 4,
    SAVE_CONCISE = 8,
};

struct SaveOptions : public hkFlags<hkSerializeUtil::SaveOptionBits, int> {
    SaveOptions(hkSerializeUtil::SaveOptionBits b);
    hkSerializeUtil::SaveOptions & useText(unsigned int);
    hkSerializeUtil::SaveOptions & useBinary(unsigned int);
    hkSerializeUtil::SaveOptions & useConcise(unsigned int);
};

enum LoadOptionBits {
    LOAD_DEFAULT,
    LOAD_FAIL_IF_VERSIONING,
    LOAD_FORCED,
};

struct LoadOptions : public hkFlags<hkSerializeUtil::LoadOptionBits, int> {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    LoadOptions(hkSerializeUtil::LoadOptionBits b);
    hkSerializeUtil::LoadOptions & useClassNameRegistry(const hkClassNameRegistry *);
    hkSerializeUtil::LoadOptions & useTypeInfoRegistry(const hkTypeInfoRegistry *);
    const hkClassNameRegistry * getClassNameRegistry() const;
    const hkTypeInfoRegistry * getTypeInfoRegistry() const;
protected:
    const hkClassNameRegistry * m_classNameReg;  // 0x8
    const hkTypeInfoRegistry * m_typeInfoReg;  // 0x10
};

struct FormatDetails {
    typedef hkHandle<int, -1, hkSerializeUtil::FormatDetails> PredicateResult;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    bool supportsPredicates() const;
    bool supportsPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>) const;
    hkHandle<int, -1, hkSerializeUtil::FormatDetails> verifiesPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>) const;
    hkEnum<hkSerializeUtil::FormatType, int> m_formatType;  // 0x0
    int m_formatVersion;  // 0x4
    hkStringPtr m_version;  // 0x8
    hkStructureLayout::LayoutRules m_layoutRules;  // 0x10
    hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> m_maxPredicateId;  // 0x14
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x18
};

}  // namespace hkSerializeUtil
