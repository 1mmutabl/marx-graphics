#include "marx/graphics-internal/audio.hpp"

#include <string>

#include "miniaudio/miniaudio.h"

using state  = marx::graphics::audioState;
using string = std::string;

extern ma_engine maEngine;

namespace marx::graphics
{
audio *audio::Instances_ = nullptr;

bool audio::init(const string &Path)
{
    if (Sound_ != nullptr)
    {
        ma_sound_uninit(Sound_);
        delete Sound_;
        Sound_ = nullptr;
    }

    unregister_instance();
    Path_ = std::move(Path);

    Sound_ = new ma_sound{};

    if (ma_sound_init_from_file(&maEngine, Path_.c_str(), 0, NULL, NULL,
                                Sound_) != MA_SUCCESS)
    {
        delete Sound_;
        Sound_ = nullptr;
        return false;
    }

    register_instance();
    return true;
}
audio::~audio()
{
    if (Sound_ != nullptr)
    {
        ma_sound_uninit(Sound_);
        delete Sound_;
        Sound_ = nullptr;
    }

    unregister_instance();
}

void audio::register_instance()
{
    if (Registered_)
        return;

    Next_ = Instances_;

    if (Instances_ != nullptr)
        Instances_->Previous_ = this;

    Instances_   = this;
    Registered_  = true;
}

void audio::unregister_instance()
{
    if (!Registered_)
        return;

    if (Previous_ != nullptr)
        Previous_->Next_ = Next_;
    else
        Instances_ = Next_;

    if (Next_ != nullptr)
        Next_->Previous_ = Previous_;

    Previous_   = nullptr;
    Next_       = nullptr;
    Registered_ = false;
}

void audio::release_all()
{
    while (Instances_ != nullptr)
    {
        audio *Instance = Instances_;

        if (Instance->Sound_ != nullptr)
        {
            ma_sound_uninit(Instance->Sound_);
            delete Instance->Sound_;
            Instance->Sound_ = nullptr;
        }

        Instance->State_ = state::Stopped;
        Instance->unregister_instance();
    }
}

void audio::play()
{
    if (Sound_ == nullptr)
        return;

    ma_sound_start(Sound_);
    State_ = state::Playing;
}
void audio::pause()
{
    if (Sound_ == nullptr)
        return;

    ma_sound_stop(Sound_);
    State_ = state::Paused;
}
void audio::stop()
{
    if (Sound_ == nullptr)
        return;

    ma_sound_stop(Sound_);
    ma_sound_seek_to_pcm_frame(Sound_, 0);
    State_ = state::Stopped;
}

bool audio::is_playing() const
{
    return State_ == state::Playing;
}

void audio::set_volume(float Volume)
{
    if (Sound_ == nullptr)
        return;

    ma_sound_set_volume(Sound_, Volume);
    Volume_ = Volume;
}
float audio::get_volume() const
{
    return Volume_;
}

string audio::get_path()
{
    return Path_;
}
state audio::get_state() const
{
    return State_;
}
} // namespace marx::graphics