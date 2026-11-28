#pragma once

#include <cassert>

#include <SDL/SdlFunctions.h>

int SDLHook_PeepEvents(void* events, int numevents, int action, unsigned minType, unsigned maxType) noexcept;

class PeepEventsHook {
public:
    explicit PeepEventsHook(sdl3::SDL_PeepEvents** peepEvents) noexcept
        : peepEventsPointer{peepEvents}
    {
    }

    [[nodiscard]] bool isValid() const noexcept
    {
        return peepEventsPointer != nullptr && *peepEventsPointer != nullptr;
    }

    void enable() noexcept
    {
        assert(isValid());
        if (!isValid())
            return;
        original = *peepEventsPointer;
        *peepEventsPointer = &SDLHook_PeepEvents;
    }

    void disable() const noexcept
    {
        assert(isValid());
        if (!isValid() || !original)
            return;
        *peepEventsPointer = original;
    }

    [[nodiscard]] bool isEnabled() const noexcept
    {
        return isValid() && original != nullptr && *peepEventsPointer == &SDLHook_PeepEvents;
    }

    sdl3::SDL_PeepEvents** peepEventsPointer{nullptr};
    sdl3::SDL_PeepEvents* original{nullptr};
};
