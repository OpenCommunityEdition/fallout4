
const char *BSstristr(const char *, const char *);

namespace BSSubBehaviorUtils {

bool DoesBehaviorWrap(const char *apBehaviorNameC) {
    return BSstristr(apBehaviorNameC, "Wrapping") != 0;
}

}  // namespace BSSubBehaviorUtils
