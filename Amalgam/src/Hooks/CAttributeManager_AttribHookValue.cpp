#include "../SDK/SDK.h"
#include "../Features/Visuals/Skinchanger/Skinchanger.h"

MAKE_SIGNATURE(CAttributeManager_AttribHookInt, "client.dll", "4C 8B DC 49 89 5B ? 49 89 6B ? 49 89 73 ? 57 41 54 41 55 41 56 41 57 48 83 EC ? 48 8B 3D ? ? ? ? 4C 8D 35", 0x0);
MAKE_SIGNATURE(CTFPlayer_FireEvent_AttribHookValue_Call, "client.dll", "8B F8 83 BE", 0x0);

static inline int ColorToInt(Color_t col)
{
    return col.r << 16 | col.g << 8 | col.b;
}

MAKE_HOOK(CAttributeManager_AttribHookInt, S::CAttributeManager_AttribHookInt(), int,
	int value, const char* name, void* econent, void* buffer, bool isGlobalConstString)
{
	DEBUG_RETURN(CAttributeManager_AttribHookInt, value, name, econent, buffer, isGlobalConstString);

	if (Vars::Visuals::Skinchanger::Enabled.Value
		&& F::Skinchanger.IsRenderingWeapon(econent)
		&& (Vars::Visuals::Skinchanger::PaintKitId.Value
			|| Vars::Visuals::Skinchanger::Festivized.Value
			|| Vars::Visuals::Skinchanger::Australium.Value
			|| Vars::Visuals::Skinchanger::UnusualEffectId.Value)
		&& name)
	{
		switch (FNV1A::Hash32(name))
		{
		case FNV1A::Hash32Const("paintkit_proto_def_index"):
			if (Vars::Visuals::Skinchanger::PaintKitId.Value)
				return Vars::Visuals::Skinchanger::PaintKitId.Value;
			break;
		case FNV1A::Hash32Const("is_festivized"):
			if (Vars::Visuals::Skinchanger::Festivized.Value)
				return 1;
			break;
		case FNV1A::Hash32Const("is australium item"):
			if (Vars::Visuals::Skinchanger::Australium.Value)
				return 1;
			break;
		case FNV1A::Hash32Const("attach particle effect"):
			if (Vars::Visuals::Skinchanger::UnusualEffectId.Value)
				return Vars::Visuals::Skinchanger::UnusualEffectId.Value;
			break;
		}
	}

	const auto dwRetAddr = uintptr_t(_ReturnAddress());
	const auto dwDesired = S::CTFPlayer_FireEvent_AttribHookValue_Call();

	if (dwRetAddr == dwDesired && Vars::Visuals::Effects::SpellFootsteps.Value
		&& econent == H::Entities.GetLocal() && FNV1A::Hash32(name) == FNV1A::Hash32Const("halloween_footstep_type"))
	{
		switch (Vars::Visuals::Effects::SpellFootsteps.Value)
		{
		case Vars::Visuals::Effects::SpellFootstepsEnum::Color: return ColorToInt(Vars::Colors::SpellFootstep.Value);
		case Vars::Visuals::Effects::SpellFootstepsEnum::Team: return 1;
		case Vars::Visuals::Effects::SpellFootstepsEnum::Halloween: return 2;
		}
	}

	return CALL_ORIGINAL(value, name, econent, buffer, isGlobalConstString);
}