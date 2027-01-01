#pragma once

#include <string>

struct ma_sound;

namespace marx::graphics
{
class window;

enum class audioState
{
    Playing,
    Paused,
    Stopped
};

class audio
{
  public:

    audio(const audio &)            = delete;
    audio &operator=(const audio &) = delete;

    void play();
    void pause();
    void stop();

    bool is_playing() const;

    void  set_volume(float Volume = 1.f);
    float get_volume() const;

    std::string get_path();
    audioState  get_state() const;

    bool init(const std::string &Path);
    audio(const std::string &Path)
    {
        init(Path);
    }
    ~audio();

  private:

    friend class window;

    static void release_all();

    void register_instance();
    void unregister_instance();

    ma_sound *Sound_ = nullptr;

    audio     *Previous_  = nullptr;
    audio     *Next_      = nullptr;
    bool       Registered_ = false;

    audioState  State_  = audioState::Stopped;
    float       Volume_ = 1.f;
    std::string Path_;

    static audio *Instances_;
};
} // namespace marx::graphics