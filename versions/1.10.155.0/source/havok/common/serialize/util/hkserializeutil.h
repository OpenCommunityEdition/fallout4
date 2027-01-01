#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/common/serialize/util/hkstructurelayout.h"
#include "havok/havokenums.h"

class hkClassNameRegistry;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT> struct hkHandle;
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ErrorDetails);
    ErrorDetails() : id(ERRORID_NONE) {}
    void raiseError(ErrorID errorId, const char *message) {
        if (id == ERRORID_NONE) {
            id = errorId;
            defaultMessage = message;
        }
    }

    hkEnum<ErrorID, int> id;
    hkStringPtr defaultMessage;
};

enum SaveOptionBits {
    SAVE_DEFAULT,
    SAVE_TEXT_FORMAT,
    SAVE_SERIALIZE_IGNORED_MEMBERS,
    SAVE_WRITE_ATTRIBUTES = 4,
    SAVE_CONCISE = 8,
};

struct SaveOptions : public hkFlags<hkSerializeUtil::SaveOptionBits, int> {
    SaveOptions(hkSerializeUtil::SaveOptionBits b) : hkFlags<hkSerializeUtil::SaveOptionBits, int>(b) {}
    hkSerializeUtil::SaveOptions &useText(unsigned int);
    hkSerializeUtil::SaveOptions &useBinary(unsigned int);
    hkSerializeUtil::SaveOptions &useConcise(unsigned int);
};

enum LoadOptionBits {
    LOAD_DEFAULT,
    LOAD_FAIL_IF_VERSIONING,
    LOAD_FORCED,
};

struct LoadOptions : public hkFlags<hkSerializeUtil::LoadOptionBits, int> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LoadOptions);
    LoadOptions(hkSerializeUtil::LoadOptionBits b) : hkFlags<hkSerializeUtil::LoadOptionBits, int>(b), m_classNameReg(0), m_typeInfoReg(0) {

    }

    hkSerializeUtil::LoadOptions &useClassNameRegistry(const hkClassNameRegistry *);
    hkSerializeUtil::LoadOptions &useTypeInfoRegistry(const hkTypeInfoRegistry *useTypeInfo) {
        m_typeInfoReg = useTypeInfo;
        return *this;
    }

    const hkClassNameRegistry *getClassNameRegistry() const;
    const hkTypeInfoRegistry *getTypeInfoRegistry() const;
protected:
    const hkClassNameRegistry *m_classNameReg;
    const hkTypeInfoRegistry *m_typeInfoReg;
};

struct FormatDetails {
    typedef hkHandle<int, -1, hkSerializeUtil::FormatDetails> PredicateResult;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FormatDetails);
    bool supportsPredicates() const;
    bool supportsPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> predicate) const {
        return predicate < m_maxPredicateId;
    }

    hkHandle<int, -1, hkSerializeUtil::FormatDetails> verifiesPredicate(hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>) const;
    hkEnum<hkSerializeUtil::FormatType, int> m_formatType;
    int m_formatVersion;
    hkStringPtr m_version;
    hkStructureLayout::LayoutRules m_layoutRules;
    hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> m_maxPredicateId;
    hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

}  // namespace hkSerializeUtil
