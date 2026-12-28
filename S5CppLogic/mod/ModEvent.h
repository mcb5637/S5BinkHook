#pragma once
#include <shok/s5_forwardDecls.h>
#include <shok/s5_baseDefs.h>
#include <shok/events/s5_events.h>
#include <shok/events/s5_netevents.h>

namespace CppLogic::Mod::Event {
	void RegisterClasses();

	class SerializedLuaEvent : public BB::CEvent {
	public:
		std::string Data;

		SerializedLuaEvent(shok::NetEventIds id, std::string data);
		SerializedLuaEvent(shok::EventIDs id, std::string data);
		SerializedLuaEvent();

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1030);
		static const BB::SerializationData SerializationData[];

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		void* operator new(size_t s);
		void operator delete(void* p);

		static void NetEventSyncCall(SerializedLuaEvent* ev);
	};
}
