#pragma once

namespace Client
{
#ifdef _DEBUG
	struct ChargeCamera
	{
		float	position[3] = { -3.f, 4.f, 37.f };
		float	yaw = 8.74616f;
		float	pitch = 4.34736f;
		bool	locked = false;
	};
	struct ChargeTest
	{
		static constexpr int	maxGroups = 25000;
		ChargeCamera			camera;
		bool					viewChanged = false;
		bool					requested = false;
		bool					active = false;
		bool					restart = false;
		bool					stop = false;
		bool					nextCycle = false;
		int						groups = 100;
		unsigned				cycles = 0;
	};
	extern ChargeTest		chargeTest;
	extern bool				playerSliding;
#endif
	extern bool		freezeMonsters;
	extern bool		torchBillboard;
	extern bool		dissolveBoss;
	extern bool		settingsMode;
	extern bool		gameInputEnabled;
	extern float	mouseSensitivity;
	extern bool		limitFrameRate;
	constexpr int	defaultFovDegrees = 60;
	extern int		cameraFovDegrees;
}
