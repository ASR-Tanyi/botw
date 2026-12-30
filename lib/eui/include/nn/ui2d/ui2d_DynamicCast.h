/**
 * @file ui2d_DynamicCast.h
 * @brief Casts that use the runtime type information.
 */

#pragma once

#include <nn/font/font_Util.h>
#include <type_traits>

namespace nn::ui2d {

/// @return null if the object is not of the specified type.
template <typename T, typename U>
inline T DynamicCast(U* obj) {
    const font::detail::RuntimeTypeInfo* target =
        std::remove_pointer_t<T>::GetRuntimeTypeInfoStatic();
    if (obj) {
        for (auto* info = obj->GetRuntimeTypeInfo(); info; info = info->m_ParentTypeInfo) {
            if (info == target)
                return static_cast<T>(obj);
        }
    }
    return nullptr;
}

}  // namespace nn::ui2d
