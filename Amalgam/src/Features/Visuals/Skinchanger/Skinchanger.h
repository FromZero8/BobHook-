#pragma once
#include "../../../SDK/SDK.h"

class CSkinchanger
{
private:
	inline static thread_local CTFWeaponBase* s_pRenderWeapon = nullptr;

public:
	CTFWeaponBase* SetRenderWeapon(CTFWeaponBase* pWeapon)
	{
		auto pPrevious = s_pRenderWeapon;
		s_pRenderWeapon = pWeapon;
		return pPrevious;
	}

	void RestoreRenderWeapon(CTFWeaponBase* pWeapon)
	{
		s_pRenderWeapon = pWeapon;
	}

	bool IsRenderingWeapon(void* pEntity) const
	{
		return pEntity && s_pRenderWeapon == pEntity;
	}
};

ADD_FEATURE(CSkinchanger, Skinchanger);
