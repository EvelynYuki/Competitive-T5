#pragma once

namespace sound_monitor
{
    void add_listener(const std::string& sound_alias, std::function<void()> callback);
}