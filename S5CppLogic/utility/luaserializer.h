#pragma once
#include <map>
#include <format>
#include <shok/s5_forwardDecls.h>
#include <shok/s5_baseDefs.h>
#include <shok/s5_defines.h>
#include <shok/globals/s5_classfactory.h>
#include <shok/globals/s5_filesystem.h>
#include <shok/s5_scriptsystem.h>
#include <luaext.h>
#include <utility/EnumIdManagerMagic.h>
#include <luapp/luapp_serialization.h>

namespace CppLogic::Serializer {
	class ObjectToLuaSerializer {
		static void SerializeField(luaext::State L, void* o, const BB::SerializationData* s, bool keypushed = false);
		static void SerializeFields(luaext::State L, void* o, const BB::SerializationData* s);
		static void SerializePushField(luaext::State L, void* o, const BB::SerializationData* s);
		static void SerializeList(luaext::State L, void* o, const BB::SerializationData* s);

		static void DeserializeField(luaext::State L, void* o, const BB::SerializationData* s, bool valuepushed = false);
		static void DeserializeCheckField(luaext::State L, void* o, const BB::SerializationData* s);
		static void DeserializeFields(luaext::State L, void* o, const BB::SerializationData* s);
		static void DeserializeList(luaext::State L, void* o, const BB::SerializationData* s);
	public:
		static void Serialize(luaext::State L, void* o, const BB::SerializationData* seri, shok::ClassId id = shok::ClassId::Invalid);
		static void Serialize(luaext::State L, BB::IObject* o);

		// if o nullptr, gets created, if id 0, gets read from lua, in this case also checks seri for 0
		static void* Deserialize(luaext::State L, void* o, const BB::SerializationData* seri, shok::ClassId id = shok::ClassId::Invalid, std::initializer_list<shok::ClassId> whitelisted_ids = {});
		static void Deserialize(luaext::State L, BB::IObject* o);

		static void DumpClassSerializationData(luaext::State L, const BB::SerializationData* seri);
		static void DumpClassSerializationData(luaext::State L, shok::ClassId id);
	};

	class FastBinarySerializer {
		static void SerializeField(BB::IStream& s, void* o, const BB::SerializationData* seri);
		static void SerializeFields(BB::IStream& s, void* o, const BB::SerializationData* seri);
		static void SerializeList(BB::IStream& s, void* o, const BB::SerializationData* seri);

		static void DeserializeField(BB::IStream& s, void* o, const BB::SerializationData* seri);
		static void DeserializeFields(BB::IStream& s, void* o, const BB::SerializationData* seri);
		static void DeserializeList(BB::IStream& s, void* o, const BB::SerializationData* seri);

	public:
		static void Serialize(BB::IStream& s, void* o, const BB::SerializationData* seri);
		static void Serialize(BB::IStream& s, BB::IObject* o, shok::ClassId id = shok::ClassId::Invalid);

		// if o nullptr, gets created, if id 0, gets read from lua, in this case also checks seri for 0
		static void* Deserialize(BB::IStream& s, void* o, const BB::SerializationData* seri, shok::ClassId id = shok::ClassId::Invalid, std::initializer_list<shok::ClassId> whitelisted_ids = {});
		static void Deserialize(BB::IStream& s, BB::IObject* o);
	};

	struct S5IO {
		BB::IStream& Stream;

		void Write(std::span<const char> data)
		{
			Stream.Write(data.data(), data.size());
		}

		void Read(std::span<char> data)
		{
			auto l = Stream.Read(data.data(), data.size());
			if (l != data.size())
				throw std::format_error{ "read error, eof" };
		}
	};


	extern std::map<std::string, lua::CFunction, std::less<>> UserdataDeserializer;
	/// <summary>
	/// better serialization of lua states.
	/// serialize writes the type (so it can write a reference instead).
	/// deserialize checks type then dispatches.
	/// <para>to serialize userdata: put a serializer function into metatable[UserdataSerializerMetaEvent], func(ud)->typenameString, anything.</para>
	/// <para>and registry a deserializer for that name in UserdataDeserializer[typenameString] = lua::CppToCFunction&lt;...&gt;, func(anything)->ud.
	/// anything can be any serializable lua value, including a table, but may not reference the to-be-serialized userdata (other serializable userdata is allowed).</para>
	/// <para>you may use CppLogic::Serializer::ObjectToLuaSerializer to turn a C++ object via BB::SerializationData into a table and back.</para>
	/// </summary>
	template<bool DataOnly>
	class AdvLuaStateSerializer : public lua::serialization::LuaSerializer<S5IO, luaext::State, DataOnly> {
	public:
		AdvLuaStateSerializer(BB::IStream& io, lua_State* l)
		: lua::serialization::LuaSerializer<S5IO, luaext::State, DataOnly>(S5IO{io}, luaext::State{l}) {
			this->GetUserdataDeserializer = [](std::string_view k) {
				auto i = UserdataDeserializer.find(k);
				if (i == UserdataDeserializer.end())
					throw std::format_error{ "unknown userclass" };
				return i->second;
			};
			this->IsGlobalSkipped = [](std::string_view v) {
				auto* nse = EScr::LuaStateSerializer::DoNotSerializeGlobals();
				for (const auto& i : *nse) {
					if (v == i)
						return true;
				}
				return false;
			};
		}
	};

	class StructAccess;
	class BBObjectAccess;
	class ListAccess;
	class FieldAccess;
	class ObjectAccess {
	public:
		virtual ~ObjectAccess() = default;

		enum class Type : int {
			Field,
			Struct,
			BBObject,
			List,
		};

		ObjectAccess(std::string_view name, void* obj, const BB::SerializationData* sd, int id, void(*onWrite)(int id));

		std::string_view SDName;
		const BB::SerializationData* SeriData;
		void* Object;
		int Id;
		void(*OnWrite)(int id);

		static int Name(luaext::State L);
		template<class T>
		static int AsSubClass(luaext::State L) {
			L.CheckUserClass<T>(1);
			L.SetTop(1);
			return 1;
		}

	protected:
		static void PushSD(luaext::State L, std::string_view n, void* obj, const BB::SerializationData* sd, int id = 0, void(*onWrite)(int id) = nullptr, bool listElement = false);
	public:
		static void PushObject(luaext::State L, std::string_view n, BB::IObject* obj, int id = 0, void(*onWrite)(int id) = nullptr, shok::ClassId c = shok::ClassId::Invalid, void** owner = nullptr, void(*onNew)(int id, shok::ClassId c, void** owner) = nullptr);
		static void PushObject(luaext::State L, std::string_view n, void* obj, const BB::SerializationData* sd, int id = 0, void(*onWrite)(int id) = nullptr);

		static constexpr std::array LuaMethods{
			luaext::FuncReference::GetRef<Name>("Name"),
			luaext::FuncReference::GetRef<AsSubClass<FieldAccess>>("AsFieldAccess"),
			luaext::FuncReference::GetRef<AsSubClass<StructAccess>>("AsStructAccess"),
			luaext::FuncReference::GetRef<AsSubClass<BBObjectAccess>>("AsObjectAccess"),
			luaext::FuncReference::GetRef<AsSubClass<ListAccess>>("AsListAccess"),
		};

		static constexpr bool UserClassMetaMethods = true;
	};

	class FieldAccess : public ObjectAccess {
	public:
		static int GetType(luaext::State L);
		static int DataType(luaext::State L);
		static int Get(luaext::State L);
		static int Set(luaext::State L);

		using ObjectAccess::ObjectAccess;

		using InheritsFrom = std::tuple<ObjectAccess>;

		static constexpr std::array LuaMethods{
			luaext::FuncReference::GetRef<GetType>("GetType"),
			luaext::FuncReference::GetRef<DataType>("DataType"),
			luaext::FuncReference::GetRef<Get>("Get"),
			luaext::FuncReference::GetRef<Set>("Set"),
		};
	};

	class StructAccess : public ObjectAccess {
	public:
		static int GetType(luaext::State L);
		static int Fields(luaext::State L);
		static int ByOffset(luaext::State L);

		static int FieldsNext(luaext::State L);

		static int Index(luaext::State L);

		using ObjectAccess::ObjectAccess;

		using InheritsFrom = std::tuple<ObjectAccess>;

		static constexpr std::array LuaMethods{
			luaext::FuncReference::GetRef<GetType>("GetType"),
			luaext::FuncReference::GetRef<Fields>("Fields"),
			luaext::FuncReference::GetRef<Index>("Get"),
			luaext::FuncReference::GetRef<ByOffset>("ByOffset"),
		};

		struct Iter {
			void* Obj;
			const BB::SerializationData* SeriData;
			const BB::SerializationData* CurrentSubObject;
			const BB::SerializationData* Root;
			bool First = true;

			Iter(void* o, const BB::SerializationData* sd);

			bool operator==(std::default_sentinel_t) const;
			[[nodiscard]] Iter begin() const {
				return *this;
			}
			[[nodiscard]] static auto end() {
				return std::default_sentinel;
			}

			std::pair<void*, const BB::SerializationData*> operator*() const;
			Iter& operator++();
			Iter operator++(int) {
				Iter r = *this;
				++(*this);
				return r;
			}
		};
	};

	class BBObjectAccess : public StructAccess {
		void** Owner;
		void(*OnNew)(int id, shok::ClassId c, void** owner);
	public:
		static int GetType(luaext::State L);
		static int ObjectType(luaext::State L);
		static int New(luaext::State L);
		static int IsNullptr(luaext::State L);

		using InheritsFrom = std::tuple<StructAccess>;

		BBObjectAccess(std::string_view name, void* obj, const BB::SerializationData* sd, int id, void(*onWrite)(int id), void** owner = nullptr, void(*onNew)(int id, shok::ClassId c, void** owner) = nullptr);

		static constexpr std::array LuaMethods{
			luaext::FuncReference::GetRef<GetType>("GetType"),
			luaext::FuncReference::GetRef<ObjectType>("ObjectType"),
			luaext::FuncReference::GetRef<New>("New"),
			luaext::FuncReference::GetRef<IsNullptr>("IsNullptr"),
		};
	};

	class ListAccess : public ObjectAccess {
	public:
		static int GetType(luaext::State L);
		static int Elements(luaext::State L);
		static int Size(luaext::State L);
		static int First(luaext::State L);
		static int Insert(luaext::State L);
		static int Remove(luaext::State L);
		static int ListType(luaext::State L);
		static int InsertAt(luaext::State L);
		static int ElementSize(luaext::State L);

		static int ElementsNext(luaext::State L);

		static int Index(luaext::State L);

		using ObjectAccess::ObjectAccess;

		using InheritsFrom = std::tuple<ObjectAccess>;

		static constexpr std::array LuaMethods{
			luaext::FuncReference::GetRef<GetType>("GetType"),
			luaext::FuncReference::GetRef<Elements>("Elements"),
			luaext::FuncReference::GetRef<Size>("Size"),
			luaext::FuncReference::GetRef<First>("First"),
			luaext::FuncReference::GetRef<Insert>("Insert"),
			luaext::FuncReference::GetRef<Remove>("Remove"),
			luaext::FuncReference::GetRef<ListType>("ListType"),
			luaext::FuncReference::GetRef<InsertAt>("InsertAt"),
			luaext::FuncReference::GetRef<ElementSize>("ElementSize"),
		};

	private:
		struct ElementIter {
			std::unique_ptr<BB::SerializationListOptions::Iter, void(__stdcall*)(BB::SerializationListOptions::Iter* i)> Iter;
		};
	};
}

namespace CppLogic {
	template<>
	inline auto GetIdManager<Serializer::ObjectAccess::Type>() {
		return CppLogic::MagicEnum::EnumIdManager<Serializer::ObjectAccess::Type>{};
	}
}
