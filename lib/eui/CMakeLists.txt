project(eui CXX ASM)

add_library(eui OBJECT
  include/eui/euiAlignPane.h
  include/eui/euiAnimator.h
  include/eui/euiAnimatorSet.h
  include/eui/euiAnimButton.h
  include/eui/euiArcResourceMgr.h
  include/eui/euiBoundingEx.h
  include/eui/euiBoxCursorControl.h
  include/eui/euiBoxCursorMgr.h
  include/eui/euiBoxCursorNode.h
  include/eui/euiButtonBase.h
  include/eui/euiButtonGroup.h
  include/eui/euiCapturePane.h
  include/eui/euiCheckButton.h
  include/eui/euiCheckKeepButton.h
  include/eui/euiConstantBuffer.h
  include/eui/euiControlBase.h
  include/eui/euiControlCreator.h
  include/eui/euiDecisionButton.h
  include/eui/euiDirection.h
  include/eui/euiDragButton.h
  include/eui/euiDrawInfoEx.h
  include/eui/euiDrawTarget.h
  include/eui/euiDynamicCapturePane.h
  include/eui/euiDynamicCaptureUsePictureEx.h
  include/eui/euiDynamicCaptureUseWindowEx.h
  include/eui/euiEffectLinkUser.h
  include/eui/euiFontMgr.h
  include/eui/euiFrameBufferMultiFilter.h
  include/eui/euiGrammar.h
  include/eui/euiHoverButton.h
  include/eui/euiLayoutEx.h
  include/eui/euiLetterAnimControl.h
  include/eui/euiLinkUser.h
  include/eui/euiListUtil.h
  include/eui/euiMassDrawPane.h
  include/eui/euiMessageMgr.h
  include/eui/euiMessageSet.h
  include/eui/euiMessageString.h
  include/eui/euiMessageTag.h
  include/eui/euiMultiArcResourceAccessor.h
  include/eui/euiMultiFilterPictureEx.h
  include/eui/euiMultiFilterWindowEx.h
  include/eui/euiNormalButton.h
  include/eui/euiPartsEx.h
  include/eui/euiPictureEx.h
  include/eui/euiRootPane.h
  include/eui/euiScalableFontMgr.h
  include/eui/euiScalableFontTextBoxEx.h
  include/eui/euiScissorPane.h
  include/eui/euiScreen.h
  include/eui/euiScreenMgr.h
  include/eui/euiSelectButton.h
  include/eui/euiSharcArchive.h
  include/eui/euiSoundLink2User.h
  include/eui/euiTagProcessor.h
  include/eui/euiTapButton.h
  include/eui/euiTextBoxEx.h
  include/eui/euiTextSearcher.h
  include/eui/euiTraceGaugeControl.h
  include/eui/euiTwoTouchCheckKeepButton.h
  include/eui/euiUIController.h
  include/eui/euiUniteButton.h
  include/eui/euiUtil.h
  include/eui/euiWindowEx.h

  include/message/seadMessageSet.h

  include/nn/ui2d/ui2d_AnimResource.h
  include/nn/ui2d/ui2d_AnimTransform.h
  include/nn/ui2d/ui2d_ArcExtractor.h
  include/nn/ui2d/ui2d_Bounding.h
  include/nn/ui2d/ui2d_ControlSrc.h
  include/nn/ui2d/ui2d_DrawInfo.h
  include/nn/ui2d/ui2d_DynamicCast.h
  include/nn/ui2d/ui2d_GraphicsResource.h
  include/nn/ui2d/ui2d_Group.h
  include/nn/ui2d/ui2d_Layout.h
  include/nn/ui2d/ui2d_Material.h
  include/nn/ui2d/ui2d_Pane.h
  include/nn/ui2d/ui2d_Parts.h
  include/nn/ui2d/ui2d_Picture.h
  include/nn/ui2d/ui2d_ResExtUserData.h
  include/nn/ui2d/ui2d_ResourceAccessor.h
  include/nn/ui2d/ui2d_ShaderInfo.h
  include/nn/ui2d/ui2d_TextBox.h
  include/nn/ui2d/ui2d_TextSearcher.h
  include/nn/ui2d/ui2d_TextureInfo.h
  include/nn/ui2d/ui2d_Types.h
  include/nn/ui2d/ui2d_Window.h

  src/euiAlignPane.cpp
  src/euiAnimator.cpp
  src/euiAnimatorSet.cpp
  src/euiAnimButton.cpp
  src/euiArcResourceMgr.cpp
  src/euiBoundingEx.cpp
  src/euiBoxCursorControl.cpp
  src/euiBoxCursorMgr.cpp
  src/euiBoxCursorNode.cpp
  src/euiButtonBase.cpp
  src/euiButtonGroup.cpp
  src/euiCheckButton.cpp
  src/euiCheckKeepButton.cpp
  src/euiConstantBuffer.cpp
  src/euiControlBase.cpp
  src/euiControlCreator.cpp
  src/euiDecisionButton.cpp
  src/euiDragButton.cpp
  src/euiDrawInfoEx.cpp
  src/euiDynamicCaptureUsePictureEx.cpp
  src/euiDynamicCaptureUseWindowEx.cpp
  src/euiEffectLinkUser.cpp
  src/euiFontMgr.cpp
  src/euiGrammar.cpp
  src/euiHoverButton.cpp
  src/euiLayoutEx.cpp
  src/euiLetterAnimControl.cpp
  src/euiMassDrawPane.cpp
  src/euiMessageMgr.cpp
  src/euiMessageSet.cpp
  src/euiMessageString.cpp
  src/euiMultiArcResourceAccessor.cpp
  src/euiMultiFilterPictureEx.cpp
  src/euiMultiFilterWindowEx.cpp
  src/euiNormalButton.cpp
  src/euiNwAllocator.cpp
  src/euiPartsEx.cpp
  src/euiPictureEx.cpp
  src/euiRootPane.cpp
  src/euiScalableFontMgr.cpp
  src/euiScalableFontTextBoxEx.cpp
  src/euiScissorPane.cpp
  src/euiScreen.cpp
  src/euiScreenMgr.cpp
  src/euiSelectButton.cpp
  src/euiSharcArchive.cpp
  src/euiSoundLink2User.cpp
  src/euiTagProcessor.cpp
  src/euiTapButton.cpp
  src/euiTextBoxEx.cpp
  src/euiTextSearcher.cpp
  src/euiTraceGaugeControl.cpp
  src/euiTwoTouchCheckKeepButton.cpp
  src/euiUIController.cpp
  src/euiUniteButton.cpp
  src/euiUtil.cpp
  src/euiWindowEx.cpp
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
