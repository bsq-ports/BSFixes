#include "main.hpp"
#include "Haptics.hpp"

#include "scotland2/modloader.h"
#include "beatsaber-hook/api.hpp"

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

MOD_EXTERN_FUNC void setup(CModInfo* info) noexcept {
    *info = modInfo.to_c();
}

MOD_EXTERN_FUNC void late_load() noexcept {
    i2c::functions::initialize();
    BSFixes::InstallHapticsFix();
}
