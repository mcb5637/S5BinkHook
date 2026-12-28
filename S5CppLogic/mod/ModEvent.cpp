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
