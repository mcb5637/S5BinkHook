#pragma once
#include <utility>
#include <utility/ConstexprString.h>

namespace shok::detail {
	union padding {
		int i;
		float f;

		constexpr auto operator<=>(const padding& o) const {
			return i <=> o.i;
		}
		constexpr bool operator==(const padding& o) const {
			return i == o.i;
		}
	};
	static_assert(sizeof(padding) == 4);
}

#define TOKENPASTE(x, y) x ## y
#define TOKENPASTE2(x, y) TOKENPASTE(x, y)
#define PADDING(size) private: char TOKENPASTE2(padding_, __LINE__) [size]={}; public:
#define PADDINGI(size) private: shok::detail::padding TOKENPASTE2(padding_, __LINE__) [size]={}; public:

#define DEBUGGER_BREAK _asm int 3

#ifdef USE_CLANG_NAKED
#define NAKED_DECL __attribute((naked))
#define NAKED_DEF
#define NAKED __attribute((naked))
#else
#define NAKED_DEF __declspec(naked)
#define NAKED_DECL
#define NAKED __declspec(naked)
#endif

constexpr int SHOK_Import_LUA_OPEN = 0x761284;
constexpr int SHOK_Import_LUA_CLOSE = 0x76126C;
constexpr int SHOK_SEGMENTSTART = 0x401000;
constexpr int SHOK_SEGMENTLENGTH = 0x64B000;

typedef uint8_t byte;

struct lua_State;

namespace shok {
	enum class ResourceType : int;
	enum class AttachmentType : int;
	enum class NetEventIds : int;
	enum class FeedbackEventIds : int;
	enum class EventIDs : int;
	enum class InputEventIds : int;
	enum class Task : int;
	enum class TaskState : int;
	enum class LeaderCommand : int;
	enum class EntityCategory : int;
	enum class DiploState : int;
	enum class TechState : int;
	enum class Keys : int;
	enum class ExperienceClass : int;
	enum class TechModifierType : int;
	enum class TaskStateExecutionResult : int;
	enum class TaskExecutionResult : int;
	enum class AdvancedDealDamageSource : byte;
	enum class AccessCategory : int;
	enum class WeatherState : int;
	enum class WorkerReason : int;
	enum class AccessCategoryFlags : int;
	enum class Goods : int;
	enum class MapType : int;
	enum class ArmyId : int;
	enum class BuildingBannerStatus : int;
	enum class MPFlags : int;
	enum class MPGameModes : int;

	enum class ScoreType : int;

	// only forward decl of these, most may change at runtime
	enum class AnimationId : int;
	enum class EntityTypeId : int;
	enum class UpgradeCategoryId : int;
	enum class DamageClassId : int;
	enum class TechnologyId : int;
	enum class TechnologyCategoryId : int;
	enum class AbilityId : int;
	enum class ArmorClassId : int;
	enum class SoundId : int;
	enum class AmbientSoundId : int;
	enum class FeedbackStateId : int;
	enum class PrincipalTaskId : int;
	enum class AnimationCategoryId : int;
	enum class AnimSetId : int;
	enum class EffectTypeId : int;
	enum class TaskListId : int;
	enum class BlessCategoryId : int;
	enum class WeatherEffectTextureId : int;
	enum class TerrainTypeId : int;
	enum class TerrainTextureId : int;
	enum class WaterTypeId : int;
	enum class ShorewaveTypeId : int;
	enum class ModelId : int;
	enum class WidgetId : int;
	enum class PlayerId : int;
	enum class EntityStaus : int;
	enum class ClassId : unsigned int;
	enum class WeatherGFXSet : int;
	enum class FontId : int;
	enum class GUITextureId : int;
	enum class WidgetGroupId : int;
	enum class TriggerId : unsigned int;
	enum class SelectionTextureId : int;
	// these definitely change at runtime
	enum class EffectId : int;
	enum class EntityId : int;
	enum class SectorId : int;
	enum class FeedbackEventShortenedId : int;

	class Technology;
	class TechCategoryManager;
	class TechManager;
}
namespace EGL {
	class CGLEEntity;
	class CGLEEntityCreator;
	class LandscapeBlockingData;
	class CGLELandscape;
	class CGLETaskArgs;
	class CGLETaskList;
	class CTaskArgsInteger;
	class CGLEBehaviorProps;
	class IEntityDisplay;
	class CEffect;
	class CGLEEffectCreator;
	class EffectsDisplayProps;
	class CGLEAnimProps;
	class CGLEAnimSet;
	class CFlyingEffectProps;
	class CGLETaskArgsThousandths;
	class CGLETerrainLowRes;
	class CGLETerrainHiRes;
	class CPlayerEntityIterator;
	class CGLEEffectProps;
	class CGLEEntitiesDisplay;
	class CGLEGameLogic;
	class CGLEGUIInterface;

	template<class T, unsigned int id>
	requires (std::same_as<T, bool>&& id == 0x65DE8317) || (std::same_as<T, int> && id == 0x483040E7) || (std::same_as<T, float> && id == 0x578EE8F7)
	class CEventGetValue;
	using CEventGetValue_Bool = CEventGetValue<bool, 0x65DE8317>;
	using CEventGetValue_Int = CEventGetValue<int, 0x483040E7>;
	using CEventGetValue_Float = CEventGetValue<float, 0x578EE8F7>;

	class CEventGetPosition;
	class CGLEScripting;
	struct EffectType;
	class CGLETaskArgsSubAnim;
}
namespace GGL {
	class CBuilding;
	class CHeroAbilityProps;
	class CCamouflageBehaviorProps;
	class CCircularAttackProps;
	class CSummonBehaviorProps;
	class CGLBuildingProps;
	class CPlayerStatus;
	class CResourceDoodad;
	class CSettler;
	class CArrowEffectProps;
	class CCannonBallEffectProps;
	class CAutoCannonBehaviorProps;
	class CBattleBehaviorProps;
	class CGLGameLogic;
	class CNetEventEventTechnologyPlayerIDAndEntityID;
	class CEventGoodsTraded;
	class CGLEffectLightningProps;
	class CCannonBuilderBehaviorProps;
	class CGLEffectFireProps;
	struct SSlotArgsBuilding;
	class CDamageClassProps;
	class ExperienceClass;
	class CGLGUIInterface;
	class CSerfBehaviorProps;
}
namespace ED {
	class CBehaviorProps;
	class CEntity;
	class CDisplayProps;
	class CVisibleEntityManager;
	struct ModelData;
	class CEffectProps;
	class EntityTypeDisplayProps;
	class CTerrainDecalBase;
	class CGUIScene;
	class CGUICamera;
	class CRenderSettingsEx;
}
namespace GD {
	class CDDisplay;
}
namespace BB {
	class CEvent;
	class CIDManagerEx;
	class CFileStreamEx;
	struct SerializationData;
	class CBinarySerializer;
	class CIDManager;
	class IStream;
}
namespace GGUI {
	class C3DViewHandler;
	class CState;
	struct SStateParameters;
}
namespace GGlue {
	class CGlueEntityProps;
	class TerrainPropsDisplay;
	class WaterPropsLogic;
	struct WaterTypeLogicData;
	struct WaterTypeDisplayData;
	struct TerrainTypeLogicData;
	struct TerrainTypeDisplayData;
}
namespace EGUIX {
	class CBaseWidget;
	class CMaterial;
	struct Rect;
	struct Color;
}
struct RwTexture;
struct RtAnimAnimation;
namespace RWE {
	struct RpClump;
	struct RpAtomic;
	using RwTexture = ::RwTexture;
	struct RpWorld;
	struct RwCamera;
	struct RwRaster;
	struct RtDict;
}
namespace RWE::Particles {
	struct RpPrtStdEmitter;
	typedef RpPrtStdEmitter* (__cdecl* RpPrtStdEmitterCallBack) (RWE::RpAtomic* atomic, RpPrtStdEmitter* emt, void* data);
}
namespace RWE::Anim {
	using RtAnimAnimation = ::RtAnimAnimation;
	struct RtAnimationFrameHandler;
	struct RtAnimInterpolator;
	struct RpHAnimHierarchy;
}
namespace RWE::P2D {
	struct Rt2dFont;
	struct Rt2dBrush;
}
namespace EScr {
	class CScriptTrigger;
}
namespace CppLogic::EntityAddon {
	class EntityAddonData;
}
namespace BBRw {
	class CEngine;
	class CDynTexRef;
}
class CProjectileEffectCreator;

namespace CppLogic {
	GGlue::CGlueEntityProps* GetEntityType(shok::EntityTypeId i);
	EGL::EffectType* GetEffectType(shok::EffectTypeId id);
	EGL::CGLETaskList* GetTaskList(shok::TaskListId id);
	GGL::CDamageClassProps* GetDamageClass(shok::DamageClassId id);
	shok::Technology* GetTechnology(shok::TechnologyId id);
	std::pair<GGlue::WaterTypeLogicData*, GGlue::WaterTypeDisplayData*> GetWaterType(shok::WaterTypeId id);
	std::pair<GGlue::TerrainTypeLogicData*, GGlue::TerrainTypeDisplayData*> GetTerrainType(shok::TerrainTypeId id);
	EGL::CGLEAnimSet* GetAnimSet(shok::AnimSetId id);
	GGL::ExperienceClass* GetExperienceClass(shok::ExperienceClass id);

	namespace Mod::Player {
		class ExtraPlayerManager;
	}

	template<class T, ConstexprString ValueName = ConstexprString(""), ConstexprString KeyName = ConstexprString("")>
	struct SerializationListOptions_Mapping;
}

#define SerializationListFriend template<class T, ConstexprString k, ConstexprString v> friend struct CppLogic::SerializationListOptions_Mapping
