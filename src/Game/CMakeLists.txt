add_subdirectory(Actor)
add_subdirectory(AOC)
add_subdirectory(AutoPlacement)
add_subdirectory(Cooking)
add_subdirectory(Scene)
add_subdirectory(Sound)
add_subdirectory(UI)

target_sources(uking PRIVATE
  gameItemUtils.cpp
  gameItemUtils.h
  gamePlayReport.cpp
  gamePlayReport.h
  gameRayCastHelper.cpp
  gameRayCastHelper.h
  gameRayCastUtil.cpp
  gameRayCastUtil.h
  E3Mgr.cpp
  E3Mgr.h
  HorseColorInfoMgr.h
  IceMakerMgr.h
  MagneMgr.h
  NXArgs.cpp
  NXArgs.h
  RuneMgr.h
  SystemPauseMgr.cpp
  SystemPauseMgr.h
)
