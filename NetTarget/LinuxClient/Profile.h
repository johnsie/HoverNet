// Profile.h -- the player's progress on this device: races, wins, experience (XP) and levels, and achievements. Nothing here touches a race; it only counts what happened.
// Kept in <config>/profile (a few lines of text). The numbers are the owner's to tune: see the constants in Profile.cpp.
#ifndef HOVERNET_PROFILE_H
#define HOVERNET_PROFILE_H

#include <string>
#include <vector>

namespace HoverNetProfile
{
enum Achievement
{
    eFirstFinish, ePodium, eWinner, eTenRaces, eFiftyRaces, eNewBest, eOnlineRacer, eGarageDesigner, eTutorialGraduate, eAchievementCount
};
const char* AchievementName(int achievement);
const char* AchievementHint(int achievement);

struct RaceResult
{
    bool finished = false;
    int rank = 1, players = 1, laps = 1;
    bool newRaceBest = false, newLapBest = false;
    bool online = false, tutorial = false;
    long day = 0;                    // today as whole days since 1970-01-01 (UTC); 0 = do not count the goals
};

struct Reward
{
    int xp = 0;
    int levelBefore = 1, levelAfter = 1;
    std::vector<int> unlocked;       // achievements earned by this race (or action)
    std::string breakdown;           // "Finished +125, Win +100, New best +75"
    std::vector<std::string> goalsDone;   // goals completed by this race ("Race online today"), their XP is in xp and the breakdown
};

// A goal for online racing: finish one race online today, finish five this week, win one this week (weeks start on Monday, UTC). Each pays XP once per day or week.
struct Goal { std::string text; int done = 0, target = 1, xp = 0; bool claimed = false; };

struct Profile
{
    long xp = 0;
    int races = 0, finishes = 0, wins = 0, podiums = 0;
    unsigned achievements = 0;       // a bit per Achievement
    // The goals' progress: the day and week it belongs to (see RaceResult::day), and what was claimed. Progress of an earlier day or week no longer counts.
    long goalDay = 0, goalWeek = 0;
    int dayFinishes = 0, weekFinishes = 0, weekWins = 0;
    bool dayClaimed = false, weekFinishClaimed = false, weekWinClaimed = false;
    std::vector<Goal> Goals(long day) const;        // today's goals with their progress (empty when day is 0)
    static long WeekOf(long day) { return (day + 3) / 7; }   // the week (starting Monday) a day is in

    Reward Apply(const RaceResult& result);        // counts a race and gives its XP
    Reward Unlock(int achievement, int xp = 50);   // an achievement earned by doing something else (saving a craft, finishing the tutorial)
    bool Has(int achievement) const { return (achievements >> achievement & 1u) != 0; }
    int Level() const { return LevelForXp(xp); }
    float LevelProgress() const;                    // 0..1 of the way to the next level

    bool Load(const std::string& path);
    bool Save(const std::string& path) const;

    static int LevelForXp(long xp);
    static long XpForLevel(int level);              // the XP a player needs to be this level
};
}

#endif
