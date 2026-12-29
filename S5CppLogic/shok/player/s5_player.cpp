#include "s5_player.h"
#include <shok/s5_defines.h>
#include <shok/globals/s5_maplogic.h>
#include <shok/events/s5_events.h>
#include <shok/s5_scriptsystem.h>
#include <shok/entity/s5_entity.h>
#include <shok/events/s5_netevents.h>
#include <shok/ui/s5_widget.h>
#include <utility/hooks.h>
#include <mod/ModPlayers.h>
#include <mod/ModEvent.h>
#include <utility/savegame_extra.h>

static inline int(__thiscall* const plattracthandlerGetAttLimit)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall*)(GGL::CPlayerAttractionHandler*)>(0x4C216F);
int GGL::CPlayerAttractionHandler::GetAttractionLimit()
{
	return plattracthandlerGetAttLimit(this);
}

static inline int(__thiscall* const plattracthandlerGetAttUsage)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall*)(GGL::CPlayerAttractionHandler*)>(0x4C278B);
int GGL::CPlayerAttractionHandler::GetAttractionUsage()
{
	return plattracthandlerGetAttUsage(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getplayersettlerpayday)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1CDE);
int GGL::CPlayerAttractionHandler::GetWorkerPaydayIncome()
{
	return shok_playerattractionhandler_getplayersettlerpayday(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getnumattractedworkers)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1BAA);
int GGL::CPlayerAttractionHandler::GetNumberOfAttractedWorkers()
{
	return shok_playerattractionhandler_getnumattractedworkers(this);
}
static inline float(__thiscall* const shok_playerattractionhandler_getplayerleaderpayday)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<float(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1D1E);
float GGL::CPlayerAttractionHandler::GetLeaderPaydayCost()
{
	return shok_playerattractionhandler_getplayerleaderpayday(this);
}
int GGL::CPlayerAttractionHandler::GetPaydayFrequency() const {
	auto* extraData = CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.GetExtraPlayer(PlayerID, false);
	auto* attractionProps = *GGL::CPlayerAttractionProps::GlobalObj;
	return extraData != nullptr && extraData->PaydayFrequency > 0 ? extraData->PaydayFrequency : attractionProps->PaydayFrequency;
}
int GGL::CPlayerAttractionHandler::GetTickProgressInPayday() const {
	if (!PaydayActive)
		return 0;
	auto tick = (*EGL::CGLEGameLogic::GlobalObj)->GetTick();
	auto freq = GetPaydayFrequency() * 10;
	return (tick - PaydayFirstOccuraceGameTurn) % freq;
}
static inline int(__thiscall* const shok_playerattractionhandler_getnumleaders)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1B28);
int GGL::CPlayerAttractionHandler::GetNumberOfLeaders()
{
	return shok_playerattractionhandler_getnumleaders(this);
}
static inline bool(__thiscall* const playerattractionhandler_isslotavail)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<bool(__thiscall*)(GGL::CPlayerAttractionHandler*)>(0x4C28D0);
bool GGL::CPlayerAttractionHandler::IsAttractionsSlotAvailable()
{
	return playerattractionhandler_isslotavail(this);
}
static inline bool(__thiscall* const playerattractionhandler_ismotilocked)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<bool(__thiscall*)(GGL::CPlayerAttractionHandler*)>(0x4C1BEC);
bool GGL::CPlayerAttractionHandler::IsMotivationLocked()
{
	return playerattractionhandler_ismotilocked(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getnumsettlers)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1B62);
int GGL::CPlayerAttractionHandler::GetNumberOfSettlers()
{
	return shok_playerattractionhandler_getnumsettlers(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getnummilitary)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C1BCB);
int GGL::CPlayerAttractionHandler::GetNumberOfMilitaryUnits()
{
	return shok_playerattractionhandler_getnummilitary(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getsleepplacelimit)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C21AA);
int GGL::CPlayerAttractionHandler::GetSleepPlaceLimit()
{
	return shok_playerattractionhandler_getsleepplacelimit(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getfreesleepplaces)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C2226);
int GGL::CPlayerAttractionHandler::GetFreeSleepPlaces()
{
	return shok_playerattractionhandler_getfreesleepplaces(this);
}
int GGL::CPlayerAttractionHandler::GetUsedSleepPlaces()
{
	return GetSleepPlaceLimit() - GetFreeSleepPlaces(); // 0x4C22A2 does the same
}
static inline int(__thiscall* const shok_playerattractionhandler_getnummissingsleeplaces)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C2D62);
int GGL::CPlayerAttractionHandler::GetNumberOfWorkersWithoutSleepPlace()
{
	return shok_playerattractionhandler_getnummissingsleeplaces(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getfarmplacelimit)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C22B9);
int GGL::CPlayerAttractionHandler::GetFarmPlaceLimit()
{
	return shok_playerattractionhandler_getfarmplacelimit(this);
}
static inline int(__thiscall* const shok_playerattractionhandler_getfreefarmplaces)(GGL::CPlayerAttractionHandler* th, bool uk) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*, bool)>(0x4C3C4C);
int GGL::CPlayerAttractionHandler::GetFreeFarmPlace()
{
	return shok_playerattractionhandler_getfreefarmplaces(this, true);
}
int GGL::CPlayerAttractionHandler::GetUsedFarmPlaces()
{
	return GetFarmPlaceLimit() - GetFreeFarmPlace(); // 0x4C3D90 does the same
}
static inline int(__thiscall* const shok_playerattractionhandler_getnummissingfarmlaces)(GGL::CPlayerAttractionHandler* th) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*)>(0x4C2D8B);
int GGL::CPlayerAttractionHandler::GetNumberOfWorkersWithoutFarmPlace()
{
	return shok_playerattractionhandler_getnummissingfarmlaces(this);
}
int GGL::CPlayerAttractionHandler::GetTimeToNextPayday() const
{
	auto* f = reinterpret_cast<int(__thiscall* const)(const GGL::CPlayerAttractionHandler*)>(0x4C1AF4);
	return f(this);
}

int GGL::CPlayerAttractionHandler::GetAttractionUsageOfVect(const shok::Vector<shok::EntityId>& v) {
	auto* f = reinterpret_cast<int(__stdcall*)(const shok::Vector<shok::EntityId>*)>(0x4c2335);
	return f(&v);
}

static inline int(__thiscall* const shok_playerattractionhandler_attachworkers)(GGL::CPlayerAttractionHandler* th, bool force) = reinterpret_cast<int(__thiscall* const)(GGL::CPlayerAttractionHandler*, bool)>(0x4C4302);
void GGL::CPlayerAttractionHandler::CheckWorkerAttachment(bool forceReAttach)
{
	shok_playerattractionhandler_attachworkers(this, forceReAttach);
}

inline bool(__thiscall* const playerattractionhand_attachwork)(GGL::CPlayerAttractionHandler* th, shok::EntityId w, shok::EntityId b) = reinterpret_cast<bool(__thiscall*)(GGL::CPlayerAttractionHandler*, shok::EntityId, shok::EntityId)>(0x4C383E);
bool GGL::CPlayerAttractionHandler::AttachWorker(shok::EntityId worker, shok::EntityId building)
{
	return playerattractionhand_attachwork(this, worker, building);
}

shok::EntityId GGL::CPlayerAttractionHandler::PerformSpawnWorker(GGL::CBuilding* workplace, GGL::CBuilding* spawner)
{
	shok::Position spawnPos{};
	spawner->GetDoorPosAbs(&spawnPos);
	EGL::CGLEEntityCreator ct{};
	ct.EntityType = workplace->GetWorkerType();
	ct.Pos = spawnPos;
	ct.PlayerId = workplace->PlayerId;
	shok::EntityId worker = (*EGL::CGLEGameLogic::GlobalObj)->CreateEntity(&ct);
	if (worker == shok::EntityId::Invalid)
		return shok::EntityId::Invalid;
	EGL::CGLEEntity::GetEntityByID(worker)->AttachEntity(shok::AttachmentType::SETTLER_ENTERED_BUILDING, spawner->EntityId, shok::EventIDs::NoDetachEvent, shok::EventIDs::NoDetachEvent);
	if (AttachWorker(worker, workplace->EntityId))
		return worker;
	return shok::EntityId::Invalid;
}

inline int(__thiscall* const playerattractionhand_getusageofvect)(const GGL::CPlayerAttractionHandler* th, const shok::Vector<shok::EntityId>* v) = reinterpret_cast<int(__thiscall*)(const GGL::CPlayerAttractionHandler*, const shok::Vector<shok::EntityId>*)>(0x4C2335);
int GGL::CPlayerAttractionHandler::GetAttractionUsageOfVector(const shok::Vector<shok::EntityId>& v) const
{
	return playerattractionhand_getusageofvect(this, &v);
}
static GGL::CEventGoodsTraded* __cdecl CastGoodsTradedEvent(BB::CEvent* ev) {
	return BB::IdentifierCast<GGL::CEventGoodsTraded, BB::CEvent, CppLogic::Mod::Event::PaydayEvent>(ev);
}
void (*GGL::CPlayerAttractionHandler::OnCheckPayDayCallback)(GGL::CPlayerAttractionHandler* th) = nullptr;
bool HookCheckPayday_Hooked = false;
void GGL::CPlayerAttractionHandler::HookCheckPayday()
{
	if (HookCheckPayday_Hooked)
		return;
	if (CppLogic::HasSCELoader())
		throw std::logic_error("HasSCELoader");
	HookCheckPayday_Hooked = true;
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4c4abe), 0x4c4ac3 - 0x4c4abe };
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4c4abe), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerAttractionHandler::CheckPaydayOverride, 0));
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x513ddc), 0x20 };
		CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x513ddc), &CastGoodsTradedEvent, reinterpret_cast<void*>(0x513de1));
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4e5053), 0x10 };
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4e5053), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerAttractionHandler::GetPaydayFrequency100Override, 0));
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4e50a4), 0x10 };
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4e50a4), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerAttractionHandler::GetTimeToNextPaydayOverride, 0));
	}
}

inline shok::EntityId(__thiscall* const playerattractionhandl_getnearestreachable)(GGL::CPlayerAttractionHandler* th, shok::Vector<shok::EntityId>* v, shok::Position* p) = reinterpret_cast<shok::EntityId(__thiscall*)(GGL::CPlayerAttractionHandler*, shok::Vector<shok::EntityId>*, shok::Position*)>(0x4C205C);
void __thiscall GGL::CPlayerAttractionHandler::CheckWorkerSpawnHook()
{
	struct Data {
		shok::EntityTypeId WorkerType;
		shok::EntityId Workplace;
		float Weight;
	};

	EGL::CGLEGameLogic* gl = *EGL::CGLEGameLogic::GlobalObj;
	if ((gl->GetTick() % (1000 / 100 * (*GGL::CPlayerAttractionProps::GlobalObj)->AttractionFrequency)) != 0) {
		return;
	}
	if (VillageCenterArray.size() == 0 && HeadquarterArray.size() == 0)
		return;
	shok::List<Data> data{};
	reinterpret_cast<void(__thiscall*)(GGL::CPlayerAttractionHandler*, shok::List<Data>*)>(0x4C46BB)(this, &data);
	for (const auto& d : data) {
		auto* wp = BB::IdentifierCast<GGL::CBuilding>(EGL::CGLEEntity::GetEntityByID(d.Workplace));
		shok::Position approachpos = wp->GetAbsoluteApproachPos();
		shok::EntityId spawner = playerattractionhandl_getnearestreachable(this, &VillageCenterArray, &approachpos);
		if (spawner == shok::EntityId::Invalid)
			spawner = playerattractionhandl_getnearestreachable(this, &HeadquarterArray, &approachpos);
		if (spawner == shok::EntityId::Invalid)
			continue;
		auto* sp = BB::IdentifierCast<GGL::CBuilding>(EGL::CGLEEntity::GetEntityByID(spawner));
		CppLogic::Mod::Event::CanBuySettlerEvent ev{ shok::EventIDs::CppLogicEvent_CanBuySettler, spawner, d.Workplace, d.WorkerType,
			AIPlayerFlag || (GetAttractionUsage() < GetAttractionLimit()), true, !IsMotivationLocked(), !sp->WorkerAlarmModeActive };
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
		if (ev.Motivation && ev.VCPop && ev.Alarm)
			PerformSpawnWorker(wp, sp);
		return;
	}
}
bool HookWorkerSpawn_Hooked = false;
void GGL::CPlayerAttractionHandler::HookWorkerSpawn()
{
	if (HookWorkerSpawn_Hooked)
		return;
	if (CppLogic::HasSCELoader())
		throw std::logic_error("HasSCELoader");
	HookWorkerSpawn_Hooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4C4AB7), 10 };
	CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4C4AB7), CppLogic::Hooks::MemberFuncPointerToVoid(&GGL::CPlayerAttractionHandler::CheckWorkerSpawnHook, 0));
}

int __thiscall GGL::CPlayerAttractionHandler::CannonsInProgressAttraction() const
{
	if (!CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.CannonInProgressAttraction)
		return 0;
	int i = 0;
	for (shok::EntityId id : WorkBuildingsArray) {
		const EGL::CGLEEntity* e = EGL::CGLEEntity::GetEntityByID(id);
		auto* f = e->GetBehavior<GGL::CFoundryBehavior>();
		if (f != nullptr && f->CannonType != shok::EntityTypeId::Invalid) {
			const auto* et = CppLogic::GetEntityType(f->CannonType);
			const auto* sp = BB::IdentifierCast<GGL::CGLSettlerProps>(et->LogicProps);
			if (sp != nullptr)
				i += sp->AttractionSlots;
		}
	}
	return i;
}

void GGL::CPlayerAttractionHandler::CheckPaydayOverride() {
	if (!PaydayActive) {
		if (GetNumberOfAttractedWorkers() > 0 || (GetNumberOfLeaders() > 0 && PayLeaderFlag)) {
			PaydayActive = true;
			PaydayFirstOccuraceGameTurn = (*EGL::CGLEGameLogic::GlobalObj)->GetTick();
		}
		return;
	}
	auto* attractionProps = *GGL::CPlayerAttractionProps::GlobalObj;
	if (GetTickProgressInPayday() == 0) {
		auto* st = (*GGL::CGLGameLogic::GlobalObj)->GetPlayer(PlayerID);
		auto tax = static_cast<float>(st->GetTotalTaxAmount());
		auto moti = st->GetTaxMotivationChange();
		float pay = 0.0f;
		if (PayLeaderFlag)
			pay = GetLeaderPaydayCost();

		if (OnCheckPayDayCallback)
			OnCheckPayDayCallback(this);
		CppLogic::Mod::Event::PaydayEvent ev{shok::EventIDs::CppLogicEvent_OnPayday, shok::ResourceType::Gold, shok::ResourceType::GoldRaw,
			tax, PlayerID, pay, moti
		};
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);

		st->CurrentResources.AddToType(shok::ResourceType::GoldRaw, ev.BuyAmount);
		if (ev.MotivationChange != 0.0f)
			st->ChangeMotivationForAllWorkers(ev.MotivationChange, shok::WorkerReason::Taxes);
		if (ev.SellAmount > 0.0f) {
			if (!st->CurrentResources.SubFromType(shok::ResourceType::Gold, ev.SellAmount, static_cast<float>(attractionProps->PlayerMoneyDispo)))
				st->CurrentResources.SubFromType(shok::ResourceType::Gold, st->CurrentResources.GetResourceAmountFromType(shok::ResourceType::Gold, true), static_cast<float>(attractionProps->PlayerMoneyDispo));
		}

		EGL::CNetEventPlayerID feedback{shok::FeedbackEventIds::FEEDBACK_EVENT_PAYDAY, PlayerID};
		EGUIX::FeedbackEventHandler::GlobalObj()->FireEvent(&feedback);
	}
}

int GGL::CPlayerAttractionHandler::GetTimeToNextPaydayOverride() const {
	return (GetPaydayFrequency() * 10 - GetTickProgressInPayday()) * 100;
}
int GGL::CPlayerAttractionHandler::GetPaydayFrequency100Override() const {
	return GetPaydayFrequency() * 1000;
}

int GGL::CPlayerAttractionHandler::GetAttractionUsageOverride() const {
	int r = GetAttractionUsageOfVect(FreeWorkerArray);
	r += GetAttractionUsageOfVect(EmployedWorkerArray);
	r += GetAttractionUsageOfVect(SoldierArray);
	r += GetAttractionUsageOfVect(LeaderArray);
	r += GetAttractionUsageOfVect(SerfArray);
	r += CannonsInProgressAttraction();
	if (CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.AttractionTriggers) {
		GGL::CEventPlayerIDInteger ev{shok::EventIDs::CppLogicEvent_CalculateAttractionUsage, PlayerID, r};
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
		r = ev.Data;
	}
	return r;
}

int GGL::CPlayerAttractionHandler::GetAttractionLimitOverride() const {
	int r = 0;
	for (auto id : VillageCenterArray) {
		auto* e = EGL::CGLEEntity::GetEntityByID(id);
		auto* bp = BB::IdentifierCast<GGL::CGLBuildingProps>(e->GetEntityType()->LogicProps);
		if (bp != nullptr) {
			r += bp->NumberOfAttractableSettlers;
		}
	}
	if (CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.AttractionTriggers) {
		GGL::CEventPlayerIDInteger ev{shok::EventIDs::CppLogicEvent_CalculateAttractionLimit, PlayerID, r};
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
		r = ev.Data;
	}
	return r;
}

void GGL::CPlayerAttractionHandler::HookAttractionCannonInProgress()
{
	static bool AttractionCannonInProgress_Hooked = false;
	if (AttractionCannonInProgress_Hooked)
		return;
	AttractionCannonInProgress_Hooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x10, {
		reinterpret_cast<void*>(0x4c278b),
		reinterpret_cast<void*>(0x4c216f),
	} };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4c278b), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerAttractionHandler::GetAttractionUsageOverride, 0), reinterpret_cast<void*>(0x4c2795));
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4c216f), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerAttractionHandler::GetAttractionLimitOverride, 0), reinterpret_cast<void*>(0x4c2176));
}

static inline shok::UpgradeCategoryId(__thiscall* const upgrademanager_getucatbybuilding)(GGL::CUpgradeManager* th, shok::EntityTypeId id) = reinterpret_cast<shok::UpgradeCategoryId(__thiscall*)(GGL::CUpgradeManager*, shok::EntityTypeId)>(0x4B3CA6);
shok::UpgradeCategoryId GGL::CUpgradeManager::GetUpgradeCategoryOfEntityType(shok::EntityTypeId etype)
{
	return upgrademanager_getucatbybuilding(this, etype);
}

static inline shok::EntityTypeId(__thiscall* const upmanager_getetybyucat)(GGL::CUpgradeManager* th, shok::UpgradeCategoryId ucat) = reinterpret_cast<shok::EntityTypeId(__thiscall*)(GGL::CUpgradeManager*, shok::UpgradeCategoryId)>(0x4B3280);
shok::EntityTypeId GGL::CUpgradeManager::GetTypeByUCat(shok::UpgradeCategoryId ucat)
{
	return upmanager_getetybyucat(this, ucat);
}

static inline void(__thiscall* const upmanager_addcat)(GGL::CUpgradeManager* th, shok::UpgradeCategoryId ucat, shok::EntityTypeId ety) = reinterpret_cast<void(__thiscall*)(GGL::CUpgradeManager*, shok::UpgradeCategoryId, shok::EntityTypeId)>(0x4B3D42);
void GGL::CSettlerUpgradeManager::AddCategory(shok::UpgradeCategoryId ucat, shok::EntityTypeId firstEntity)
{
	upmanager_addcat(this, ucat, firstEntity);
}

static inline GGL::CBuildingUpgradeManager::ScholarInfo* (__thiscall* const buildupmanager_getscolarinfo)(void* th, shok::UpgradeCategoryId* ucat) = reinterpret_cast<GGL::CBuildingUpgradeManager::ScholarInfo * (__thiscall*)(void*, shok::UpgradeCategoryId*)>(0x4CA5A2);
void GGL::CBuildingUpgradeManager::AddCategory(shok::UpgradeCategoryId ucat, shok::EntityTypeId firstEntity, int maxscholar)
{
	upmanager_addcat(this, ucat, firstEntity);
	auto* i = buildupmanager_getscolarinfo(&ScholarInfoElement, &ucat);
	i->CurrentAmount = 0;
	i->MaxAmount = maxscholar;
}

static inline void(__thiscall* const trademng_resdata_adjust)(GGL::CTradeManager::ResData* th, float a, bool b) = reinterpret_cast<void(__thiscall*)(GGL::CTradeManager::ResData*, float, bool)>(0x4C866C);
void GGL::CTradeManager::ResData::AdjustPrice(float amount, bool buyed)
{
	trademng_resdata_adjust(this, amount, buyed);
}

static inline void(__thiscall* const tradeorder_setdata)(GGL::CTradeManager::TradeOrder* th, shok::PlayerId pl, shok::ResourceType s, shok::ResourceType bu, float am) = reinterpret_cast<void(__thiscall*)(GGL::CTradeManager::TradeOrder*, shok::PlayerId, shok::ResourceType, shok::ResourceType, float)>(0x4E7CFF);
void GGL::CTradeManager::TradeOrder::SetData(shok::PlayerId player, shok::ResourceType sellTy, shok::ResourceType buyTy, float buyAm)
{
	tradeorder_setdata(this, player, sellTy, buyTy, buyAm);
}
static inline bool(__thiscall* const tradeorder_isvalid)(GGL::CTradeManager::TradeOrder* th) = reinterpret_cast<bool(__thiscall*)(GGL::CTradeManager::TradeOrder*)>(0x516E6E);
bool GGL::CTradeManager::TradeOrder::IsTradeValid()
{
	return tradeorder_isvalid(this);
}
static inline float(__thiscall* const tradeorder_getpmax)(GGL::CTradeManager::TradeOrder* th) = reinterpret_cast<float(__thiscall*)(GGL::CTradeManager::TradeOrder*)>(0x516EFD);
float GGL::CTradeManager::TradeOrder::GetProgressMax()
{
	return tradeorder_getpmax(this);
}
bool GGL::CTradeManager::TradeOrder::IsFinished()
{
	return GetProgressMax() <= ProgressAmount; // also 0x5170B3
}
static inline bool(__thiscall* const tradeorder_remsell)(GGL::CTradeManager::TradeOrder* th) = reinterpret_cast<bool(__thiscall*)(GGL::CTradeManager::TradeOrder*)>(0x516F45);
bool GGL::CTradeManager::TradeOrder::RemoveSellRes()
{
	return tradeorder_remsell(this);
}
static inline bool(__thiscall* const tradeorder_complete)(GGL::CTradeManager::TradeOrder* th, bool rs) = reinterpret_cast<bool(__thiscall*)(GGL::CTradeManager::TradeOrder*, bool)>(0x517027);
void GGL::CTradeManager::TradeOrder::Complete(bool removeSell)
{
	tradeorder_complete(this, removeSell);
}
static inline bool(__thiscall* const tradeorder_adv)(GGL::CTradeManager::TradeOrder* th, float p) = reinterpret_cast<bool(__thiscall*)(GGL::CTradeManager::TradeOrder*, float)>(0x517080);
void GGL::CTradeManager::TradeOrder::AdvanceProgress(float p)
{
	tradeorder_adv(this, p);
}

static inline void(__thiscall* const trademng_applytrade)(GGL::CTradeManager* th, const GGL::CTradeManager::TradeOrder* o) = reinterpret_cast<void(__thiscall*)(GGL::CTradeManager*, const GGL::CTradeManager::TradeOrder*)>(0x4C8903);
void GGL::CTradeManager::ApplyPriceChangesOfTrade(const TradeOrder* o)
{
	trademng_applytrade(this, o);
}

static inline GGL::CTradeManager::ResData* (__thiscall* const trademng_getres)(GGL::CTradeManager* th, shok::ResourceType rt) = reinterpret_cast<GGL::CTradeManager::ResData * (__thiscall*)(GGL::CTradeManager*, shok::ResourceType)>(0x4C8732);
GGL::CTradeManager::ResData* GGL::CTradeManager::GetResource(shok::ResourceType rt)
{
	return trademng_getres(this, rt);
}

float GGL::CTradeManager::GetRelativePrice(shok::ResourceType buy, shok::ResourceType sell)
{
	return reinterpret_cast<float(__thiscall*)(GGL::CTradeManager*, shok::ResourceType, shok::ResourceType)>(0x4C89C5)(this, buy, sell);
}

GGL::CTechConditionPredicate::CTechConditionPredicate()
{
	*reinterpret_cast<int*>(this) = vtp;
}
GGL::CPreConditionPredicate::CPreConditionPredicate()
{
	*reinterpret_cast<int*>(this) = vtp;
}

bool GGL::PlayerTechManager::Tech::AddTechProgressRaw(shok::TechnologyId techId, int amount)
{
	auto* f = reinterpret_cast<bool(__thiscall*)(Tech*, shok::TechnologyId, int)>(0x4A1A29);;
	return f(this, techId, amount);
}
inline void(__thiscall* const techmng_researched)(GGL::PlayerTechManager* th, shok::TechnologyId t, shok::EntityId id) = reinterpret_cast<void(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId, shok::EntityId)>(0x4A1C6D);
void GGL::PlayerTechManager::TechResearched(shok::TechnologyId techId, shok::EntityId researcherId)
{
	techmng_researched(this, techId, researcherId);
}
inline void(__thiscall* const techmng_addprogworker)(GGL::PlayerTechManager* th, shok::TechnologyId t, float a) = reinterpret_cast<void(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId, float)>(0x4A1D02);
void GGL::PlayerTechManager::AddTechProgressWorker(shok::TechnologyId techId, float amount)
{
	techmng_addprogworker(this, techId, amount);
}
inline bool(__thiscall* const techmng_checktechreq)(GGL::PlayerTechManager* th, shok::TechnologyId t, const GGL::CTechConditionPredicate* p) = reinterpret_cast<bool(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId, const GGL::CTechConditionPredicate*)>(0x4A2640);
bool GGL::PlayerTechManager::CheckTechnologyRequirementsFor(shok::TechnologyId tech, const CTechConditionPredicate& p)
{
	return techmng_checktechreq(this, tech, &p);
}
inline bool(__thiscall* const techmng_checkallreq)(GGL::PlayerTechManager* th, shok::TechnologyId t, const GGL::CTechConditionPredicate* p) = reinterpret_cast<bool(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId, const GGL::CTechConditionPredicate*)>(0x4A2772);
bool GGL::PlayerTechManager::CheckAllRequirementsFor(shok::TechnologyId tech, const CTechConditionPredicate& p)
{
	return techmng_checkallreq(this, tech, &p);
}
inline shok::TechState(__thiscall* const techmng_getstate)(GGL::PlayerTechManager* th, shok::TechnologyId t) = reinterpret_cast<shok::TechState(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId)>(0x4A2A8D);
shok::TechState GGL::PlayerTechManager::GetTechState(shok::TechnologyId tech)
{
	return techmng_getstate(this, tech);
}
inline void(__thiscall* const techmng_forceresearch)(GGL::PlayerTechManager* th, shok::TechnologyId t) = reinterpret_cast<void(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId)>(0x4A1CE0);
void GGL::PlayerTechManager::ForceResearch(shok::TechnologyId tech)
{
	return techmng_forceresearch(this, tech);
}

void GGL::PlayerTechManager::AddExtendedTechProgress(shok::EntityId worker, shok::EntityId build, shok::TechnologyId tech, float amount) {
	if (CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.ResearchTriggers) {
		CppLogic::Mod::Event::TechProgressEvent ev{
			shok::EventIDs::CppLogicEvent_ResearchProgress,
			worker,
			build,
			tech,
			amount
		};
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
		amount = ev.Progress;
	}
	AddTechProgressWorker(tech, amount);
}

void GGL::PlayerTechManager::ForceResearchNoFeedback(shok::TechnologyId tech)
{
	int te = static_cast<int>(tech);
	TechnologyState[te].TechStatus = shok::TechState::Researched;
	TechnologyState[te].ResearchProgress = 0;

	lua::State L{ *EScr::CScriptTriggerSystem::GameState };
	int t = L.GetTop();
	L.Push("GameCallback_OnTechnologyResearched");
	L.GetGlobal();
	L.Push(static_cast<int>(PlayerID));
	L.Push(te);
	L.Push(0);
	L.PCall(3, 0);
	L.SetTop(t);

	(*GGL::CGLGameLogic::GlobalObj)->GetPlayer(PlayerID)->Statistics.AddTechResearched(tech);
}
void GGL::PlayerTechManager::HookResearchTrigger() {
	static bool HookResearchTrigger_Hooked = false;
	if (HookResearchTrigger_Hooked)
		return;
	HookResearchTrigger_Hooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x10, {
		reinterpret_cast<void*>(0x4a1b42),
		reinterpret_cast<void*>(0x4a1ca5),
	}};
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4a1b42), CppLogic::Hooks::MemberFuncPointerToVoid(&PlayerTechManager::TickOverride, 0), reinterpret_cast<void*>(0x4a1b47));
	CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x4a1ca5), CppLogic::Hooks::MemberFuncPointerToVoid(&PlayerTechManager::ResearchedCallbackOverride, 0));
}
void GGL::PlayerTechManager::StartResearch(shok::TechnologyId tech, shok::EntityId res) {
	auto* f = reinterpret_cast<void(__thiscall*)(PlayerTechManager*, shok::TechnologyId, shok::EntityId)>(0x4A29DD);
	f(this, tech, res);
}
void GGL::PlayerTechManager::StartResearchWithTrigger(shok::TechnologyId tech, shok::EntityId res) {
	StartResearch(tech, res);
	if (!CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.ResearchTriggers)
		return;
	CppLogic::Mod::Event::EntityAndTechEvent ev{shok::EventIDs::CppLogicEvent_StartResearch, res, tech, PlayerID};
	(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
}
void GGL::PlayerTechManager::TickOverride() {
	auto v = TechnologyInProgress.SaveVector();
	auto prog = (*EGL::CGLEGameLogic::GlobalObj)->InGameTime->TicksPerMS;
	for (auto it = v.Vector.begin(); it != v.Vector.end();) {
		auto tid = *it;
		auto& tech = TechnologyState[static_cast<int>(tid)];
		auto am = prog;
		if (CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.ResearchTriggers) {
			CppLogic::Mod::Event::TechProgressEvent ev{
				shok::EventIDs::CppLogicEvent_ResearchProgress,
				shok::EntityId::Invalid,
				tech.ResearcherId,
				tid,
				static_cast<float>(am) / Tech::ProgressFactor,
			};
			(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
			am = static_cast<int>(ev.Progress * Tech::ProgressFactor);
		}
		if (tech.AddTechProgressRaw(tid, am)) {
			TechResearched(tid, tech.ResearcherId);
			it = v.Vector.erase(it);
		}
		else {
			++it;
		}
	}
}
void GGL::PlayerTechManager::ResearchedCallbackOverride(GGL::CNetEventEventTechnologyPlayerIDAndEntityID* ev) {
	if (CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.ResearchTriggers) {
		CppLogic::Mod::Event::EntityAndTechEvent e{
			shok::EventIDs::LogicEvent_ResearchDone,
			ev->EntityID,
			ev->TechId,
			ev->PlayerID
		};
		(*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&e);
	}
	auto* f = reinterpret_cast<void(__thiscall*)(PlayerTechManager*, CNetEventEventTechnologyPlayerIDAndEntityID*)>(0x4a1ad9);
	f(this, ev);
}

static inline void(__thiscall* const tributemanager_setdata)(GGL::PlayerTributesManager* th, int tid, const shok::CostInfo* c, shok::EntityId ownerent, shok::PlayerId offeringpl, const char* txt) = reinterpret_cast<void(__thiscall*)(GGL::PlayerTributesManager*, int, const shok::CostInfo*, shok::EntityId, shok::PlayerId, const char*)>(0x4BE63E);
void GGL::PlayerTributesManager::SetTributeData(int tid, const shok::CostInfo& c, shok::EntityId ownerEntityId, shok::PlayerId offeringPlayerId, const char* text)
{
	tributemanager_setdata(this, tid, &c, ownerEntityId, offeringPlayerId, text);
}
static inline bool(__thiscall* const tributemanager_remove)(GGL::PlayerTributesManager* th, int tid) = reinterpret_cast<bool(__thiscall*)(GGL::PlayerTributesManager*, int)>(0x4BE520);
bool GGL::PlayerTributesManager::RemoveTribute(int tid)
{
	return tributemanager_remove(this, tid);
}
bool GGL::PlayerTributesManager::PayTribute(int tid) {
	auto* f = reinterpret_cast<bool(__thiscall*)(PlayerTributesManager*, int)>(0x4be562);
	return f(this, tid);
}

static inline void(__thiscall* const questmanager_setdata)(GGL::PlayerQuestManager* th, int qid, GGL::PlayerQuestManager::QuestStatus qty, const char* name, const char* txt, const shok::Position* p, int info) = reinterpret_cast<void(__thiscall*)(GGL::PlayerQuestManager*, int, GGL::PlayerQuestManager::QuestStatus, const char*, const char*, const shok::Position*, int)>(0x4C8474);
void GGL::PlayerQuestManager::SetQuestData(int questId, QuestStatus questType, const char* name, const char* text, const shok::Position* pos, bool info)
{
	questmanager_setdata(this, questId, questType, name, text, pos, info);
}
static inline void(__thiscall* const questmanager_settype)(GGL::PlayerQuestManager* th, int qid, GGL::PlayerQuestManager::QuestStatus qty, int info) = reinterpret_cast<void(__thiscall*)(GGL::PlayerQuestManager*, int, GGL::PlayerQuestManager::QuestStatus, int)>(0x4C8564);
void GGL::PlayerQuestManager::SetQuestType(int questId, QuestStatus questType, bool info)
{
	questmanager_settype(this, questId, questType, info);
}
static inline void(__thiscall* const questmanager_setpos)(GGL::PlayerQuestManager* th, int qid, const shok::Position* p, int info) = reinterpret_cast<void(__thiscall*)(GGL::PlayerQuestManager*, int, const shok::Position*, int)>(0x4C80B4);
void GGL::PlayerQuestManager::SetQuestPosition(int questId, const shok::Position* pos, bool info)
{
	questmanager_setpos(this, questId, pos, info);
}
static inline bool(__thiscall* const questmanager_removequest)(GGL::PlayerQuestManager* th, int qid, int info) = reinterpret_cast<bool(__thiscall*)(GGL::PlayerQuestManager*, int, int)>(0x4C818E);
bool GGL::PlayerQuestManager::RemoveQuest(int questId, bool info)
{
	return questmanager_removequest(this, questId, info);
}

unsigned int __stdcall GGL::CResourceStatistics::GetClassIdentifier() const
{
	return 0xC1488787;
}

unsigned int __stdcall GGL::CGameStatistics::GetClassIdentifier() const
{
	return 0x964BEA57;
}

inline void(__thiscall* const gamestatistics_addtech)(GGL::CGameStatistics* th, shok::TechnologyId t) = reinterpret_cast<void(__thiscall*)(GGL::CGameStatistics*, shok::TechnologyId)>(0x4C15A1);
void GGL::CGameStatistics::AddTechResearched(shok::TechnologyId tech)
{
	gamestatistics_addtech(this, tech);
}
inline void(__thiscall* const gamestatistics_resrefined)(GGL::CGameStatistics* th, shok::ResourceType rt, float am) = reinterpret_cast<void(__thiscall*)(GGL::CGameStatistics*, shok::ResourceType, float)>(0x4E101E);
void GGL::CGameStatistics::OnResRefined(shok::ResourceType rt, float am)
{
	gamestatistics_resrefined(this, rt, am);
}
inline void(__thiscall* const gamestatistics_resmined)(GGL::CGameStatistics* th, shok::ResourceType rt, float am) = reinterpret_cast<void(__thiscall*)(GGL::CGameStatistics*, shok::ResourceType, float)>(0x4E6544);
void GGL::CGameStatistics::OnResMined(shok::ResourceType rt, float am)
{
	gamestatistics_resmined(this, rt, am);
}

void* GGL::CGameStatistics::operator new(size_t s)
{
	return shok::Malloc(s);
}
void GGL::CGameStatistics::operator delete(void* p) {
	shok::Free(p);
}

GGL::CGameStatistics& GGL::CGameStatistics::operator=(const CGameStatistics &other) {
	auto f = reinterpret_cast<CGameStatistics*(__thiscall*)(CGameStatistics*, const CGameStatistics*)>(0x4c174b);
	f(this, &other);
	return *this;
}

static inline shok::DiploState(__thiscall* const shok_GGL_CPlayerStatus_getDiploState)(GGL::PlayerDiplomacyManager* d, shok::PlayerId p) = reinterpret_cast<shok::DiploState(__thiscall*)(GGL::PlayerDiplomacyManager * d, shok::PlayerId p)>(0x4B4D5B);
shok::DiploState GGL::CPlayerStatus::GetDiploStateTo(shok::PlayerId p)
{
	return shok_GGL_CPlayerStatus_getDiploState(&DiplomacyData, p);
}

static inline shok::TechState(__thiscall* const playerstatus_gettechstatus)(GGL::PlayerTechManager* th, shok::TechnologyId tech) = reinterpret_cast<shok::TechState(__thiscall*)(GGL::PlayerTechManager*, shok::TechnologyId)>(0x4A2A8D);
shok::TechState GGL::CPlayerStatus::GetTechStatus(shok::TechnologyId tech)
{
	return playerstatus_gettechstatus(&TechnologyStates, tech);
}

static inline int(__thiscall* const playerstatus_gettaxperworker)(GGL::CPlayerStatus* th) = reinterpret_cast<int(__thiscall*)(GGL::CPlayerStatus*)>(0x4B4AC5);
int GGL::CPlayerStatus::GetTaxPerWorker()
{
	return playerstatus_gettaxperworker(this);
}

int GGL::CPlayerStatus::GetTotalTaxAmount() {
	auto* f = reinterpret_cast<int(__thiscall*)(GGL::CPlayerStatus*)>(0x4b4dd5);
	return f(this);
}

float GGL::CPlayerStatus::GetTaxMotivationChange() {
	auto* f = reinterpret_cast<float(__thiscall*)(GGL::CPlayerStatus*)>(0x4b4ad7);
	return f(this);
}

static inline int(__thiscall* const playerstatus_getlevytaxperworker)(GGL::CPlayerStatus* th) = reinterpret_cast<int(__thiscall*)(GGL::CPlayerStatus*)>(0x4B4A93);
int GGL::CPlayerStatus::GetLevyTaxPerWorker()
{
	return playerstatus_getlevytaxperworker(this);
}
static inline int(__thiscall* const playerstatus_getlevytax)(GGL::CPlayerStatus* th) = reinterpret_cast<int(__thiscall*)(GGL::CPlayerStatus*)>(0x4B4AA9);
int GGL::CPlayerStatus::GetLevyTaxAmount()
{
	return playerstatus_getlevytax(this);
}
inline void(__thiscall* const playerstatus_changemoti)(GGL::CPlayerStatus* th, float delta, shok::WorkerReason reason) = reinterpret_cast<void(__thiscall*)(GGL::CPlayerStatus*, float, shok::WorkerReason)>(0x4B5401);
void GGL::CPlayerStatus::ChangeMotivationForAllWorkers(float delta, shok::WorkerReason reason)
{
	playerstatus_changemoti(this, delta, reason);
}
inline void(__thiscall* const playerstatus_changemaxmoti)(GGL::CPlayerStatus* th, float deltan) = reinterpret_cast<void(__thiscall*)(GGL::CPlayerStatus*, float)>(0x4B587F);
void GGL::CPlayerStatus::ChangeMaxMotivation(float delta)
{
	playerstatus_changemaxmoti(this, delta);
}
float GGL::CPlayerStatus::GetAverageMotivation() const
{
	auto* f = reinterpret_cast<float(__thiscall* const)(const GGL::CPlayerStatus*, int)>(0x4B5494);
	return f(this, 0);
}
float GGL::CPlayerStatus::GetCurrentMaxMotivation() const {
	auto* f = reinterpret_cast<float(__thiscall*)(const GGL::CPlayerStatus*)>(0x4b4ae9);
	return f(this);
}
float GGL::CPlayerStatus::GetAbsoluteMaxMotivation() const {
	auto* pl = CppLogic::SavegameExtra::SerializedMapdata::GlobalObj.GetExtraPlayer(PlayerID, false);
	if (pl != nullptr && pl->AbsoluteMaxMotivation > 0.0f)
		return pl->AbsoluteMaxMotivation;
	return (*GGL::CLogicProperties::GlobalObj)->MotivationAbsoluteMaxMotivation;
}

static inline bool(__thiscall* const playerstatus_setstatus)(GGL::CPlayerStatus* th, GGL::CPlayerStatus::PlayerStatus s) = reinterpret_cast<bool(__thiscall*)(GGL::CPlayerStatus*, GGL::CPlayerStatus::PlayerStatus)>(0x4B4B38);
bool GGL::CPlayerStatus::SetState(PlayerStatus s)
{
	return playerstatus_setstatus(this, s);
}

inline bool(__thiscall* const playerstatus_hasresfeedback)(GGL::CPlayerStatus* th, const shok::CostInfo* c, bool fb) = reinterpret_cast<bool(__thiscall*)(GGL::CPlayerStatus*, const shok::CostInfo*, bool)>(0x4B619D);
bool GGL::CPlayerStatus::HasResourcesFeedback(const shok::CostInfo& c, bool feedback)
{
	return playerstatus_hasresfeedback(this, &c, feedback);
}

void GGL::CPlayerStatus::Tick() {
	auto f = reinterpret_cast<void(__thiscall*)(GGL::CPlayerStatus*)>(0x4b4bef);
	f(this);
}

bool GGL::CPlayerStatus::ArePlayersHostile(shok::PlayerId p1, shok::PlayerId p2)
{
	GGL::CPlayerStatus* ps = (*GGL::CGLGameLogic::GlobalObj)->GetPlayer(p1);
	if (!ps)
		return false;
	return ps->GetDiploStateTo(p2) == shok::DiploState::Hostile;
}
bool GGL::CPlayerStatus::ArePlayersFriendly(shok::PlayerId p1, shok::PlayerId p2)
{
	GGL::CPlayerStatus* ps = (*GGL::CGLGameLogic::GlobalObj)->GetPlayer(p1);
	if (!ps)
		return false;
	return ps->GetDiploStateTo(p2) == shok::DiploState::Friendly;
}

bool (*GGL::CPlayerStatus::CanPlaceBuildingCallback)(shok::EntityTypeId entitytype, shok::PlayerId player, shok::Position* pos, float rotation, shok::EntityId buildOnId) = nullptr;

bool Player_HookExtraPlayers = false;
void GGL::CPlayerStatus::HookExtraPlayers() {
	if (Player_HookExtraPlayers)
		return;
	Player_HookExtraPlayers = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x100, {
		reinterpret_cast<void*>(0x4b4d74),
		reinterpret_cast<void*>(0x4b4d5b),
	}};
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4b4d74), &SetDiploExtra, reinterpret_cast<void*>(0x4b4d7e));
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4b4d5b), &GetDiploExtra, reinterpret_cast<void*>(0x4b4d62));
}
bool Player_HookMaxMoti = false;
void GGL::CPlayerStatus::HookMaxMoti() {
	if (Player_HookMaxMoti)
		return;
	Player_HookMaxMoti = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ 0x100, {
		reinterpret_cast<void*>(0x4b4ae9),
	}};
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4b4ae9), CppLogic::Hooks::MemberFuncPointerToVoid(&CPlayerStatus::GetCurrentMaxMotivationOverride, 0), reinterpret_cast<void*>(0x4b4af4));
}

int __stdcall GGL::CPlayerStatus::CanPlaceBuildingHook(shok::EntityTypeId entitytype, shok::PlayerId player, shok::Position* pos, float rotation, shok::EntityId buildOnId)
{
	if (GGL::CPlayerStatus::CanPlaceBuildingCallback)
		return GGL::CPlayerStatus::CanPlaceBuildingCallback(entitytype, player, pos, rotation, buildOnId);
	return true;
}

void GGL::CPlayerStatus::CanPlaceBuildingHookASM() {
	__asm {

		test bl, bl;
		jz retu;

		push[ebp + 0x18];
		push[ebp + 0x14];
		push[ebp + 0x10];
		push[ebp + 0xC];
		push[ebp + 0x8];
		call GGL::CPlayerStatus::CanPlaceBuildingHook;
		jmp modif;

	retu:
		mov al, bl;

	modif:
		mov ecx, [ebp + 0xC];
		pop ebx;
		push 0x4B45BF;
		ret;
	}
}

bool __thiscall GGL::CPlayerStatus::SetDiploExtra(PlayerDiplomacyManager *th, shok::PlayerId p, shok::DiploState d) {
	return CppLogic::Mod::Player::ExtraPlayerManager::GlobalObj().SetDiplomacy(th->PlayerID, p, d);
}

shok::DiploState __thiscall GGL::CPlayerStatus::GetDiploExtra(PlayerDiplomacyManager *th, shok::PlayerId p) {
	return CppLogic::Mod::Player::ExtraPlayerManager::GlobalObj().GetDiplomacy(th->PlayerID, p);
}
float __thiscall GGL::CPlayerStatus::GetCurrentMaxMotivationOverride() const {
	return std::min(CurrentMaxMotivation, GetAbsoluteMaxMotivation());
}

int GGL::PostGameStatisticsHolder::PlayerScores::GetScore(shok::ScoreType t) {
	auto f = reinterpret_cast<int(__thiscall*)(PlayerScores*, shok::ScoreType)>(0x53049d);
	return f(this, t);
}

void GGL::PostGameStatisticsHolder::PlayerScores::ReadScores(shok::PlayerId p) {
	auto f = reinterpret_cast<int(__thiscall*)(PlayerScores*, shok::PlayerId)>(0x4a12eb);
	f(this, p);
}

GGL::PostGameStatisticsHolder::Player* GGL::PostGameStatisticsHolder::GetPlayerRaw(shok::PlayerId p) {
	if (p < shok::PlayerId::P1 || p > shok::PlayerId::P8)
		return nullptr;
	auto* r = &Players[static_cast<int>(p)];
	return r;
}

bool PostGame_HookExtraPlayers_Hooked = false;
void GGL::PostGameStatisticsHolder::HookExtraPlayers() {
	if (PostGame_HookExtraPlayers_Hooked)
		return;
	PostGame_HookExtraPlayers_Hooked = true;
	{
		CppLogic::Hooks::SaveVirtualProtect vp{0x10, {
			reinterpret_cast<void*>(0x5304b4),
		}};
		CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x5304b4), CppLogic::Hooks::MemberFuncPointerToVoid(&PostGameStatisticsHolder::GetPlayerExtra, 0), reinterpret_cast<void*>(0x5304bb));
	}
	{
		CppLogic::Hooks::SaveVirtualProtect vp{0x10, {
			reinterpret_cast<void*>(0x40ca35),
		}};
		// replaces call to shok::SetLowPrecFPU in the only lua func that calls update
		CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40ca35), &UpdatePlayerExtra);
	}
}

GGL::PostGameStatisticsHolder::Player* GGL::PostGameStatisticsHolder::GetPlayerExtra(shok::PlayerId p) {
	auto* r = CppLogic::Mod::Player::ExtraPlayerManager::GlobalObj().TryGetPostgamePlayer(p);
	if (r != nullptr && r->Valid)
		return r;
	return nullptr;
}

void GGL::PostGameStatisticsHolder::UpdatePlayerExtra() {
	try {
		auto& ex = CppLogic::Mod::Player::ExtraPlayerManager::GlobalObj();
		auto max = ex.PrepareCopyToPostgame();
		for (auto p = static_cast<shok::PlayerId>(9); p <= max; ++p) {
			auto& pl = ex.GetGGL(p);
			auto& d = *ex.TryGetPostgamePlayer(p);
			d.Valid = true;
			d.PlayerIsHumanFlag = pl.PlayerIsHumanFlag;
			d.PlayerColorR = pl.PlayerColorR;
			d.PlayerColorG = pl.PlayerColorG;
			d.PlayerColorB = pl.PlayerColorB;
			d.PlayerNameStringRaw = pl.PlayerNameStringRaw;
			d.PlayerNameStringTableKey = pl.PlayerNameStringTableKey;
			d.Scores.ReadScores(p);
			d.GameStatistics = std::make_unique<GGL::CGameStatistics>(shok::PlayerId::P0);
			*d.GameStatistics = pl.Statistics;
		}
	}
	catch (const std::exception& e) {
		shok::LogString("error copying player postgame statistics: %s\n", e.what());
	}
}

bool HookCanPlaceBuilding_Hooked = false;
void GGL::CPlayerStatus::HookCanPlaceBuilding()
{
	if (HookCanPlaceBuilding_Hooked)
		return;
	HookCanPlaceBuilding_Hooked = true;
	CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x4B45B9), 20 };
	CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x4B45B9), &CanPlaceBuildingHookASM, reinterpret_cast<void*>(0x4B45BF));
}
