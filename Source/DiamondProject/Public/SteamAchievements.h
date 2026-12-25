#pragma once

#include "CoreMinimal.h"
#if !UE_SERVER
#include "steam/steam_api.h"
#endif

namespace DiamondAchievements
{
	// Returns true only if the unlock was set and sent to Steam, so callers can retry otherwise.
	inline bool Unlock(const char* AchievementId)
	{
#if !UE_SERVER
		ISteamUserStats* UserStats = SteamUserStats();
		if (UserStats && UserStats->SetAchievement(AchievementId) && UserStats->StoreStats())
		{
			return true;
		}
		UE_LOG(LogTemp, Warning, TEXT("Failed to unlock achievement %hs"), AchievementId);
#endif
		return false;
	}
}
