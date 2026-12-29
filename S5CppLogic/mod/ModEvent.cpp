#include "ModEvent.h"

#include <shok/s5_scriptsystem.h>
#include <shok/globals/s5_classfactory.h>

void CppLogic::Mod::Event::RegisterClasses() {
	auto* cf = *BB::CClassFactory::GlobalObj;
	cf->AddClassToFactory<SerializedLuaEvent>();
}

CppLogic::Mod::Event::SerializedLuaEvent::SerializedLuaEvent(shok::NetEventIds id, std::string data) : BB::CEvent(id), Data(std::move(data)) {
}
CppLogic::Mod::Event::SerializedLuaEvent::SerializedLuaEvent(shok::EventIDs id, std::string data) : BB::CEvent(id), Data(std::move(data)) {
}
CppLogic::Mod::Event::SerializedLuaEvent::SerializedLuaEvent() : BB::CEvent(shok::EventIDs{}) {
}

shok::ClassId __stdcall CppLogic::Mod::Event::SerializedLuaEvent::GetClassIdentifier() const {
	return Identifier;
}

const BB::SerializationData CppLogic::Mod::Event::SerializedLuaEvent::SerializationData[] {
	BB::SerializationData::AutoBaseClass<SerializedLuaEvent, BB::CEvent>(),
	AutoMemberSerialization(SerializedLuaEvent, Data),
	BB::SerializationData::GuardData(),
};

void* CppLogic::Mod::Event::SerializedLuaEvent::operator new(size_t s) {
	return shok::New(s);
}
void CppLogic::Mod::Event::SerializedLuaEvent::operator delete(void* p) {
	shok::Free(p);
}

void CppLogic::Mod::Event::SerializedLuaEvent::NetEventSyncCall(SerializedLuaEvent* ev) {
	ev->EventTypeId = static_cast<int>(shok::EventIDs::CppLogicEvent_SyncLuaCall);
	auto* st = *EScr::CScriptTriggerSystem::GlobalObj;
	st->RunTrigger(ev);
	ev->EventTypeId = static_cast<int>(shok::NetEventIds::CppL_SyncLuaCall);
}

CppLogic::Mod::Event::AdvHurtEvent::AdvHurtEvent(shok::EventIDs e, shok::EntityId aid, shok::EntityId tid, int dmg, shok::AdvancedDealDamageSource sou, shok::PlayerId attpl)
	: EGL::CEvent2Entities(e, aid, tid)
{
	Damage = dmg;
	Source = sou;
	AttackerPlayer = attpl;
}
shok::ClassId __stdcall CppLogic::Mod::Event::AdvHurtEvent::GetClassIdentifier() const
{
	return Identifier;
}

CppLogic::Mod::Event::ResourceEvent::ResourceEvent(shok::EventIDs e, shok::EntityId id, shok::ResourceType rt, int am)
	: EGL::CEvent1Entity(e, id)
{
	Type = rt;
	ResourceAmount = am;
}
shok::ClassId __stdcall CppLogic::Mod::Event::ResourceEvent::GetClassIdentifier() const
{
	return Identifier;
}

CppLogic::Mod::Event::ConversionEvent::ConversionEvent(shok::EventIDs e, shok::EntityId id, shok::EntityId told, shok::EntityId tnew)
	: BB::CEvent(e)
{
	ConverterId = id;
	TargetIDOld = told;
	TargetIDNew = tnew;
}
shok::ClassId __stdcall CppLogic::Mod::Event::ConversionEvent::GetClassIdentifier() const
{
	return Identifier;
}
void* __stdcall CppLogic::Mod::Event::ConversionEvent::CastToIdentifier(shok::ClassId id)
{
	if (id == EGL::IEventEntityID::Identifier)
		return static_cast<EGL::IEventEntityID*>(this);
	if (id == EGL::IEvent2Entities::Identifier)
		return static_cast<EGL::IEvent2Entities*>(this);
	return nullptr;
}
shok::EntityId CppLogic::Mod::Event::ConversionEvent::GetEntityID() const
{
	return ConverterId;
}
shok::EntityId CppLogic::Mod::Event::ConversionEvent::GetActorID() const
{
	return TargetIDOld;
}
shok::EntityId CppLogic::Mod::Event::ConversionEvent::GetTargetID() const
{
	return TargetIDNew;
}

CppLogic::Mod::Event::AdvHurtByEvent::AdvHurtByEvent(shok::EventIDs e, shok::EntityId aid, int dmg, shok::AdvancedDealDamageSource sou, shok::PlayerId attpl)
	: EGL::CEvent1Entity(e, aid)
{
	Damage = dmg;
	Source = sou;
	AttackerPlayer = attpl;
}
shok::ClassId __stdcall CppLogic::Mod::Event::AdvHurtByEvent::GetClassIdentifier() const
{
	return Identifier;
}

CppLogic::Mod::Event::CanBuySettlerEvent::CanBuySettlerEvent(shok::EventIDs e, shok::EntityId buyat, shok::EntityId target, shok::EntityTypeId tobuy, bool vc, bool cost, bool moti, bool alarm, bool hqpop)
	: EGL::CEvent1Entity(e, buyat), ToBuy(tobuy), Target(target), VCPop(vc), Cost(cost), Motivation(moti), Alarm(alarm), HQPop(hqpop)
{
}
shok::ClassId __stdcall CppLogic::Mod::Event::CanBuySettlerEvent::GetClassIdentifier() const
{
	return Identifier;
}

CppLogic::Mod::Event::PaydayEvent::PaydayEvent(shok::EventIDs e, shok::ResourceType sell, shok::ResourceType buy, float buyAm, shok::PlayerId pl, float sellam, float moti) :
	CEventGoodsTraded(e, sell, buy, buyAm, static_cast<shok::EntityId>(static_cast<int>(pl)), sellam), MotivationChange(moti) {
}

shok::PlayerId CppLogic::Mod::Event::PaydayEvent::GetPlayerID() const {
	return static_cast<shok::PlayerId>(static_cast<int>(Entity));
}

shok::ClassId __stdcall CppLogic::Mod::Event::PaydayEvent::GetClassIdentifier() const {
	return Identifier;
}

void* __stdcall CppLogic::Mod::Event::PaydayEvent::CastToIdentifier(shok::ClassId id) {
	if (id == EGL::IEventEntityID::Identifier)
		return static_cast<EGL::IEventEntityID*>(this);
	if (id == EGL::IEventPlayerID::Identifier)
		return static_cast<EGL::IEventPlayerID*>(this);
	return nullptr;
}

CppLogic::Mod::Event::EntityAndTechEvent::EntityAndTechEvent(shok::EventIDs e, shok::EntityId ent, shok::TechnologyId tech, shok::PlayerId pl)
	: EGL::CEvent1Entity(e, ent), Technology(tech), Player(pl) {
}
shok::ClassId __stdcall CppLogic::Mod::Event::EntityAndTechEvent::GetClassIdentifier() const {
	return Identifier;
}
void* __stdcall CppLogic::Mod::Event::EntityAndTechEvent::CastToIdentifier(shok::ClassId id) {
	if (id == GGL::IEventTributeUniqueID::Identifier)
		return static_cast<GGL::IEventTributeUniqueID*>(this);
	if (id == EGL::IEventPlayerID::Identifier)
		return static_cast<EGL::IEventPlayerID*>(this);
	return CEvent1Entity::CastToIdentifier(id);
}
int CppLogic::Mod::Event::EntityAndTechEvent::GetTributeID() const {
	return static_cast<int>(Technology);
}
shok::PlayerId CppLogic::Mod::Event::EntityAndTechEvent::GetPlayerID() const {
	return Player;
}

CppLogic::Mod::Event::TechProgressEvent::TechProgressEvent(shok::EventIDs e, shok::EntityId id1, shok::EntityId id2, shok::TechnologyId tech, float progress)
	: EGL::CEvent2Entities(e, id1, id2), Technology(tech), Progress(progress) {
}
shok::ClassId __stdcall CppLogic::Mod::Event::TechProgressEvent::GetClassIdentifier() const {
	return Identifier;
}
void* __stdcall CppLogic::Mod::Event::TechProgressEvent::CastToIdentifier(shok::ClassId id) {
	if (id == GGL::IEventTributeUniqueID::Identifier)
		return static_cast<GGL::IEventTributeUniqueID*>(this);
	return CEvent2Entities::CastToIdentifier(id);
}
int CppLogic::Mod::Event::TechProgressEvent::GetTributeID() const {
	return static_cast<int>(Technology);
}

CppLogic::Mod::Event::ConstructionProgressEvent::ConstructionProgressEvent(shok::EventIDs id, shok::EntityId ent, float prog)
	: CEvent1Entity(id, ent), Progress(prog) {
}
shok::ClassId __stdcall CppLogic::Mod::Event::ConstructionProgressEvent::GetClassIdentifier() const {
	return Identifier;
}
