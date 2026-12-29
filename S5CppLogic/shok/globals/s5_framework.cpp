#include "s5_framework.h"

#include <format>

#include <shok/globals/s5_mapdisplay.h>
#include <shok/globals/s5_classfactory.h>
#include <shok/s5_exception.h>
#include <shok/events/s5_events.h>
#include <utility/hooks.h>
#include <mod/ModEvent.h>

void __stdcall GS3DTools::CGUIReplaySystem::LoadFromStream(BB::IStream* stream, BB::CBinarySerializer* seri) {
	auto* f = reinterpret_cast<void(__stdcall*)(CGUIReplaySystem*, BB::IStream*, BB::CBinarySerializer*)>(0x518e87);
	f(this, stream, seri);
}

void __stdcall GS3DTools::CGUIReplaySystem::WriteToStream(BB::IStream* stream, BB::CBinarySerializer* seri) {
	auto* f = reinterpret_cast<void(__stdcall*)(CGUIReplaySystem*, BB::IStream*, BB::CBinarySerializer*)>(0x518ea1);
	f(this, stream, seri);
}

void __stdcall GS3DTools::CGUIReplaySystem::PostEvent(BB::CEvent* ev)
{
}
void __stdcall GS3DTools::CGUIReplaySystem::CPlayingReplay::PostEvent(BB::CEvent* ev)
{
}

inline bool(__thiscall* skeys_checknorm)(const Framework::SKeys* th, const Framework::SKeys* map) = reinterpret_cast<bool(__thiscall*)(const Framework::SKeys*, const Framework::SKeys*)>(0x51B9F7);
bool Framework::SKeys::Check(const SKeys& map) const
{
    return skeys_checknorm(this, &map);
}
inline bool(__thiscall* skeys_checksp)(const Framework::SKeys* th, const Framework::SKeys* map) = reinterpret_cast<bool(__thiscall*)(const Framework::SKeys*, const Framework::SKeys*)>(0x51BA3C);
bool Framework::SKeys::CheckSP(const SKeys& map) const
{
    return skeys_checksp(this, &map);
}

void __stdcall GS3DTools::CMapData::WriteToStream(BB::IStream* stream, BB::CBinarySerializer* seri) {
	auto* f = reinterpret_cast<void(__stdcall*)(CMapData*, BB::IStream*, BB::CBinarySerializer*)>(0x517941);
	f(this, stream, seri);
}

void __stdcall GS3DTools::CMapData::LoadFromStream(BB::IStream* stream, BB::CBinarySerializer* seri) {
	auto* f = reinterpret_cast<void(__stdcall*)(CMapData*, BB::IStream*, BB::CBinarySerializer*)>(0x51795b);
	f(this, stream, seri);
}

inline GS3DTools::CMapData* (__thiscall* const mapdata_assign)(GS3DTools::CMapData* th, const GS3DTools::CMapData* o) = reinterpret_cast<GS3DTools::CMapData * (__thiscall*)(GS3DTools::CMapData*, const GS3DTools::CMapData*)>(0x4029B8);
GS3DTools::CMapData& GS3DTools::CMapData::operator=(const CMapData& o)
{
    if (this == &o)
        return *this;
    return *mapdata_assign(this, &o); // NOLINT(*-unconventional-assign-operator)
}

int(__thiscall* const cinfo_getindex)(Framework::CampagnInfo* th, const char* s) = reinterpret_cast<int(__thiscall* const)(Framework::CampagnInfo*, const char*)>(0x51A23B);
int Framework::CampagnInfo::GetMapIndexByName(const char* s)
{
    return cinfo_getindex(this, s);
}

Framework::MapInfo* Framework::CampagnInfo::GetMapInfoByName(const char* n)
{
    int i = GetMapIndexByName(n);
    if (i < 0)
        return nullptr;
    return &Maps[i];
}

void Framework::CampagnInfo::HookLoad()
{
    CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x51AA04), 0x10 };
    CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x51AA04), CppLogic::Hooks::MemberFuncPointerToVoid(&CampagnInfo::LoadOverride, 0), reinterpret_cast<void*>(0x51AA0E));
}
void __thiscall Framework::CampagnInfo::LoadOverride(const char* path, const SKeys* keys, bool isSp)
{
    auto* fs = *BB::CFileSystemMgr::GlobalObj;
    auto ar = BB::CBBArchiveFile::CreateUnique();
    auto seri = BB::CXmlSerializer::CreateUnique();
    CampagnName = strrchr(path, '\\') + 1;
    BB::SerializationData* data = reinterpret_cast<BB::SerializationData * (*)()>(0x51A41D)();
    shok::Set<shok::String> maps{};
    fs->FillFilesInDirectory(&maps, path, BB::IFileSystem::SearchOptions::None);
    auto v = Maps.SaveVector();
    v.Vector.clear();
    for (const shok::String& m : maps) {
        MapInfo inf{};
        inf.MapFileName = m;
        inf.MapFilePath = std::format("{}\\{}", path, static_cast<std::string_view>(m));
        BB::IFileSystem::FileInfo finf{};
        char abspath[2001]{};
        fs->GetFileInfo(&finf, inf.MapFilePath.c_str(), 0);
        fs->MakeAbsolute(abspath, inf.MapFilePath.c_str());
        if (!finf.IsDirectory) {
            if (!static_cast<std::string_view>(m).ends_with(".s5x"))
                continue;
            try {
                ar->OpenArchive(abspath);
                auto file = ar->OpenFileStreamUnique("Maps\\ExternalMap\\Info.xml", BB::IStream::Flags::DefaultRead);
                seri->DeserializeByData(file.get(), &inf, data);
                inf.MapFilePath = abspath;
                inf.MapFileName = static_cast<std::string_view>(m).substr(0, m.size() - 4);
                ar->CloseArchive();
            }
            catch (const BB::CFileException&) {
                ar->CloseArchive();
                continue;
            }
            inf.IsExternalmap = true;
        }
        else {
            auto infoxml = std::format("{}\\{}", inf.MapFilePath.c_str(), "Info.xml");
            BB::CFileStreamEx file{};
            try {
                file.OpenFile(infoxml.c_str(), BB::IStream::Flags::DefaultRead);
                seri->DeserializeByData(&file, &inf, data);
                file.Close();
            }
            catch (const BB::CFileException&) {
                file.Close();
                continue;
            }
            inf.IsExternalmap = false;
        }
        if (isSp) {
            if (keys->CheckSP(inf.Keys))
                v.Vector.push_back(inf);
        }
        else {
            if (keys->Check(inf.Keys))
                v.Vector.push_back(inf);
        }
    }
}

inline bool(__thiscall* const savedata_load)(Framework::SavegameSystem* th, const char* s) = reinterpret_cast<bool(__thiscall* const)(Framework::SavegameSystem*, const char*)>(0x403253);
bool Framework::SavegameSystem::LoadSaveData(const char* name)
{
    return savedata_load(this, name);
}

inline void(__thiscall* const savesys_save)(Framework::SavegameSystem* th, const char* slot, GS3DTools::CMapData* mapdata, const char* name, bool debugSave) = reinterpret_cast<void(__thiscall*)(Framework::SavegameSystem*, const char*, GS3DTools::CMapData*, const char*, bool)>(0x4031C4);
void Framework::SavegameSystem::SaveGame(const char* slot, GS3DTools::CMapData* mapdata, const char* name, bool debugSave)
{
    savesys_save(this, slot, mapdata, name, debugSave);
}

void (*Framework::SavegameSystem::OnGameSavedTo)(const char* folder, const char* savename) = nullptr;
void (*Framework::SavegameSystem::OnGameSavedTo2)(const char* folder, const char* savename) = nullptr;
void (*Framework::SavegameSystem::PreGameSavedTo)(const char* path, GGL::CGLGameLogic* gl, GS3DTools::CMapData* mapdata, const char* name) = nullptr;
void (*Framework::SavegameSystem::PostGameSavedTo)(const char* path, GGL::CGLGameLogic* gl, GS3DTools::CMapData* mapdata, const char* name) = nullptr;
inline void(__thiscall* const savedata_save)(Framework::SaveData* th, const char* path, GGL::CGLGameLogic* gl, GS3DTools::CMapData* mapdata, const char* name) = reinterpret_cast<void(__thiscall*)(Framework::SaveData*, const char*, GGL::CGLGameLogic*, GS3DTools::CMapData*, const char*)>(0x402DAD);

void __thiscall Framework::SaveData::SaveGameOverride(const char* path, GGL::CGLGameLogic* gl, GS3DTools::CMapData* mapdata, const char* name)
{
    if (SavegameSystem::PreGameSavedTo)
        SavegameSystem::PreGameSavedTo(path, gl, mapdata, name);
    savedata_save(this, path, gl, mapdata, name);
    if (SavegameSystem::PostGameSavedTo)
        SavegameSystem::PostGameSavedTo(path, gl, mapdata, name);
    if (SavegameSystem::OnGameSavedTo)
        SavegameSystem::OnGameSavedTo(path, name);
    if (SavegameSystem::OnGameSavedTo2)
        SavegameSystem::OnGameSavedTo2(path, name);
}
void Framework::SavegameSystem::HookSaveGame()
{
    CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x403235), 0x10 };
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x403235), CppLogic::Hooks::MemberFuncPointerToVoid(&SaveData::SaveGameOverride, 0));
}

int Framework::SavegameSystem::SavegameValidOverride(lua::State L)
{
    auto save = L.CheckStringView(1);
    L.Push(IsSaveValidOverride(save));
    return 1;
}
bool (*Framework::SavegameSystem::IsSaveValidOverride)(std::string_view savename) = nullptr;
void Framework::SavegameSystem::HookSavegameValid()
{
    CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x40D0F0), 0x40D0FA-0x40D0F0 };
    auto* p = &lua::State::CppToCFunction<SavegameValidOverride>;
    CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x40D0F0), p, reinterpret_cast<void*>(0x40D0FA));
}

bool(__thiscall* const gdb_iskeyvalid)(GDB::CList* th, const char* k) = reinterpret_cast<bool(__thiscall* const)(GDB::CList*, const char*)>(0x40E038);
bool GDB::CList::IsKeyValid(const char* key)
{
    return gdb_iskeyvalid(this, key);
}
const char* (__thiscall* const gdb_getstring)(GDB::CList* th, const char* k) = reinterpret_cast<const char* (__thiscall* const)(GDB::CList*, const char*)>(0x40E01C);
const char* GDB::CList::GetString(const char* key)
{
    return gdb_getstring(this, key);
}
void(__thiscall* const gdb_setstring)(GDB::CList* th, const char* k, const char* v) = reinterpret_cast<void(__thiscall* const)(GDB::CList*, const char*, const char*)>(0x40E1AD);
void GDB::CList::SetString(const char* key, const char* value)
{
    return gdb_setstring(this, key, value);
}
float(__thiscall* const gdb_getval)(GDB::CList* th, const char* k) = reinterpret_cast<float(__thiscall* const)(GDB::CList*, const char*)>(0x40E000);
float GDB::CList::GetValue(const char* key)
{
    return gdb_getval(this, key);
}
void(__thiscall* const gdb_setval)(GDB::CList* th, const char* k, float v) = reinterpret_cast<void(__thiscall* const)(GDB::CList*, const char*, float)>(0x40E18A);
void GDB::CList::SetValue(const char* key, float value)
{
    gdb_setval(this, key, value);
}

shok::ClassId __stdcall GDB::CList::GetClassIdentifier() const
{
    return Identifier;
}

void GDB::CList::RemoveKey(const std::string& k)
{
    size_t off = k.find('\\');
    if (off == std::string::npos) {
        shok::String s{ k.c_str() };
        auto i = Entries.find(s);
        if (i != Entries.end()) {
            delete i->second;
            Entries.erase(i);
        }
    }
    else {
        std::string key = k.substr(0, off);
        std::string next = k.substr(off + 1);
        shok::String s{ key.c_str() };
        auto i = Entries.find(s);
        if (i != Entries.end()) {
            if (auto* n = dynamic_cast<CList*>(i->second)) {
                n->RemoveKey(next);
            }
        }
    }
}

void* ECore::CReplayHandler::Storage::operator new(size_t s) {
	return shok::New(s);
}

void ECore::CReplayHandler::Storage::operator delete(void* p) {
	shok::Free(p);
}

void ECore::CReplayMgr::CleanupAfterReplay() {
	delete ReplayHandler->PlaybackStore;
	ReplayHandler->PlaybackStore = nullptr;
	delete MemoryStream;
	MemoryStream = nullptr;
	ReplayHandler->IsPlaybackActive = false;
	delete ReplayHandler->FileOutputStore;
	ReplayHandler->FileOutputStore = nullptr;
	delete ReplayHandler->FileStream;
	ReplayHandler->FileStream = nullptr;
}

inline void(__thiscall* const timemng_setfixedupdate)(CTimeManager* th, double t) = reinterpret_cast<void(__thiscall*)(CTimeManager*, double)>(0x406D5E);
void CTimeManager::SetFixedUpdateTime(double t)
{
    timemng_setfixedupdate(this, t);
}
inline void(__thiscall* const timemng_settimefactor)(CTimeManager* th, double t) = reinterpret_cast<void(__thiscall*)(CTimeManager*, double)>(0x406E23);
void CTimeManager::SetTimeFactor(double f)
{
    timemng_settimefactor(this, f);
}

void __stdcall Framework::CEventTimeManager::PostEvent(BB::CEvent* ev)
{
    const auto f = reinterpret_cast<void (__stdcall*)(CEventTimeManager*, BB::CEvent*)>(0x40e1ee);
    f(this, ev);
}
void __stdcall Framework::CCheckSumCalculator::PostEvent(BB::CEvent* ev)
{
    const auto f = reinterpret_cast<void (__stdcall*)(CCheckSumCalculator*, BB::CEvent*)>(0x40e91f);
    f(this, ev);
}
void __stdcall Framework::CEscapeEventHandler::PostEvent(BB::CEvent* ev)
{
    const auto f = reinterpret_cast<void (__stdcall*)(CEscapeEventHandler*, BB::CEvent*)>(0x40e69f);
    f(this, ev);
}

static inline bool(__thiscall* const gamemodebase_addarchiveifexternalmap)(Framework::AGameModeBase* th, Framework::GameModeStartMapData* data, GS3DTools::CMapData* map, const char* path) = reinterpret_cast<bool(__thiscall*)(Framework::AGameModeBase*, Framework::GameModeStartMapData*, GS3DTools::CMapData*, const char*)>(0x40F109);
bool Framework::AGameModeBase::AddArchiveIfExternalmap(GameModeStartMapData* data, GS3DTools::CMapData* map, const char* path)
{
    return gamemodebase_addarchiveifexternalmap(this, data, map, path);
}
static inline void(__thiscall* const gamemodebase_removearchiveifexternalmap)(Framework::AGameModeBase* th) = reinterpret_cast<void(__thiscall*)(Framework::AGameModeBase*)>(0x40E47B);
void Framework::AGameModeBase::RemoveArchiveIfExternalmap()
{
    gamemodebase_removearchiveifexternalmap(this);
}

void (*Framework::AGameModeBase::PreStartMap)(lua_State* ingame, const char* name, const char* path, bool externalmap) = nullptr;
void (*Framework::AGameModeBase::PreStartMap2)(lua_State* ingame, const char* name, const char* path, bool externalmap) = nullptr;
static inline bool(__thiscall* const gamemodebase_startmap)(Framework::AGameModeBase* mode, const char* name, const char* path) = reinterpret_cast<bool(__thiscall*)(Framework::AGameModeBase*, const char*, const char*)>(0x40E5F0);
bool __thiscall Framework::AGameModeBase::StartMapOverride(const char* name, const char* path)
{
    if (PreStartMap2)
        PreStartMap2(IngameLuaState, name, path, IsExternalMap);
    if (PreStartMap)
        PreStartMap(IngameLuaState, name, path, IsExternalMap);
    return gamemodebase_startmap(this, name, path);
}
inline void(__stdcall* const gamemodebase_callluafunc)(lua_State* L, const char* f) = reinterpret_cast<void(__stdcall*)(lua_State*, const char*)>(0x59B4B4);
void __stdcall Framework::AGameModeBase::FireMapStartTrigger(lua_State* L, const char* f)
{
    gamemodebase_callluafunc(L, f);
    BB::CEvent ev{ shok::EventIDs::CppLogicEvent_OnMapStarted };
    (*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
}
bool HookStartMap_Hooked = false;
void Framework::AGameModeBase::HookStartMap()
{
    if (HookStartMap_Hooked)
        return;
    HookStartMap_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{ 0x10, {reinterpret_cast<void*>(0x40F851),
        reinterpret_cast<void*>(0x40F8C6),
        reinterpret_cast<void*>(0x40F566),
        reinterpret_cast<void*>(0x40F5F0),
    } };
    // sp
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F851), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::StartMapOverride, 0));
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F8C6), &AGameModeBase::FireMapStartTrigger);
    // mp
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F566), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::StartMapOverride, 0));
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F5F0), &AGameModeBase::FireMapStartTrigger);
}

bool Framework::AGameModeBase::DoNotRemoveNextArchive = false; void __thiscall Framework::AGameModeBase::RemoveArchiveIfExternalmapOverride()
{
    if (!DoNotRemoveNextArchive)
        RemoveArchiveIfExternalmap();
    DoNotRemoveNextArchive = false;
}
bool HookRemoveArchive_Hooked = false;
void Framework::AGameModeBase::HookRemoveArchive()
{
    if (HookRemoveArchive_Hooked)
        return;
    HookRemoveArchive_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{ 0x20, {
        reinterpret_cast<void*>(0x40F8CD),
        reinterpret_cast<void*>(0x40F604),
        reinterpret_cast<void*>(0x40FC68)
    } };
    //sp load map
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F8CD), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::RemoveArchiveIfExternalmapOverride, 0));
    // mp
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40F604), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::RemoveArchiveIfExternalmapOverride, 0));
    // sp load save
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40FC68), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::RemoveArchiveIfExternalmapOverride, 0));
}


void (*Framework::AGameModeBase::PreLoadSave)(lua_State* ingame, GameModeStartMapData* data, bool externalmap) = nullptr;
void (*Framework::AGameModeBase::PreLoadSave2)(lua_State* ingame, GameModeStartMapData* data, bool externalmap) = nullptr;
void __fastcall Framework::AGameModeBase::OnSaveLoadedEx(AGameModeBase* th, GameModeStartMapData* d)
{
    if (PreLoadSave2)
        PreLoadSave2(th->IngameLuaState, d, th->IsExternalMap);
    if (PreLoadSave)
        PreLoadSave(th->IngameLuaState, d, th->IsExternalMap);
}

void __stdcall Framework::AGameModeBase::FireSaveLoadTrigger(lua_State* L, const char* f)
{
    gamemodebase_callluafunc(L, f);
    if (CMain::OnSaveLoaded)
        CMain::OnSaveLoaded(luaext::State{L});
    CppLogic::Mod::Event::SaveLoadedEvent ev{ shok::EventIDs::CppLogicEvent_OnSavegameLoaded, "" };
    (*EScr::CScriptTriggerSystem::GlobalObj)->RunTrigger(&ev);
}
void NAKED_DEF Framework::AGameModeBase::OnSaveLoadedExASM() {
    __asm {
        mov ecx, esi;
        mov edx, [ebp + 8];
        call Framework::AGameModeBase::OnSaveLoadedEx;

        mov edi, [esi + 0x10];
        mov eax, 0x403158;
        call eax;

        push 0x40FB76;
        ret;
    };
}
bool __thiscall Framework::AGameModeBase::LoadSaveAddS5xOverride(GameModeStartMapData* data, GS3DTools::CMapData* map, const char* path)
{
    std::string back{ static_cast<std::string_view>(map->MapGUID) };
    auto l = static_cast<std::string_view>(map->MapGUID).find(';');
    if (l != std::string_view::npos) {
        map->MapGUID.resize(l);
    }

    bool r = AddArchiveIfExternalmap(data, map, path);

    map->MapGUID = back;
    return r;
}
bool __fastcall Framework::AGameModeBase::LoadSaveCheckIsSaveValid(GameModeStartMapData* data)
{
    if (SavegameSystem::IsSaveValidOverride) {
        return SavegameSystem::IsSaveValidOverride(data->Folder);
    }
    return true;
}

void NAKED_DEF Framework::AGameModeBase::LoadSaveCheckIsSaveValidASM() {
    __asm {
        mov eax, 0x40E764;
        call eax;
        test al, al;
        jz re;

        mov ecx, [ebp + 0x8];
        call Framework::AGameModeBase::LoadSaveCheckIsSaveValid;

    re:
        push 0x40FA76;
        ret;
    };
}
bool HookLoadSave_Hooked = false;
void Framework::AGameModeBase::HookLoadSave()
{
    if (HookLoadSave_Hooked)
        return;
    HookLoadSave_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{ std::max(0x40FB76 - 0x40FB6E, 0x10), {
        reinterpret_cast<void*>(0x40FB6E),
        reinterpret_cast<void*>(0x40FC61),
        reinterpret_cast<void*>(0x40FB0B),
        reinterpret_cast<void*>(0x40FA71),
    } };
    CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x40FB6E), &OnSaveLoadedExASM, reinterpret_cast<void*>(0x40FB76));
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40FC61), &FireSaveLoadTrigger);
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40FB0B), CppLogic::Hooks::MemberFuncPointerToVoid(&AGameModeBase::LoadSaveAddS5xOverride, 0));
    CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x40FA71), &LoadSaveCheckIsSaveValidASM, reinterpret_cast<void*>(0x40FA76));
}

void __stdcall Framework::CSinglePlayerMode::CNetworkEvent::PostEvent(BB::CEvent* ev)
{
    const auto f = reinterpret_cast<void (__stdcall*)(CNetworkEvent*, BB::CEvent*)>(0x40f952);
    f(this, ev);
}
void __stdcall Framework::CMultiPlayerMode::CNetworkEvent::PostEvent(BB::CEvent* ev)
{
    const auto f = reinterpret_cast<void (__stdcall*)(CNetworkEvent*, BB::CEvent*)>(0x40f31b);
    f(this, ev);
}

void (*Framework::CSinglePlayerMode::PreUpdate)() = nullptr;
bool HookSPMUpdate_Hooked = false;
void Framework::CSinglePlayerMode::HookUpdate()
{
    if (HookSPMUpdate_Hooked)
        return;
    HookSPMUpdate_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x7632D0), 4 };
    *reinterpret_cast<void**>(0x7632D0) = CppLogic::Hooks::MemberFuncPointerToVoid(&CSinglePlayerMode::UpdateOverride, 0);
}
inline int(__thiscall* const framework_spmode_update)(Framework::CSinglePlayerMode* th, int u) = reinterpret_cast<int(__thiscall*)(Framework::CSinglePlayerMode*, int)>(0x40FA13);
int __thiscall Framework::CSinglePlayerMode::UpdateOverride(int u)
{
    if (PreUpdate)
        PreUpdate();
    return framework_spmode_update(this, u);
}
static NAKED Framework::CampagnInfo* __fastcall getcinfo(void* th, int i, const char* n) {
    __asm {
        // ecx already correct
        mov eax, [esp + 4];
        push eax;
        mov eax, edx
        mov edx, 0x40BB16; // this thing has first param in eax, no known calling convention, so i have to improvise
        call edx;
        pop edx;
        ret 4;
    }
}
Framework::CampagnInfo* Framework::CMain::CIH::GetCampagnInfo(shok::MapType i, const char* n)
{
    int i2 = static_cast<int>(i);
    if (i2 < -1 || i2 >= 4)
        return nullptr;
    return getcinfo(this, i2, n);
}
Framework::CampagnInfo*(__thiscall* const framew_getcinfo)(void* th, const GS3DTools::CMapData* s) = reinterpret_cast<Framework::CampagnInfo*(__thiscall* const)(void*, const GS3DTools::CMapData*)>(0x5190D5);
Framework::CampagnInfo* Framework::CMain::CIH::GetCampagnInfo(GS3DTools::CMapData* d)
{
    return framew_getcinfo(this, d);
}

const char* Framework::CMain::SUserPaths::FormatReplayPath(const char* name) {
	auto* f = reinterpret_cast<const char*(__cdecl*)(const char*, SUserPaths*)>(0x518b16);
	return f(name, this);
}

inline void(__thiscall* const framew_savegdb)(Framework::CMain* th) = reinterpret_cast<void(__thiscall* const)(Framework::CMain*)>(0x40AED0);
void Framework::CMain::SaveGDB()
{
    framew_savegdb(this);
}
inline ED::CGUICamera* (__thiscall* const framew_getcam)(Framework::CMain* th) = reinterpret_cast<ED::CGUICamera * (__thiscall*)(Framework::CMain*)>(0x4088AF);
ED::CGUICamera* Framework::CMain::GetCamera()
{
    return framew_getcam(this);
}

void (*Framework::CMain::OnModeChange)(NextMode mode) = nullptr;
void (*Framework::CMain::OnSaveLoaded)(luaext::State L) = nullptr;
void (*Framework::CMain::OnReplayMapFileLoaded)() = nullptr;
void (*Framework::CMain::MainmenuUpdate)() = nullptr;
void __thiscall Framework::CMain::CheckToDoOverride()
{
	auto* cmain_startmapsp = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40A916);
	auto* cmain_gotomainmenu = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40AA1B);
	auto* cmain_loadsave = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40AA76);
	auto* cmain_startmapmp = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40ACFE);
	auto* cmain_loadreplay = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40abec);
    if (ToDo != NextMode::NoChange)
        if (OnModeChange)
            OnModeChange(ToDo);
    switch (ToDo)
    {
    case NextMode::StartMapSP:
    	Data.ReplayToLoad = "";
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        cmain_startmapsp(this);
        break;
    case NextMode::ToMainMenu:
    	Data.ReplayToLoad = "";
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        cmain_gotomainmenu(this);
        break;
    case NextMode::LoadSaveSP:
    	Data.ReplayToLoad = "";
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        cmain_loadsave(this);
        break;
    case NextMode::StartMapMP:
    	Data.ReplayToLoad = "";
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        cmain_startmapmp(this);
        break;
    case NextMode::RestartMapSP:
    	Data.ReplayToLoad = "";
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        cmain_gotomainmenu(this);
        cmain_startmapsp(this);
        break;
    case NextMode::LeaveGame:
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
        PostQuitMessage(0);
        break;
    case NextMode::NoChange:
        if (CurrentMode == Mode::MainMenu && MainmenuUpdate)
            MainmenuUpdate();
        return;
	case NextMode::LoadReplay:
    	(*ECore::CReplaySystem::GlobalObj)->Get(0)->CleanupAfterReplay();
    	cmain_loadreplay(this);
    	Data.ReplayToLoad = "";
    	GGUI::CManager::GlobalObj()->HackPostEvent();
    	GGUI::CManager::PostEventCallback2 = [](BB::CEvent*){ return true; };
		break;
	}
    ToDo = NextMode::NoChange;
}

void __thiscall Framework::CMain::ReplayStartMapOverride() {
	if (OnReplayMapFileLoaded != nullptr)
		OnReplayMapFileLoaded();
	auto* cmain_startmapsp = reinterpret_cast<void(__thiscall*)(CMain*)>(0x40A916);
	cmain_startmapsp(this);
}


bool HookModeChange_Hooked = false;
void Framework::CMain::HookModeChange()
{
    if (HookModeChange_Hooked)
        return;
    HookModeChange_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{
	    0x40B3C7 - 0x40B3BE,
    	{
    		reinterpret_cast<void*>(0x40B3BE),
    		reinterpret_cast<void*>(0x40ac3a),
    	}
    };
    CppLogic::Hooks::WriteJump(reinterpret_cast<void*>(0x40B3BE), CppLogic::Hooks::MemberFuncPointerToVoid(&CMain::CheckToDoOverride, 0), reinterpret_cast<void*>(0x40B3C7));
	CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40ac3a), CppLogic::Hooks::MemberFuncPointerToVoid(&CMain::ReplayStartMapOverride, 0));
}

void (*Framework::CMain::ResizeWindow)(SWindowData* wd) = nullptr;

BBRw::CEngine* __cdecl initrw_override(Framework::CMain::SWindowData* wd) {
    if (Framework::CMain::ResizeWindow)
        Framework::CMain::ResizeWindow(wd);
    auto f = reinterpret_cast<BBRw::CEngine * (__cdecl*)(Framework::CMain::SWindowData * wd)>(0x48C77B);
    return f(wd);
}

bool HookOverrideWindowInit_Hooked = false;
void Framework::CMain::HookOverrideWindowInit()
{
    if (HookOverrideWindowInit_Hooked)
        return;
    HookOverrideWindowInit_Hooked = true;
    CppLogic::Hooks::SaveVirtualProtect vp{ reinterpret_cast<void*>(0x40B31A), 0x10 };
    CppLogic::Hooks::RedirectCall(reinterpret_cast<void*>(0x40B31A), &initrw_override);
}

bool Framework::CMain::DataT::LoadReplayData(const char* replayFile, GS3DTools::CMapData* to, SUserPaths* up) {
	auto* f = reinterpret_cast<bool(__cdecl*)(DataT*, const char*, GS3DTools::CMapData*, SUserPaths*, int)>(0x518b6e);
	return f(this, replayFile, to, up, 0);
}

void Framework::CMain::SWindowData::OverrideSizeWindowed(int x, int y, int w, int h, bool borderless)
{
    int ww = w;
    int wh = h;
    if (borderless) {
        SetWindowLong(MainWindow, GWL_STYLE, 0);
    }
    else {
        RECT win{
            .left = 0,
            .top = 0,
            .right = w,
            .bottom = h,
        };
        AdjustWindowRect(&win, GetWindowLong(MainWindow, GWL_STYLE), false);
        ww = win.right - win.left;
        wh = win.bottom - win.top;
    }
    SetWindowPos(MainWindow, nullptr, x, y, ww, wh, 0);
    Width = w;
    Height = h;
    Fullscreen = false;
}

void Framework::CMain::SWindowData::OverrideSizeBorderlessFullscreen(std::string_view screen)
{
    struct D {
        std::string_view N;
        std::optional<RECT> First = std::nullopt;
        std::optional<RECT> Selected = std::nullopt;
    };
    D d{ screen };

    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR m, HDC, LPRECT r, LPARAM vd) -> BOOL {
        D* d = reinterpret_cast<D*>(vd);
        if (!d->First.has_value()) {
            d->First = *r;
        }
        MONITORINFOEX mi{};
        mi.cbSize = sizeof(MONITORINFOEX);
        if (GetMonitorInfo(m, &mi)) {
            if (d->N == mi.szDevice) {
                d->Selected = *r;
            }
        }
        return true;
    }, reinterpret_cast<LPARAM>(&d));

    if (d.Selected.has_value()) {
        OverrideSizeWindowed(*d.Selected, true);
        return;
    }
    if (d.First.has_value()) {
        OverrideSizeWindowed(*d.First, true);
        return;
    }
}
