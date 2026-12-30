project(eui CXX ASM)

add_library(eui OBJECT
  include/eui/euiAnimator.h
  include/eui/euiAnimatorSet.h
  include/eui/euiAnimButton.h
  include/eui/euiBoxCursorControl.h
  include/eui/euiBoxCursorMgr.h
  include/eui/euiBoxCursorNode.h
  include/eui/euiButtonBase.h
  include/eui/euiButtonGroup.h
  include/eui/euiCheckButton.h
  include/eui/euiCheckKeepButton.h
  include/eui/euiControlBase.h
  include/eui/euiControlCreator.h
  include/eui/euiDecisionButton.h
  include/eui/euiDirection.h
  include/eui/euiDragButton.h
  include/eui/euiDrawTarget.h
  include/eui/euiHoverButton.h
  include/eui/euiLayoutEx.h
  include/eui/euiListUtil.h
  include/eui/euiMessageMgr.h
  include/eui/euiMessageSet.h
  include/eui/euiMessageString.h
  include/eui/euiNormalButton.h
  include/eui/euiScreen.h
  include/eui/euiScreenMgr.h
  include/eui/euiSelectButton.h
  include/eui/euiSharcArchive.h
  include/eui/euiTapButton.h
  include/eui/euiTextSearcher.h
  include/eui/euiTraceGaugeControl.h
  include/eui/euiTwoTouchCheckKeepButton.h
  include/eui/euiUniteButton.h
  include/eui/euiUtil.h

  include/message/seadMessageSet.h

  include/nn/ui2d/ui2d_AnimResource.h
  include/nn/ui2d/ui2d_AnimTransform.h
  include/nn/ui2d/ui2d_ControlSrc.h
  include/nn/ui2d/ui2d_Group.h
  include/nn/ui2d/ui2d_Layout.h
  include/nn/ui2d/ui2d_Pane.h
  include/nn/ui2d/ui2d_ResExtUserData.h
  include/nn/ui2d/ui2d_TextSearcher.h
  include/nn/ui2d/ui2d_Types.h

  src/euiAnimator.cpp
  src/euiAnimatorSet.cpp
  src/euiAnimButton.cpp
  src/euiBoxCursorControl.cpp
  src/euiBoxCursorMgr.cpp
  src/euiBoxCursorNode.cpp
  src/euiButtonBase.cpp
  src/euiButtonGroup.cpp
  src/euiCheckButton.cpp
  src/euiCheckKeepButton.cpp
  src/euiControlBase.cpp
  src/euiControlCreator.cpp
  src/euiDecisionButton.cpp
  src/euiDragButton.cpp
  src/euiMessageMgr.cpp
  src/euiMessageSet.cpp
  src/euiMessageString.cpp
  src/euiNormalButton.cpp
  src/euiSelectButton.cpp
  src/euiSharcArchive.cpp
  src/euiTextSearcher.cpp
  src/euiTraceGaugeControl.cpp
  src/euiTwoTouchCheckKeepButton.cpp
  src/euiUniteButton.cpp
  src/seadMessageSet.cpp
)

target_compile_options(eui PRIVATE -fno-exceptions)
target_compile_options(eui PRIVATE -fno-strict-aliasing)
target_compile_options(eui PRIVATE -Wall -Wextra)
target_compile_options(eui PRIVATE -Wno-unused-parameter -Wno-unused-private-field)
target_compile_options(eui PRIVATE -Wno-invalid-offsetof)
# getClassName and GetRuntimeTypeInfo are not marked as override by the nn::font macros.
target_compile_options(eui PUBLIC -Wno-inconsistent-missing-override)
target_include_directories(eui PUBLIC include/)

if(NOT TARGET libms)
  add_subdirectory(../libms)
endif()
if(NOT TARGET sead)
  add_subdirectory(../sead)
endif()
target_link_libraries(eui PUBLIC sead agl libms nn_font xlink2)
