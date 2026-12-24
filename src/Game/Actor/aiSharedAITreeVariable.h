#pragma once

#include <basis/seadNew.h>
#include <basis/seadRawPrint.h>
#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking {

/// Base class of the objects that AITreeVariablePointer variables point to.
class AITreeVariableBase {
    SEAD_RTTI_BASE(AITreeVariableBase)
public:
    virtual ~AITreeVariableBase() = default;
};

/// Base class of the objects that are managed by SharedAITreeVariable.
class SharedAITreeVariableBaseMaybe : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(SharedAITreeVariableBaseMaybe, AITreeVariableBase)
};

/// A reference to an object that several actions of an AI tree share. The first user creates the
/// object, the last one deletes it.
/// T::Value is the part of T that is used by the actions.
template <typename T>
class SharedAITreeVariable {
public:
    ~SharedAITreeVariable() { release(); }

    bool acquire(sead::Heap* heap, void* variable_);
    void release();

    bool isValid() const {
        if (!mVariable)
            return false;
        auto* object = get();
        return object && object->ref_count > 0;
    }

    T* get() const { return sead::DynamicCast<T>(*mVariable); }
    typename T::Value* operator->() const { return getValue(); }
    typename T::Value* getValue() const {
        auto* object = *mVariable;
        auto* type_info = T::getRuntimeTypeInfoStatic();
        typename T::Value* value = nullptr;
        if (object && object->checkDerivedRuntimeTypeInfo(type_info))
            value = static_cast<T*>(object);
        return value;
    }

private:
    AITreeVariableBase** mVariable = nullptr;
};

template <typename T>
inline bool SharedAITreeVariable<T>::acquire(sead::Heap* heap, void* variable_) {
    mVariable = nullptr;
    auto** variable = static_cast<AITreeVariableBase**>(variable_);
    if (!variable)
        return false;

    if (*variable) {
        auto* object = sead::DynamicCast<T>(*variable);
        if (!object)
            return false;
        ++object->ref_count;
    } else {
        auto* object = new (heap) T;
        if (!object)
            return false;
        object->ref_count = 1;
        *variable = object;
    }

    mVariable = variable;
    return true;
}

template <typename T>
inline void SharedAITreeVariable<T>::release() {
    if (!mVariable)
        return;

    if (auto* object = get()) {
        const s32 count = object->ref_count;
        if (count > 0) {
            object->ref_count = count - 1;
            if (count == 1) {
                *mVariable = nullptr;
                delete object;
            }
        }
    }
    mVariable = nullptr;
}

}  // namespace uking
