cmake_minimum_required(VERSION 4.0)
project(S5CppLogic)

enable_language(CXX ASM)

set(CMAKE_CXX_STANDARD 23)

find_package(magic_enum REQUIRED)

include(CheckIPOSupported)
check_ipo_supported(RESULT IPO OUTPUT IPO_Err)

if (IPO)
    message("IPO on")
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
else()
    message(WARNING "IPO is not supported: ${IPO_Err}")
endif()

option(DEBUG_FUNCS OFF)
option(INCLUDE_ENV OFF)

set(CMAKE_ASM_COMPILE_OBJECT "<CMAKE_ASM_COMPILER> <FLAGS> -o <OBJECT> -c <SOURCE>")

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_compile_options(-Wno-invalid-offsetof -Wno-microsoft-cast -Wno-microsoft-string-literal-from-predefined)
    add_compile_definitions($<$<COMPILE_LANGUAGE:CXX>:USE_CLANG_NAKED>)
endif()

if (INCLUDE_ENV)
    include_directories(SYSTEM $ENV{INCLUDE})
endif()
if(DEBUG_FUNCS)
    add_compile_definitions($<$<COMPILE_LANGUAGE:CXX>:DEBUG_FUNCS>)
endif()

if (NOT CMAKE_SYSTEM_NAME STREQUAL "Windows")
    message(FATAL_ERROR "needs windows")
endif()
if (NOT CMAKE_SIZEOF_VOID_P EQUAL "4")
    message(FATAL_ERROR "needs 32 bit")
endif()
if (NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "X86")
    message(FATAL_ERROR "needs x86")
endif()

file(DOWNLOAD "https://github.com/mcb5637/Luapp/raw/refs/heads/master/.clang-format"
    "${CMAKE_SOURCE_DIR}/.clang-format"
    TLS_VERIFY ON
)

add_library(LuaDebugger SHARED
        S5CppLogic/dllmain.cpp
        S5CppLogic/luaext.cpp

        S5CppLogic/luafuncs/l_api.cpp
        S5CppLogic/luafuncs/l_combat.cpp
        S5CppLogic/luafuncs/l_effect.cpp
        S5CppLogic/luafuncs/l_entity.cpp
        S5CppLogic/luafuncs/l_entitytype.cpp
        S5CppLogic/luafuncs/l_logic.cpp
        S5CppLogic/luafuncs/l_mem.cpp
        S5CppLogic/luafuncs/l_tech.cpp
        S5CppLogic/luafuncs/l_ua.cpp
        S5CppLogic/luafuncs/l_ui.cpp

        S5CppLogic/Luapp/src50/luapp50_d.cpp

        S5CppLogic/shok/s5_baseDefs.cpp
        S5CppLogic/shok/s5_datastructures.cpp
        S5CppLogic/shok/s5_scriptsystem.cpp

        S5CppLogic/shok/effect/s5_effects.cpp
        S5CppLogic/shok/effect/s5_effects_manual.asm
        S5CppLogic/shok/effect/s5_effecttype.cpp

        S5CppLogic/shok/engine/s5_BBRw.cpp
        S5CppLogic/shok/engine/s5_RWE_2d.cpp
        S5CppLogic/shok/engine/s5_RWE_anim.cpp
        S5CppLogic/shok/engine/s5_RWE_particles.cpp
        S5CppLogic/shok/engine/s5_RWEngine.cpp

        S5CppLogic/shok/entity/s5_animset.cpp
        S5CppLogic/shok/entity/s5_baseprops.cpp
        S5CppLogic/shok/entity/s5_behaviors.cpp
        S5CppLogic/shok/entity/s5_entity.cpp
        S5CppLogic/shok/entity/s5_entity_manual.asm
        S5CppLogic/shok/entity/s5_entitydisplay.cpp
        S5CppLogic/shok/entity/s5_tasklist.cpp

        S5CppLogic/shok/entitytype/s5_behaviorProps.cpp
        S5CppLogic/shok/entitytype/s5_behaviorProps_manual.asm
        S5CppLogic/shok/entitytype/s5_entitytype.cpp

        S5CppLogic/shok/events/s5_events.cpp
        S5CppLogic/shok/events/s5_netevents.cpp

        S5CppLogic/shok/globals/s5_classfactory.cpp
        S5CppLogic/shok/globals/s5_config.cpp
        S5CppLogic/shok/globals/s5_filesystem.cpp
        S5CppLogic/shok/globals/s5_filesystem_maual.asm
        S5CppLogic/shok/globals/s5_framework.cpp
        S5CppLogic/shok/globals/s5_framework_maual.asm
        S5CppLogic/shok/globals/s5_glue.cpp
        S5CppLogic/shok/globals/s5_idmanager.cpp
        S5CppLogic/shok/globals/s5_mapdisplay.cpp
        S5CppLogic/shok/globals/s5_maplogic.cpp
        S5CppLogic/shok/globals/s5_staticlist.cpp

        S5CppLogic/shok/player/s5_ai.cpp
        S5CppLogic/shok/player/s5_player.cpp
        S5CppLogic/shok/player/s5_player_manual.asm

        S5CppLogic/shok/sound/s5_sound.cpp

        S5CppLogic/shok/tech/s5_tech.cpp

        S5CppLogic/shok/ui/s5_guistates.cpp
        S5CppLogic/shok/ui/s5_ui.cpp
        S5CppLogic/shok/ui/s5_widget.cpp

        S5CppLogic/utility/EntityAddonData.cpp
        S5CppLogic/utility/entityiterator.cpp
        S5CppLogic/utility/hooks.cpp
        S5CppLogic/utility/luaserializer.cpp
        S5CppLogic/mod/ModBehavior.cpp
        S5CppLogic/mod/ModConfig.cpp
        S5CppLogic/mod/ModEffect.cpp
        S5CppLogic/mod/ModFilesystem.cpp
        S5CppLogic/mod/ModPlayers.cpp
        S5CppLogic/mod/ModUI.cpp
        S5CppLogic/mod/ModGUIState.cpp
        S5CppLogic/mod/ModEvent.cpp
        S5CppLogic/utility/modloader.cpp
        S5CppLogic/utility/savegame_extra.cpp
        S5CppLogic/utility/SchemaGenerator.cpp
        S5CppLogic/utility/StringUtil.cpp
        S5CppLogic/utility/WinAPIUtil.cpp

        S5CppLogic/Resource.rc
)

target_include_directories(LuaDebugger
        PRIVATE
        S5CppLogic
        S5CppLogic/Luapp/include
        S5CppLogic/lua50
)

target_link_libraries(LuaDebugger PRIVATE
        magic_enum::magic_enum
        "${CMAKE_CURRENT_SOURCE_DIR}/S5CppLogic/lua50/S5Lua5.lib"
)
