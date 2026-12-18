#include "s5_effects.h"
#include <shok/effect/s5_effecttype.h>
#include <shok/globals/s5_classfactory.h>
#include <shok/globals/s5_mapdisplay.h>
#include <utility/hooks.h>
#include <utility/entityiterator.h>

shok::ClassId EGL::CEffect::GetClassIdentifier() const
{
	return Identifier;
}
void EGL::CEffect::FromCreator(EGL::CGLEEffectCreator* ct)
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CEffect*, EGL::CGLEEffectCreator*)>(0x588BE6);
	p(this, ct);
}
void EGL::CEffect::OnCreated()
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CEffect*)>(0x588D9C);
	p(this);
}
void EGL::CEffect::OnLoaded()
{
}
void EGL::CEffect::OnTick()
{
}
void EGL::CEffect::FireEvent(BB::CEvent* ev)
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CEffect*, BB::CEvent*)>(0x588EFA);
	p(this, ev);
}
void __stdcall EGL::CEffect::emptyfunc2()
{
}

shok::EffectTypeId __stdcall EGL::CEffect::GetEffectType() const
{
	return EffectType;
}
shok::PlayerId __stdcall EGL::CEffect::GetPlayerID() const
{
	return PlayerID;
}
EGL::ISlot* __stdcall EGL::CEffect::GetFlyingEffectSlot()
{
	return nullptr;
}


shok::ClassId __stdcall EGL::CFlyingEffect::GetClassIdentifier() const
{
	return Identifier;
}
void EGL::CFlyingEffect::FromCreator(EGL::CGLEEffectCreator* ct)
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CFlyingEffect*, EGL::CGLEEffectCreator*)>(0x589697);
	p(this, ct);
}
void EGL::CFlyingEffect::OnCreated()
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CFlyingEffect*)>(0x589687);
	p(this);
}
void EGL::CFlyingEffect::OnTick()
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CFlyingEffect*)>(0x589477);
	p(this);
}
EGL::ISlot* __stdcall EGL::CFlyingEffect::GetFlyingEffectSlot()
{
	return &FlyingEffectSlot;
}
void EGL::CFlyingEffect::OnHit()
{
	delete this;
}
void EGL::CFlyingEffect::CalculateGravityStuff()
{
	auto p = reinterpret_cast<void(__thiscall* const)(EGL::CFlyingEffect*)>(0x589787);
	p(this);
}
bool EGL::CFlyingEffect::OnTickMove()
{
	auto p = reinterpret_cast<bool(__thiscall* const)(EGL::CFlyingEffect*)>(0x58937E);
	return p(this);
}

void EGL::CFlyingEffect::GetHeightsOverride(float* start, float* target) const {
	auto* l = (*ED::CGlobalsLogicEx::GlobalObj)->Landscape;
	*start = l->GetHigherTerrainOrWaterHeightAtPos(FlyingEffectSlot.StartPosition.X, FlyingEffectSlot.StartPosition.Y) + FlyingEffectProps->HeightOffsetStart;
	*target = l->GetHigherTerrainOrWaterHeightAtPos(FlyingEffectSlot.TargetPosition.X, FlyingEffectSlot.TargetPosition.Y) + FlyingEffectProps->HeightOffsetTarget;
}

void(__stdcall*EGL::CEffect::OnDestroyCb)(EGL::CEffect* th) = nullptr;
void __declspec(naked) effect_ondestroyhookasm() {
	__asm {
		mov dword ptr[edi], 0x784AE4;

		mov eax, EGL::CEffect::OnDestroyCb;
		cmp eax, 0;
		je retu;
		push ecx;
		call eax;

	retu:
		push 0x588FE0;
		ret;
	};
}
bool HookOnDestroyHooked = false;
void EGL::CEffect::HookOnDestroy()
{
	if (HookOnDestroyHooked)
		return;
	HookOnDestroyHooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x588FDA), 10 };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x588FDA), &effect_ondestroyhookasm, reinterpret_cast<void*>(0x588FE0));
}


EGL::CGLEEffectCreator::CGLEEffectCreator()
{
	SetVT(EGL::CGLEEffectCreator::vtp);
}
void EGL::CGLEEffectCreator::SetVT(int vt) {
	*reinterpret_cast<int*>(this) = vt;
}
shok::ClassId __stdcall EGL::CGLEEffectCreator::GetClassIdentifier() const {
	return Identifier;
}
void* __stdcall EGL::CGLEEffectCreator::CastToIdentifier(shok::ClassId id) {
	return nullptr;
}

EGL::CFlyingEffectCreator::CFlyingEffectCreator()
{
	SetVT(EGL::CFlyingEffectCreator::vtp);
}

CProjectileEffectCreator::CProjectileEffectCreator()
{
	SetVT(CProjectileEffectCreator::vtp);
}

void __stdcall EGL::CFlyingEffectSlot::FillSlot(SSlotArgsFlyingEffect* data)
{
	reinterpret_cast<void(__stdcall*)(CFlyingEffectSlot*, SSlotArgsFlyingEffect*)>(0x589338)(this, data);
}
shok::ClassId EGL::CFlyingEffectSlot::GetClassIdentifier() const
{
	return Identifier;
}
void* __stdcall EGL::CFlyingEffectSlot::CastToIdentifier(shok::ClassId id)
{
	return nullptr;
}

EGL::CGLEEffectProps* EGL::CEffect::LogicProps() const
{
	return (*EGL::CGLEEffectsProps::GlobalObj)->GetLogic(this->EffectType);
}

void EGL::CFlyingEffect::FixOnLoad()
{
	auto* pr = this->LogicProps();
	this->FlyingEffectProps = dynamic_cast<EGL::CFlyingEffectProps*>(pr);
	auto& slot = this->FlyingEffectSlot;
	slot.Speed = this->FlyingEffectProps->Speed; // buggy, wrong offset, should be fixed, but for old save just in case
}

void GGL::CArrowEffect::FixOnLoad()
{
	EGL::CFlyingEffect::FixOnLoad();
	this->ArrowEffectProps = dynamic_cast<GGL::CArrowEffectProps*>(this->FlyingEffectProps);
}

void GGL::CCannonBallEffect::FixOnLoad()
{
	EGL::CFlyingEffect::FixOnLoad();
	this->CannonBallEffectProps = dynamic_cast<GGL::CCannonBallEffectProps*>(this->FlyingEffectProps);
}

void EGL::CFlyingEffect::HookOnLoadFix()
{
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 4, {
			reinterpret_cast<void*>(0x7775F8),
			reinterpret_cast<void*>(0x778E38),
			reinterpret_cast<void*>(0x7776A4),
		} };
		*reinterpret_cast<void**>(0x7775F8) = CppLogic::Hooks::MemberFuncPointerToVoid(&CFlyingEffect::FixOnLoad, 0);
		*reinterpret_cast<void**>(0x778E38) = CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CArrowEffect::FixOnLoad, 0);
		*reinterpret_cast<void**>(0x7776A4) = CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CCannonBallEffect::FixOnLoad, 0);
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 6, {
			reinterpret_cast<void*>(0x589798),
		} };
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x589798), CppLogic::Hooks::MemberFuncPointerToVoid(&CFlyingEffect::GetHeightsOverride, 0));
	}
}


bool GGL::CCannonBallEffect::FixDamageClass = false;
bool GGL::CCannonBallEffect::AddDamageSourceOverride = false;
void __fastcall GGL::CCannonBallEffect::CannonFromCreatorAdd(GGL::CCannonBallEffect* th, CProjectileEffectCreator* cr)
{
	if (GGL::CCannonBallEffect::FixDamageClass) {
		th->DamageClass = cr->DamageClass;
		if (GGL::CCannonBallEffect::AddDamageSourceOverride)
			th->AdvancedDamageSourceOverride = cr->AdvancedDamageSourceOverride;
	}
	else {
		th->DamageClass = shok::DamageClassId::Invalid;
		th->AdvancedDamageSourceOverride = shok::AdvancedDealDamageSource::Unknown;
	}
}

void NAKED_DEF GGL::CCannonBallEffect::CannonFromCreatorAddASM() {
	__asm {
		mov[esi + 0x0C8], eax;
		mov eax, [edi + 0x38];
		mov[esi + 0x0CC], eax;

		mov ecx, esi;
		mov edx, edi;
		call GGL::CCannonBallEffect::CannonFromCreatorAdd;

		push 0x4FF951;
		ret;
	}
}

GGL::CCannonBallEffect* GGL::CCannonBallEffect::CtorAdd() {
	auto* f = reinterpret_cast<GGL::CCannonBallEffect*(__thiscall*)(GGL::CCannonBallEffect*)>(0x4ff3de);
	f(this);
	AdvancedDamageSourceOverride = shok::AdvancedDealDamageSource::Unknown;
	return this;
}

bool HookFromCreator_Hooked = false;
void GGL::CCannonBallEffect::HookFromCreator()
{
	if (HookFromCreator_Hooked)
		return;
	HookFromCreator_Hooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4FF942), 0x4FF951 - 0x4FF942 };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4FF942), &CannonFromCreatorAddASM, reinterpret_cast<void*>(0x4FF951));
}

void __declspec(naked) arrowonhit_damage() {
	__asm {
		mov ebx, 0;
		mov bl, [esi + 50 * 4 + 3]; // AdvancedDamageSourceOverride
		cmp ebx, 0;
		jne pu;
		mov ebx, 2; // arrow

	pu:
		push ebx;
		push 1;
		push 1;
		push 1;

		push[esi + 22 * 4]; // effect player

		push ecx;
		push eax;

		mov ecx, [ebp - 0x10];
		call EGL::CGLEEntity::AdvancedHurtEntityByStatic;

		push 0x5113CF;
		ret;
	};
}
void GGL::CArrowEffect::HookDealDamage()
{
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x40, {
		reinterpret_cast<void*>(0x5113C2),
	} };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x5113C2), &arrowonhit_damage, reinterpret_cast<void*>(0x5113CF));
}

const BB::SerializationData GGL::CArrowEffect::SerializationData[] = {
	BB::SerializationData::AutoBaseClass<GGL::CArrowEffect, EGL::CFlyingEffect>(),
	BB::SerializationData::FieldData("FiringEntityID", offsetof(CArrowEffect, AttackerID), sizeof(AttackerID), reinterpret_cast<const BB::FieldSerializer*>(0x828a2c)),
	BB::SerializationData::FieldData("TargetEntityID", offsetof(CArrowEffect, TargetID), sizeof(TargetID), reinterpret_cast<const BB::FieldSerializer*>(0x828a2c)),
	BB::SerializationData::FieldData("OverrideDamage", offsetof(CArrowEffect, DamageAmount), sizeof(DamageAmount), reinterpret_cast<const BB::FieldSerializer*>(0x828a2c)),
	BB::SerializationData::FieldData("Misses", offsetof(CArrowEffect, Misses), sizeof(Misses), reinterpret_cast<const BB::FieldSerializer*>(0x8289ec)),
	// added
	AutoMemberSerialization(CArrowEffect, AdvancedDamageSourceOverride),
	BB::SerializationData::GuardData(),
};

void __declspec(naked) cannonballhit_damage() {
	__asm {
		push 1; // range affects dmg

		mov eax, [esi + 212];
		cmp eax, 0;
		jne pu;

		mov eax, 3;
	pu:
		push eax; // source

		push 1; // stat
		push 1; // xp
		push 1; // feedback
		push [esi + 52 * 4]; // dmgclass
		push [esi + 48 * 4]; // player
		push edx; // dmg
		push edx; // range
		fstp dword ptr [esp]; // replace range

		lea eax, [esi + 16 * 4]; // pos
		push eax;
		push ebx; // attacker
		call EGL::CGLEEntity::AdvancedDealAoEDamage;

		mov eax, [esi + 0xC4];
		push 0x4FF51B;
		ret;
	};
}
void GGL::CCannonBallEffect::HookDealDamage()
{
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x40, {
		reinterpret_cast<void*>(0x4FF4EB)
	} };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4FF4EB), &cannonballhit_damage, reinterpret_cast<void*>(0x4FF51B));
}

EGL::CFlyingEffect* EGL::CFlyingEffect::CurrentHittingEffect = nullptr;
void (*EGL::CFlyingEffect::FlyingEffectOnHitCallback2)(EGL::CFlyingEffect* eff) = nullptr;
void (*EGL::CFlyingEffect::FlyingEffectOnHitCallback)(EGL::CFlyingEffect* eff) = nullptr;
inline void(__thiscall* const CannonBallOnHit)(GGL::CCannonBallEffect* th) = reinterpret_cast<void(__thiscall*)(GGL::CCannonBallEffect*)>(0x4FF476);
void GGL::CCannonBallEffect::OnHitHooked()
{
	EGL::CFlyingEffect::CurrentHittingEffect = this;
	if (EGL::CFlyingEffect::FlyingEffectOnHitCallback)
		EGL::CFlyingEffect::FlyingEffectOnHitCallback(this);
	if (EGL::CFlyingEffect::FlyingEffectOnHitCallback2)
		EGL::CFlyingEffect::FlyingEffectOnHitCallback2(this);
	CannonBallOnHit(this);
	EGL::CFlyingEffect::CurrentHittingEffect = nullptr;
	// TODO remove rewriting vtable after kimichura removes the reset of it
	HookOnHit();
}

const BB::SerializationData GGL::CCannonBallEffect::SerializationData[] = {
	BB::SerializationData::AutoBaseClass<GGL::CCannonBallEffect, EGL::CFlyingEffect>(),
	BB::SerializationData::FieldData("FiringEntityID", offsetof(CCannonBallEffect, AttackerID), sizeof(AttackerID), reinterpret_cast<const BB::FieldSerializer*>(0x8236c0)),
	BB::SerializationData::FieldData("PlayerID", offsetof(CCannonBallEffect, PlayerID), sizeof(PlayerID), reinterpret_cast<const BB::FieldSerializer*>(0x8236c0)),
	BB::SerializationData::FieldData("OverrideDamage", offsetof(CCannonBallEffect, DamageAmount), sizeof(DamageAmount), reinterpret_cast<const BB::FieldSerializer*>(0x8236c0)),
	BB::SerializationData::FieldData("OverrideDamageRange", offsetof(CCannonBallEffect, AoERange), sizeof(AoERange), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)),
	BB::SerializationData::FieldData("DamageClass", offsetof(CCannonBallEffect, DamageClass), sizeof(DamageClass), reinterpret_cast<const BB::FieldSerializer*>(0x860558)),
	// added
	AutoMemberSerialization(CCannonBallEffect, AdvancedDamageSourceOverride),
	BB::SerializationData::GuardData(),
};

inline void(__thiscall* const ArrowOnHit)(GGL::CArrowEffect* th) = reinterpret_cast<void(__thiscall*)(GGL::CArrowEffect*)>(0x511336);
void GGL::CArrowEffect::OnHitHooked()
{
	EGL::CFlyingEffect::CurrentHittingEffect = this;
	if (EGL::CFlyingEffect::FlyingEffectOnHitCallback)
		EGL::CFlyingEffect::FlyingEffectOnHitCallback(this);
	if (EGL::CFlyingEffect::FlyingEffectOnHitCallback2)
		EGL::CFlyingEffect::FlyingEffectOnHitCallback2(this);
	ArrowOnHit(this);
	EGL::CFlyingEffect::CurrentHittingEffect = nullptr;
	HookOnHit();
}
void EGL::CFlyingEffect::HookOnHit()
{
	CppLogic::Hooks::SaveVirtualProtect vp{ 4, {reinterpret_cast<void*>(0x778E48),
			reinterpret_cast<void*>(0x7776B4) }};
	*reinterpret_cast<void**>(0x778E48) = CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CArrowEffect::OnHitHooked, 0);
	*reinterpret_cast<void**>(0x7776B4) = CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CCannonBallEffect::OnHitHooked, 0);
}

const BB::SerializationData EGL::CFlyingEffectSlot::SerializationData[] = {
	BB::SerializationData::FieldData("StartTurn", offsetof(CFlyingEffectSlot, StartTurn), sizeof(StartTurn), reinterpret_cast<const BB::FieldSerializer*>(0x8236c0)),
	BB::SerializationData::FieldData("a", offsetof(CFlyingEffectSlot, HeightPolyQuadratic), sizeof(HeightPolyQuadratic), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)),
	BB::SerializationData::FieldData("b", offsetof(CFlyingEffectSlot, HeightPolyLinear), sizeof(HeightPolyLinear), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)),
	BB::SerializationData::FieldData("c", offsetof(CFlyingEffectSlot, HeightPolyConst), sizeof(HeightPolyConst), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)),
	BB::SerializationData::EmbeddedData("Position", offsetof(CFlyingEffectSlot, Position), sizeof(Position), reinterpret_cast<const BB::SerializationData*>(0x85d9b0)),
	BB::SerializationData::EmbeddedData("StartPosition", offsetof(CFlyingEffectSlot, StartPosition), sizeof(StartPosition), reinterpret_cast<const BB::SerializationData*>(0x85d9b0)),
	BB::SerializationData::FieldData("Orientation", offsetof(CFlyingEffectSlot, FlightDirection), sizeof(FlightDirection), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)),
	BB::SerializationData::FieldData("Speed", offsetof(CFlyingEffectSlot, FlightDirection), sizeof(FlightDirection), reinterpret_cast<const BB::FieldSerializer*>(0x8236a0)), // to keep the misplaced offset out of the actual speed variable
	// added
	AutoMemberSerialization(CFlyingEffectSlot, TargetPosition),
	AutoMemberSerialization(CFlyingEffectSlot, LastPosition),
	AutoMemberSerializationName(CFlyingEffectSlot, FlightDirection, "SpeedFixed"),
	BB::SerializationData::GuardData(),
};

const BB::SerializationData EGL::CFlyingEffect::SerializationData[] = {
	BB::SerializationData::AutoBaseClass<CFlyingEffect, CEffect>(),
	AutoMemberSerialization(CFlyingEffect, FlyingEffectSlot),
	BB::SerializationData::EmbeddedData("TargetPosition", offsetof(CFlyingEffect, TargetPosition), sizeof(TargetPosition), reinterpret_cast<const BB::SerializationData*>(0x85d9b0)),
	BB::SerializationData::GuardData(),
};

void EGL::CFlyingEffect::HookFixStorage() {
	static bool Hooked = false;
	if (Hooked)
		return;
	Hooked = true;
	auto* cf = *BB::CClassFactory::GlobalObj;
	auto entry = cf->Info.find(CFlyingEffect::Identifier);
	if (entry == cf->Info.end())
		throw 0;
	entry->second.SData = SerializationData;

	entry = cf->Info.find(GGL::CArrowEffect::Identifier);
	if (entry == cf->Info.end())
		throw 0;
	entry->second.SData = GGL::CArrowEffect::SerializationData;

	entry = cf->Info.find(GGL::CCannonBallEffect::Identifier);
	if (entry == cf->Info.end())
		throw 0;
	entry->second.SData = GGL::CCannonBallEffect::SerializationData;

	// arrow init & copy AdvancedDamageSourceOverride
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 0x40, {
			reinterpret_cast<byte*>(0x4DBA20),
			reinterpret_cast<byte*>(0x511637),
		} };
		// projectile creator bigger zero for AdvancedDamageSourceOverride
		*reinterpret_cast<byte*>(0x4DBA20) = 0x89; // mov [esi+0x44], al -> mov [esi+0x44], eax
		// arrow projcetile AdvancedDamageSourceOverride
		*reinterpret_cast<byte*>(0x511634) = 0x8B; // mov al, [edi+0x44] -> mov eax, [edi+0x44]
		*reinterpret_cast<byte*>(0x511637) = 0x89; // mov [esi+0xC8], al -> mov [esi+0xC8], eax
	}
	// cannonball init & copy AdvancedDamageSourceOverride
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 0x40, {
			reinterpret_cast<byte*>(0x004FF605),
		} };
		static_assert(sizeof(GGL::CCannonBallEffect) == 0xd8);
		*reinterpret_cast<byte*>(0x004FF605) = 0xd8;
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4ff61d), CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CCannonBallEffect::CtorAdd, 0));
	}
}

static inline void(__stdcall* const rain_slot_fill)(GGL::CEffectRain::CSlotStartTurn* th, EGL::SSlotArgsStartTurn* d) = reinterpret_cast<void(__stdcall*)(GGL::CEffectRain::CSlotStartTurn*, EGL::SSlotArgsStartTurn*)>(0x5170E0);
void __stdcall GGL::CEffectRain::CSlotStartTurn::FillSlot(EGL::SSlotArgsStartTurn* data)
{
	return rain_slot_fill(this, data);
}

RWE::RpLight* __cdecl setcolor_nop(RWE::RpLight* l, void* color) {
	return l;
}
void __stdcall displayeff_light_updategametime(int, float) {

}
void GD::CDisplayEffectLightning::HookColorOverride(bool active)
{
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 5, {
			reinterpret_cast<void*>(0x4875FB),
		} };
		void* target = active ? static_cast<void*>(&setcolor_nop) : reinterpret_cast<void*>(0x6274C0);
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4875FB), target);
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ 5, {
			reinterpret_cast<void*>(0x76AE18),
		} };
		void* target = active ? static_cast<void*>(&displayeff_light_updategametime) : reinterpret_cast<void*>(0x4874BB);
		*reinterpret_cast<void**>(0x76AE18) = target;
	}
}

ED::IEffect* ED::CDEVisibleEffectManager::GetDisplayForEffectID(shok::EffectId id)
{
	for (auto& e : Effects) {
		if (e.ID == id)
			return e.Effect;
	}
	return nullptr;
}

void ED::CDEVisibleEffectManager::DestroyDisplayForEffect(shok::EffectId id)
{
	struct data { // NOLINT(*-pro-type-member-init)
		data* p;
		data* n;
		VisEffect e;
	};
	data* d = nullptr;
	for (auto& e : Effects) {
		if (e.ID == id) {
			int v = reinterpret_cast<int>(&e.Effect);
			v -= offsetof(data, e.Effect);
			d = reinterpret_cast<data*>(v);
		}
	}
	if (d == nullptr)
		return;
	int nexout = 0;
	delete d->e.Effect;
	reinterpret_cast<void(__thiscall*)(int, void*, data*)>(0x7221EF)(reinterpret_cast<int>(this) + 8, &nexout, d);
}
