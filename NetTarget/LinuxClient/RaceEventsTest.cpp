#include "RaceEvents.h"

#include <cstdio>

using namespace HoverNetEvents;
namespace { int gFail = 0; void Check(bool ok, const char* what) { std::printf("%s: %s\n", ok ? "ok  " : "FAIL", what); if (!ok) ++gFail; } }

int main()
{
    const std::int64_t day = 20000 * 86400LL;
    Event e = Now(day + 12 * 3600);
    Check(!e.live && e.seconds == 7 * 3600 && e.track == TrackFor(20000), "at noon the race is seven hours away, on today's track");
    e = Now(day + 19 * 3600);
    Check(e.live && e.seconds == 30 * 60, "at 19:00 it is live with thirty minutes left");
    e = Now(day + 19 * 3600 + 29 * 60 + 59);
    Check(e.live && e.seconds == 1, "and still live a second before the window closes");
    e = Now(day + 19 * 3600 + 30 * 60);
    Check(!e.live && e.track == TrackFor(20001) && e.seconds == 23 * 3600 + 30 * 60, "when the window closes the next race is tomorrow's, on tomorrow's track");
    e = Now(day + 23 * 3600 + 59 * 60);
    Check(!e.live && e.seconds == 19 * 3600 + 60, "late at night it is nineteen hours and a minute away");
    bool allSame = true;
    for (int d = 0; d < 5; ++d) for (int e2 = 0; e2 < d; ++e2) if (std::string(TrackFor(20000 + d)) == TrackFor(20000 + e2)) allSame = false;
    Check(allSame, "five days in a row use five different tracks");
    Check(Describe(Now(day + 12 * 3600)).find("in 7 h 00 min") != std::string::npos && Describe(Now(day + 18 * 3600 + 40 * 60)).find("in 20 min") != std::string::npos && Describe(Now(day + 19 * 3600 + 10 * 60)).find("live now") != std::string::npos, "the announcement says how long to go, or that it is live");
    std::printf(gFail == 0 ? "events: all checks passed\n" : "events: FAILED\n");
    return gFail == 0 ? 0 : 1;
}
