#include "KingSystem/Event/evtEventFactory.h"
#include "KingSystem/Event/evtEventFlowchart.h"
#include "KingSystem/Event/evtEventMovie.h"
#include "KingSystem/Event/evtEventTimeline.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

// NON_MATCHING: regalloc (is_movie_forced, has_movie, is_movie_not_found)
Event* EventFactory::createEvent(sead::Heap* heap, const al::ByamlIter* info,
                                 const Event::InitArg& arg_) {
    Event::InitArg arg = arg_;

    bool is_flowchart = true;
    bool is_movie_forced = false;
    bool has_movie = false;
    bool is_movie_not_found = false;

    bool text_only_movie = false;
    bool exist_fade_in = true;
    bool exist_flag_control = false;
    bool exist_enable_camera_input = false;
    bool exist_disable_camera_input = false;
    bool auto_save = false;
    const char* movie = nullptr;
    const char* mode = "Seamless";
    const char* next_event = nullptr;
    bool exist_gimmick_reset = false;
    bool is_pause_non_demo_member = true;
    bool is_hide_non_demo_member = false;
    bool is_hide_non_demo_member_character = false;
    bool exist_disable_unequip = false;
    bool exist_disable_unlift = false;
    bool exist_enable_squat = false;
    bool exist_disable_get_off_sunaz = false;
    bool demo_event = false;
    bool disable_event_start_interval = false;
    s32 fade_in_color = 1;
    s32 fade_out_color = 1;
    arg.transition.is_specified = false;
    s32 wait_frame = 0;
    bool vanish_motorcycle = false;
    bool cloth_centered_at_location = false;

    if (info) {
        bool is_timeline;
        const bool found = info->tryGetBoolByKey(&is_timeline, "is_timeline");
        is_flowchart = !found || !is_timeline;

        info->tryGetStringByKey(&mode, "mode");

        if (Manager::instance()->getFlags1d2f4().isOff(4))
            info->tryGetStringByKey(&next_event, "next_event");

        if (info->tryGetStringByKey(&movie, "movie")) {
            has_movie = true;
            bool always_movie = true;
            info->tryGetBoolByKey(&always_movie, "always_movie");
            if (!always_movie) {
                if (Manager::instance()->getFlags1d2f4().isOn(2))
                    is_movie_forced = true;
                else
                    movie = nullptr;
            }
        }

        {
            bool not_found_movie = false;
            if (info->tryGetBoolByKey(&not_found_movie, "not_found_movie")) {
                is_movie_not_found = true;
                if (Manager::instance()->getFlags1d2f4().isOn(2))
                    is_movie_forced = true;
            }
        }

        info->tryGetBoolByKey(&text_only_movie, "text_only_movie");
        info->tryGetBoolByKey(&exist_fade_in, "exist_fade_in");
        info->tryGetBoolByKey(&exist_flag_control, "exist_flag_control");
        info->tryGetBoolByKey(&auto_save, "auto_save");
        info->tryGetBoolByKey(&exist_gimmick_reset, "exist_gimmick_reset");
        info->tryGetBoolByKey(&exist_enable_camera_input, "exist_enable_camera_input");
        info->tryGetBoolByKey(&exist_disable_camera_input, "exist_disable_camera_input");
        info->tryGetBoolByKey(&is_pause_non_demo_member, "is_pause_non_demo_member");
        info->tryGetBoolByKey(&is_hide_non_demo_member, "is_hide_non_demo_member");
        info->tryGetBoolByKey(&is_hide_non_demo_member_character,
                              "is_hide_non_demo_member_charactor");
        info->tryGetIntByKey(&fade_in_color, "fade_in_color");
        info->tryGetIntByKey(&fade_out_color, "fade_out_color");
        info->tryGetBoolByKey(&exist_disable_unequip, "exist_disable_unequip_in_event");
        info->tryGetBoolByKey(&exist_disable_unlift, "exist_disable_unlift_in_event");
        info->tryGetBoolByKey(&exist_enable_squat, "exist_enable_squat_in_event");
        info->tryGetBoolByKey(&exist_disable_get_off_sunaz, "exist_disable_getoff_sunaz_in_event");
        info->tryGetBoolByKey(&disable_event_start_interval, "disable_event_start_interval");
        info->tryGetBoolByKey(&demo_event, "demo_event");

        auto& transition = arg.transition;
        transition.last_camera_fov = 0.0;
        transition.init_camera_fov = 0.0;
        transition.special_actor_name = nullptr;
        if (al::tryGetByamlV3f(&transition.init_camera_pos, *info, "init_camera_pos"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.init_camera_at, *info, "init_camera_at"))
            transition.is_specified = true;
        if (al::tryGetByamlF32(&transition.init_camera_fov, *info, "init_camera_fov"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.last_camera_pos, *info, "last_camera_pos"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.last_camera_at, *info, "last_camera_at"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.last_player_pos, *info, "last_player_pos"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.last_player_dir, *info, "last_player_dir"))
            transition.is_specified = true;
        if (al::tryGetByamlF32(&transition.last_camera_fov, *info, "last_camera_fov"))
            transition.is_specified = true;
        info->tryGetStringByKey(&transition.special_actor_name, "special_actor_name");
        if (al::tryGetByamlV3f(&transition.last_special_actor_pos, *info, "last_special_actor_pos"))
            transition.is_specified = true;
        if (al::tryGetByamlV3f(&transition.last_special_actor_dir, *info, "last_special_actor_dir"))
            transition.is_specified = true;

        info->tryGetIntByKey(&wait_frame, "wait_frame");
        info->tryGetBoolByKey(&vanish_motorcycle, "vanish_motorcycle");
        info->tryGetBoolByKey(&cloth_centered_at_location, "cloth_centererd_at_location");
    }

    {
        const sead::SafeString mode_ = mode;
        arg.async = false;
        if (mode_ == "FullPackage") {
            arg.type = Event::Type::FullPackage;
        } else if (mode_ == "Seamless") {
            arg.type = Event::Type::Seamless;
        } else if (mode_ == "Load") {
            arg.type = Event::Type::Load;
        } else if (mode_ == "Async") {
            arg.type = Event::Type::Async;
            arg.async = true;
        }
    }
    if (arg.forced_type != 4 && !demo_event)
        arg.type = arg.forced_type;

    arg.text_only_movie = text_only_movie;
    arg._50 = is_movie_forced;
    arg.exist_fade_in = exist_fade_in;
    arg.exist_flag_control = exist_flag_control;
    arg.auto_save = auto_save;
    arg.next_event = next_event;
    arg.exist_gimmick_reset = exist_gimmick_reset;
    arg.exist_enable_camera_input = exist_enable_camera_input;
    arg.exist_disable_camera_input = exist_disable_camera_input;
    arg.pause_non_demo_member = is_pause_non_demo_member;
    arg.hide_non_demo_member = is_hide_non_demo_member;
    arg.hide_non_demo_member_character = is_hide_non_demo_member_character;
    arg.fade_in_color = fade_in_color;
    arg.fade_out_color = fade_out_color;
    arg.demo_event = demo_event;
    arg.wait_frame = wait_frame;
    arg.disable_event_start_interval = disable_event_start_interval;
    arg.vanish_motorcycle = vanish_motorcycle;
    arg.cloth_centered_at_location = cloth_centered_at_location;
    arg.has_movie = has_movie;
    arg.movie = movie;
    arg.disable_unequip = exist_disable_unequip;
    arg.disable_unlift = exist_disable_unlift;
    arg.not_found_movie = is_movie_not_found;
    arg.disable_get_off_sunazarashi = exist_disable_get_off_sunaz;
    arg.info = info;
    arg.enable_squat = exist_enable_squat;

    if (text_only_movie || movie)
        return new (heap) EventMovie(arg);
    if (is_flowchart)
        return new (heap) EventFlowchart(arg);
    return new (heap) EventTimeline(arg);
}

Event* EventFactory::createEvent(sead::Heap* heap, const sead::SafeString& event_name,
                                 const sead::SafeString& entry_point, const Event::InitArg& arg) {
    al::ByamlIter info;
    if (InfoData::instance()->getEntry(&info, event_name, entry_point))
        return createEvent(heap, &info, arg);
    return createEvent(heap, nullptr, arg);
}

}  // namespace ksys::evt
