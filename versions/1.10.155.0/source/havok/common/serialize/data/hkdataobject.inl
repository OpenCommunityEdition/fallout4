#pragma once

inline hkDataClass::hkDataClass(hkDataClassImpl *impl) : m_impl(impl) {}

inline hkDataClass::~hkDataClass() {}

inline const char *hkDataClass::getName() const {
    return m_impl->getName();
}

inline int hkDataClass::getVersion() const {
    return m_impl->getVersion();
}

inline hkDataClass hkDataClass::getParent() const {
    return hkDataClass(m_impl->getParent());
}

inline const hkDataWorld *hkDataClass::getWorld() const {
    return m_impl->getWorld();
}

inline hkBool hkDataClass::isSuperClass(const hkDataClass &k) const {
    return m_impl->isSuperClass(k.m_impl);
}

inline int hkDataClass::getNumDeclaredMembers() const {
    return m_impl->getNumDeclaredMembers();
}

inline void hkDataClass::getDeclaredMemberInfo(int i, hkDataClass_MemberInfo &info) const {
    m_impl->getDeclaredMemberInfo(i, info);
}

inline int hkDataClass::getDeclaredMemberIndexByName(const char *name) const {
    return m_impl->getDeclaredMemberIndexByName(name);
}

inline void hkDataClass::getMemberInfo(int i, hkDataClass_MemberInfo &info) const {
    m_impl->getMemberInfo(i, info);
}

inline int hkDataClass::getNumMembers() const {
    return m_impl->getNumMembers();
}

inline int hkDataClass::getMemberIndexByName(const char *name) const {
    return m_impl->getMemberIndexByName(name);
}

inline void hkDataClass::getAllMemberInfo(hkArrayBase<hkDataClass_MemberInfo> &infos) const {
    m_impl->getAllMemberInfo(infos);
}

inline hkDataObject::hkDataObject() : m_impl(0) {}

inline hkDataObject::hkDataObject(hkDataObjectImpl *impl) : m_impl(impl) {
    if (m_impl) {
        m_impl->addExternalReference();
    }
}

inline hkDataObject::hkDataObject(const hkDataObject &other) : m_impl(other.m_impl) {
    if (m_impl) {
        m_impl->addExternalReference();
    }
}

inline void hkDataObject::operator=(const hkDataObject &other) {
    if (other.m_impl) {
        other.m_impl->addExternalReference();
    }
    if (m_impl) {
        m_impl->removeExternalReference();
    }
    m_impl = other.m_impl;
}

inline bool hkDataObject::operator==(const hkDataObject &other) {
    const hkDataObject_Handle a = getHandle();
    const hkDataObject_Handle b = other.getHandle();
    return a == b;
}

inline bool hkDataObject::operator!=(const hkDataObject &other) {
    return !(*this == other);
}

inline hkDataObject::~hkDataObject() {
    if (m_impl) {
        m_impl->removeExternalReference();
    }
}

inline hkDataObject_Handle hkDataObject::getHandle() const {
    hkDataObject_Handle nullHandle = {0, 0};
    return m_impl ? m_impl->getHandle() : nullHandle;
}

inline const hkDataClass hkDataObject::getClass() const {
    return hkDataClass(const_cast<hkDataClassImpl *>(m_impl->getClass()));
}

inline hkDataObject_Value hkDataObject::operator[](const char *name) {
    return m_impl->accessByName(name);
}

inline const hkDataObject_Value hkDataObject::operator[](const char *name) const {
    return m_impl->accessByName(name);
}

inline int hkDataObject::getMemberIterator() const {
    return m_impl->getMemberIterator();
}

inline unsigned int hkDataObject::isValid(int it) const {
    return m_impl->isValid(it);
}

inline int hkDataObject::getNextMember(int it) const {
    return m_impl->getNextMember(it);
}

inline const char *hkDataObject::getMemberName(int it) const {
    return m_impl->getMemberName(it);
}

inline const hkDataObject_Value hkDataObject::getMemberValue(int it) const {
    return m_impl->getMemberValue(it);
}

inline unsigned int hkDataObject::hasMember(const char *name) const {
    return m_impl->hasMember(name);
}

inline void hkDataObject::destroy() {
    m_impl->destroy();
}

inline void hkDataObject::destroyMember(const char *name) {
    m_impl->destroyMember(name);
}

inline void hkDataObject::getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle *> &handles) const {
    m_impl->getAllMemberHandles(handles);
}

inline __int64 hkDataObject_Value::asInt64() const {
    return m_impl->asInt(m_handle);
}

inline int hkDataObject_Value::asInt() const {
    return static_cast<int>(m_impl->asInt(m_handle));
}

inline hkDataArray hkDataObject_Value::asArray() const {
    return hkDataArray(m_impl->asArray(m_handle));
}

inline const float *hkDataObject_Value::asVec(int n) const {
    return m_impl->asVec(m_handle, n);
}

inline const char *hkDataObject_Value::asString() const {
    return m_impl->asString(m_handle);
}

inline hkDataObject hkDataObject_Value::asObject() const {
    return hkDataObject(m_impl->asObject(m_handle));
}

inline float hkDataObject_Value::asReal() const {
    return m_impl->asReal(m_handle);
}

inline void hkDataObject_Value::operator=(int v) {
    m_impl->assign(m_handle, v);
}

inline void hkDataObject_Value::operator=(const hkDataObjectImpl *v) {
    m_impl->assign(m_handle, const_cast<hkDataObjectImpl *>(v));
}

inline void hkDataObject_Value::operator=(const hkDataObject &v) {
    m_impl->assign(m_handle, const_cast<hkDataObjectImpl *>(v.getImplementation()));
}

inline void hkDataObject_Value::setNull() {
    m_impl->assign(m_handle, 0);
}

inline void hkDataObject_Value::operator=(const hkDataArray &v) {
    m_impl->assign(m_handle, const_cast<hkDataArrayImpl *>(v.getImplementation()));
}

inline void hkDataObject_Value::operator=(__int64 v) {
    m_impl->assign(m_handle, v);
}

inline void hkDataObject_Value::operator=(float v) {
    m_impl->assign(m_handle, v);
}

inline void hkDataObject_Value::operator=(hkHalf v) {
    m_impl->assign(m_handle, v);
}

inline void hkDataObject_Value::setVec(const float *v, int n) {
    m_impl->assign(m_handle, v, n);
}

inline void hkDataObject_Value::operator=(const char *v) {
    m_impl->assign(m_handle, v);
}

inline unsigned int hkDataObject_Value::isSet() const {
    return m_impl && m_impl->isSet(m_handle);
}

inline void hkDataObject_Value::getMemberInfo(hkDataClass_MemberInfo &info) const {
    m_impl->getMemberInfo(m_handle, info);
}

inline hkDataArray::hkDataArray(hkDataArrayImpl *impl) : m_impl(impl) {
    if (m_impl) {
        m_impl->addExternalReference();
    }
}

inline hkDataArray::hkDataArray(const hkDataArray &other) : m_impl(other.m_impl) {
    if (m_impl) {
        m_impl->addExternalReference();
    }
}

inline hkDataArray::~hkDataArray() {
    if (m_impl) {
        m_impl->removeExternalReference();
    }
}

inline void hkDataArray::operator=(const hkDataArray &other) {
    if (other.m_impl) {
        other.m_impl->addExternalReference();
    }
    if (m_impl) {
        m_impl->removeExternalReference();
    }
    m_impl = other.m_impl;
}

inline hkDataArray_Value hkDataArray::operator[](int index) {
    return hkDataArray_Value(m_impl, index);
}

inline const hkDataArray_Value hkDataArray::operator[](int index) const {
    return hkDataArray_Value(m_impl, index);
}

inline void hkDataArray::clear() {
    m_impl->clear();
}

inline void hkDataArray::reserve(int n) {
    m_impl->reserve(n);
}

inline void hkDataArray::setSize(int n) {
    m_impl->setSize(n);
}

inline int hkDataArray::getSize() const {
    return m_impl->getSize();
}

inline hkTypeManager::Type *hkDataArray::getType() const {
    return m_impl->getType();
}

inline hkTypeManager::Type *hkDataArray_Value::getType() const {
    return m_impl->getType();
}

inline hkDataClass hkDataArray::getClass() const {
    return hkDataClass(const_cast<hkDataClassImpl *>(m_impl->getClass()));
}

inline const float *hkDataArray_Value::asVec(int n) const {
    return m_impl->asVec(m_index);
}

inline const char *hkDataArray_Value::asString() const {
    return m_impl->asString(m_index);
}

inline float hkDataArray_Value::asReal() const {
    return m_impl->asReal(m_index);
}

inline int hkDataArray_Value::asInt() const {
    return m_impl->asInt(m_index);
}

inline __int64 hkDataArray_Value::asInt64() const {
    return m_impl->asInt64(m_index);
}

inline hkDataObject hkDataArray_Value::asObject() const {
    return hkDataObject(m_impl->asObject(m_index));
}

inline hkDataArray hkDataArray_Value::asArray() const {
    return hkDataArray(m_impl->asArray(m_index));
}

inline void hkDataArray_Value::operator=(const hkDataObject &v) {
    m_impl->setObject(m_index, const_cast<hkDataObjectImpl *>(v.getImplementation()));
}

inline void hkDataArray_Value::setNull() {
    m_impl->setObject(m_index, 0);
}

inline void hkDataArray_Value::operator=(float v) {
    m_impl->setReal(m_index, v);
}

inline void hkDataArray_Value::operator=(hkHalf v) {
    m_impl->setHalf(m_index, v);
}

inline void hkDataArray_Value::operator=(const hkDataArray &v) {
    m_impl->setArray(m_index, const_cast<hkDataArrayImpl *>(v.getImplementation()));
}

inline void hkDataArray_Value::setVec(const float *v, int n) {
    m_impl->setVec(m_index, v);
}

inline void hkDataArray_Value::operator=(__int64 v) {
    m_impl->setInt64(m_index, v);
}

inline void hkDataArray_Value::operator=(int v) {
    m_impl->setInt(m_index, v);
}

inline void hkDataArray_Value::operator=(const char *v) {
    m_impl->setString(m_index, v);
}

inline void hkDataArray_Value::operator=(const hkDataObject_Value &v) {
    m_impl->set(m_index, v);
}

inline int hkDataArray::getUnderlyingIntegerSize() const {
    return m_impl->getUnderlyingIntegerSize();
}

inline hkDataWorld *hkDataArray::getWorld() const {
    return m_impl->getWorld();
}

inline void hkDataArray::setAll(const hkBool *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const char *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const signed char *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const unsigned char *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const short *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const unsigned short *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const int *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const unsigned int *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const __int64 *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const unsigned __int64 *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const float *v, int n) {
    m_impl->setAll(v, n);
}

inline void hkDataArray::setAll(const hkHalf *v, int n) {
    m_impl->setAll(v, n);
}

inline hkDataArray hkDataArray::swizzleObjectMember(const char *name) const {
    return hkDataArray(m_impl->swizzleObjectMember(name));
}

inline hkResult hkDataArray::asStridedBasicArray(hkStridedBasicArray &array) const {
    return m_impl->asStridedBasicArray(array);
}
