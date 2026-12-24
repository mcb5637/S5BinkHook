---@diagnostic disable: inject-field
ModLoader = ModLoader or {}

---@class CArmorDamageMapping
---@field ArmorClass string
---@field Factor number

---@class CDamageClass
---@field ObjectClassName "CppLogic::Mod::Config::DamageClassExt"|"GGL::CDamageClassProps"
---@field ArmorClassNoneFactor number
---@field ArmorClassJerkinFactor number
---@field ArmorClassLeatherFactor number
---@field ArmorClassIronFactor number
---@field ArmorClassFortificationFactor number
---@field ArmorClassHeroFactor number
---@field ArmorClassFurFactor number
---@field ExtraArmorClass CArmorDamageMapping[]|nil

---@class ManifestMergeOperation
---@field MergeFunc fun(obj:CppStructAccess, type:number|string)
---@field AppliesTo (number|string)[]|"all"
---@field DoNotRemoveOnOverride boolean?

---@class Manifest
---@field package MissingFilled boolean|nil
---@field ArmorClasses string[]|nil
---@field EntityCategories string[]|nil
---@field DamageClasses table<string,CDamageClass>|nil
---@field DirectXEffects string[]|nil
---@field TerrainTextures string[]|nil
---@field WaterTypes (string|number)[]|nil
---@field TerrainTypes (string|number)[]|nil
---@field SelectionTextures string[]|nil
---@field Animations (string|number)[]|nil
---@field AnimSets (string|number)[]|nil
---@field Models (string|number)[]|nil
---@field EffectTypes (string|number)[]|nil
---@field TaskLists (string|number)[]|nil
---@field EntityTypes (string|number)[]|nil
---@field Technologies (string|number)[]|nil
---@field GUITextures string[]|nil
---@field SettlerUpgradeCategory table<string,string|number>|nil
---@field BuildingUpgradeCategory table<string,string|number>|nil
---@field ExperienceClasses table<string,string|number>|nil
---@field SoundGroups (string|number)[][]|nil
---@field StringTableTexts table<string,string|true>|nil
---@field Fonts string[]|nil
---@field FeedbackEventSoundData string[]|nil
---@field EntityTypeMerges ManifestMergeOperation[]|nil
---@field TaskListMerges ManifestMergeOperation[]|nil
---@field TechnologyMerges ManifestMergeOperation[]|nil
---@field EffectTypeMerges ManifestMergeOperation[]|nil
---@field FeedbackEventSoundDataMerges ManifestMergeOperation[]|nil
---@field ConfigFileMerges ManifestMergeOperation[]|nil
---@field DamageClassMerges ManifestMergeOperation[]|nil
---@field Players table<string,number>|nil

---@class CManifestEntry
---@field package Key string
---@field package Preload nil|fun(s:string):number
---@field package Load nil|fun(s:string|number):number
---@field package Table table<string,number>?
---@field package Type nil|"kv"|"sound"|"config"|"player"
---@field package Deprecated string?
---@field package ObjectMerge string?
---@field package ObjectMergeFunc nil|fun(is:string|number):CppStructAccess
---@field package ObjectPostMerge nil|fun(is:string|number):nil

---@class CManifestType
---@field Preload fun(e:CManifestEntry, m:Manifest)
---@field Load fun(e:CManifestEntry, m:Manifest)
---@field Merge fun(e:CManifestEntry, into:Manifest, from:Manifest)
---@field Fix fun(e:CManifestEntry, m:Manifest)
---@field PerformObjectMerge fun(e:CManifestEntry, m:Manifest)?

---@class ModList
---@field Mods ModpackDesc[]
---@field Incompatible string[]
---@field Failed string[]
---@field package UISettings table<string, table<string,string>>
---@field UserRequestedLog string?

---@class ModPack
---@field Manifest Manifest
---@field Init fun(ModpackDesc)|nil
---@field Settings table<string,string|boolean>

---@class MLMapInfo
---@field MapName string
---@field MapType number
---@field MapCampagnName string
---@field MapGUID string
---@field IsSavegame boolean
---@field SaveLoading string?
---@field IsReplay boolean
---@field ReplayLoading string?

---@class ModLoader
---@field KeepArchive boolean|nil
---@field Manifest Manifest
---@field RequiredMods string[]
---@field Initialize fun()|nil
---@field MapStart fun()|nil
---@field LoadSave fun()|nil
---@field CheckUserRequestedMod nil|fun(string):boolean
---@field Cleanup fun()|nil
---@field LanguageOrder string[]|nil
---@field MapInfo MLMapInfo

if false then
	---@type MLMapInfo
	---@diagnostic disable-next-line: missing-fields
	ModLoader.MapInfo = {}
end

--- applying everything in Manifest
function ModLoader.ApplyManifest()
	ModLoader.FillMissingManifestEntries(ModLoader.Manifest)
	local mt = ModLoader.ManifestTypes()
	for _, m in ipairs(mt) do
		ModLoader.ManifestType[m.Type or "default"].Preload(m, ModLoader.Manifest)
	end
	for _, m in ipairs(mt) do
		ModLoader.ManifestType[m.Type or "default"].Load(m, ModLoader.Manifest)
	end
	for _, m in ipairs(mt) do
		local t = ModLoader.ManifestType[m.Type or "default"]
		if m.ObjectMerge then
			t.PerformObjectMerge(m, ModLoader.Manifest)
		end
	end
end

---@return CManifestEntry[]
function ModLoader.ManifestTypes()
	---@type CManifestEntry[]
	local r = {
		---@diagnostic disable-next-line: undefined-global
		{
			Key = "ArmorClasses",
			Preload = CppLogic.ModLoader.PreLoadArmorClass,
			Table = ArmorClasses,
			Load = nil,
		},
		{
			Key = "EntityCategories",
			Preload = CppLogic.ModLoader.PreLoadEntityCategory,
			Table = EntityCategories,
			Load = nil,
		},
		{
			Key = "DamageClasses",
			Preload = nil,
			Table = DamageClasses,
			Load = CppLogic.ModLoader.AddDamageClass,
			Type = "kv",
			ObjectMerge = "DamageClassMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetDamageClassMem,
		},
		{
			Key = "DirectXEffects",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.LoadDirectXEffect,
		},
		{
			Key = "TerrainTextures",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddTerrainTexture,
		},
		{
			Key = "TerrainTextures_Add",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "TerrainTextures",
		},
		{
			Key = "TerrainTextures_Reload",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "TerrainTextures",
		},
		---@diagnostic disable-next-line: undefined-global
		{
			Key = "WaterTypes",
			Preload = nil,
			Table = WaterTypes,
			Load = CppLogic.ModLoader.AddWaterType,
		},
		---@diagnostic disable-next-line: undefined-global
		{
			Key = "TerrainTypes",
			Preload = nil,
			Table = TerrainTypes,
			Load = CppLogic.ModLoader.AddTerrainType,
		},
		{
			Key = "SelectionTextures",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddSelectionTexture,
		},
		{
			Key = "SelectionTextures_Add",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "SelectionTextures",
		},
		{
			Key = "SelectionTextures_Reload",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "SelectionTextures",
		},
		{
			Key = "Animations",
			Preload = nil,
			Table = Animations,
			Load = CppLogic.ModLoader.AddAnimation,
		},
		{
			Key = "AnimSets",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddAnimSet,
		},
		{
			Key = "Models",
			Preload = nil,
			Table = Models,
			Load = CppLogic.ModLoader.AddModel,
		},
		{
			Key = "EffectTypes",
			Preload = CppLogic.ModLoader.PreLoadEffectType,
			Table = GGL_Effects,
			Load = CppLogic.ModLoader.AddEffectType,
			ObjectMerge = "EffectTypeMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetEffectTypeMem,
		},
		{
			Key = "TaskLists",
			Preload = CppLogic.ModLoader.PreLoadTaskList,
			Table = TaskLists,
			Load = CppLogic.ModLoader.AddTaskList,
			ObjectMerge = "TaskListMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetTaskListMem,
		},
		{
			Key = "EntityTypes",
			Preload = CppLogic.ModLoader.PreLoadEntityType,
			Table = Entities,
			Load = CppLogic.ModLoader.AddEntityType,
			ObjectMerge = "EntityTypeMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetEntityTypeMem,
			ObjectPostMerge = CppLogic.ModLoader.EntityTypeRefreshPostModify,
		},
		{
			Key = "Technologies",
			Preload = CppLogic.ModLoader.PreLoadTechnology,
			Table = Technologies,
			Load = CppLogic.ModLoader.AddTechnology,
			ObjectMerge = "TechnologyMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetTechnologyMem,
		},
		{
			Key = "GUITextures",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddGUITexture,
		},
		{
			Key = "GUITextures_Add",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "GUITextures",
		},
		{
			Key = "GUITextures_Reload",
			Preload = nil,
			Table = nil,
			Load = nil,
			Deprecated = "GUITextures",
		},
		{
			Key = "SettlerUpgradeCategory",
			Preload = CppLogic.ModLoader.PreLoadUpgradeCategory,
			Table = UpgradeCategories,
			Load = CppLogic.ModLoader.AddSettlerUpgradeCategory,
			Type = "kv",
		},
		{
			Key = "BuildingUpgradeCategory",
			Preload = CppLogic.ModLoader.PreLoadUpgradeCategory,
			Table = UpgradeCategories,
			Load = CppLogic.ModLoader.AddBuildingUpgradeCategory,
			Type = "kv",
		},
		{
			Key = "ExperienceClasses",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddExperienceClass,
			Type = "kv",
		},
		{
			Key = "SoundGroups",
			Preload = nil,
			Table = Sounds,
			Load = CppLogic.ModLoader.AddSounds,
			Type = "sound",
		},
		{
			Key = "StringTableTexts",
			Preload = nil,
			Table = nil,
			Load = ModLoader.LoadSTTOverride,
			Type = "kv",
		},
		{
			Key = "Fonts",
			Preload = nil,
			Table = nil,
			Load = CppLogic.ModLoader.AddFont,
		},
		{
			Key = "FeedbackEventSoundData",
			Load = CppLogic.ModLoader.LoadFeedbackEventSoundData,
			ObjectMerge = "FeedbackEventSoundDataMerges",
			ObjectMergeFunc = CppLogic.ModLoader.GetFeedbackEventMem,
		},
		{
			Key = "ConfigFileMerges_",
			ObjectMerge = "ConfigFileMerges",
			Type = "config",
			ObjectMergeFunc = function(t)
				if t == "LogicProperties" then
					return CppLogic.ModLoader.GetLogicPropertiesMem()
				elseif t == "PlayerAttractionProps" then
					return CppLogic.ModLoader.GetPlayerAttractionPropsMem()
				else
					assert(false, "unknown config merge type "..tostring(t))
					---@diagnostic disable-next-line: missing-return
				end
			end,
		},
		{
			Key = "Players",
			Type = "player",
		},
	}
	return r
end

---@type table<string, CManifestType>
ModLoader.ManifestType = {
	default = {
		Preload = function(t, manifest)
			local preload = t.Preload
			if not preload then
				return
			end
			local entries = manifest[t.Key]
			for _, k in ipairs(entries) do
				if type(k) == "string" then
					preload(k)
				end
			end
		end,
		Load = function(t, manifest)
			local add = t.Load
			if not add then
				return
			end
			local entries = manifest[t.Key]
			for _, k in ipairs(entries) do
				add(k)
			end
		end,
		Merge = function(t, into, from)
			local function contains(t, v)
				for _, d in ipairs(t) do
					if d == v then
						return true
					end
				end
				return false
			end
			local at = into[t.Key]
			for _, d in ipairs(from[t.Key]) do
				if not contains(at, d) then
					table.insert(at, d)
				end
			end
			if t.ObjectMerge then
				---@type ManifestMergeOperation[]
				local merges = into[t.ObjectMerge]
				for _, id in pairs(from[t.Key]) do
					for _, merge in ipairs(merges) do
						if not merge.DoNotRemoveOnOverride and merge.AppliesTo ~= "all" then
							local to = merge.AppliesTo
							---@cast to (string|number)[]
							for i = table.getn(to), 1, -1 do
								local id2 = merge.AppliesTo[i]
								if id2 == id then
									table.remove(to, i)
								end
							end
						end
					end
				end
				for i = table.getn(merges), 1, -1 do
					local to = merges[i].AppliesTo
					---@cast to (string|number)[]
					if to ~= "all" and table.getn(to) == 0 then
						table.remove(merges, i)
					end
				end
				---@type ManifestMergeOperation[]
				local merges_from = from[t.ObjectMerge]
				for _, m in ipairs(merges_from) do
					table.insert(merges, m)
				end
			end
		end,
		Fix = function(t, manifest)
			local data = t.Table
			if not data then
				return
			end
			local entries = manifest[t.Key]
			local function deref(d)
				for k, v in pairs(data) do
					if v == d then
						return k
					end
				end
				return d
			end
			for i, e in ipairs(entries) do
				entries[i] = deref(e)
			end
			if t.ObjectMerge then
				---@type ManifestMergeOperation[]
				local merges = manifest[t.ObjectMerge]
				for _, merge in ipairs(merges) do
					if merge.AppliesTo ~= "all" then
						local to = merge.AppliesTo
						---@cast to (string|number)[]
						for i, m in ipairs(to) do
							to[i] = deref(m)
						end
					end
				end
			end
		end,
		PerformObjectMerge = function(t, manifest)
			if not t.ObjectMerge or not t.ObjectMergeFunc then
				return
			end
			---@type ManifestMergeOperation[]
			local merges = manifest[t.ObjectMerge]
			if not merges then
				return
			end
			for _, merge in ipairs(merges) do
				local to = merge.AppliesTo
				if to == "all" then
					to = t.Table
				end
				---@cast to (string|number)[]
				for _, id in ipairs(to) do
					xpcall(function()
							   merge.MergeFunc(t.ObjectMergeFunc(id), id)
						   end, LuaDebugger.Log)
					if t.ObjectPostMerge then
						t.ObjectPostMerge(id)
					end
				end
			end
		end,
	},
	kv = {
		Preload = function(t, manifest)
			local preload = t.Preload
			if not preload then
				return
			end
			local entries = manifest[t.Key]
			local data = t.Table
			for k, _ in pairs(entries) do
				if type(k) == "string" then
					preload(k)
				end
			end
		end,
		Load = function(t, manifest)
			local add = t.Load
			if not add then
				return
			end
			local entries = manifest[t.Key]
			for k, v in pairs(entries) do
				---@diagnostic disable-next-line: redundant-parameter
				add(k, v)
			end
		end,
		Merge = function(t, into, from)
			local at = into[t.Key]
			for u, v in pairs(from[t.Key]) do
				at[u] = v
			end
			if t.ObjectMerge then
				---@type ManifestMergeOperation[]
				local merges = into[t.ObjectMerge]
				for id, _ in pairs(from[t.Key]) do
					for _, merge in ipairs(merges) do
						if not merge.DoNotRemoveOnOverride and merge.AppliesTo ~= "all" then
							local to = merge.AppliesTo
							---@cast to (string|number)[]
							for i = table.getn(to), 1, -1 do
								local id2 = merge.AppliesTo[i]
								if id2 == id then
									table.remove(to, i)
								end
							end
						end
					end
				end
				for i = table.getn(merges), 1, -1 do
					local to = merges[i].AppliesTo
					---@cast to (string|number)[]
					if to ~= "all" and table.getn(to) == 0 then
						table.remove(merges, i)
					end
				end
				---@type ManifestMergeOperation[]
				local merges_from = from[t.ObjectMerge]
				for _, m in ipairs(merges_from) do
					table.insert(merges, m)
				end
			end
		end,
		Fix = function(t, manifest)
			local data = t.Table
			if not data then
				return
			end
			local entries = manifest[t.Key]
			local function deref(d)
				for k, v in pairs(data) do
					if v == d then
						return k
					end
				end
				return d
			end
			local change = {}
			for k, _ in pairs(entries) do
				local kn = deref(k)
				if kn ~= k then
					change[k] = kn
				end
			end
			for k, kn in pairs(change) do
				entries[kn] = entries[k]
				entries[k] = nil
			end
			if t.ObjectMerge then
				---@type ManifestMergeOperation[]
				local merges = manifest[t.ObjectMerge]
				for _, merge in ipairs(merges) do
					if merge.AppliesTo ~= "all" then
						local to = merge.AppliesTo
						---@cast to (string|number)[]
						for i, m in ipairs(to) do
							to[i] = deref(m)
						end
					end
				end
			end
		end,
		PerformObjectMerge = function(t, manifest)
			if not t.ObjectMerge or not t.ObjectMergeFunc then
				return
			end
			---@type ManifestMergeOperation[]
			local merges = manifest[t.ObjectMerge]
			if not merges then
				return
			end
			for _, merge in ipairs(merges) do
				local to = merge.AppliesTo
				if to == "all" then
					to = {}
					for k, _ in pairs(t.Table) do
						table.insert(to, k)
					end
				end
				---@cast to (string|number)[]
				for _, id in ipairs(to) do
					xpcall(function()
							   merge.MergeFunc(t.ObjectMergeFunc(id), id)
						   end, LuaDebugger.Log)
					if t.ObjectPostMerge then
						t.ObjectPostMerge(id)
					end
				end
			end
		end,
	},
	sound = {
		Preload = function(t, manifest)
		end,
		Load = function(t, manifest)
			local add = t.Load
			if not add then
				return
			end
			local entries = manifest[t.Key]
			for _, k in ipairs(entries) do
				---@diagnostic disable-next-line: deprecated
				add(unpack(k))
			end
		end,
		Merge = function(t, into, from)
			local at = into[t.Key]
			for _, sg in ipairs(from[t.Key]) do
				local c = false
				for i, s in ipairs(at) do
					if sg[1] == s[1] then
						c = true
						at[i] = sg
					end
				end
				if not c then
					table.insert(at, sg)
				end
			end
		end,
		Fix = function(t, manifest)

		end,
	},
	config = {
		Preload = function(t, manifest)
		end,
		Load = function(t, manifest)
		end,
		Merge = function(t, into, from)
			local function contains(t, v)
				for _, d in ipairs(t) do
					if d == v then
						return true
					end
				end
				return false
			end
			local at = into[t.Key]
			for _, d in ipairs(from[t.Key]) do
				if not contains(at, d) then
					table.insert(at, d)
				end
			end
			if t.ObjectMerge then
				---@type ManifestMergeOperation[]
				local merges = into[t.ObjectMerge]
				---@type ManifestMergeOperation[]
				local merges_from = from[t.ObjectMerge]
				for _, m in ipairs(merges_from) do
					table.insert(merges, m)
				end
			end
		end,
		Fix = function(t, manifest)
		end,
		PerformObjectMerge = function(t, manifest)
			if not t.ObjectMerge then
				return
			end
			---@type ManifestMergeOperation[]
			local merges = manifest[t.ObjectMerge]
			if not merges then
				return
			end
			for _, merge in ipairs(merges) do
				local to = merge.AppliesTo
				assert(to ~= "all")
				---@cast to (string|number)[]
				for _, id in ipairs(to) do
					xpcall(function()
							   merge.MergeFunc(t.ObjectMergeFunc(id), id)
						   end, LuaDebugger.Log)
				end
			end
		end,
	},
	player = {
		Preload = function(t, manifest)
		end,
		Load = function(t, manifest)
			local pid = (ModLoader.ReservedPlayerIds or 8) + 1
			local pd = manifest.Players or {}
			for k, v in pairs(pd) do
				pd[k] = pid
				pid = pid + 1
			end
			CppLogic.ModLoader.SetMaxPlayers(pid - 1)
		end,
		Merge = function(t, into, from)
			local i = into.Players
			if not i then
				i = {}
				into.Players = i
			end
			local f = from.Players
			if not f then
				return
			end
			for k, v in pairs(f) do
				assert(i[k] == nil, "player name already in use")
				i[k] = v
			end
		end,
		Fix = function(t, manifest)
		end,
	},
}

--- merges all manifest entries from from into into
--- @param into Manifest
--- @param from Manifest
function ModLoader.MergeManifest(into, from)
	ModLoader.FillMissingManifestEntries(into)
	ModLoader.FillMissingManifestEntries(from)
	local mt = ModLoader.ManifestTypes()
	for _, m in ipairs(mt) do
		ModLoader.ManifestType[m.Type or "default"].Merge(m, into, from)
	end
end

--- walks a mod list, discovers and adds all requirements
--- @param req string[]
--- @param modlist ModList|nil
--- @param checkUserRequested boolean|nil
--- @param failuresToList boolean?
--- @return ModList
function ModLoader.DiscoverRequired(req, modlist, checkUserRequested, failuresToList)
	modlist = modlist or {Mods = {}, Incompatible = {}, Failed = {}, UISettings = ModLoader.LoadUISettings()}
	local userreq, userfail = {}, {}
	local function checkfail(cond, msg)
		if failuresToList then
			if not cond then
				table.insert(modlist.Failed, msg)
				return false
			end
		else
			assert(cond, msg)
		end
		return true
	end
	for _, r in ipairs(req) do
		local name, cmp, sett = ModLoader.ParseModString(r)
		local found = false
		for _, m in ipairs(modlist.Mods) do
			if m.Name == name then
				found = true
				checkfail(cmp(m.Version), "mod version missmatch: requested "..r.." has "..m.Name.."@"..m.Version.." already loading")
				for _, s in ipairs(m.Settings) do
					if sett[s.Key] then
						checkfail(sett[s.Key] == s.Set, "mod setting missmatch: requested "..r.." has "..s.Key.."="..s.Set.." already loading")
					end
				end
				break
			end
		end
		if not found then
			local m = CppLogic.ModLoader.GetModpackInfo(name)
			if type(m) == "table" then
				local good = checkfail(cmp(m.Version), "mod version missmatch: requested "..r.." has "..m.Name.."@"..m.Version)
				if checkUserRequested then
					good = checkfail(m.UserRequestable or m.MainmenuMod, name.." is user requested, but not marked as user requestable or mainmenu")
					if not m.UserRequestable then
						good = false
					else
						if not ModLoader.CheckUserRequestedMod(m.Name) then
							good = false
						end
					end
					table.insert(good and userreq or userfail, m.Name)
				end
				if good then
					for _, s in ipairs(m.Settings) do
						if sett[s.Key] then
							s.Set = sett[s.Key]
						elseif s.UI and modlist.UISettings[name] and modlist.UISettings[name][s.Key] then
							s.Set = modlist.UISettings[name][s.Key]
						end
					end
					table.insert(modlist.Mods, m)
					for _, i in ipairs(m.Incompatible) do
						local f = false
						for _, i2 in ipairs(modlist.Incompatible) do
							if i == i2 then
								f = true
								break
							end
						end
						if not f then
							table.insert(modlist.Incompatible, i)
						end
					end
					ModLoader.DiscoverRequired(m.Required, modlist)
				end
			else
				checkfail(false, "missing mod: "..name)
			end
		end
	end
	if checkUserRequested then
		local s = modlist.UserRequestedLog or ""
		if userreq[1] then
			if s ~= "" then
				s = s.."\n"
			end
			s = s.."ModLoader: loading user-requested modpacks: "..table.concat(userreq, ", ")
		end
		if userfail[1] then
			if s ~= "" then
				s = s.."\n"
			end
			s = s.."ModLoader: user-requested modpacks denied: "..table.concat(userfail, ", ")
		end
		modlist.UserRequestedLog = s
	end
	return modlist
end

--- checks a modlist and sorts it
--- ... [2] overrides [1]
--- @param modlist ModList
--- @param failuresToList boolean?
function ModLoader.SortMods(modlist, failuresToList)
	---@generic T
	---@param t T[]
	---@param v T
	---@return T|nil
	local function contains(t, v)
		for _, d in ipairs(t) do
			if d == v then
				return d
			end
		end
		return nil
	end
	local function checkfail(cond, msg)
		if failuresToList then
			if not cond then
				table.insert(modlist.Failed, msg)
			end
		else
			assert(cond, msg)
		end
	end
	for _, m in ipairs(modlist.Mods) do
		local c = contains(modlist.Incompatible, m.Name)
		if c then
			local with = "Map"
			for _, mp in ipairs(modlist.Mods) do
				if contains(mp.Incompatible, m.Name) then
					with = mp.Name
					break
				end
			end
			checkfail(false, "incompatibility found: "..m.Name.." with "..with)
		end
	end

	local old = modlist.Mods
	---@type ModpackDesc[]
	local new = {}
	table.sort(old, function(a, b)
		return a.Name < b.Name
	end)

	---@param m ModpackDesc
	---@return boolean
	local function hasReqirements(m)
		for _, e in ipairs(old) do
			if contains(m.Override, e.Name) then
				return false
			end
		end
		return true
	end

	while old[1] do
		local i = 1
		local added = 0
		while old[i] do
			local m = old[i]
			if hasReqirements(m) then
				added = added + 1
				table.insert(new, m)
				table.remove(old, i)
			else
				i = i + 1
			end
		end
		if added == 0 then
			checkfail(false, "circular override")
		end
	end

	modlist.Mods = new
end

--- loads a ModPack bba, if present
--- @param mod ModpackDesc|string
--- @return ModpackDesc
function ModLoader.LoadMod(mod)
	if type(mod) == "string" then
		mod = CppLogic.ModLoader.GetModpackInfo(mod)
		assert(type(mod) == "table")
	end
	mod.Archive = CppLogic.ModLoader.LoadModpackBBA(mod.Name)
	return mod
end

--- initializes mod (load its loader, then call Init)
--- @param mod ModpackDesc
function ModLoader.InitMod(mod)
	if mod.DataMod and mod.LoaderPath ~= "" then
		Script.Load(mod.LoaderPath)
		xpcall(function()
				   ModLoader[mod.Name].Settings = {}
				   for _, s in ipairs(mod.Settings) do
					   local o = s.Set or s.Options[1]
					   if o == "true" then
						   ---@diagnostic disable-next-line: undefined-field
						   ModLoader[mod.Name].Settings[s.Key] = true
					   elseif o == "false" then
						   ---@diagnostic disable-next-line: undefined-field
						   ModLoader[mod.Name].Settings[s.Key] = false
					   else
						   ---@diagnostic disable-next-line: undefined-field
						   ModLoader[mod.Name].Settings[s.Key] = o
					   end
				   end
				   ---@diagnostic disable-next-line: undefined-field
				   ModLoader[mod.Name].Init(mod)
			   end, function(err)
				   CppLogic.ModLoader.InvalidModPackPanic("failed to initialize "..mod.Name..": "..err)
			   end)
	end
end

--- @param modlist ModList
function ModLoader.LoadArchives(modlist)
	-- [n] ... [2] overrides [1]
	-- always inserted after s5x -> {s5x, n, ..., 2, 1}
	for i, m in ipairs(modlist.Mods) do
		modlist.Mods[i] = ModLoader.LoadMod(m)
	end
end

--- loads a modlst
--- @param modlist ModList
function ModLoader.LoadMods(modlist)
	-- [n] ... [2] overrides [1]
	ModLoader.LoadArchives(modlist)
	local mapManifest = ModLoader.Manifest
	ModLoader.Manifest = {}
	-- s5x [n] ... [2] overrides [1]
	for _, m in ipairs(modlist.Mods) do
		ModLoader.InitMod(m)
	end
	ModLoader.MergeManifest(ModLoader.Manifest, mapManifest)
end

--- removes no longer needed ModPack bbas
--- @param modlist ModList
--- @param script boolean|nil
--- @param lib boolean|nil
--- @param force boolean|nil
function ModLoader.CleanupMods(modlist, script, lib, force)
	for _, m in ipairs(modlist.Mods) do
		if m.Archive then
			if force or (not m.KeepArchive and (script or m.ScriptPath == "") and (lib or not m.ScriptLib)) then
				m.Archive:Remove()
				m.Archive = nil
				if m.RedirectLayer then
					m.RedirectLayer:Remove()
					m.RedirectLayer = nil
				end
			end
		end
	end
end

--- discovers mods and loads them
function ModLoader.RequireModList()
	xpcall(function()
			   ---@type ModList
			   ModLoader.ModList = {Mods = {}, Incompatible = {}, Failed = {}, UISettings = ModLoader.LoadUISettings()}
			   if ModLoader.MapInfo.IsSavegame or ModLoader.MapInfo.IsReplay then
				   local _, ml = ModLoader.ParseSaveGUID(ModLoader.MapInfo.MapGUID, ModLoader.MapInfo.MapName,
														 ModLoader.MapInfo.MapType, ModLoader.MapInfo.MapCampagnName
				   )
				   ModLoader.RequiredMods = ml
			   else
				   local r, i = CppLogic.ModLoader.MapGetModPacks(Framework.GetCurrentMapName(), Framework.GetCurrentMapTypeAndCampaignName())
				   if r[1] then
					   if not ModLoader.RequiredMods[1] then
						   ModLoader.RequiredMods = r
					   else
						   for _, m in ipairs(r) do
							   table.insert(ModLoader.RequiredMods, m)
						   end
					   end
				   end
				   ModLoader.ModList.Incompatible = i
			   end
			   ModLoader.DiscoverRequired(ModLoader.RequiredMods, ModLoader.ModList)
			   if not ModLoader.MapInfo.IsSavegame and not ModLoader.MapInfo.IsReplay then
				   ModLoader.DiscoverUserRequested(ModLoader.ModList)
				   local log = ModLoader.ModList.UserRequestedLog
				   if LuaDebugger.Log and log and log ~= "" and log ~= " " then
					   LuaDebugger.Log(log)
				   end
			   end
			   ModLoader.SortMods(ModLoader.ModList)
			   ModLoader.LoadMods(ModLoader.ModList)
			   ModLoader.StoreModList(ModLoader.ModList)
		   end, function(msg)
			   CppLogic.ModLoader.InvalidModPackPanic(msg)
		   end)
end

--- serializes a modlist to a string
---@param ml ModpackDesc[]
---@param noVers boolean
---@param select nil|fun(mp:ModpackDesc):boolean
---@param defaultSetting boolean?
---@param writeUI boolean?
---@return string
function ModLoader.SerializeModList(ml, noVers, select, defaultSetting, writeUI)
	if not select then
		select = function() return true end
	end
	local s = ""
	for _, m in ipairs(ml) do
		if select(m) then
			s = s..";"..m.Name
			if not noVers then
				s = s.."@"..m.Version
			end
			for _, se in ipairs(m.Settings) do
				if not se.UI or writeUI then
					local to = se.Set
					if not to and defaultSetting then
						to = se.Options[1]
					end
					if to and se.Key ~= "" then
						s = s.."?"..se.Key.."="..to
					end
				end
			end
		end
	end
	if s == "" then
		s = ";"
	end
	return s
end

--- stores modlist for savegames
---@param ml ModList
function ModLoader.StoreModList(ml)
	local s = ModLoader.SerializeModList(ml.Mods, false, nil, true)
	CppLogic.ModLoader.SetModPackList(s)
end

---loads modlist
---@param s string|nil
---@return string[]
function ModLoader.LoadModList(s)
	s = s or CppLogic.ModLoader.GetModPackList()
	if not s then
		return {}
	end
	local r = {}
	for m in string.gfind(s, "([%w_/\\@<>=%.\\?]+)") do
		table.insert(r, m)
	end
	return r
end

---parses mod versioned name
---@param s string
---@return string name
---@return fun(v:string):boolean validate
---@return table<string,string> settings
function ModLoader.ParseModString(s)
	local f, _, n, op, v, set = string.find(s, "^([%w_/\\]+)([@<>=]*)([%w_/\\%.]*)([\\?]?[%w\\?=]*)$")
	if not f then
		assert(false, "mod name is invalid: "..s)
	end
	---@param v string
	---@return number[]
	local function parsenumbers(v)
		local t = {}
		for n in string.gfind(v, "(%d+)") do
			table.insert(t, tonumber(n))
		end
		return t
	end
	local cmp = nil
	if op == "@" then
		cmp = function(w)
			return v == w
		end
	elseif op == "==" then
		cmp = function(w)
			return v == string.sub(w, 1, string.len(v))
		end
	elseif op == "<=" then
		cmp = function(w)
			local vn = parsenumbers(v)
			local wn = parsenumbers(w)
			local i = 1
			while vn[i] and wn[i] do
				if vn[i] < wn[i] then
					return false
				elseif vn[i] > wn[i] then
					return true
				end
				i = i + 1
			end
			if not vn[i] and not wn[i] then
				return true
			elseif wn[i] then
				return false
			else
				return true
			end
		end
	elseif op == ">=" then
		cmp = function(w)
			local vn = parsenumbers(v)
			local wn = parsenumbers(w)
			local i = 1
			while vn[i] and wn[i] do
				if vn[i] > wn[i] then
					return false
				elseif vn[i] < wn[i] then
					return true
				end
				i = i + 1
			end
			if not vn[i] and not wn[i] then
				return true
			elseif wn[i] then
				return true
			else
				return false
			end
		end
	elseif op and op ~= "" then
		assert(false, "invalid operator: "..s)
	end
	if not cmp then
		cmp = function() return true end
	end
	local settings = {}
	for k, v in string.gfind(set, "\\?(%w+)=(%w+)") do
		settings[k] = v
	end
	return n, cmp, settings
end

--- loads script mods
function ModLoader.LoadModScripts()
	if ModLoader.ModScriptsLoaded then
		return
	end
	ModLoader.ModScriptsLoaded = true
	for _, m in ipairs(ModLoader.ModList.Mods) do
		if m.ScriptMod and m.ScriptPath ~= "" then
			Script.Load(m.ScriptPath)
		end
	end
	ModLoader.CleanupMods(ModLoader.ModList, true)
end

--- executes ScriptPath of a ModPack, to be used from your mapscript if no ModLoader is present
--- does not handle modpack dependencies
--- @param name string
--- @return ModpackDesc
function ModLoader.LoadScriptMod(name)
	local mod = CppLogic.ModLoader.GetModpackInfo(name)
	assert(type(mod) ~= "string")
	assert(mod.ScriptMod)
	assert(not mod.DataMod)
	mod.Archive = CppLogic.ModLoader.LoadModpackBBA(name)
	Script.Load(mod.ScriptPath)
	if not mod.KeepArchive then
		mod.Archive:Remove()
	end
	return mod
end

--- user requested mods allowed by default
--- @param modname string
--- @return boolean
function ModLoader.IsUserRequestedModWhitelisted(modname)
	if modname == "test" or modname == "WideScreenMode" or modname == "BugFixes" or modname == "MPW_Core" or
		modname == "MPW_CombatPlus" or modname == "MPW_AOE" or modname == "MPW_Territory" or modname == "QualityOfLife" or modname == "AdvancedUI" or
		modname == "HookAdaptor" then
		return true
	end
	if not ModLoader.UserRequestedModWhitelisted then
		local _, _, ur = CppLogic.ModLoader.MapGetModPacks(Framework.GetCurrentMapName(), Framework.GetCurrentMapTypeAndCampaignName())
		ModLoader.UserRequestedModWhitelisted = ur
	end
	for _, s in ipairs(ModLoader.UserRequestedModWhitelisted) do
		if s == modname then
			return true
		end
	end
	return false
end

--- parse user requested mods and add them to the mod list
--- @param modlist ModList
--- @param requested string|string[]|nil
--- @param failuresToList boolean?
function ModLoader.DiscoverUserRequested(modlist, requested, failuresToList)
	if not requested then
		requested = GDB.GetString("CppLogic\\UserRequestedMods")
	end
	---@type string[]
	local l
	if type(requested) == "string" then
		l = ModLoader.LoadModList(requested)
	else
		l = requested
	end
	if not ModLoader.CheckUserRequestedMod then
		return
	end
	ModLoader.DiscoverRequired(l, modlist, true, failuresToList)
end

--- loads user settings of all mods
--- @param requested string|string[]|nil
--- @return table<string,table<string,string>>
function ModLoader.LoadUISettings(requested)
	if not requested then
		requested = GDB.GetString("CppLogic\\UserRequestedMods")
	end
	---@type string[]
	local l
	if type(requested) == "string" then
		l = ModLoader.LoadModList(requested)
	else
		l = requested
	end
	local t = {}
	for _, m in ipairs(l) do
		local n, _, s = ModLoader.ParseModString(m)
		t[n] = s
	end
	return t
end

--- adds empty tables, for compatibility with old modloaders
--- @param manifest Manifest
function ModLoader.FillMissingManifestEntries(manifest)
	if manifest.MissingFilled then
		return
	end
	local mt = ModLoader.ManifestTypes()
	local function getdepr(d)
		for _, m in ipairs(mt) do
			if m.Key == d then
				return m
			end
		end
		assert(false)
	end
	for _, m in ipairs(mt) do
		local t = ModLoader.ManifestType[m.Type or "default"]
		if not manifest[m.Key] then
			manifest[m.Key] = {}
		elseif m.Deprecated then
			local n = getdepr(m.Deprecated)
			ModLoader.ManifestType[n.Type or "default"].Merge(n, manifest, {
				[n.Key] = manifest[m.Key],
			})
		end
		if m.ObjectMerge then
			if not manifest[m.ObjectMerge] then
				manifest[m.ObjectMerge] = {}
			end
		end
		t.Fix(m, manifest)
	end
	manifest.MissingFilled = true
end

---@param name string
---@param into string|boolean|nil
function ModLoader.LoadSTTOverride(name, into)
	if type(into) ~= "string" then
		into = nil
	end
	local langs = ModLoader.LanguageOrder or {XNetworkUbiCom.Tool_GetCurrentLanguageShortName(), "en", "de"}
	for _, l in ipairs(langs) do
		if CppLogic.ModLoader.LoadStringTableTextOverrides(name, l, into) >= 0 then
			return
		end
	end
	assert(false, "cannot find STT override file "..name)
end

---parses a savegame guid into map guid and mod list
---returns nil, if map could not be found
---@param guid string
---@param mapname string
---@param maptype number
---@param cname string
---@return string|nil mapguid
---@return string[]|nil modlist
function ModLoader.ParseSaveGUID(guid, mapname, maptype, cname)
	local _, mapguid, _, err = CppLogic.API.MapGetDataPath(mapname, maptype, cname, true)
	if err then
		return nil, nil
	end
	local len = string.len(mapguid)
	local g = string.sub(guid, 1, len)
	if g ~= mapguid then
		return nil, nil
	end
	local ml = ModLoader.LoadModList(string.sub(guid, len + 1))
	return g, ml
end

---	unloads all script lib bbas
function ModLoader.UnloadScriptLibs()
	ModLoader.CleanupMods(ModLoader.ModList, true, true)
end

function ModLoader.FixExtraPlayers()
    if not Score then
        return
    end
	local max = CppLogic.ModLoader.GetMaxPlayers()
	for i = 9, max do
		Score.Player[i] = {}
		Score.Player[i]["all"] = 0
		Score.Player[i]["resources"] = 0
		Score.Player[i]["buildings"] = 0
		Score.Player[i]["technology"] = 0
		Score.Player[i]["settlers"] = 0
		Score.Player[i]["battle"] = 0
	end
end

---@param obj CppStructAccess
---@return CppBBObjectAccess
function ModLoader.AutoUpgradeDamageClass(obj)
	local c = obj:AsObjectAccess()
	if c:ObjectType() == "GGL::CDamageClassProps" then
		---@type table<string, number>
		local back = {}
		for f in c:Fields() do
			back[f:Name()] = f:AsFieldAccess():Get()
		end
		c:New("CppLogic::Mod::Config::DamageClassExt", false)
		for n, v in pairs(back) do
			c[n]:AsFieldAccess():Set(v)
		end
	end
	return c
end

---@param ac number|string
---@param getFactor table<string, number>|fun(dc:string):number
---@return ManifestMergeOperation
function ModLoader.MakeAddArmorClassMerge(ac, getFactor)
	---@type ManifestMergeOperation
	local t = {
		AppliesTo = "all",
		MergeFunc = function(obj, ty)
			obj = ModLoader.AutoUpgradeDamageClass(obj)
			local fact = 1
			---@cast ty string
			if type(getFactor) == "function" then
				fact = getFactor(ty)
			else
				fact = getFactor[ty] or 1
			end
			obj.ExtraArmorClass:AsListAccess():Insert(function(toinsert)
				toinsert:AsStructAccess().ArmorClass:AsFieldAccess():Set(ac)
				toinsert:AsStructAccess().Factor:AsFieldAccess():Set(fact)
			end)
		end
	}
	return t
end

Trigger.RequestTriggerBackup = Trigger.RequestTrigger
