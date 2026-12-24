---@diagnostic disable: inject-field
---@type ModPack
ModLoader.YourModName = {
	Manifest = {}, -- see ModLoader.lua
	-- modpack settings will find their way into here. (prefill for ease of use, will be overriden)
	-- if the setting has only true/false options, the value will be a boolean, a string otherwise
	Settings = {
		CoolSetting = "foo",
	},
}

---gets called on loading your ModPack.
---@param mp ModpackDesc
function ModLoader.YourModName.Init(mp)
	--- merge own manifest into the main mods one
	ModLoader.MergeManifest(ModLoader.Manifest, ModLoader.YourModName.Manifest)
end
