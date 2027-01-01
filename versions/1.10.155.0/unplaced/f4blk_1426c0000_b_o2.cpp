#include "f4_common.h"
#include <stdint.h>
#include <vector>


// 1.10.163: 0x1426cb070
namespace f4m_1426cb070 {
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template<size_t N> struct MappingString {
    char *first, *last, *limit;
    size_t length;
    char local[N];
};
struct Publisher { uint64_t details[12]; };
struct Entitlement { uint64_t details[154]; };
struct EntitlementsType { enum Status { kUnknown }; };
struct BaseMapping {
    EntitlementsType::Status status;
    Publisher publisher;
    Entitlement entitlement;
    MappingString<40> buid;
    unsigned entitlementMappingID;
    MappingString<40> creationDate, modifyDate;
    MappingString<240> annotation;
};
template<class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> FUN_142606550(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool FUN_1426c8f90(const Conversion*, const char*, Optional<EntitlementsType::Status,1> (*)(const char*), EntitlementsType::Status&, bool);
extern int FUN_14269fb10(const ElementNode*, const char*, const ElementNode**);
extern bool FUN_1426cb430(const ElementNode*, Publisher*, const char*, BNetError*, ErrorMessage*);
extern int FUN_1426a0030(const ElementNode*, const char*, JsonSubString*);
extern void FUN_1426a1070(const JsonSubString*, MappingString<40>*);
extern void FUN_1426629d0(const JsonSubString*, MappingString<40>*);
extern bool FUN_1426de910(const Conversion*, const char*, unsigned&, bool);
extern void FUN_1426c9530(const JsonSubString*, MappingString<240>*);
extern bool FUN_1426cb540(const ElementNode*, Entitlement*, BNetError*, ErrorMessage*);
extern ErrorMessage* FUN_142694bc0(ErrorMessage*, const char*, ...);
static inline bool missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    FUN_142694bc0(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
    return false;
}

// src: STRING "ConvertBaseMapping"
bool ConvertBaseMapping(const ElementNode* node, BaseMapping& mapping, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertBaseMapping";
    Conversion convertID;
    {
        Conversion convertEnum = {name, node, &result, &errors};
        convertID = convertEnum;
        if (!FUN_1426c8f90(&convertEnum, "status", FUN_142606550, mapping.status, false))
            return false;
    }
    const ElementNode* child;
    {
        if (!FUN_14269fb10(node, "publisher", &child)) {
            if (!FUN_1426cb430(child, &mapping.publisher, "publisherID", &result, &errors))
                return false;
        } else {
            return missing(errors, result, name, "publisher");
        }
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "creationDate", &value))
            FUN_1426a1070(&value, &mapping.creationDate);
        else
            return missing(errors, result, name, "creationDate");
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "modifyDate", &value))
            FUN_1426a1070(&value, &mapping.modifyDate);
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "buid", &value))
            FUN_1426629d0(&value, &mapping.buid);
        else
            return missing(errors, result, name, "buid");
    }
    if (!FUN_1426de910(&convertID, "entitlementMappingID", mapping.entitlementMappingID, false))
        return false;
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "annotation", &value))
            FUN_1426c9530(&value, &mapping.annotation);
    }
    if (!FUN_14269fb10(node, "entitlement", &child))
        FUN_1426cb540(child, &mapping.entitlement, &result, &errors);
    else
        missing(errors, result, name, "entitlement");
    result = kSuccess;
    return true;
}
}
}   // namespace f4m_1426cb070

// 1.10.163: 0x1426cbeb0
namespace f4m_1426cbeb0 {
struct _1426cbeb0_Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_1425c2090(_1426cbeb0_Holder* self, size_t n);
extern "C" void __fastcall FUN_1425c2130(_1426cbeb0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbeb0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425c2090(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_1425c2130(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426cbeb0

// 1.10.163: 0x1426cbfa0
namespace f4m_1426cbfa0 {
struct _1426cbfa0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142626b60(_1426cbfa0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142626cf0(_1426cbfa0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426cbfa0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142626cf0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426cbfa0
