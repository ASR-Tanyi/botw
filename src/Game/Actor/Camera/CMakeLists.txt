add_subdirectory(AI)
add_subdirectory(Action)
target_sources(uking PRIVATE
  actCamera.h
  actCameraAccessor.cpp
  actCameraAccessor.h
  actCameraControlBlock.cpp
  actCameraControlBlock.h
  actCameraParams.cpp
  actCameraParams.h
  actCameraState.cpp
  actCameraUtil.cpp
  actCameraUtil.h
)
