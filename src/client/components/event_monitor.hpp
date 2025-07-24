#pragma once

namespace sound_monitor
{
    void add_listener(const std::string& event_name, std::function<void()> callback);
}