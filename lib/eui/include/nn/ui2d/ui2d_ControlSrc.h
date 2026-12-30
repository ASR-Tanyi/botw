#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class ResExtUserData;
struct ResExtUserDataList;

/// Describes a control. This is used to find the panes and the animations of the control.
class ControlSrc {
public:
    void Initialize(const void* block, const ResExtUserDataList* user_data_list);

    const char* GetControlName() const { return m_pControlName; }
    const char* FindFunctionalPaneName(const char* parameter_name) const;
    const char* FindFunctionalAnimName(const char* parameter_name) const;
    const ResExtUserData* FindExtUserDataByName(const char* name) const;

private:
    const char* m_pControlName;
    const char* m_pControlUserName;
};

}  // namespace nn::ui2d
