
namespace { extern const wchar_t *szXboxProductIdW; }

namespace BSPlatform { namespace Steam {

unsigned int QCcPackAppId() {
    return 0x9205E;
}

}}  // namespace BSPlatform::Steam

namespace BSPlatform { namespace Xbox {

const wchar_t *QProductIdW() {
    return szXboxProductIdW;
}

}}  // namespace BSPlatform::Xbox

namespace BSPlatform { namespace PS4 {

const char *QCreationClubStoreCategory() {
    return "CREATIONCLUB";
}

}}  // namespace BSPlatform::PS4
