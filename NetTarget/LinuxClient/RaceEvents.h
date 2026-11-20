// RaceEvents.h -- the daily evening race: every day at 19:00 UTC a public race on one of the official tracks is announced on the main menu, and for thirty minutes
// RACE NOW joins it (or hosts it) instead of any other race, so the players who come at that time meet each other. Nothing here talks to a server: the time and
// the date decide, the same on every computer. Header only and free of SDL (RaceEventsTest.cpp).
#pragma once

#include <cstdint>
#include <cstdio>
#include <string>

namespace HoverNetEvents
{
constexpr int kStartHourUtc = 19;
constexpr int kWindowMinutes = 30;
constexpr int kTrackCount = 5;
inline const char* TrackFor(std::int64_t day)   // by the date: official tracks that ship with every version, in a fixed order
{
    static const char* const tracks[kTrackCount] = {"ClassicH", "The River", "Steeplechase", "Switchback", "The Alley2"};
    return tracks[((day % kTrackCount) + kTrackCount) % kTrackCount];
}

struct Event
{
    bool live = false;            // inside the thirty minutes after the start
    std::int64_t seconds = 0;     // until the start (not live) or until the window closes (live)
    std::string track;            // the race of the day (of tomorrow when today's window has closed)
};

inline Event Now(std::int64_t unixTime)
{
    Event e;
    const std::int64_t day = unixTime / 86400, secondOfDay = unixTime % 86400;
    const std::int64_t start = static_cast<std::int64_t>(kStartHourUtc) * 3600, end = start + static_cast<std::int64_t>(kWindowMinutes) * 60;
    if (secondOfDay >= start && secondOfDay < end) { e.live = true; e.seconds = end - secondOfDay; e.track = TrackFor(day); }
    else if (secondOfDay < start) { e.seconds = start - secondOfDay; e.track = TrackFor(day); }
    else { e.seconds = 86400 - secondOfDay + start; e.track = TrackFor(day + 1); }
    return e;
}

// "Evening race: The River, in 3 h 12 min" / "Evening race live now: The River (18 min left)"
inline std::string Describe(const Event& e)
{
    char text[160];
    if (e.live) { std::snprintf(text, sizeof text, "Evening race live now: %s  (%d min left)", e.track.c_str(), static_cast<int>((e.seconds + 59) / 60)); return text; }
    const int minutes = static_cast<int>((e.seconds + 59) / 60);
    if (minutes >= 60) std::snprintf(text, sizeof text, "Evening race at %02d:00 UTC: %s, in %d h %02d min", kStartHourUtc, e.track.c_str(), minutes / 60, minutes % 60);
    else std::snprintf(text, sizeof text, "Evening race at %02d:00 UTC: %s, in %d min", kStartHourUtc, e.track.c_str(), minutes);
    return text;
}
}
