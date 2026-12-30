#pragma once

#include "aal/aalShape.h"

namespace sead {
class Heap;
}

namespace aal {

// TODO: incomplete
class ShapeCapsule : public Shape {
public:
    static ShapeCapsule* create(const sead::SafeString& name, sead::Heap* heap);
};

}  // namespace aal
