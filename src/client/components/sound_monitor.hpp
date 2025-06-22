#pragma once

namespace sound_monitor
{
    // look for specific aliases
    void add_listener(const std::string& sound_alias, std::function<void()> callback);
}