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

	class AdvHurtEvent : public EGL::CEvent2Entities {
	public:
		int Damage;
		shok::AdvancedDealDamageSource Source;
		shok::PlayerId AttackerPlayer;

		AdvHurtEvent(shok::EventIDs e, shok::EntityId aid, shok::EntityId tid, int dmg, shok::AdvancedDealDamageSource sou, shok::PlayerId attpl);

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1001);
	};

	class ResourceEvent : public EGL::CEvent1Entity {
	public:
		shok::ResourceType Type;
		int ResourceAmount;

		ResourceEvent(shok::EventIDs e, shok::EntityId id, shok::ResourceType rt, int am);

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1002);
	};

	class ConversionEvent : public BB::CEvent, public EGL::IEventEntityID, public EGL::IEvent2Entities {
	public:
		shok::EntityId ConverterId;
		shok::EntityId TargetIDOld, TargetIDNew;

		ConversionEvent(shok::EventIDs e, shok::EntityId id, shok::EntityId told, shok::EntityId tnew);

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;

		[[nodiscard]] virtual shok::EntityId GetEntityID() const override;

		[[nodiscard]] virtual shok::EntityId GetActorID() const override;
		[[nodiscard]] virtual shok::EntityId GetTargetID() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1003);
	};

	class AdvHurtByEvent : public EGL::CEvent1Entity {
	public:
		int Damage;
		shok::AdvancedDealDamageSource Source;
		shok::PlayerId AttackerPlayer;

		AdvHurtByEvent(shok::EventIDs e, shok::EntityId aid, int dmg, shok::AdvancedDealDamageSource sou, shok::PlayerId attpl);

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1007);
	};

	class CanBuySettlerEvent : public EGL::CEvent1Entity {
	public:
		shok::EntityTypeId ToBuy;
		shok::EntityId Target;
		bool VCPop, Cost, Motivation, Alarm;
		bool HQPop;

		CanBuySettlerEvent(shok::EventIDs e, shok::EntityId buyat, shok::EntityId target, shok::EntityTypeId tobuy, bool vc, bool cost, bool moti, bool alarm, bool hqpop = true);

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x100F);
	};

	class SaveLoadedEvent : public BB::CEvent {
	public:
		std::string_view Slot;

		inline SaveLoadedEvent(shok::EventIDs id, std::string_view s) : BB::CEvent(id), Slot(s) {}

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1012);
		[[nodiscard]] inline virtual shok::ClassId __stdcall GetClassIdentifier() const override {
			return Identifier;
		}
	};

	class ClickOnMapEvent : public EGL::CEventPosition {
	public:
		shok::Keys ModifiedButton;
		bool Done = false;

		inline ClickOnMapEvent(shok::EventIDs id, const shok::Position& p, shok::Keys modifiedButton)
			: EGL::CEventPosition(id, p), ModifiedButton(modifiedButton) {}

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x102A);
		[[nodiscard]] inline virtual shok::ClassId __stdcall GetClassIdentifier() const override {
			return Identifier;
		}
	};

	class PaydayEvent : public GGL::CEventGoodsTraded, public EGL::IEventPlayerID {
	public:
		float MotivationChange;

		PaydayEvent(shok::EventIDs e, shok::ResourceType sell, shok::ResourceType buy, float buyAm, shok::PlayerId pl, float sellam, float moti);
		[[nodiscard]] virtual shok::PlayerId GetPlayerID() const override;

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x102B);
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;
	};

	class EntityAndTechEvent : public EGL::CEvent1Entity, public GGL::IEventTributeUniqueID, public EGL::IEventPlayerID {
	public:
		shok::TechnologyId Technology;
		shok::PlayerId Player;

		EntityAndTechEvent(shok::EventIDs e, shok::EntityId ent, shok::TechnologyId tech, shok::PlayerId pl);

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x102C);
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;
		[[nodiscard]] virtual int GetTributeID() const override;
		[[nodiscard]] virtual shok::PlayerId GetPlayerID() const override;
	};

	class TechProgressEvent : public EGL::CEvent2Entities, public GGL::IEventTributeUniqueID  {
	public:
		shok::TechnologyId Technology;
		float Progress;

		TechProgressEvent(shok::EventIDs e, shok::EntityId id1, shok::EntityId id2, shok::TechnologyId tech, float progress);

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x102D);
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;
		[[nodiscard]] virtual int GetTributeID() const override;
	};

	class ConstructionProgressEvent : public EGL::CEvent1Entity {
	public:
		float Progress;

		ConstructionProgressEvent(shok::EventIDs id, shok::EntityId ent, float prog);

		static inline constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x102E);
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
	};
}
