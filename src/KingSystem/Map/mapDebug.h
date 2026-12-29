#pragma once

#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::map {

class Object;

void* makeProjectMapMuuntPath(const sead::SafeString& path, Object* object);
/// Gets the name and the unique name of an object.
// 0x0000007100ee72c8
void getNameAndUniqueName(Object* object, sead::BufferedSafeString* name,
                          sead::BufferedSafeString* unique_name);

bool printDebugMsg(Object* object, const sead::SafeString& msg, const char* config_name);
bool printDebugMsg(ksys::act::Actor* actor, const sead::SafeString& msg, const char* config_name);

}  // namespace ksys::map
