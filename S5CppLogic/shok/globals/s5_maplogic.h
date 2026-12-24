#pragma once
#include <random>

#include <utility/enumflags.h>
#include <shok/s5_forwardDecls.h>
#include <shok/s5_baseDefs.h>
#include <luaext.h>
#include <shok/ui/s5_ui.h>

namespace EGL {
	class CMapProps;

	class ITerrainVertexColors {
	public:
		virtual ~ITerrainVertexColors() = default;
		// more funcs for serialization

		static inline constexpr int vtp = 0x7841DC;
	};
	class CTerrainVertexColors : public ITerrainVertexColors {
	public:
		int ArraySizeX, ArraySizeY;
		int* VertexColors;

		static inline constexpr int vtp = 0x7841F8;

		static void ToTerrainCoord(shok::Position& p, int* out);
		bool IsCoordValid(const int* out) const;
		int GetTerrainVertexColor(shok::Position& p) const;
		void SetTerrainVertexColor(shok::Position& p, int col); // a,r,g,b each int8
	};

	class CGLETerrainHiResDisplay : public BB::IObject {

	};
	class CGLETerrainHiRes : public CGLETerrainHiResDisplay {
	public:
		friend class EGL::CGLELandscape;
		shok::Vector<int16_t> TerrainHeights;
		int MaxSizeX = 0, MaxSizeY = 0; // 5
		int ArraySizeX = 0, ArraySizeY = 0; // 7

		static inline constexpr int vtp = 0x7837B0;

		// is valid 0x58E0EE thiscall(pos*)
		static void ToTerrainCoord(const shok::Position& p, int* out);
		[[nodiscard]] bool IsCoordValid(const int* out) const;
		[[nodiscard]] bool IsCoordValid(int x, int y) const;
		int GetTerrainHeight(const shok::Position& p);
		void SetTerrainHeight(const shok::Position& p, int h); // int16
	private:
		int GetTerrainHeight(int x, int y);
	};

	class CGLETerrainLowResDisplay : public BB::IObject {

	};
	class CGLETerrainLowRes : public CGLETerrainLowResDisplay {
	public:
		friend class EGL::CGLELandscape;
		shok::Vector<int> Data; // terrain type &0xFF, water type &0x3F00 >>8, water height &0x3FFFC000 >>14
		shok::Vector<int> BridgeHeights;
		int MaxSizeX = 0, MaxSizeY = 0; // 9
		int ArraySizeX = 0, ArraySizeY = 0; // 11

		static inline constexpr int vtp = 0x7837C0;

		static void ToQuadCoord(const shok::Position& p, int* out);
		[[nodiscard]] bool IsCoordValid(const int* out) const;
		[[nodiscard]] bool IsCoordValid(int x, int y) const;
		[[nodiscard]] bool IsBridgeHeightCoordValid(int x, int y) const;
		int GetTerrainTypeAt(const shok::Position& p);
		void SetTerrainTypeAt(const shok::Position& p, int tty); // byte (int8)
		int GetWaterTypeAt(const shok::Position& p);
		void SetWaterTypeAt(const shok::Position& p, int wty); // int6
		int GetWaterHeightAt(const shok::Position& p);
		void SetWaterHeightAt(const shok::Position& p, int wh); // int16
		int GetBridgeHeight(const shok::Position& p);
		void SetBridgeHeight(const shok::Position& p, int bh);
		// hires coords if HiResBridgeHeightEnabled
		int* GetBridgeHeightP(int x, int y);
		static int* __thiscall GetBridgeHeightPStatic(CGLETerrainLowRes* th, int x, int y);


		static bool HiResBridgeHeightEnabled;
		static void EnableHiResBridgeHeight();
		static void ClearBridgeArea();
		static int* Dbg_bh;
	private:
		int GetWaterHeightAt(int x, int y);
		void CheckBridgeHeightSize();
		float GetBridgeHeightFloat(float x, float y);
	};

	// ReSharper disable once CppPolymorphicClassWithNonVirtualPublicDestructor
	class CTiling { // this thing has some strange inheritance going on...
		virtual void unknown0() = 0;
		virtual void unknown1() = 0;
		virtual void unknown2() = 0;
		virtual void unknown3() = 0;
		virtual void unknown4() = 0;
	public:
		virtual void OnPreBlockingAddedAt(int x, int y) = 0;
		virtual void OnPreBlockingMode1Removed(int x, int y) = 0;
		virtual void OnPostBlockingMode2Removed(int x, int y) = 0; // 5
	private:
		virtual void unknown5() = 0;
		virtual void unknown6() = 0;
		virtual void unknown7() = 0;
		virtual void unknown8() = 0;
		virtual void unknown9() = 0;
		virtual void unknown10() = 0;
	public:
		virtual bool GetSomeGlobal() = 0; // 14
	public:
		static inline constexpr int vtp = 0x783BAC;

		// is node on map 0x58E113 cdecl(x,y) (no this)
	};

	class IRegionInfo {
	public:
		virtual ~IRegionInfo() = default;
	};
	class CRegionInfo : public IRegionInfo {
		PADDINGI(1);
		static inline constexpr int vtp = 0x783878;
	};

	// ReSharper disable once CppPolymorphicClassWithNonVirtualPublicDestructor
	class CLandscapeBase {
		virtual void unknown() = 0;
	};
	// ReSharper disable once CppPolymorphicClassWithNonVirtualPublicDestructor
	class CGLELandscape : public CLandscapeBase {
	public:
		enum class BlockingMode : byte {
			None = 0x0,
			Blocked = 0x1,
			BridgeArea = 0x2,
			BuildBlock = 0x4,
			TerrainSlope = 0x8,
		};

		EGL::LandscapeBlockingData* BlockingData = nullptr;
		PADDINGI(1); //  0 array?
		EGL::CTiling* Tiling = nullptr;
		PADDINGI(3); // set/list of BB::TSlotEx1<EGL::CGLEGameLogic,EGL::C2DVector const &>
		EGL::CGLETerrainHiRes* HiRes = nullptr;
		EGL::CGLETerrainLowRes* LowRes = nullptr;
		EGL::CTerrainVertexColors* VertexColors = nullptr; // 9
		bool IsNotWinter = false;

		static inline constexpr int vtp = 0x783C38;

		// only works with 90� rotation steps, cause behind the scenes its still an AA rect. maybe fix if needed.
		struct AdvancedAARectIterator {
			struct Coord {
				int x = 0, y = 0;
			};
			Coord Low, High;

			struct Iter {
			private:
				const AdvancedAARectIterator* I;
				Coord Curr;
			public:
				const Coord& operator*() const;
				bool operator==(const Iter& o) const;
				bool operator!=(const Iter& o) const;
				Iter& operator++();
				Iter operator++(int);
				Iter(const AdvancedAARectIterator& i, const Coord& c);
			};

			AdvancedAARectIterator(const shok::Position& p, const shok::AARect& area, float rot, bool LowRes, bool AddOne);
			AdvancedAARectIterator(const shok::Position& p, const shok::AARect& area, float rot, bool LowRes);
			[[nodiscard]] bool HasNext(const Coord& Curr) const;
			void ToNext(Coord& Curr) const;
			[[nodiscard]] Iter begin() const;
			[[nodiscard]] Iter end() const;
		};

		shok::SectorId GetSector(const shok::Position* p);
		bool GetNearestPositionInSector(const shok::Position* pIn, float range, shok::SectorId sector, shok::Position* pOut);
		shok::Position GetNearestFreePos(const shok::Position* p, float range);
		bool IsValidPos(shok::Position* p);
		shok::Position GetMapSize();
		bool IsPosBlockedInMode(const shok::Position* p, BlockingMode mode);
		[[nodiscard]] BlockingMode GetBlocking(const shok::Position& p) const;
		void FlattenPosForBuilding(const shok::Position& p, const shok::AARect& area, float rot);
		// block for vector of aarect: thiscall 577B07 (this, pos*, vector<aarect>*, float, byte*)
		// unblock for vector of aarect: thiscall 577C12 (this, pos*, vector<aarect>*, float, byte*)
		void ApplyBlocking(const shok::Position& p, const shok::AARect& area, float rot, BlockingMode blockingmode);
		void RemoveBlocking(const shok::Position& p, const shok::AARect& area, float rot, BlockingMode blockingmode);
		void AdvancedApplyBridgeHeight(const shok::Position& p, const shok::AARect& area, float rot, int height);
		void UpdateBlocking(const shok::AARect& area);
		void WeatherChangeBlockingUpdate();
		void AdvancedRemoveBridgeHeight(const shok::Position& p, const shok::AARect& area, float rot);
		void AdvancedApplyBlocking(const shok::Position& p, const shok::AARect& area, float rot, BlockingMode blockingmode);
		void AdvancedRemoveBlocking(const shok::Position& p, const shok::AARect& area, float rot, BlockingMode blockingmode) const;
		[[nodiscard]] bool IsAreaUnblockedInMode(const shok::Position& p, const shok::AARect& area, float rot, BlockingMode mode, bool AddOne) const;
		[[nodiscard]] bool IsAreaNotUnderWater(const shok::Position& p, const shok::AARect& area, float rot, bool AddOne) const;

		bool IsPosUnderwater(const shok::Position& p);
		bool IsWaterAtPosFreezable(const shok::Position& p);

		static inline CGLELandscape** const GlobalObj = reinterpret_cast<EGL::CGLELandscape**>(0x898B84);
		// 0x58E8B0 is blocked by water cdecl(int) as y*mapsize+x
		// 0x58E830 get water blocked cdecl(int) ->0x20000000 if blocked else 0x10000000
		// 578585 get lowres
	private:
		void RemoveSingleBlockingPoint(int x, int y, BlockingMode mode) const; // this probably got inlined by the compiler originally...
	};
	//constexpr int i = offsetof(CGLELandscape, CurrentWeather) / 4;
}


template<>
class enum_is_flags<EGL::CGLELandscape::BlockingMode> : public std::true_type {};

namespace EGL {
	class LandscapeBlockingData {
	public:
		friend class EGL::CGLELandscape;
		int ArraySizeXY;
		byte* data;

		[[nodiscard]] bool IsCoordValid(int x, int y) const;
		shok::Position GetFreeBuildingPlacementPos(const GGL::CGLBuildingProps* bprops, const shok::PositionRot& pos, float range) const;
		[[nodiscard]] EGL::CGLELandscape::BlockingMode GetBlockingData(int x, int y) const;

		// 0x898B80 global to data
		// 57ef15 is blocking at pos set(int x, int y, EGL::CGLELandscape::BlockingMode* mode)
	};

	class CPlayerExplorationUpdate;
	class CPlayerExplorationHandler : public BB::IObject {
	public:
		struct ExCircle {
			int CenterV, CenterW, Radius;
		};

		shok::PlayerId PlayerID;
		unsigned int ShareExplorationWithPlayersMask;
		int SizeX, SizeY; // 3
		EGL::C2DArray1Bit* ExplorationMapWork; // 5 currently updating
		EGL::C2DArray1Bit* ExplorationMapCurrent;
		EGL::C2DArray1Bit* ExplorationMapSeen;
		shok::Vector<ExCircle> ExplorationCircle; // 8
		unsigned int UpdateCounter; // 12

		bool IsPositionExplored(const shok::Position& p);

		// ctor 58D64D thiscall(pid)

		static inline constexpr int vtp = 0x784E04;
		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0xEE20FA93);

		// clears ExplorationMapWork and ExplorationCircle
		void ClearWork();
		void FillCircles();
		size_t DrawNumCirclesIntoWork(const shok::Vector<ExCircle>& from, size_t index, size_t num);
		// swap work & current, then update seen
		void UpdateSeen();
		[[nodiscard]] bool IsUpdateSeenEnabled() const;
	private:
		void UpdateSeenExtra();
		friend class CPlayerExplorationUpdate;
	};

	class CPlayerExplorationUpdate : public BB::IObject {
	public:
		enum class States : int {
			Init = 0,
			ClearAll = 1,
			FillCircles = 2,
			Reset = 3,
			DrawCircles = 4,
			DrawCirclesIdle = 5, // counts down unused draw circle ticks
			UpdateSeen = 6,
		};

		States State;
		shok::PlayerId FirstPlayerToUpdate;
		shok::PlayerId LastPlayerToUpdate;
		shok::PlayerId DrawCirclesCurrentPlayerToUpdate;
		shok::PlayerId DrawCirclesCurrentPlayerDrawCircles;
		size_t DrawCirclesCurrentIndex;
		int DrawCirclesTurnCounter;
		unsigned int DrawCirclesNumCirclesToDrawPerTurn;

		static inline constexpr int vtp = 0x784D1C;
		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x81E57CD);

		void SetPlayersToUpdate(shok::PlayerId first, shok::PlayerId last);

		void Tick(CPlayerExplorationHandler** handlers);

		static void HookExtraPlayers();

	private:
		void Init(CPlayerExplorationHandler** handlers);
		void ClearWork(CPlayerExplorationHandler** handlers);
		void FillCircles(CPlayerExplorationHandler** handlers);
		void Reset();
		void UpdateNumCirclesToDraw(CPlayerExplorationHandler** handlers);
		bool DrawCirclesIncremental(CPlayerExplorationHandler** handlers);
		void UpdateSeen(CPlayerExplorationHandler** handlers);

		void FillCirclesExtra(CPlayerExplorationHandler** handlers) const;
		bool DrawCirclesIncrementalExtra(CPlayerExplorationHandler** handlers);
		void UpdateNumCirclesToDrawExtra(CPlayerExplorationHandler** handlers);
	};
	static_assert(sizeof(CPlayerExplorationUpdate) == 9 * 4);

	class CEntityVectorMap : public BB::IObject {
	public:
		shok::Map<shok::EntityTypeId, shok::Vector<EGL::CGLEEntity*>> Items; // EntityType -> EntityVector.Item

		// ctor 575F0D thiscall()

		static inline constexpr int vtp = 0x783B4C;
		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1A5477F7);

		// remove entity 58d859
	};

	class CPlayerFeedbackHandler : public BB::IObject {
	public:
		struct SingleFeedack {
			int FeedbackReason;
			shok::FeedbackStateId FeedbackState;
			shok::EntityTypeId EntityType;
			int GameTurn;

			auto operator<=>(const SingleFeedack&) const noexcept = default;
		};
		struct SingleArrival {
			shok::EntityTypeId EntityType;
			int GameTurn;
		};
		struct SingleResOut {
			shok::Goods GoodType{};
			shok::Position MapPosition;
			int GameTurn = 0;
		};
		struct GenMessageData {
			int LastGameTurn;
			shok::EntityTypeId EntityID;
		};

		shok::PlayerId PlayerID;
		int UpdateFeedbackFrequency;
		int TimeFeedbackStaysInSystem;
		shok::Array<shok::Set<SingleFeedack>, 7> SettlerFeedbackList; // members SettlerFeedBack
		shok::Vector<SingleArrival> SettlerEntityTypeArrival;
		shok::Array<GenMessageData, 4> GenericMessageData;
		shok::Vector<SingleResOut> ResourceRunningOutMessageData;

		// ctor 58551E thiscall(pid)

		static inline constexpr int vtp = 0x7847A8;
		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0xC375BEA3);

		void Tick();
	};
	static_assert(offsetof(CPlayerFeedbackHandler, SettlerFeedbackList) == 16);
	static_assert(sizeof(CPlayerFeedbackHandler::SettlerFeedbackList) == 12 * 7 + 4);
	static_assert(offsetof(CPlayerFeedbackHandler, SettlerEntityTypeArrival) == 104);
	static_assert(offsetof(CPlayerFeedbackHandler, GenericMessageData) == 120);

	class PlayerManager { // name from the file in savegames
	public:
		struct Player {
			bool PlayerInGame = false;
			// probably not unique ptrs originally, but it makes things easier
			std::unique_ptr<BB::IObject> PlayerData = nullptr; // nullptr mp related?
			std::unique_ptr<CPlayerExplorationHandler> ExplorationHandler = nullptr;
			std::unique_ptr<CPlayerFeedbackHandler> FeedbackHandler = nullptr;
			std::unique_ptr<CEntityVectorMap> EntityVectorMap = nullptr;

			static inline auto* const SerializationData = reinterpret_cast<BB::SerializationData*(__stdcall*)()>(0x575a04);
		};
		shok::Array<Player, 9> Players{};
		CPlayerExplorationUpdate* ExplorationUpdate = nullptr; //46

		EGL::CPlayerExplorationHandler* GetExplorationHandlerByPlayer(shok::PlayerId pl);
		void SetShareExplorationFlag(shok::PlayerId pl1, shok::PlayerId pl2, bool share);
		[[nodiscard]] bool GetSharedExplorationFlag(shok::PlayerId pl1, shok::PlayerId pl2) const;
		void ActivateUpdateOfExplorationForAllPlayers();
		CPlayerExplorationUpdate* GetUpdate(); // creates if nullptr
		bool IsPlayerIngame(shok::PlayerId pl);
		CEntityVectorMap* GetEntityVectorMapByPlayer(shok::PlayerId pl);
		CPlayerFeedbackHandler* GetFeedbackByPlayer(shok::PlayerId pl);

		// activate player thiscall 575F63(pid)
		// activate player callback 8973C8
		// ctor 5757bd()

		// tick 57590d
		// set exploration update all 575884

		// seridata of this thing is 0x897508, but it is missing its guard
		// fixed here
		static const BB::SerializationData SerializationData[];

		static Player* __stdcall GetPlayerExt(shok::PlayerId pl);
		static Player* __stdcall GetPlayerExtIngame(shok::PlayerId pl);

		static void HookExtraPlayers();
	private:
		static void NAKED_DECL ExtraActivatePlayer();
		static bool __stdcall ExtraIsPlayerIngame(shok::PlayerId pl);
		static CPlayerExplorationHandler* __stdcall ExtraGetExplorationHandlerByPlayer(shok::PlayerId pl);
		static CEntityVectorMap* __stdcall ExtraGetEntityVectorMapByPlayer(shok::PlayerId pl);
		static CPlayerFeedbackHandler* __stdcall ExtraGetFeedbackByPlayer(shok::PlayerId pl);
		static void NAKED_DECL ExtraLoadPlayerNumberASM();
		static void __stdcall ExtraLoadPlayerNumber(EGL::CMapProps* p);
		static void NAKED_DECL ExtraDeserializeASM();
		static const BB::SerializationData* ExtraDeserialize();
		void TickExtra();
		void SetUpdateAllExtra();
		void SetSharedExplorationFlagExtra(shok::PlayerId p1, shok::PlayerId p2, bool b);
	};
	static_assert(sizeof(EGL::PlayerManager::Player) * 9 + 4 == 184);
	static_assert(offsetof(EGL::PlayerManager, ExplorationUpdate) == 46 * 4);

	struct LogicGameTime {
		int Tick;
		int TicksPerMS;
		float CurrentWeatherSpeedFactor;

		static inline BB::SerializationData* (__stdcall* const SerializationData)() = reinterpret_cast<BB::SerializationData * (__stdcall*)()>(0x571DF8);
	};

	struct RegionDataEntity { // not sure if it has anything to do with region
		struct Entry {
			shok::Vector<EGL::CGLEEntity*> EntitiesByAccessCategory[7];
			PADDINGI(2);

			shok::Vector<EGL::CGLEEntity*>& GetByAccessCategory(shok::AccessCategory ac);

			// remove entity 587A1C
		};
		shok::Vector<Entry> Data;

		Entry* GetEntry(const shok::Position& p);
		void GetEntryComponents(const shok::Position& p, int& x, int& y);
		Entry* GetEntry(int x, int y);
		static int GetSingleEntryComponent(float x);
	private:
		size_t GetEntryIdByComponents(int x, int y);
		size_t GetEntryId(const shok::Position& p);
		// add entity 587AF1
		// on entity move 587B4D __thiscall(this, entity, lastpos)
		// on entity destroyed 587a4c
	};
	static_assert(sizeof(RegionDataEntity::Entry) == 120);

	// ReSharper disable once CppPolymorphicClassWithNonVirtualPublicDestructor
	class IGLEGameLogic : public BB::IPostEvent {

	};

	class CMapProps : public BB::IObject {
	public:
		int NumberOfPlayer;

		static inline constexpr int vtp = 0x783808;
		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x33ca7b88);
	};

	class IEntitiesSound {

	};
	class CEntitiesSound : public IEntitiesSound {
		// just vtable
		static inline constexpr int vtp = 0x7838b0;
	};

	class IGLEEffectsDisplay {

	};
	class CGLEEffectsDisplay : public IGLEEffectsDisplay {
		// just vtable
		static inline constexpr int vtp = 0x78389c;
	};

	using RandomNumberGenerator = std::linear_congruential_engine<uint32_t, 1812433253, 1, 0>;
	static_assert(sizeof(RandomNumberGenerator) == 4);
	class CGLEGameLogic : public IGLEGameLogic {
		EGL::CGLEEntitiesDisplay* EntitiesDisplay = nullptr;
		EGL::CEntitiesSound* EntitiesSound = nullptr;
		EGL::CGLEEffectsDisplay* EffectsDisplay = nullptr;
		EGL::CGLEGUIInterface* GUIInterface = nullptr;
		PADDINGI(1);
		EGL::CRegionInfo* RegionInfo = nullptr;
		LogicGameTime* InGameTime = nullptr; // 7
		GGlue::WaterPropsLogic* WaterPropsLogic = nullptr;
		EGL::CGLELandscape* Landscape = nullptr; // 9
		RegionDataEntity RegionDataEntityObj; // 10
		PADDINGI(4);
		CMapProps* MapProps = nullptr;
		EGL::PlayerManager* PlayerMng = nullptr; // 19
		PADDINGI(8); // 24 multimap of netevent handlers?, empty
		shok::Vector<EGL::CGLEEntity*> ToDestroy; // 28 not sure of something other that entities ends up here
		EGL::CGLEScripting* Scripting = nullptr;
		BB::IPostEvent* GGL_GameLogic_NeteventHandler = nullptr;
		RandomNumberGenerator RNG; // 34 pretty sure this is not c++ std originally, but this one does the same as the original.
		PADDINGI(1); // 140 something entity distance check?

	private:
		virtual void Destroy() = 0;
	public:
		virtual ~CGLEGameLogic() = default; // 2
	private:
		virtual EGL::CEntitiesSound* GetEntitiesSound() = 0;
		virtual EGL::CGLEGUIInterface* GetGUIInterface() = 0;
		virtual EGL::CGLEEntitiesDisplay* GetEntitiesDisplay() = 0; // 5
		virtual EGL::CGLEEffectsDisplay* GetEffectsDisplay() = 0;
		virtual EGL::CGLETerrainHiRes* GetLandscapeHiRes() = 0;
		virtual EGL::CGLETerrainLowRes* GetLandscapeLowRes() = 0;
		virtual EGL::CGLELandscape* GetLandscape() = 0;
		virtual void unknown8() = 0; // 10
		virtual void unknown9() = 0;
		virtual EGL::CRegionInfo* GetRegionInfo() = 0;
		virtual void Tick() = 0;
		virtual int GetTickVT() = 0;
		virtual void StartMap(const char* mapPath) = 0; // 15
		virtual void Serialize(const char* folder) = 0;
		virtual void Deserialize(const char* folder) = 0;
		virtual void unknown16() = 0;
		virtual void unknown17() = 0;
		virtual CPlayerExplorationHandler* GetExplorationHandlerByPlayer(shok::PlayerId pl) = 0; // 20
		virtual void CalcHash(int* h) = 0; // max entity slot used, entityids, num entities, max effect slot used, RNG, InGameTime->Tick
		virtual shok::EntityId CreateEntity(EGL::CGLEEntityCreator* data, int i) = 0; // 22
	public:
		virtual shok::EffectId CreateEffect(EGL::CGLEEffectCreator* data) = 0;
	private:
		virtual void unknown29() = 0; // add to multimap? at 24
		virtual void HandleNetEvent(BB::CEvent* ev) = 0; // 25 uses multimap? at 24
	public:

		static inline constexpr int vtp = 0x7839CC;

		// ctor 573a36

		shok::EntityId CreateEntity(EGL::CGLEEntityCreator* cr);
		[[nodiscard]] int GetTimeMS() const;
		[[nodiscard]] int GetTick() const;
		[[nodiscard]] float GetTimeSeconds() const;
		void ClearToDestroy();

		static void HookCreateEffect();
		static void(*CreateEffectHookCallback)(shok::EffectId id);

		static void HookOnMapscriptLoaded();
		static void (*OnMapscriptLoaded)();

		static void HookFixDeserialize();

		static inline EGL::CGLEGameLogic** const GlobalObj = reinterpret_cast<EGL::CGLEGameLogic**>(0x895DAC); // also 85A3A4, 85a39c
		static inline int* const MapSize = reinterpret_cast<int*>(0x898B74);

	private:
		shok::EffectId CreateEffectOverride(EGL::CGLEEffectCreator* data);
		static void __stdcall OnMapscriptLoadedCaller();
		static void __thiscall LoadMapscriptOverride(CGLEGameLogic* th, const char* path);
		static void NAKED_DECL LoadMapscriptOverrideASM();
		void __thiscall DeserializeFixedOverride(const char* folder);
	};
	static_assert(offsetof(CGLEGameLogic, RNG) == 4 * 34);
	static_assert(sizeof(CGLEGameLogic) == 144);
	//constexpr int i = offsetof(CGLEGameLogic, RNG)/4;

	class IEntityDisplayIterator;
	class CGLEEntityAreaIterator;
	class IEntitiesDisplay {
	public:
		virtual ~IEntitiesDisplay() = default;
		virtual IEntityDisplayIterator* __stdcall GetEntitiesToRenderIter(int x, int y, shok::AccessCategoryFlags cats, bool render_invisible) = 0;
		virtual CGLEEntityAreaIterator* __stdcall GetAreaIter(float x1, float y1, float x2, float y2, bool render_invisible) = 0;
		virtual IEntityDisplay* __stdcall GetDisplayOfEntity(shok::EntityId id) = 0;

		static inline constexpr int vtp = 0x783780;
	};
	class CGLEEntitiesDisplay : public IEntitiesDisplay {
	public:

		static inline constexpr int vtp = 0x783888;
	};
}

namespace GGL {
	struct WeatherTransitionProgress {
		int ToGFXState;
		int FromGFXState;
		int EndTick; // Logic.GetTick() + (StartedTimeOffset - CurrentWeatherOffset)
		int TransitionLength;
	};
	class IWeatherSystem {
		// no vtable
	};
	// ReSharper disable once CppPolymorphicClassWithNonVirtualPublicDestructor
	class CWeatherHandler : public IWeatherSystem {
		virtual void GetStateChangingProgress(WeatherTransitionProgress*) = 0;
	public:
		virtual shok::WeatherState GetCurrentWeatherState() = 0;
		struct WeatherElementData {
			int StartTimeOffset = 0; // ticks, sec*10
			int Length = 0; // ticks, sec*10
			shok::WeatherState State = static_cast<shok::WeatherState>(0);
			PADDINGI(1); // nonperiodic index?
			bool IsPeriodic = false;
			PADDING(3);
			int WeatherIndex = 0; //5
			int Forerun = 0;
			shok::WeatherGFXSet GfxSet = {};
			int Transition = 0;
		};

		shok::WeatherState CurrentWeatherState{};
		int CurrentWeatherIndex = 0;
		PADDINGI(1);// 3 next nonperiodic weather?
		int NextWeatherIndex = 0;
		int CurrentWeatherOffset = 0; // 5
		shok::Map<int, WeatherElementData> Elements;
		int NextPeriodicWeatherStartTimeOffset = 0;
		struct { // 10
			int CurrentWeatherGFXState = 0; //0
			shok::WeatherGFXSet FromGFXState{};
			int StartedTimeOffset = 0;
			shok::WeatherGFXSet ToGFXState{}; //3 0 if no chnage
			int TransitionLength = 0;
			shok::WeatherState StateToChangeFrom{};
			shok::WeatherState StateToChangeTo{};
			int WeatherStateChangeTimeOffset = 0; //7
			int WIndexToChangeTo = 0;
			int State = 0; // 1 changing, 2 fix
		} WeatherChange;


		static inline constexpr int vtp = 0x770140;
		static inline constexpr int TypeDesc = 0x811DE8;

		shok::WeatherState GetNextWeatherState();
		int GetTicksToNextPeriodicWeatherChange();
		void AddWeatherElement(shok::WeatherState state, int dur, bool peri, int forerun, shok::WeatherGFXSet gfx, int transition); // all times in ticks
		void SetOffset(int o);
		void ClearQueue(shok::WeatherState state, int dur, int forerun, shok::WeatherGFXSet gfx, int transition);

		static inline BB::SerializationData* (__stdcall* const SerializationData)() = reinterpret_cast<BB::SerializationData * (__stdcall*)()>(0x49ECE9);
	};

	class PlayerManager { // name from the file in savegames
		friend class CppLogic::Mod::Player::ExtraPlayerManager;
	public:
		struct PlayerData {
			PADDINGI(1);
			GGL::CPlayerStatus* GameStatus = nullptr;
		};

		shok::Array<PlayerData, 9> Player{};

		GGL::CPlayerStatus* GetPlayer(shok::PlayerId p);
		// create player 4A9131 thiscall(pid)
		// on egl player created 4A9218(pid, eglplayer)
		// tick 4a91e3

		static inline BB::SerializationData* (__stdcall* const SerializationData)() = reinterpret_cast<BB::SerializationData * (__stdcall*)()>(0x49BE76);


		static void HookExtraPlayers(lua::CFunction getnumberofplayers);
		CPlayerStatus* GetPlayerRaw(shok::PlayerId p);
	private:
		static GGL::CPlayerStatus* __stdcall ExtraGetPlayer(shok::PlayerId p);
		void __thiscall ExtraCreatePlayer(shok::PlayerId p);
		void TickExtra();
	};
	static_assert(sizeof(GGL::PlayerManager::Player) == 19 * 4);
	static_assert(sizeof(GGL::PlayerManager) == 19 * 4);

	class IGLGameLogic {
	public:
		virtual void __stdcall Destroy() = 0;
	protected:
		virtual ~IGLGameLogic() = default;
	private:
		virtual int SomethingStream(BB::IStream* s) = 0;
		virtual void unknown0(int) = 0;
		virtual void __stdcall Tick() = 0;
		virtual void Serialize(const char* savename) = 0; // 5
		virtual void Deserialize(const char* savename) = 0;
		virtual void CalculateHash(int* h) = 0; // EGL::CGLEGameLogic hash, player res, techs
		virtual GGL::CWeatherHandler* GetWeatherHandler() = 0;
		virtual void unknown4(int, int) = 0;
		virtual void unknown5() = 0;
	public:
		virtual void AddNetEventHandler(shok::NetEventIds id, EGL::IGLEHandler<BB::CEvent, void>* h) = 0;
		virtual void HandleNetEvent(BB::CEvent* ev) = 0;
	};
	class CGLGameLogic : public IGLGameLogic, public BB::IPostEvent {
		PADDINGI(2);
		shok::Map<shok::NetEventIds, EGL::IGLEHandler<BB::CEvent, void>*> NetEventHandlers;
		PADDINGI(3);
	public:
		GGL::PlayerManager* Players; // 10
		GGL::CWeatherHandler* WeatherHandler;
		shok::TechCategoryManager* TechCategoryManager;
		shok::TechManager* TechManager; // 13
		PADDINGI(1);
		bool GlobalInvulnerability, AreWeatherMachineEffectsActive;
		PADDING(2);

		static inline constexpr int vtp = 0x76E018;

		[[nodiscard]] GGL::CPlayerStatus* GetPlayer(shok::PlayerId i) const;
		void EnableAlarmForPlayer(shok::PlayerId pl);
		void DisableAlarmForPlayer(shok::PlayerId pl);
		void UpgradeSettlerCategory(shok::PlayerId pl, shok::UpgradeCategoryId ucat);
		void PlayerActivateWeathermachine(shok::PlayerId player, shok::WeatherState weathertype);
		void PlayerBlessSettlers(shok::PlayerId player, shok::BlessCategoryId blessCat);
		void SetDiplomacy(shok::PlayerId p1, shok::PlayerId p2, shok::DiploState state);
		void BuyHero(shok::PlayerId pl, shok::EntityTypeId ty, shok::EntityId hq);

		template<shok::NetEventIds id, class EventType, class ObjectType>
		void CreateNetEventHandler(ObjectType* ob, void (ObjectType::* handler)(EventType*)) {
			using hty = EGL::THandler<static_cast<int>(id), BB::CEvent, EventType, ObjectType, void>;
			AddNetEventHandler(id, new hty(ob, handler));
		}
		template<shok::NetEventIds id, class EventType>
		void CreateNetEventHandler(void (*handler)(EventType*)) {
			using hty = CppLogic::StaticHandler<static_cast<int>(id), BB::CEvent, EventType, void>;
			AddNetEventHandler(id, new hty(handler));
		}

		static inline GGL::CGLGameLogic** const GlobalObj = reinterpret_cast<GGL::CGLGameLogic**>(0x85A3A0);
		// create net event handlers thiscall 0x49FD49()
		// only globalinvul and weathermachineactive
		static inline BB::SerializationData* (__stdcall* const SerializationData)() = reinterpret_cast<BB::SerializationData * (__stdcall*)()>(0x49AC82);

		// on tech researched event void __stdcall(this, const GGL::CNetEventEventTechnologyPlayerIDAndEntityID&) 0x49A75F, put into GGL::PlayerTechManager

		void SetTechResearchedCallback(shok::PlayerId p);
	};
	static_assert(offsetof(CGLGameLogic, NetEventHandlers) == 4 * 4);
	static_assert(offsetof(CGLGameLogic, Players) == 10 * 4);
}
